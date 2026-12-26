{ The stream of zpaq-std's codec pza1 (pas/plugin/pza_zpaqstd.pas): a file
  as its segments, in a shape a ZPAQL program reads (pas/plugin/zpaql/
  pzadec.zl, compiled into pas/plugin/pza1zpaql.inc), and back.

    byte   version (PZA1_VERSION)
    u32    number of segments
    per segment, 13 bytes: type (P1_RAW, P1_DEFLATE), length (u32: a raw
           segment's bytes, a deflate stream's plain bytes), and for a
           deflate stream level strategy memLevel wbits flags h0 h1 endPad
           (pzadefl.TZlibRecipe: the arguments of PPA's deflate.zl), else
           eight zeros
    the raw segments' bytes, one after another, then the deflate streams'
    plain bytes, one after another
  u32: little-endian. zpaq-std puts the file's size (u32) in front of it,
  and the block's ZPAQL model compresses the whole.

  Only the streams of kind 0 (zlib's parameters, levels 1 to 9) are kept
  as plain bytes: that is what the ZPAQL rebuilds (deflate.zl). Every other
  stream, and anything not in a stream, goes as raw bytes. }
unit pzapza1;

{$I pza.inc}
{$ifopt R-}{$fatal pzapza1: range checks ($R+) are mandatory}{$endif}
{$ifopt Q-}{$fatal pzapza1: overflow checks ($Q+) are mandatory}{$endif}

interface

uses SysUtils, pzadefl, pzacodec;

const
  P1_RAW = 0;
  P1_DEFLATE = 1;
  P1_HEAD = 5;
  { the most bytes a stream may hold: zpaq-std hands over files up to 64
    MB; the ZPAQL keeps the whole stream in M }
  P1_MAX_STREAM = QWord(1) shl 30;
  { the most Pza1Encode writes: with the 4 bytes of size, M is at most
    2^28 bytes, the memory (and the time, at the model's speed) any zpaq
    needs to extract it. What does not fit stays as raw bytes. (0.1.0 wrote
    up to P1_MAX_STREAM, which is still read.) }
  P1_MAX_WRITTEN = QWord(1) shl 28 - 5;

{$I plugin/pza1zpaql.inc}

{ A file's pza1 stream, of at most budget bytes (and P1_MAX_WRITTEN): the
  streams that would pass it go as raw bytes. False when it holds no
  stream of kind 0. st: what the segment search saw. }
function Pza1Encode(const a: TBytes; out s: TBytes; out st: TCodecStats;
  budget: QWord = P1_MAX_WRITTEN): Boolean;

{ The file a pza1 stream gives; size is its exact size. Raises ECodec on a
  damaged stream. }
function Pza1Decode(const s: TBytes; size: QWord): TBytes;

{ For a pza1 stream, the ZPAQL decoder's arguments: $3 (log2 of PCOMP's H
  in words), $4 (log2 of its M in bytes) and $5 (log2 of the MATCH's hash
  table) in bits 0-7, 8-15 and 16-23; -1 for a stream it would not decode. }
function Pza1Args(const s: TBytes): Int64;

implementation

const
  SEGREC = PZA1_ZPAQL_SEGREC;
  { the MATCH's hash table: -m5's 22 (2^24 bytes of history) at 16 MiB,
    2 bits less than the segment's log2, within these }
  MATCH_MIN = 12;
  MATCH_MAX = 24;

type
  TRec = record
    kind: Byte;
    len: QWord;
    z: TZlibRecipe;
    pos: SizeInt;                { raw: in the file }
    plain: TBytes;               { deflate }
  end;

procedure Put32(var b: TBytes; var n: SizeInt; v: LongWord);
begin
  b[n] := v and 255; b[n + 1] := (v shr 8) and 255;
  b[n + 2] := (v shr 16) and 255; b[n + 3] := v shr 24;
  Inc(n, 4);
end;

function Get32(const b: TBytes; p: SizeInt): LongWord;
begin
  Result := LongWord(b[p]) or (LongWord(b[p + 1]) shl 8) or (LongWord(b[p + 2]) shl 16) or
            (LongWord(b[p + 3]) shl 24);
end;

function Pza1Encode(const a: TBytes; out s: TBytes; out st: TCodecStats;
  budget: QWord): Boolean;
var segs: TCodecSegs; recs: array of TRec; nr, i, n: SizeInt; total: QWord;
    z: TZlibRecipe; r: TRec; any: Boolean;

  procedure AddRaw(pos, len: SizeInt);
  begin
    if len = 0 then Exit;
    if (nr > 0) and (recs[nr - 1].kind = P1_RAW) and (recs[nr - 1].pos + SizeInt(recs[nr - 1].len) = pos) then
      Inc(recs[nr - 1].len, len)
    else begin
      if nr = Length(recs) then SetLength(recs, 2 * nr + 16);
      recs[nr] := Default(TRec);
      recs[nr].kind := P1_RAW; recs[nr].pos := pos; recs[nr].len := len;
      Inc(nr);
    end;
  end;

begin
  s := nil;
  Result := False;
  if budget > P1_MAX_WRITTEN then budget := P1_MAX_WRITTEN;
  if QWord(Length(a)) + P1_HEAD > budget then Exit;
  { what it will not keep is not held in memory either: a small file may
    hold gigabytes }
  if not CodecSegments(a, segs, st, False, budget - QWord(Length(a)) - P1_HEAD) then Exit;
  recs := nil; nr := 0; any := False;
  { the file's bytes and a record a segment are a bound of the rest }
  total := QWord(Length(a)) + P1_HEAD + QWord(Length(segs)) * SEGREC;
  for i := 0 to High(segs) do
    if (segs[i].kind = SEG_DEFLATE) and (Length(segs[i].plain) > 0) and TPzaDefl.AsZlib(segs[i].plain, segs[i].recipe, z) and
       (total + QWord(Length(segs[i].plain)) <= budget) then begin
      Inc(total, Length(segs[i].plain));
      if nr = Length(recs) then SetLength(recs, 2 * nr + 16);
      r := Default(TRec);
      r.kind := P1_DEFLATE; r.len := Length(segs[i].plain); r.z := z; r.plain := segs[i].plain;
      recs[nr] := r;
      Inc(nr);
      any := True;
    end else
      AddRaw(segs[i].pos, segs[i].len);
  if not any then Exit;
  total := P1_HEAD + QWord(nr) * SEGREC;
  for i := 0 to nr - 1 do Inc(total, recs[i].len);
  if total > budget then Exit;
  SetLength(s, total);
  n := 0;
  s[0] := PZA1_ZPAQL_VERSION; n := 1;
  Put32(s, n, nr);
  for i := 0 to nr - 1 do begin
    s[n] := recs[i].kind;
    Inc(n);
    Put32(s, n, recs[i].len);
    FillChar(s[n], 8, 0);
    if recs[i].kind = P1_DEFLATE then
      with recs[i].z do begin
        s[n] := level; s[n + 1] := strategy; s[n + 2] := memLevel; s[n + 3] := wbits;
        s[n + 4] := flags; s[n + 5] := h0; s[n + 6] := h1; s[n + 7] := endPad;
      end;
    Inc(n, 8);
  end;
  for i := 0 to nr - 1 do
    if (recs[i].kind = P1_RAW) and (recs[i].len > 0) then begin
      Move(a[recs[i].pos], s[n], recs[i].len);
      Inc(n, recs[i].len);
    end;
  for i := 0 to nr - 1 do
    if recs[i].kind = P1_DEFLATE then begin
      Move(recs[i].plain[0], s[n], recs[i].len);
      Inc(n, recs[i].len);
    end;
  Result := n = Length(s);
end;

procedure Damaged(const why: string);
begin
  raise ECodec.Create('pza1 stream: ' + why);
end;

type
  { the stream's table, checked: where each part is }
  TLayout = record
    nseg: SizeInt;
    tab, rawAt, plainAt: SizeInt;
    maxWords: QWord;             { deflate.zl's scratch, the most a stream needs }
  end;

function ZWords(memLevel, wbits: Integer): QWord;
begin
  if wbits < 9 then wbits := 9;
  Result := (QWord(1) shl (memLevel + 7)) + (QWord(1) shl wbits) + (QWord(1) shl (memLevel + 6));
end;

{ what pzadec.zl checks, in the same order; False where it says error() }
function Layout(const s: TBytes; out l: TLayout): Boolean;
var i, r: SizeInt; raw, plain, n: QWord; ml, wb: Integer;
begin
  l := Default(TLayout);
  Result := False;
  if (Length(s) < P1_HEAD) or (s[0] <> PZA1_ZPAQL_VERSION) then Exit;
  l.nseg := Get32(s, 1);
  l.tab := P1_HEAD;
  if QWord(l.nseg) > QWord(Length(s) - l.tab) div SEGREC then Exit;
  l.rawAt := l.tab + l.nseg * SEGREC;
  raw := 0; plain := 0;
  for i := 0 to l.nseg - 1 do begin
    r := l.tab + i * SEGREC;
    n := Get32(s, r + 1);
    case s[r] of
      P1_RAW: Inc(raw, n);
      P1_DEFLATE: begin
        if n = 0 then Exit;
        Inc(plain, n);
        ml := s[r + 7]; wb := s[r + 8];
        if (ml < 1) or (ml > 9) or (wb < 8) or (wb > 15) then Exit;
        if ZWords(ml, wb) > l.maxWords then l.maxWords := ZWords(ml, wb);
      end;
    else Exit;
    end;
  end;
  if raw + plain <> QWord(Length(s) - l.rawAt) then Exit;
  l.plainAt := l.rawAt + SizeInt(raw);
  Result := True;
end;

function Pza1Decode(const s: TBytes; size: QWord): TBytes;
var l: TLayout; d: TPzaDefl; i, r, rp, pp, n, o: SizeInt; z: TZlibRecipe; plain, stream: TBytes;
begin
  Result := nil;
  if not Layout(s, l) then Damaged('its table does not add up');
  if size > P1_MAX_STREAM * 2 then Damaged('too large');
  SetLength(Result, size);
  o := 0; rp := l.rawAt; pp := l.plainAt;
  d := TPzaDefl.Create(P1_MAX_STREAM);
  try
    for i := 0 to l.nseg - 1 do begin
      r := l.tab + i * SEGREC;
      n := Get32(s, r + 1);
      if s[r] = P1_RAW then begin
        if QWord(o) + QWord(n) > size then Damaged('longer than the file');
        if n > 0 then Move(s[rp], Result[o], n);
        Inc(rp, n); Inc(o, n);
      end else begin
        z.level := s[r + 5]; z.strategy := s[r + 6]; z.memLevel := s[r + 7]; z.wbits := s[r + 8];
        z.flags := s[r + 9]; z.h0 := s[r + 10]; z.h1 := s[r + 11]; z.endPad := s[r + 12];
        plain := Copy(s, pp, n);
        Inc(pp, n);
        if not d.RebuildZlib(plain, z, stream) then Damaged('a stream does not rebuild');
        if QWord(o) + QWord(Length(stream)) > size then Damaged('longer than the file');
        Move(stream[0], Result[o], Length(stream));
        Inc(o, Length(stream));
      end;
    end;
  finally
    d.Free;
  end;
  if QWord(o) <> size then Damaged('shorter than the file');
end;

function CeilLog2(v: QWord): Integer;
begin
  Result := 0;
  while (QWord(1) shl Result) < v do Inc(Result);
end;

function Pza1Args(const s: TBytes): Int64;
var l: TLayout; h, m, k: Integer;
begin
  Result := -1;
  if not Layout(s, l) then Exit;
  { PCOMP's H: the program's words, then deflate.zl's scratch; M: the
    segment, its 4 bytes of size and the stream }
  h := CeilLog2(QWord(PZA1_ZPAQL_STATIC_WORDS) + l.maxWords + 1);
  m := CeilLog2(QWord(Length(s)) + 5);
  if (h > 31) or (m > 31) then Exit;
  k := m - 2;
  if k < MATCH_MIN then k := MATCH_MIN;
  if k > MATCH_MAX then k := MATCH_MAX;
  Result := h or (m shl 8) or (k shl 16);
end;

end.
