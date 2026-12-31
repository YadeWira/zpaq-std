{ One deflate stream at a time, over PPA's engine (vendor/ppa: ppapreflate,
  doc/PREFLATE.md there): a stream -> the bytes it holds and a recipe, and
  back to the same bits. What libppa's ppa_deflate_* do (PPA's ppadeflctx),
  without PPA's PNG codec behind it.

  A recipe's bytes: the codec stream version of PPA that holds its encoder
  (ppapreflate.RecipeVersion, kind 0's taken as 3), then RecipeBytes with
  no tail: what follows the stream is the caller's (consumed).

  A context is one thread's. It keeps the last stream's recipe and tries it
  first on the next one: an archive's streams are mostly made by one
  encoder with one setting. It also keeps the predictor's parameters of the
  last kind-3 recipe searched for on a stream of code lengths neither
  zlib's nor libdeflate's (an encoder PPA does not emulate: PKZIP's in a
  ZIP) and tries them on the next such stream, taking their corrections
  while they are not many more than the search's (PPA 0.8.0's
  ppadeflctx, #33 of PPA). The hints change how long the search takes,
  and which of the recipes that give the stream back is found; never the
  stream a recipe gives back. }
unit pzadefl;

{$I pza.inc}
{$ifopt R-}{$fatal pzadefl: range checks ($R+) are mandatory}{$endif}
{$ifopt Q-}{$fatal pzadefl: overflow checks ($Q+) are mandatory}{$endif}

interface

uses SysUtils, pzaskim, ppadeflate, ppazlib, ppapreflate, ppacorr;

const
  { the highest recipe version this PZA reads: PPA's codec stream version
    7 is the last that adds a deflate encoder (zlib-ng); its 8 is about
    interlaced images, nothing of deflate }
  PZA_RECIPE_VERSION_MAX = 7;
  { zopfli is tried on streams of at most this many bytes (its search and
    its rebuild run zopfli: about 0.2 MB/s), PPA's default level }
  ZOPFLI_MAX = 64 * 1024;
  { and the most iterations the search tries (ppazopfli's TRIES_*). No PZA
    writes a zopfli recipe past either; one read past them is refused, for
    it could keep a processor busy for hours }
  ZOPFLI_ITERATIONS = 100;

type
  TStreamFraming = (sfRaw, sfZlib);

  { a recipe of kind 0 (zlib's parameters) as zpaq-std's codec pza1 holds
    it, the arguments of PPA's deflate.zl: flags bit 0 a bare deflate
    stream, bit 1 the Adler-32 written }
  TZlibRecipe = record
    level, strategy, memLevel, wbits, flags, h0, h1, endPad: Byte;
  end;

  TPzaDefl = class
    maxPlain: SizeInt;
    havePrev: Boolean;
    prev: TDeflRecipe;
    { the last kind-3 recipe's predictor parameters (on a stream of trees
      of its own), and its corrections' bytes per stream byte; corrHint
      False (pza a --best): not tried, the search always }
    corrHint: Boolean;
    haveCorr: Boolean;
    corrPrm: TPredParams;
    corrRate: Double;
    { streams the hints gave (the tests') }
    hits: SizeInt;
    { what the last Analyze cost: the bytes read and those inflated }
    looked: Int64;
    scratch: TZlibScratch;
    constructor Create(aMaxPlain: SizeInt);
    { a[start .. start+n) holds a stream at its start, maybe followed by
      other bytes. True when it is a deflate stream a recipe gives back bit
      for bit: plain, the recipe's bytes, and consumed, the stream's length
      (with its Adler-32 when zlib-framed and it is the right one). }
    function Analyze(const a: TBytes; start, n: SizeInt; framing: TStreamFraming;
      out plain, recipe: TBytes; out consumed: SizeInt): Boolean;
    { Analyze for a stream already parsed: s its bytes, z what
      ppapreflate.Parse gave for them (no tail); z.plain is what it holds }
    function AnalyzeParsed(const s: TBytes; var z: TZStream; out recipe: TBytes): Boolean;
    { plain and a recipe of Analyze's -> the stream. False on a recipe this
      version does not read or that does not fit plain. }
    function Rebuild(const plain, recipe: TBytes; out stream: TBytes): Boolean;
    { whether a recipe is of a later PZA (a version above
      PZA_RECIPE_VERSION_MAX) }
    class function TooNew(const recipe: TBytes): Boolean;
    { a recipe of Analyze's for plain as a TZlibRecipe: True for kind 0 of
      levels 1 to 9 (level 0, stored blocks, is not deflate.zl's) }
    class function AsZlib(const plain, recipe: TBytes; out z: TZlibRecipe): Boolean;
    { a TZlibRecipe's stream for plain; False on parameters out of range }
    function RebuildZlib(const plain: TBytes; const z: TZlibRecipe; out stream: TBytes): Boolean;
  private
    procedure TrimScratch;
  end;

{ Whether a stream of size bytes has more blocks than PZA takes: each costs
  the parser some 400 bytes of memory. More than one every 3 bytes (an
  encoder flushed at every byte gives 2 every 7), or, past 1 MB or so, one
  every 10 (a log flushed at every line of 40 letters has one every 11). }
function TooManyBlocks(blocks, size: SizeInt): Boolean;

implementation

const
  { the most tokens kept in the scratch between streams (4 bytes each) }
  SCRATCH_TOKENS_KEPT = 1 shl 20;

function RecipeVer(const r: TDeflRecipe): Integer;
begin
  Result := RecipeVersion(r);
  if Result < 3 then Result := 3;
end;

function Same(const a, b: TBytes): Boolean;
begin
  Result := (Length(a) = Length(b)) and ((Length(a) = 0) or CompareMem(@a[0], @b[0], Length(a)));
end;

constructor TPzaDefl.Create(aMaxPlain: SizeInt);
begin
  inherited Create;
  maxPlain := aMaxPlain;
  corrHint := True;
end;

{ whether z's first dynamic block has code lengths neither zlib's (nor
  miniz's, zlib-ng's: the same) nor libdeflate's: an encoder of its own.
  False with no dynamic block. }
function OwnTrees(const z: TZStream): Boolean;
var bi: SizeInt;
begin
  for bi := 0 to High(z.blocks) do
    if z.blocks[bi].btype = btDynamic then
      Exit(not ZlibTreesAre(z, bi) and not LibdeflateTrees(z, bi));
  Result := False;
end;

procedure TPzaDefl.TrimScratch;
begin
  if Length(scratch.tokLen) > SCRATCH_TOKENS_KEPT then begin
    scratch.tokLen := nil;
    scratch.tokVal := nil;
  end;
end;

{ a zlib header with FDICT: the stream needs a dictionary it does not hold }
function IsFdict(const a: TBytes; p: SizeInt): Boolean;
var b0, b1: Byte;
begin
  if p + 2 > Length(a) then Exit(False);
  b0 := a[p]; b1 := a[p + 1];
  Result := ((b0 and $0F) = 8) and ((b0 shr 4) <= 7) and ((b1 and $20) <> 0) and
            (((LongWord(b0) shl 8) or b1) mod 31 = 0);
end;

function TooManyBlocks(blocks, size: SizeInt): Boolean;
begin
  Result := (blocks > 1024 + size div 3) or (blocks > 335544 + size div 10);
end;

function TPzaDefl.Analyze(const a: TBytes; start, n: SizeInt; framing: TStreamFraming;
  out plain, recipe: TBytes; out consumed: SizeInt): Boolean;
var s: TBytes; z: TZStream; res: TZResult; df: TDeflFraming; head, k, held, blocks: SizeInt; fits: Boolean;
begin
  plain := nil; recipe := nil; consumed := 0;
  Result := False;
  looked := 0;
  if (start < 0) or (n <= 0) or (start > Length(a) - n) then Exit;
  if framing = sfZlib then begin
    if IsFdict(a, start) then Exit;
    df := dfZlib;
  end else df := dfRaw;
  { read first without keeping anything: its end, and what it would take }
  head := 0;
  if framing = sfZlib then head := 2;
  if n <= head then Exit;
  fits := SkimDeflate(a, start + head, n - head, maxPlain, k, held, blocks);
  looked := head + k;
  if not fits or TooManyBlocks(blocks, k) then Exit;
  { (a zlib stream's Adler-32 comes after its end) }
  Inc(k, head);
  if framing = sfZlib then begin
    if k > n - 4 then k := n else Inc(k, 4);
  end;
  s := Copy(a, start, k);
  res := Parse(s, df, maxPlain, z);
  Inc(looked, k + held);
  if not res.Ok then Exit;
  consumed := k - Length(z.tail);
  if Length(z.tail) > 0 then begin
    SetLength(s, consumed);
    z.tail := nil;
  end;
  Result := AnalyzeParsed(s, z, recipe);
  if Result then plain := z.plain else consumed := 0;
end;

function TPzaDefl.AnalyzeParsed(const s: TBytes; var z: TZStream; out recipe: TBytes): Boolean;
var back, rb, c: TBytes; r: TDeflRecipe; found, own: Boolean;
begin
  recipe := nil;
  Result := False;
  r := Default(TDeflRecipe);
  back := nil;
  found := False;
  if havePrev then begin
    r := prev;
    r.raw := z.raw; r.adlerOk := z.adlerOk; r.header := z.header;
    r.endPad := z.endPad; r.tail := nil;
    found := ppapreflate.Rebuild(z.plain, r, back, 1, @scratch) and Same(back, s);
    TrimScratch;
    if found then Inc(hits);
  end;
  { the last kind-3 recipe's parameters, on a stream of trees of its own:
    their corrections, while not many more than the search's were (the
    trees keep the hint off zlib's streams, whose search finds a recipe of
    a few bytes) }
  own := not found and OwnTrees(z);
  if own and haveCorr and corrHint then begin
    r := Default(TDeflRecipe);
    r.kind := RECIPE_CORR;
    r.pred := corrPrm;
    r.raw := z.raw; r.adlerOk := z.adlerOk; r.header := z.header;
    r.endPad := z.endPad; r.tail := nil;
    try
      c := CorrEncode(z, r.pred);
    except
      on EOutOfMemory do raise;
      on Exception do c := nil;
    end;
    if (Length(c) > 0) and (Length(c) <= 16 + 2 * corrRate * Length(s)) then begin
      r.corr := c;
      found := ppapreflate.Rebuild(z.plain, r, back, 1, @scratch) and Same(back, s);
      TrimScratch;
    end;
    if found then Inc(hits);
  end;
  if not found then begin
    if FindRecipe(s, z, r, RECIPE_KIND_LAST, 1, ENC_LAST, ZOPFLI_MAX) <> dsOk then Exit;
    { worth trying again: what costs one encode (zlib's parameters, miniz,
      libdeflate, zlib-ng) }
    if (r.kind = RECIPE_ZLIB) or
      ((r.kind = RECIPE_ENCODER) and (r.encoder in [ENC_MINIZ, ENC_LIBDEFLATE, ENC_ZLIBNG])) then begin
      havePrev := True;
      prev := r;
    end else if (r.kind = RECIPE_CORR) and own then begin
      haveCorr := True;
      corrPrm := r.pred;
      corrRate := Length(r.corr) / Length(s);
    end;
  end;
  rb := RecipeBytes(r);
  SetLength(recipe, Length(rb) + 1);
  recipe[0] := RecipeVer(r);
  Move(rb[0], recipe[1], Length(rb));
  Result := True;
end;

class function TPzaDefl.TooNew(const recipe: TBytes): Boolean;
begin
  Result := (Length(recipe) > 0) and (recipe[0] > PZA_RECIPE_VERSION_MAX);
end;

class function TPzaDefl.AsZlib(const plain, recipe: TBytes; out z: TZlibRecipe): Boolean;
var pos: SizeInt; r: TDeflRecipe;
begin
  z := Default(TZlibRecipe);
  Result := False;
  if (Length(recipe) < 2) or (recipe[0] < 3) or (recipe[0] > PZA_RECIPE_VERSION_MAX) then Exit;
  pos := 1;
  if ReadRecipe(recipe, pos, Length(plain), 0, r) <> rrOk then Exit;
  if (pos <> Length(recipe)) or (r.kind <> RECIPE_ZLIB) or (Length(r.tail) > 0) then Exit;
  if (r.prm.level < 1) or (r.prm.level > 9) then Exit;
  z.level := r.prm.level; z.strategy := r.prm.strategy;
  z.memLevel := r.prm.memLevel; z.wbits := r.prm.wbits;
  z.flags := Ord(r.raw) or (Ord(r.adlerOk) shl 1);
  z.h0 := r.header[0]; z.h1 := r.header[1]; z.endPad := r.endPad;
  Result := True;
end;

function TPzaDefl.RebuildZlib(const plain: TBytes; const z: TZlibRecipe; out stream: TBytes): Boolean;
var r: TDeflRecipe;
begin
  stream := nil;
  Result := False;
  if (z.level < 1) or (z.level > 9) or (z.strategy > 4) or (z.memLevel < 1) or (z.memLevel > 9) or
     (z.wbits < 8) or (z.wbits > 15) or (z.flags > 3) then Exit;
  r := Default(TDeflRecipe);
  r.kind := RECIPE_ZLIB;
  r.prm.level := z.level; r.prm.strategy := z.strategy;
  r.prm.memLevel := z.memLevel; r.prm.wbits := z.wbits;
  r.raw := (z.flags and 1) <> 0; r.adlerOk := (z.flags and 2) <> 0;
  r.header[0] := z.h0; r.header[1] := z.h1; r.endPad := z.endPad;
  Result := ppapreflate.Rebuild(plain, r, stream, 1, @scratch);
  TrimScratch;
  if not Result then stream := nil;
end;

function TPzaDefl.Rebuild(const plain, recipe: TBytes; out stream: TBytes): Boolean;
var pos: SizeInt; r: TDeflRecipe;
begin
  stream := nil;
  Result := False;
  if (Length(recipe) < 2) or (recipe[0] < 3) or (recipe[0] > PZA_RECIPE_VERSION_MAX) then Exit;
  pos := 1;
  if ReadRecipe(recipe, pos, Length(plain), 0, r) <> rrOk then Exit;
  if (pos <> Length(recipe)) or (RecipeVer(r) <> recipe[0]) then Exit;
  if (r.kind = RECIPE_ENCODER) and (r.encoder = ENC_ZOPFLI) and
     ((r.zop.iterations > ZOPFLI_ITERATIONS) or (Length(plain) > ZOPFLI_MAX)) then Exit;
  Result := ppapreflate.Rebuild(plain, r, stream, 1, @scratch);
  TrimScratch;
  if not Result then stream := nil;
end;

end.
