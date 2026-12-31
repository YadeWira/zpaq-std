{ A file -> its segments and the coded payload, and back.

  A file is cut into segments, in order: bytes kept as they are (a gzip
  header and trailer, a zip's local headers, data descriptors and central
  directory, anything not understood), and deflate streams, each kept as
  the bytes it holds and the recipe that writes it again bit for bit
  (pzadefl, over PPA's engine). The containers are only read to find where
  streams start: a candidate becomes a stream only when its recipe gives it
  back exactly, so a container read wrong costs ratio, never bytes. A
  file with no stream (another format, a zip of stored entries) is one raw
  segment: the model still codes it.

  Found today:
    - gzip: every member, one after another (RFC 1952: FEXTRA, FNAME,
      FCOMMENT, FHCRC);
    - zip: the local headers from the start of the file, entries of method
      8 (deflate), with or without a data descriptor, zip64 sizes; past a
      header that does not fit, the next local header's signature;
    - a zlib stream at the start of the file (a bare .zlib, a git object);
    - PDF: a zlib stream after each "stream" keyword (FlateDecode; the
      dictionaries are not read: any other filter's bytes are not one);
    - SWF: the zlib stream of a compressed one (CWS).

  The payload (codec version 1, or 2 when it has images):
    byte     codec version (CODEC_VERSION)
    byte     model of the data: MODEL_NONE, the data as they are;
             MODEL_ZPAQ, one zpaq block of them (pzazpaq: libzpaq's
             model, zpaq-std's -m4 or -m5); MODEL_ZPAQ_BLOCKS, the data
             cut into zpaq blocks, each with its own model
    varint   number of segments
    per segment:
      byte   type: SEG_RAW, SEG_DEFLATE
      varint SEG_RAW: its length; SEG_DEFLATE: the length of the bytes it
             holds, the length of the stream (checked on rebuild), the
             length of its recipe, then the recipe
    with codec version 2, the images taken out of the data (pzaimage):
      varint number of images (at least 1)
      per image: varint the data's bytes between the image before and this
             one, byte its kind (IMG_SAME, IMG_JPEG, IMG_PNG), and
             IMG_SAME: varint which earlier image it repeats (from 0);
             else varint its size, varint the length of its stream
      the images' streams, one after another: IMG_JPEG, PJA's codec
             stream (versions 5 and 7); IMG_PNG, PPA's
    with MODEL_ZPAQ_BLOCKS:
      varint number of blocks (at least 2)
      per block: varint the data's bytes in it (at least 1), varint the
             length of its zpaq block
    the data: the raw segments' bytes, one after another, then the
    deflate segments' bytes (what they inflate to), one after another;
    through the model (with MODEL_ZPAQ_BLOCKS, the zpaq blocks one after
    another); with codec version 2, without the images. The segments'
    lengths count the images' bytes
  The encoder cuts data longer than ZPAQ_BLOCK (4 times that at
  ZLEVEL_BEST) into the fewest blocks of at most that many bytes, of sizes as even as can be (the first ones a
  byte longer): a cut that depends on the data's length alone, so that the
  payload is the same on every machine, whatever its threads. The blocks
  are coded and decoded at once on CodecThreads threads.
  Varints: 7 bits a byte, low first, at most 9 bytes (63 bits).
  A file with no image taken is written as version 1, which 0.1.0 reads.
  The segment types 2 to 255 are reserved for other compressions, the
  image kinds 3 to 255 for other siblings. }
unit pzacodec;

{$I pza.inc}
{$ifopt R-}{$fatal pzacodec: range checks ($R+) are mandatory}{$endif}
{$ifopt Q-}{$fatal pzacodec: overflow checks ($Q+) are mandatory}{$endif}

interface

uses SysUtils, pzadefl, pzazpaq, pzapar;

const
  { what this PZA reads up to; written: 1, or 2 with images }
  CODEC_VERSION = 2;
  MODEL_NONE = 0;
  MODEL_ZPAQ = 1;
  MODEL_ZPAQ_BLOCKS = 2;
  { the most data bytes in a zpaq block: zpaq-std's blocks at -m4 and -m5
    with a model of 2^24 bytes (b4); a quarter of them costs about 4% (on
    C sources), and this size about 3% against one block of 32 MiB }
  ZPAQ_BLOCK = 16 * 1024 * 1024;
  SEG_RAW = 0;
  SEG_DEFLATE = 1;
  { the most bytes one stream may inflate to }
  MAX_PLAIN = SizeInt(1) shl 30;
  { the most a file's streams may hold in all: CodecKeep }
  KEEP_BASE = 256 * 1024 * 1024;
  KEEP_RATE = 16;
  KEEP_MAX = High(LongInt);

type
  { what the coder saw }
  TCodecStats = record
    Streams: SizeInt;            { deflate streams taken }
    Refused: SizeInt;            { candidates that were not taken }
    StreamBytes: QWord;          { their compressed size }
    PlainBytes: QWord;           { what they inflate to }
    RecipeBytes: QWord;
    RawBytes: QWord;             { kept as they are }
    Images: SizeInt;             { taken out of the streams' and the raw bytes }
    ImageBytes, ImageStreams: QWord;   { their size, and coded }
    Pdf: Boolean;                { the streams are a PDF's }
  end;

const
  IMG_SAME = 0;
  IMG_JPEG = 1;
  IMG_PNG = 2;

type
  TImageRec = record
    gap: SizeInt;                { the data before it, from the image before }
    kind: Byte;
    size: SizeInt;
    same: SizeInt;               { IMG_SAME: the earlier image }
    stream: TBytes;
  end;
  TImageRecs = array of TImageRec;
  TImageBytes = array of TBytes;

  ECodec = class(Exception);
  { written by a later PZA }
  ECodecLater = class(ECodec);
  { holds more data than the caller allows }
  ECodecLimit = class(ECodec);

  { a segment of a file: SEG_RAW, the bytes a[pos .. pos+len); SEG_DEFLATE,
    the stream there, the bytes it holds and its recipe (pzadefl) }
  TCodecSeg = record
    kind: Byte;
    pos, len: SizeInt;
    plain, recipe: TBytes;
  end;
  TCodecSegs = array of TCodecSeg;

var
  { pzaimage's, in a program that uses it. ImagesTake takes the images out
    of data, whose segments end at ends; ImagesBack gives them back (or raises). nil: no
    image is looked for, and a payload with images is a later PZA's }
  ImagesTake: function(var data: TBytes; const ends: array of SizeInt; level, threads: Integer): TImageRecs = nil;
  ImagesBack: function(const recs: TImageRecs; threads: Integer): TImageBytes = nil;
  { the threads a file's zpaq blocks are coded on: set before any work
    (pza's -th), read only after; the payload does not depend on it }
  CodecThreads: Integer = 1;
threadvar
  { the same for the calls of one thread, when not 0 (libpza: each call has
    its own) }
  CallThreads: Integer;
var
  { the most data bytes in a block the encoder cuts: ZPAQ_BLOCK; only the
    tests change it (test_format: blocks of a few KiB) }
  CodecBlock: SizeInt = ZPAQ_BLOCK;

{ A file's segments, in order, covering it all (the codecs' common part:
  this one's and zpaq-std's pza1). False when no stream was found. best
  (pza a --best): every stream searched, no kind-3 hint (pzadefl).
  keepZlib (pza1): only streams TPzaDefl.AsZlib takes are kept, and only
  while the bytes they hold are not more than this in all, so that they are
  never held in memory either; the rest is raw, and so are PDF and SWF
  files, which pza1 leaves as they are. -1: every stream, up to
  CodecKeep. }
function CodecSegments(const a: TBytes; out segs: TCodecSegs; out st: TCodecStats; best: Boolean = False;
  keepZlib: SizeInt = -1): Boolean;

{ where a PDF's header ("%PDF-" and a digit) is, in the first KiB (a MacBinary header may come
  before it); -1: none }
function PdfHeader(const a: TBytes): SizeInt;

{ whether a file is an SWF compressed with zlib }
function IsSwfZlib(const a: TBytes): Boolean;

{ The most bytes the encoder keeps from the streams of a file of size
  bytes: 256 MiB and 16 times the file, never past 2 GiB. A small file may
  inflate to a thousand times its size; the streams that do not fit stay as
  raw bytes, given up while they are inflated. The same on every machine,
  so that the .pza is. (0.1.0 and 0.2.0 had no such limit.) }
function CodecKeep(size: QWord): QWord;

{ The payload for a file: its streams as recipes and their bytes, and
  every other byte as it is, all through the model; a file with no stream
  is one raw segment, still through the model. False for an empty file
  (the caller stores it, as it does a payload not smaller than the file). }
function CodecEncode(const a: TBytes; out payload: TBytes; out st: TCodecStats;
  level: Integer = ZLEVEL_STRONG): Boolean;

{ The file a payload gives. cap: the most bytes it may give (the declared
  size). Raises ECodec on a damaged payload, one of a later PZA, or an
  output that would pass cap; ECodecLimit, before decoding anything, when
  its streams hold more than CodecKeep(cap), which only 0.1.0 and 0.2.0
  wrote, and a file made to exhaust the memory: anyData takes it. }
function CodecDecode(const p: TBytes; cap: QWord; anyData: Boolean = False): TBytes;

implementation

type
  TSeg = TCodecSeg;

  TBuilder = record
    a: TBytes;
    segs: array of TSeg;
    n: SizeInt;
    rawStart: SizeInt;           { the first byte not in a segment yet }
    defl: TPzaDefl;
    room: SizeInt;               { what the streams may still hold }
    zlibOnly: Boolean;           { CodecSegments' keepZlib was given }
    wasted: Int64;               { the cost of the candidates refused }
    st: TCodecStats;
    procedure Add(const s: TSeg);
    { a[start..start+maxLen) may hold a stream at its start: when taken,
      the bytes before it become a raw segment; the stream's length, or 0 }
    function TryAt(start, maxLen: SizeInt; framing: TStreamFraming): SizeInt;
    procedure Finish;
  end;

procedure TBuilder.Add(const s: TSeg);
begin
  if n = Length(segs) then SetLength(segs, 2 * n + 16);
  segs[n] := s;
  Inc(n);
end;

function TBuilder.TryAt(start, maxLen: SizeInt; framing: TStreamFraming): SizeInt;
var s: TSeg; plain, recipe: TBytes; used: SizeInt; z: TZlibRecipe;
begin
  Result := 0;
  { a stream that holds more than there is room for is given up while it is
    inflated }
  defl.maxPlain := MAX_PLAIN;
  if room < MAX_PLAIN then defl.maxPlain := room;
  { candidates that lead nowhere may cost some times the file, no more }
  if wasted > 4 * Int64(KEEP_BASE) + KEEP_RATE * Int64(Length(a)) then Exit;
  if (start < rawStart) or (maxLen <= 0) or (start > Length(a) - maxLen) then Exit;
  if not defl.Analyze(a, start, maxLen, framing, plain, recipe, used) then begin
    Inc(wasted, defl.looked);
    Inc(st.Refused);
    Exit;
  end;
  { passed over, its bytes left for the raw segment }
  if zlibOnly and ((Length(plain) = 0) or not TPzaDefl.AsZlib(plain, recipe, z)) then begin
    Inc(st.Refused);
    Exit(used);
  end;
  Dec(room, Length(plain));
  if start > rawStart then begin
    s := Default(TSeg);
    s.kind := SEG_RAW; s.pos := rawStart; s.len := start - rawStart;
    Add(s);
    Inc(st.RawBytes, s.len);
  end;
  s := Default(TSeg);
  s.kind := SEG_DEFLATE; s.pos := start; s.len := used;
  s.plain := plain; s.recipe := recipe;
  Add(s);
  Inc(st.Streams);
  Inc(st.StreamBytes, used);
  Inc(st.PlainBytes, Length(plain));
  Inc(st.RecipeBytes, Length(recipe));
  rawStart := start + used;
  Result := used;
end;

procedure TBuilder.Finish;
var s: TSeg;
begin
  if rawStart < Length(a) then begin
    s := Default(TSeg);
    s.kind := SEG_RAW; s.pos := rawStart; s.len := Length(a) - rawStart;
    Add(s);
    Inc(st.RawBytes, s.len);
    rawStart := Length(a);
  end;
end;

function U16(const a: TBytes; p: SizeInt): LongWord; inline;
begin
  Result := a[p] or (LongWord(a[p + 1]) shl 8);
end;

function U32(const a: TBytes; p: SizeInt): LongWord; inline;
begin
  Result := U16(a, p) or (U16(a, p + 2) shl 16);
end;

function U64(const a: TBytes; p: SizeInt): QWord; inline;
begin
  Result := U32(a, p) or (QWord(U32(a, p + 4)) shl 32);
end;

function Sig(const a: TBytes; p: SizeInt; b2, b3: Byte): Boolean; inline;
begin
  Result := (p >= 0) and (p + 4 <= Length(a)) and (a[p] = $50) and (a[p + 1] = $4B) and
            (a[p + 2] = b2) and (a[p + 3] = b3);
end;

function BlockThreads: Integer;
begin
  Result := CallThreads;
  if Result < 1 then Result := CodecThreads;
end;

{ gzip members from p on: each member's deflate stream }
procedure ScanGzip(var b: TBuilder; p: SizeInt);
var flg: Byte; j, used: SizeInt; len: SizeInt;
begin
  len := Length(b.a);
  while (p + 18 <= len) and (b.a[p] = $1F) and (b.a[p + 1] = $8B) and (b.a[p + 2] = 8) do begin
    flg := b.a[p + 3];
    if (flg and $E0) <> 0 then Exit;
    j := p + 10;
    if (flg and 4) <> 0 then begin
      if j + 2 > len then Exit;
      j := j + 2 + SizeInt(U16(b.a, j));
    end;
    if (flg and 8) <> 0 then begin
      while (j < len) and (b.a[j] <> 0) do Inc(j);
      Inc(j);
    end;
    if (flg and 16) <> 0 then begin
      while (j < len) and (b.a[j] <> 0) do Inc(j);
      Inc(j);
    end;
    if (flg and 2) <> 0 then Inc(j, 2);
    if j >= len then Exit;
    used := b.TryAt(j, len - j, sfRaw);
    if used = 0 then Exit;
    { the trailer (CRC-32, ISIZE) stays raw; the next member after it }
    p := j + used + 8;
  end;
end;

{ the next local header's signature from p on, or -1 }
function NextLocal(const a: TBytes; p: SizeInt): SizeInt;
begin
  if p < 0 then p := 0;
  while p + 4 <= Length(a) do begin
    if Sig(a, p, 3, 4) then Exit(p);
    Inc(p);
  end;
  Result := -1;
end;

{ zip's local headers from p on. A header whose sizes do not fit the file
  (Krita writes its "mimetype" entry so), or an entry of unknown size whose
  stream is not taken, sends the scan to the next local header's signature
  after it: a signature found inside other data costs a refused candidate,
  never bytes. }
procedure ScanZip(var b: TBuilder; p: SizeInt);
var flags, method, nl, el, id, sz: LongWord; csize, usize: QWord; d, q, e, used, len, maxLen: SizeInt;
    z64, known: Boolean;
begin
  len := Length(b.a);
  while Sig(b.a, p, 3, 4) and (p + 30 <= len) do begin
    flags := U16(b.a, p + 6);
    method := U16(b.a, p + 8);
    csize := U32(b.a, p + 18);
    usize := U32(b.a, p + 22);
    nl := U16(b.a, p + 26);
    el := U16(b.a, p + 28);
    d := p + 30 + SizeInt(nl) + SizeInt(el);
    if d > len then begin p := NextLocal(b.a, p + 4); Continue; end;
    { zip64: the sizes in the extra field 1, those the header gives as FFFFFFFF }
    z64 := False;
    q := p + 30 + SizeInt(nl); e := d;
    while q + 4 <= e do begin
      id := U16(b.a, q); sz := U16(b.a, q + 2);
      if q + 4 + SizeInt(sz) > e then Break;
      if id = 1 then begin
        z64 := True;
        q := q + 4;
        if (usize = $FFFFFFFF) and (sz >= 8) then begin usize := U64(b.a, q); q := q + 8; sz := sz - 8; end;
        if (csize = $FFFFFFFF) and (sz >= 8) then csize := U64(b.a, q);
        Break;
      end;
      q := q + 4 + SizeInt(sz);
    end;
    { the size is known unless a data descriptor gives it after the data }
    known := ((flags and 8) = 0) or (csize <> 0);
    if known and (csize > QWord(len - d)) then begin
      { sizes that do not fit: the stream, if any, as an entry of unknown size }
      known := False;
    end;
    used := 0;
    if (method = 8) and ((flags and 1) = 0) then begin
      if known then maxLen := SizeInt(csize) else maxLen := len - d;
      used := b.TryAt(d, maxLen, sfRaw);
    end;
    if known then e := d + SizeInt(csize)
    else if used > 0 then e := d + used
    else begin p := NextLocal(b.a, d); Continue; end;
    if (flags and 8) <> 0 then begin
      if Sig(b.a, e, 7, 8) then Inc(e, 4);
      if z64 then Inc(e, 20) else Inc(e, 12);
    end;
    p := e;
  end;
end;

function IsZlibHeader(const a: TBytes; p: SizeInt): Boolean;
begin
  Result := (p + 2 <= Length(a)) and ((a[p] and $0F) = 8) and ((a[p] shr 4) <= 7) and
            ((((LongWord(a[p]) shl 8) or a[p + 1]) mod 31) = 0);
end;

function PdfHeader(const a: TBytes): SizeInt;
var p: SizeInt;
begin
  p := 0;
  while (p < 1024) and (p + 8 <= Length(a)) do begin
    if (a[p] = Ord('%')) and (a[p + 1] = Ord('P')) and (a[p + 2] = Ord('D')) and (a[p + 3] = Ord('F')) and
       (a[p + 4] = Ord('-')) and (a[p + 5] in [Ord('0')..Ord('9')]) then Exit(p);
    Inc(p);
  end;
  Result := -1;
end;

function IsSwfZlib(const a: TBytes): Boolean;
begin
  Result := (Length(a) >= 10) and (a[0] = Ord('C')) and (a[1] = Ord('W')) and (a[2] = Ord('S')) and IsZlibHeader(a, 8);
end;

function KeyAt(const a: TBytes; p: SizeInt; const key: string): Boolean;
var k: Integer;
begin
  Result := False;
  if p + Length(key) > Length(a) then Exit;
  for k := 1 to Length(key) do
    if a[p + k - 1] <> Ord(key[k]) then Exit;
  Result := True;
end;

{ a PDF's streams: after the keyword and its end of line (CR LF or LF; some
  write a CR alone), up to the next "endstream": so a damaged stream does
  not run on into the ones after it. "endstream" is a "stream" too, with no
  zlib header after it. }
procedure ScanPdf(var b: TBuilder; p: SizeInt);
var len, q, stop: SizeInt;
begin
  len := Length(b.a);
  stop := p;                     { the next "endstream" from the last one looked for }
  while p + 9 <= len do begin
    if (b.a[p] <> Ord('s')) or not KeyAt(b.a, p, 'stream') then begin Inc(p); Continue; end;
    q := p + 6;
    if b.a[q] = 13 then Inc(q);
    if b.a[q] = 10 then Inc(q);
    p := p + 6;
    if (q = p) or not IsZlibHeader(b.a, q) then Continue;
    if stop < q then begin
      stop := q;
      while (stop < len) and ((b.a[stop] <> Ord('e')) or not KeyAt(b.a, stop, 'endstream')) do Inc(stop);
    end;
    p := q + b.TryAt(q, stop - q, sfZlib);
  end;
end;

{ ---- varints and the payload ---- }

type
  TOut = record
    b: TBytes;
    n: SizeInt;
    procedure Need(k: SizeInt);
    procedure Byte1(v: Byte);
    procedure VarInt(v: QWord);
    procedure Bytes(const s: TBytes; from, count: SizeInt);
  end;

procedure TOut.Need(k: SizeInt);
begin
  if n + k > Length(b) then SetLength(b, 2 * (n + k) + 64);
end;

procedure TOut.Byte1(v: Byte);
begin
  Need(1); b[n] := v; Inc(n);
end;

procedure TOut.VarInt(v: QWord);
begin
  repeat
    if v >= $80 then Byte1(Byte(v and $7F) or $80) else Byte1(Byte(v));
    v := v shr 7;
  until v = 0;
end;

procedure TOut.Bytes(const s: TBytes; from, count: SizeInt);
begin
  if count <= 0 then Exit;
  Need(count);
  Move(s[from], b[n], count);
  Inc(n, count);
end;

function CodecKeep(size: QWord): QWord;
begin
  if size >= (KEEP_MAX - KEEP_BASE) div KEEP_RATE then Exit(KEEP_MAX);
  Result := KEEP_BASE + KEEP_RATE * size;
end;

function CodecSegments(const a: TBytes; out segs: TCodecSegs; out st: TCodecStats; best: Boolean;
  keepZlib: SizeInt): Boolean;
var bd: TBuilder;
begin
  bd := Default(TBuilder);
  bd.a := a;
  bd.zlibOnly := keepZlib >= 0;
  if bd.zlibOnly then bd.room := keepZlib else bd.room := CodecKeep(Length(a));
  bd.defl := TPzaDefl.Create(MAX_PLAIN);
  bd.defl.corrHint := not best;
  try
    if (Length(a) >= 18) and (a[0] = $1F) and (a[1] = $8B) then ScanGzip(bd, 0)
    else if Sig(a, 0, 3, 4) then ScanZip(bd, 0)
    else if IsZlibHeader(a, 0) and (bd.TryAt(0, Length(a), sfZlib) > 0) then
    else if not bd.zlibOnly then begin
      if IsSwfZlib(a) then bd.TryAt(8, Length(a) - 8, sfZlib)
      else if PdfHeader(a) >= 0 then begin
        ScanPdf(bd, PdfHeader(a));
        bd.st.Pdf := bd.st.Streams > 0;
      end;
    end;
    bd.Finish;
  finally
    bd.defl.Free;
  end;
  st := bd.st;
  segs := Copy(bd.segs, 0, bd.n);
  Result := st.Streams > 0;
end;

type
  { a file's data as zpaq blocks: what each thread of ParallelFor does }
  TBlocks = class
    level: Integer;
    data: TBytes;                { Compress: all the blocks' data, one after another }
    starts, lens: array of SizeInt;
    blks: array of TBytes;
    procedure Compress(i: SizeInt);
    procedure Decompress(i: SizeInt);
  end;

procedure TBlocks.Compress(i: SizeInt);
var d: TBytes;
begin
  d := Copy(data, starts[i], lens[i]);
  blks[i] := ZpaqCompress(ZpaqModelHeader(level, d), d);
end;

{ into blks[i]: a block's data grow as they are decoded, so that a
  damaged payload cannot claim memory with the lengths it declares }
procedure TBlocks.Decompress(i: SizeInt);
var b: TBytes;
begin
  b := blks[i];
  blks[i] := ZpaqDecompress(b, lens[i], True);
  if Length(blks[i]) <> lens[i] then raise EZpaq.Create('damaged: a zpaq block shorter than its declared size');
end;

{ CodecEncode, once. keepZlib: CodecSegments'. table: the payload's bytes
  before the images and the data }
function EncodeOnce(const a: TBytes; out payload: TBytes; out st: TCodecStats;
  level: Integer; keepZlib: SizeInt; out table: SizeInt): Boolean;
var segs: TCodecSegs; o, dt: TOut; i, nb, at, bsize: SizeInt; blk: TBytes; bs: TBlocks; plens, ends: array of SizeInt; imgs: TImageRecs;
begin
  payload := nil; table := 0;
  CodecSegments(a, segs, st, level = ZLEVEL_BEST, keepZlib);
  if Length(a) = 0 then Exit(False);
  o := Default(TOut);
  { the data in one piece, of its exact length; each stream's own copy goes
    as soon as it is in }
  dt := Default(TOut);
  SetLength(plens, Length(segs));
  at := 0;
  for i := 0 to High(segs) do
    if segs[i].kind = SEG_RAW then Inc(at, segs[i].len)
    else begin plens[i] := Length(segs[i].plain); Inc(at, plens[i]); end;
  SetLength(dt.b, at);
  SetLength(ends, Length(segs)); nb := 0;
  for i := 0 to High(segs) do
    if segs[i].kind = SEG_RAW then begin
      dt.Bytes(a, segs[i].pos, segs[i].len);
      ends[nb] := dt.n; Inc(nb);
    end;
  for i := 0 to High(segs) do
    if segs[i].kind = SEG_DEFLATE then begin
      dt.Bytes(segs[i].plain, 0, plens[i]);
      segs[i].plain := nil;
      ends[nb] := dt.n; Inc(nb);
    end;
  imgs := nil;
  if (ImagesTake <> nil) and (level <> 0) then begin
    imgs := ImagesTake(dt.b, ends, level, BlockThreads);
    dt.n := Length(dt.b);
  end;
  nb := 1;
  if (level <> 0) and (CodecBlock > 0) then begin
    bsize := CodecBlock;
    if level = ZLEVEL_BEST then bsize := 4 * CodecBlock;
    nb := (dt.n + bsize - 1) div bsize;
  end;
  if imgs = nil then o.Byte1(1) else o.Byte1(2);
  if level = 0 then o.Byte1(MODEL_NONE)
  else if nb <= 1 then o.Byte1(MODEL_ZPAQ)
  else o.Byte1(MODEL_ZPAQ_BLOCKS);
  o.VarInt(Length(segs));
  for i := 0 to High(segs) do
    with segs[i] do begin
      o.Byte1(kind);
      if kind = SEG_RAW then o.VarInt(len)
      else begin
        o.VarInt(plens[i]);
        o.VarInt(len);
        o.VarInt(Length(recipe));
        o.Bytes(recipe, 0, Length(recipe));
      end;
    end;
  table := o.n;
  if imgs <> nil then begin
    st.Images := Length(imgs);
    o.VarInt(Length(imgs));
    for i := 0 to High(imgs) do begin
      o.VarInt(imgs[i].gap);
      o.Byte1(imgs[i].kind);
      if imgs[i].kind = IMG_SAME then o.VarInt(imgs[i].same)
      else begin
        o.VarInt(imgs[i].size);
        o.VarInt(Length(imgs[i].stream));
      end;
      Inc(st.ImageBytes, imgs[i].size);
      Inc(st.ImageStreams, Length(imgs[i].stream));
    end;
    for i := 0 to High(imgs) do begin
      o.Bytes(imgs[i].stream, 0, Length(imgs[i].stream));
      imgs[i].stream := nil;
    end;
  end;
  if level = 0 then o.Bytes(dt.b, 0, dt.n)
  else if nb <= 1 then begin
    blk := ZpaqCompress(ZpaqModelHeader(level, dt.b), dt.b);
    o.Bytes(blk, 0, Length(blk));
  end else begin
    bs := TBlocks.Create;
    try
      bs.level := level; bs.data := dt.b;
      SetLength(bs.starts, nb); SetLength(bs.lens, nb); SetLength(bs.blks, nb);
      at := 0;
      for i := 0 to nb - 1 do begin
        bs.starts[i] := at;
        bs.lens[i] := dt.n div nb;
        if i < dt.n mod nb then Inc(bs.lens[i]);
        Inc(at, bs.lens[i]);
      end;
      ParallelFor(nb, BlockThreads, @bs.Compress);
      o.VarInt(nb);
      for i := 0 to nb - 1 do begin
        o.VarInt(bs.lens[i]);
        o.VarInt(Length(bs.blks[i]));
      end;
      for i := 0 to nb - 1 do o.Bytes(bs.blks[i], 0, Length(bs.blks[i]));
    finally
      bs.Free;
    end;
  end;
  SetLength(o.b, o.n);
  payload := o.b;
  Result := True;
end;

{ A PDF may hold thousands of tiny streams, much alike: each costs some 15
  bytes of the table, which no model sees, and its bytes as they are may
  cost less. When the table is more than an eighth of the payload, the file
  is coded with none opened too, and the smaller is kept. }
function CodecEncode(const a: TBytes; out payload: TBytes; out st: TCodecStats;
  level: Integer): Boolean;
var closed: TBytes; st2: TCodecStats; table, t2: SizeInt;
begin
  Result := EncodeOnce(a, payload, st, level, -1, table);
  if Result and st.Pdf and (table > Length(payload) div 8) and EncodeOnce(a, closed, st2, level, 0, t2) and
     (Length(closed) < Length(payload)) then begin
    payload := closed;
    st := st2;
  end;
end;

type
  TIn = record
    b: TBytes;
    pos: SizeInt;
    function Byte1: Byte;
    function VarInt: QWord;
    { a length that must fit in what is left }
    function Len: SizeInt;
  end;

procedure Damaged(const why: string);
begin
  raise ECodec.Create('damaged: ' + why);
end;

function TIn.Byte1: Byte;
begin
  if pos >= Length(b) then Damaged('cut short');
  Result := b[pos];
  Inc(pos);
end;

function TIn.VarInt: QWord;
var sh: Integer; c: Byte;
begin
  Result := 0; sh := 0;
  repeat
    if sh > 56 then Damaged('a number too long');
    c := Byte1;
    Result := Result or (QWord(c and $7F) shl sh);
    Inc(sh, 7);
  until c < $80;
end;

function TIn.Len: SizeInt;
var v: QWord;
begin
  v := VarInt;
  if v > QWord(Length(b) - pos) then Damaged('a length past the end');
  Result := SizeInt(v);
end;

function CodecDecode(const p: TBytes; cap: QWord; anyData: Boolean): TBytes;
var r: TIn; nseg, i, outN, total, rawTotal, plainTotal, piece, pieceAt: SizeInt; model: Byte;
    kinds: array of Byte; lens, slen: array of SizeInt; recipes: array of TBytes;
    v: QWord; defl: TPzaDefl; plain, stream: TBytes; data: array of TBytes; nb, at, sumBlk: SizeInt; bs: TBlocks; blkLen: array of SizeInt;
    ver, nimg, dataTotal, sumImg, inImg, gapLeft, imgAt: SizeInt; ib: record recs: TImageRecs; imgs: TImageBytes; end;
  { a length of the data: at most what the model can give (its own bound
    is checked again by the decoder), and with MODEL_NONE what is left }
  function DataLen(limit: QWord): SizeInt;
  begin
    v := r.VarInt;
    if (model = MODEL_NONE) and (ver = 1) and (v > QWord(Length(p) - r.pos)) then Damaged('a length past the end');
    if v > limit then Damaged('a length past the declared size');
    Result := SizeInt(v);
  end;
  { the next count bytes of the data; a piece goes as soon as it is used }
  procedure TakeData(dst: PByte; count: SizeInt);
  var k: SizeInt;
  begin
    while count > 0 do begin
      if piece > High(data) then Damaged('the data''s length');
      k := Length(data[piece]) - pieceAt;
      if k > count then k := count;
      if k > 0 then Move(data[piece][pieceAt], dst^, k);
      Inc(dst, k); Inc(pieceAt, k); Dec(count, k);
      if pieceAt = Length(data[piece]) then begin
        data[piece] := nil;
        Inc(piece); pieceAt := 0;
      end;
    end;
  end;
  { the same with the images in their places }
  procedure Take(dst: PByte; count: SizeInt);
  var k: SizeInt;
  begin
    while (count > 0) and (inImg < nimg) do begin
      if gapLeft > 0 then begin
        k := gapLeft;
        if k > count then k := count;
        TakeData(dst, k);
        Dec(gapLeft, k);
      end else begin
        k := Length(ib.imgs[inImg]) - imgAt;
        if k > count then k := count;
        Move(ib.imgs[inImg][imgAt], dst^, k);
        Inc(imgAt, k);
        if imgAt = Length(ib.imgs[inImg]) then begin
          ib.imgs[inImg] := nil;
          Inc(inImg); imgAt := 0;
          if inImg < nimg then gapLeft := ib.recs[inImg].gap;
        end;
      end;
      Inc(dst, k); Dec(count, k);
    end;
    TakeData(dst, count);
  end;
begin
  Result := nil;
  piece := 0; pieceAt := 0;
  nimg := 0; inImg := 0; imgAt := 0; gapLeft := 0;
  r.b := p; r.pos := 0;
  v := r.Byte1;
  if (v > CODEC_VERSION) or ((v = 2) and (ImagesBack = nil)) then raise ECodecLater.Create('a payload of a later PZA (codec version ' + IntToStr(v) + ')');
  if v = 0 then Damaged('codec version');
  ver := SizeInt(v);
  model := r.Byte1;
  if not (model in [MODEL_NONE, MODEL_ZPAQ, MODEL_ZPAQ_BLOCKS]) then raise ECodecLater.Create('a model of a later PZA (' + IntToStr(model) + ')');
  v := r.VarInt;
  { every segment takes at least a byte of the payload }
  if v > QWord(Length(p)) then Damaged('too many segments');
  nseg := SizeInt(v);
  SetLength(kinds, nseg); SetLength(lens, nseg); SetLength(slen, nseg); SetLength(recipes, nseg);
  total := 0; rawTotal := 0; plainTotal := 0;
  for i := 0 to nseg - 1 do begin
    kinds[i] := r.Byte1;
    case kinds[i] of
      SEG_RAW: begin
        lens[i] := DataLen(cap);
        Inc(rawTotal, lens[i]);
        slen[i] := lens[i];
      end;
      SEG_DEFLATE: begin
        lens[i] := DataLen(MAX_PLAIN);
        Inc(plainTotal, lens[i]);
        v := r.VarInt;
        if (v = 0) or (v > cap) then Damaged('a stream''s length');
        slen[i] := SizeInt(v);
        recipes[i] := Copy(p, r.pos, r.Len);
        Inc(r.pos, Length(recipes[i]));
        if TPzaDefl.TooNew(recipes[i]) then
          raise ECodecLater.Create('a recipe of a later PZA (version ' + IntToStr(recipes[i][0]) + ')');
      end;
    else
      Damaged('segment type ' + IntToStr(kinds[i]));
    end;
    if QWord(total) + QWord(slen[i]) > cap then Damaged('longer than its declared size');
    Inc(total, slen[i]);
    { deflate gives at most 1032 bytes a byte: the data are bounded by the
      declared size }
    if (model = MODEL_NONE) and (ver = 1) and ((rawTotal > Length(p)) or (plainTotal > Length(p))) then
      Damaged('a length past the end');
    if QWord(plainTotal) > 1033 * cap + 1024 then Damaged('more data than the streams can hold');
  end;
  if not anyData and (QWord(plainTotal) > CodecKeep(cap)) then
    raise ECodecLimit.Create('its streams hold ' + IntToStr(plainTotal) + ' bytes, more than this PZA writes for a file this size');
  dataTotal := rawTotal + plainTotal;
  ib.recs := nil; ib.imgs := nil;
  if ver = 2 then begin
    v := r.VarInt;
    { each takes at least 3 bytes }
    if (v = 0) or (v > QWord(Length(p) - r.pos) div 3) then Damaged('the number of images');
    nimg := SizeInt(v);
    SetLength(ib.recs, nimg); SetLength(blkLen, nimg);
    sumImg := 0;
    for i := 0 to nimg - 1 do
      with ib.recs[i] do begin
        v := r.VarInt;
        if v > QWord(dataTotal) then Damaged('an image''s place');
        gap := SizeInt(v);
        kind := r.Byte1;
        if kind = IMG_SAME then begin
          v := r.VarInt;
          if v >= QWord(i) then Damaged('an image''s repeat');
          same := SizeInt(v);
          size := ib.recs[same].size;
        end else begin
          if not (kind in [IMG_JPEG, IMG_PNG]) then raise ECodecLater.Create('an image of a later PZA (kind ' + IntToStr(kind) + ')');
          v := r.VarInt;
          if (v = 0) or (v > QWord(dataTotal)) then Damaged('an image''s size');
          size := SizeInt(v);
          v := r.VarInt;
          if (v = 0) or (v >= QWord(size)) or (v > QWord(Length(p) - r.pos - sumImg)) then Damaged('an image''s length');
          blkLen[i] := SizeInt(v);
          Inc(sumImg, blkLen[i]);
        end;
        { what is left of the data after it }
        if QWord(gap) + QWord(size) > QWord(dataTotal) then Damaged('the images'' sizes');
        Dec(dataTotal, size);
        Dec(dataTotal, gap);
      end;
    for i := 0 to nimg - 1 do Inc(dataTotal, ib.recs[i].gap);
    if sumImg > Length(p) - r.pos then Damaged('the images'' lengths');
    for i := 0 to nimg - 1 do
      if ib.recs[i].kind <> IMG_SAME then begin
        ib.recs[i].stream := Copy(p, r.pos, blkLen[i]);
        Inc(r.pos, blkLen[i]);
      end;
    ib.imgs := ImagesBack(ib.recs, BlockThreads);
    gapLeft := ib.recs[0].gap;
  end;
  if model = MODEL_NONE then begin
    if dataTotal <> Length(p) - r.pos then Damaged('the data''s length');
    data := [p];
    pieceAt := r.pos;
  end else if model = MODEL_ZPAQ then begin
    try
      data := [ZpaqDecompress(Copy(p, r.pos, Length(p) - r.pos), dataTotal, True)];
    except
      on e: EZpaq do Damaged(e.Message);
    end;
    if Length(data[0]) <> dataTotal then Damaged('the data''s length');
  end else begin
    { the blocks: their data add up to the segments', their lengths to
      what is left of the payload }
    v := r.VarInt;
    if (v < 2) or (v > QWord(Length(p) - r.pos)) then Damaged('the number of blocks');
    nb := SizeInt(v);
    bs := TBlocks.Create;
    try
      SetLength(bs.starts, nb); SetLength(bs.lens, nb); SetLength(bs.blks, nb); SetLength(blkLen, nb);
      at := 0; sumBlk := 0;
      for i := 0 to nb - 1 do begin
        v := r.VarInt;
        if (v = 0) or (v > QWord(dataTotal - at)) then Damaged('a block''s data');
        bs.starts[i] := at;
        bs.lens[i] := SizeInt(v);
        Inc(at, bs.lens[i]);
        v := r.VarInt;
        if v > QWord(Length(p) - r.pos - sumBlk) then Damaged('a block''s length');
        blkLen[i] := SizeInt(v);
        Inc(sumBlk, blkLen[i]);
      end;
      if (at <> dataTotal) or (sumBlk <> Length(p) - r.pos) then Damaged('the blocks'' lengths');
      for i := 0 to nb - 1 do begin
        bs.blks[i] := Copy(p, r.pos, blkLen[i]);
        Inc(r.pos, blkLen[i]);
      end;
      try
        ParallelFor(nb, BlockThreads, @bs.Decompress);
      except
        on e: EZpaq do Damaged(e.Message);
      end;
      data := bs.blks;
      bs.blks := nil;
    finally
      bs.Free;
    end;
  end;
  { the data: the raw segments' first, then the streams' }
  SetLength(Result, total);
  outN := 0;
  for i := 0 to nseg - 1 do begin
    if (kinds[i] = SEG_RAW) and (lens[i] > 0) then Take(@Result[outN], lens[i]);
    Inc(outN, slen[i]);
  end;
  outN := 0;
  defl := TPzaDefl.Create(MAX_PLAIN);
  try
    for i := 0 to nseg - 1 do
      if kinds[i] = SEG_RAW then Inc(outN, lens[i])
      else begin
        plain := nil;
        SetLength(plain, lens[i]);
        if lens[i] > 0 then Take(@plain[0], lens[i]);
        if not defl.Rebuild(plain, recipes[i], stream) then Damaged('a recipe that does not rebuild');
        if Length(stream) <> slen[i] then Damaged('a stream rebuilt to another length');
        Move(stream[0], Result[outN], slen[i]);
        Inc(outN, slen[i]);
      end;
  finally
    defl.Free;
  end;
end;

end.
