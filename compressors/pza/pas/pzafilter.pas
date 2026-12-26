{ libpza's filter (pas/lib/pza.h: pza_filter_encode, pza_filter_decode): the
  deflate streams inside a stream of any bytes, each replaced by the bytes
  it holds and the recipe that writes it again; every other byte passed
  through as it was. What comes out is larger: it is for the compressor
  after it (LZMA2, zstd), which sees the data instead of deflate's output.

  The filter's stream (doc/LIBRARY.md):

    "PZAF" 01               magic and version
    records, each a tag byte:
      00 n bytes            n raw bytes (1 to 256 KiB)
      01 p s r recipe data  a deflate stream of s bytes: its recipe (r
                            bytes, pzadefl's) and the p bytes it holds
      FF                    the end
  Numbers are varints: 7 bits a byte, low first. The tags 02 to FE are left
  for later releases: a decoder that meets one says so (frVersion), as it
  does at a version or a recipe past its own.

  The encoder looks for the local header of a zip entry (method 8) and for
  a gzip member's header; the deflate stream after it is inflated to find
  its end. A header that is not one costs time, never bytes.

  The output depends on the input alone, not on the threads nor on how the
  input was read. The streams go in groups, each analyzed in order by a
  TPzaDefl of its own (which tries the last stream's recipe first): a group
  ends after GROUP_COUNT streams, or GROUP_PLAIN bytes held, or GROUP_SPAN
  bytes of input from its first stream. Several groups make a batch, worked
  on at once and then written. Raw records are cut every RAW_RUN bytes from
  the end of the last stream taken. }
unit pzafilter;

{$I pza.inc}
{$ifopt R-}{$fatal pzafilter: range checks ($R+) are mandatory}{$endif}
{$ifopt Q-}{$fatal pzafilter: overflow checks ($Q+) are mandatory}{$endif}

interface

uses SysUtils, ppadeflate, ppapreflate, pzadefl, pzapar, pzareserve;

type
  { pza.h's callbacks }
  TFilterRead = function(ctx, buf: Pointer; size: SizeUInt): PtrInt; cdecl;
  TFilterWrite = function(ctx, buf: Pointer; size: SizeUInt): LongInt; cdecl;
  TFilterResult = (frOk, frData, frVersion, frRead, frWrite);

{ Both raise EOutOfMemory when there is not enough. }
function FilterEncode(rd: TFilterRead; rdCtx: Pointer; wr: TFilterWrite; wrCtx: Pointer;
  threads: Integer): TFilterResult;
function FilterDecode(rd: TFilterRead; rdCtx: Pointer; wr: TFilterWrite; wrCtx: Pointer;
  threads: Integer): TFilterResult;

implementation

const
  MAGIC: array[0..4] of Byte = (Ord('P'), Ord('Z'), Ord('A'), Ord('F'), 1);
  TAG_RAW = 0;
  TAG_DEFLATE = 1;
  TAG_END = $FF;
  RAW_RUN = 256 * 1024;
  { the most bytes a stream may take, and may hold }
  MAX_STREAM = 256 * 1024 * 1024;
  MAX_HELD = 256 * 1024 * 1024;
  { the shortest stream worth a record }
  MIN_STREAM = 32;
  GROUP_COUNT = 256;
  GROUP_PLAIN = 4 * 1024 * 1024;
  GROUP_SPAN = 16 * 1024 * 1024;
  { a batch's bytes in memory; no change of the output }
  BATCH_BYTES = 64 * 1024 * 1024;
  { the longest name or comment of a gzip header: past this it is not one }
  MAX_NAME = 4096;
  FIRST_LOOK = 64 * 1024;
  { what headers that lead nowhere may cost, in bytes read, inflated or
    held: this much, and this many times the input so far. Past it a header
    is not looked at until the input has caught up }
  WASTE_BASE = 128 * 1024 * 1024;
  WASTE_RATE = 8;
  IOBUF = 256 * 1024;

type
  EStop = class(Exception)
    res: TFilterResult;
    constructor Create(r: TFilterResult);
  end;

constructor EStop.Create(r: TFilterResult);
begin
  inherited Create('');
  res := r;
end;

type
  TWriter = object
    wr: TFilterWrite;
    ctx: Pointer;
    b: TBytes;
    n: SizeInt;
    procedure Flush;
    procedure Bytes(p: PByte; count: SizeInt);
    procedure Byte1(v: Byte);
    procedure VarInt(v: QWord);
  end;

procedure TWriter.Flush;
begin
  if (n > 0) and (wr(ctx, @b[0], n) <> 0) then raise EStop.Create(frWrite);
  n := 0;
end;

procedure TWriter.Bytes(p: PByte; count: SizeInt);
begin
  if count <= 0 then Exit;
  if count > Length(b) - n then Flush;
  if count >= Length(b) then begin
    if wr(ctx, p, count) <> 0 then raise EStop.Create(frWrite);
    Exit;
  end;
  Move(p^, b[n], count);
  Inc(n, count);
end;

procedure TWriter.Byte1(v: Byte);
begin
  if n = Length(b) then Flush;
  b[n] := v;
  Inc(n);
end;

procedure TWriter.VarInt(v: QWord);
begin
  while v >= $80 do begin Byte1(Byte(v and $7F) or $80); v := v shr 7; end;
  Byte1(Byte(v));
end;

{ ---------- the encoder ---------- }

type
  TItem = record
    at: Int64;                 { where the stream starts in the input }
    s: TBytes;
    z: TZStream;
    recipe: TBytes;
    taken: Boolean;
  end;
  TGroup = record
    items: array of TItem;
    n: Integer;
    start: Int64;
    held: SizeInt;
  end;

  TEncoder = class
    rd: TFilterRead;
    rdCtx: Pointer;
    o: TWriter;
    threads: Integer;
    { buf[0 .. have) is the input from base on; before rawAt it is written }
    buf: TBytes;
    base, rawAt: Int64;
    have: SizeInt;
    eof: Boolean;
    groups: array of TGroup;
    ng: Integer;
    open: Boolean;             { the last group takes more streams }
    bytes: SizeInt;            { the batch's, in memory }
    wasted: Int64;             { the cost of headers that were not }
    procedure Fill;
    function Avail(upTo: Int64): Boolean;
    function At(p: Int64): Byte; inline;
    function U16(p: Int64): LongWord;
    function U32(p: Int64): LongWord;
    procedure RawTo(p: Int64; all: Boolean);
    function GzipData(c: Int64; out d: Int64): Boolean;
    function ZipData(c: Int64; out d, size: Int64): Boolean;
    function Inflate(d, limit: Int64; out s: TBytes; out z: TZStream): Boolean;
    procedure Add(d: Int64; const s: TBytes; const z: TZStream);
    procedure Work(i: SizeInt);
    procedure FlushBatch;
    procedure Run;
  end;

{ more input at the end of buf; what is written already makes room first }
procedure TEncoder.Fill;
var drop, got: SizeInt;
begin
  if eof then Exit;
  if have = Length(buf) then begin
    drop := SizeInt(rawAt - base);
    if drop >= Length(buf) div 2 then begin
      if have > drop then Move(buf[drop], buf[0], have - drop);
      Dec(have, drop);
      Inc(base, drop);
    end else SetLength(buf, 2 * Length(buf));
  end;
  got := rd(rdCtx, @buf[have], Length(buf) - have);
  if (got < 0) or (got > Length(buf) - have) then raise EStop.Create(frRead);
  if got = 0 then eof := True else Inc(have, got);
end;

{ whether the input has bytes up to upTo (read as needed) }
function TEncoder.Avail(upTo: Int64): Boolean;
begin
  while (base + have < upTo) and not eof do Fill;
  Result := base + have >= upTo;
end;

function TEncoder.At(p: Int64): Byte;
begin
  Result := buf[SizeInt(p - base)];
end;

function TEncoder.U16(p: Int64): LongWord;
begin
  Result := At(p) or (LongWord(At(p + 1)) shl 8);
end;

function TEncoder.U32(p: Int64): LongWord;
begin
  Result := U16(p) or (U16(p + 2) shl 16);
end;

{ the raw bytes up to p: whole records only, unless all }
procedure TEncoder.RawTo(p: Int64; all: Boolean);
var k: SizeInt;
begin
  while (p - rawAt >= RAW_RUN) or (all and (p > rawAt)) do begin
    k := RAW_RUN;
    if p - rawAt < k then k := SizeInt(p - rawAt);
    o.Byte1(TAG_RAW);
    o.VarInt(k);
    o.Bytes(@buf[SizeInt(rawAt - base)], k);
    Inc(rawAt, k);
  end;
end;

{ a gzip member's header at c (its signature is there): d, its data }
function TEncoder.GzipData(c: Int64; out d: Int64): Boolean;
var flg: Byte; k, n: Integer;
begin
  Result := False;
  d := c + 10;
  if not Avail(d) then Exit;
  flg := At(c + 3);
  if (flg and $E0) <> 0 then Exit;
  if (flg and 4) <> 0 then begin
    if not Avail(d + 2) then Exit;
    d := d + 2 + U16(d);
  end;
  for k := 3 to 4 do
    if (flg and (1 shl k)) <> 0 then begin
      n := 0;
      repeat
        if (n = MAX_NAME) or not Avail(d + 1) then begin
          Inc(wasted, 8 * n);
          Exit;
        end;
        Inc(d); Inc(n);
      until At(d - 1) = 0;
    end;
  if (flg and 2) <> 0 then Inc(d, 2);
  Result := Avail(d + 1);
end;

{ a zip entry's local header at c, of method 8 and not encrypted: d, its
  data, and size, their length (-1: not known, a data descriptor says) }
function TEncoder.ZipData(c: Int64; out d, size: Int64): Boolean;
var flags, sz: LongWord; q, e: Int64; cs, us: LongWord; hi: LongWord;
begin
  Result := False;
  size := -1;
  d := c + 30;
  if not Avail(d) then Exit;
  flags := U16(c + 6);
  if (U16(c + 8) <> 8) or ((flags and 1) <> 0) then Exit;
  cs := U32(c + 18); us := U32(c + 22);
  q := d + U16(c + 26);
  e := q + U16(c + 28);
  d := e;
  if not Avail(d + 1) then Exit;
  Result := True;
  if cs = $FFFFFFFF then begin
    { zip64: the sizes are in the extra field 1 }
    while q + 4 <= e do begin
      sz := U16(q + 2);
      if q + 4 + sz > e then Break;
      if U16(q) = 1 then begin
        q := q + 4;
        if us = $FFFFFFFF then begin q := q + 8; if sz >= 8 then Dec(sz, 8) else sz := 0; end;
        if sz >= 8 then begin
          hi := U32(q + 4);
          if hi = 0 then size := U32(q) else size := High(Int64);
        end;
        Break;
      end;
      q := q + 4 + sz;
    end;
  end else if ((flags and 8) = 0) or (cs <> 0) then size := cs;
end;

{ blocks far smaller than any encoder's: each costs the parser some 400
  bytes of memory, and the recipe search far more than its bytes }
function TooManyBlocks(blocks, size: SizeInt): Boolean;
begin
  Result := blocks > 1024 + size div 16;
end;

{ the deflate stream at d, of at most limit bytes (-1: unknown): more of
  the input is looked at until its end is there }
function TEncoder.Inflate(d, limit: Int64; out s: TBytes; out z: TZStream): Boolean;
var w, k, cost: Int64; res: TZResult; last: Boolean;
begin
  Result := False;
  s := nil;
  z := Default(TZStream);
  if (limit > MAX_STREAM) or ((limit >= 0) and not Avail(d + limit)) then limit := -1;
  cost := 0;
  w := FIRST_LOOK;
  if (limit >= 0) and (limit < w) then w := limit;
  repeat
    last := not Avail(d + w) or (w >= MAX_STREAM) or (w = limit);
    k := base + have - d;
    if k > w then k := w;
    if k < MIN_STREAM then Exit;
    s := Copy(buf, SizeInt(d - base), SizeInt(k));
    try
      res := Parse(s, dfRaw, MAX_HELD, z);
    except
      { a stream made to take more memory than there is: raw bytes }
      on EOutOfMemory do begin
        z := Default(TZStream);
        ArmReserve;
        Inc(wasted, WASTE_BASE);
        Exit;
      end;
    end;
    Inc(cost, k + Length(z.plain) + 4 * Int64(Length(z.tokLen)) + 400 * Int64(Length(z.blocks)));
    if res.Ok then begin
      SetLength(s, Length(s) - Length(z.tail));
      z.tail := nil;
      Result := (Length(s) >= MIN_STREAM) and not TooManyBlocks(Length(z.blocks), Length(s));
      if not Result then Inc(wasted, cost);
      Exit;
    end;
    { (the arrays of a stream that failed are up to twice as long as used) }
    if last or (res.err <> zeTruncated) or TooManyBlocks(Length(z.blocks) div 2, k) then begin
      Inc(wasted, cost);
      Exit;
    end;
    w := 4 * w;
    if (limit >= 0) and (w > limit) then w := limit;
  until False;
end;

procedure TEncoder.Add(d: Int64; const s: TBytes; const z: TZStream);
var g, k: Integer; cost: SizeInt;
begin
  if open and (d - groups[ng - 1].start > GROUP_SPAN) then open := False;
  if not open then begin
    if ng = Length(groups) then SetLength(groups, 2 * ng + 16);
    groups[ng] := Default(TGroup);
    groups[ng].start := d;
    Inc(ng);
    open := True;
  end;
  g := ng - 1;
  k := groups[g].n;
  if k = Length(groups[g].items) then SetLength(groups[g].items, 2 * k + 8);
  groups[g].items[k].at := d;
  groups[g].items[k].s := s;
  groups[g].items[k].z := z;
  Inc(groups[g].n);
  Inc(groups[g].held, Length(z.plain));
  cost := Length(s) + Length(z.plain) + 4 * Length(z.tokLen) + Length(z.blocks) * SizeOf(TDeflateBlock);
  Inc(bytes, cost);
  if (groups[g].n >= GROUP_COUNT) or (groups[g].held >= GROUP_PLAIN) then open := False;
end;

{ group i of the batch: each stream's recipe, one that is worth it }
procedure TEncoder.Work(i: SizeInt);
var defl: TPzaDefl; k: Integer;
begin
  defl := TPzaDefl.Create(MAX_HELD);
  try
    for k := 0 to groups[i].n - 1 do
      with groups[i].items[k] do begin
        taken := defl.AnalyzeParsed(s, z, recipe) and (Length(recipe) <= 32 + Length(s) div 8);
        { what the record does not need }
        z.tokLen := nil; z.tokVal := nil; z.blocks := nil;
        if not taken then z.plain := nil;
      end;
  finally
    defl.Free;
  end;
end;

procedure TEncoder.FlushBatch;
var g, k: Integer;
begin
  ParallelFor(ng, threads, @Work);
  for g := 0 to ng - 1 do begin
    for k := 0 to groups[g].n - 1 do
      with groups[g].items[k] do
        if taken then begin
          RawTo(at, True);
          o.Byte1(TAG_DEFLATE);
          o.VarInt(Length(z.plain));
          o.VarInt(Length(s));
          o.VarInt(Length(recipe));
          o.Bytes(@recipe[0], Length(recipe));
          if Length(z.plain) > 0 then o.Bytes(@z.plain[0], Length(z.plain));
          rawAt := at + Length(s);
        end;
    groups[g] := Default(TGroup);
  end;
  ng := 0; bytes := 0; open := False;
end;

procedure TEncoder.Run;
var pos, d, size: Int64; p, last: SizeInt; b: PByte; found: Boolean; s: TBytes; z: TZStream; zip: Boolean;
begin
  o.Bytes(@MAGIC[0], SizeOf(MAGIC));
  pos := 0;
  repeat
    { the next signature in what is here: PK 03 04, or 1F 8B 08 }
    found := False; zip := False;
    p := SizeInt(pos - base);
    last := have - 4;
    if p <= last then begin
      b := @buf[0];
      while p <= last do begin
        if (b[p] = $50) and (b[p + 1] = $4B) and (b[p + 2] = 3) and (b[p + 3] = 4) then begin
          found := True; zip := True; Break;
        end;
        if (b[p] = $1F) and (b[p + 1] = $8B) and (b[p + 2] = 8) then begin found := True; Break; end;
        Inc(p);
      end;
    end;
    pos := base + p;
    if open and (pos - groups[ng - 1].start > GROUP_SPAN) then open := False;
    if (ng > 0) and not open and ((ng >= 4 * threads) or (bytes >= BATCH_BYTES) or
       (pos - rawAt >= BATCH_BYTES)) then FlushBatch;
    if ng = 0 then RawTo(pos, False);
    if not found then begin
      if eof then Break;
      Fill;
      Continue;
    end;
    if wasted > WASTE_BASE + WASTE_RATE * pos then found := False
    else if zip then found := ZipData(pos, d, size)
    else begin found := GzipData(pos, d); size := -1; end;
    if found and Inflate(d, size, s, z) then begin
      Add(d, s, z);
      pos := d + Length(s);
      s := nil;
      z := Default(TZStream);
    end else Inc(pos, 3);
  until False;
  if ng > 0 then FlushBatch;
  RawTo(base + have, True);
  o.Byte1(TAG_END);
  o.Flush;
end;

function FilterEncode(rd: TFilterRead; rdCtx: Pointer; wr: TFilterWrite; wrCtx: Pointer;
  threads: Integer): TFilterResult;
var e: TEncoder;
begin
  Result := frOk;
  e := TEncoder.Create;
  try
    e.rd := rd; e.rdCtx := rdCtx;
    e.o.wr := wr; e.o.ctx := wrCtx; e.o.n := 0;
    SetLength(e.o.b, IOBUF);
    if threads < 1 then threads := 1;
    e.threads := threads;
    SetLength(e.buf, 4 * IOBUF);
    try
      e.Run;
    except
      on x: EStop do Result := x.res;
    end;
  finally
    e.Free;
  end;
end;

{ ---------- the decoder ---------- }

type
  { a record: raw bytes, or a stream's recipe and bytes, then the stream }
  TRec = record
    data, recipe: TBytes;
    size: SizeInt;             { the stream's; 0 for raw bytes }
    bad: Boolean;
  end;

  TDecoder = class
    rd: TFilterRead;
    rdCtx: Pointer;
    o: TWriter;
    threads: Integer;
    buf: TBytes;
    pos, have: SizeInt;
    recs: array of TRec;
    n: SizeInt;
    bytes: SizeInt;
    function Byte1: Byte;
    function VarInt(max: QWord): SizeInt;
    function Bytes_(count: SizeInt): TBytes;
    procedure Work(t: SizeInt);
    procedure FlushBatch;
    procedure Run;
  end;

function TDecoder.Byte1: Byte;
var got: PtrInt;
begin
  if pos = have then begin
    got := rd(rdCtx, @buf[0], Length(buf));
    if (got < 0) or (got > Length(buf)) then raise EStop.Create(frRead);
    if got = 0 then raise EStop.Create(frData);
    pos := 0; have := got;
  end;
  Result := buf[pos];
  Inc(pos);
end;

{ a number from 1 to max }
function TDecoder.VarInt(max: QWord): SizeInt;
var v: QWord; sh: Integer; c: Byte;
begin
  v := 0; sh := 0;
  repeat
    if sh > 56 then raise EStop.Create(frData);
    c := Byte1;
    v := v or (QWord(c and $7F) shl sh);
    Inc(sh, 7);
  until c < $80;
  if v > max then raise EStop.Create(frData);
  Result := SizeInt(v);
end;

{ count bytes; the array grows as they come, so that a damaged length does
  not take memory the input does not back }
function TDecoder.Bytes_(count: SizeInt): TBytes;
var k, at, room: SizeInt;
begin
  Result := nil;
  at := 0;
  while at < count do begin
    if pos = have then begin Byte1; Dec(pos); end;
    k := have - pos;
    if k > count - at then k := count - at;
    if at + k > Length(Result) then begin
      room := 2 * Length(Result) + IOBUF;
      if (room > count) then room := count;
      if room < at + k then room := at + k;
      SetLength(Result, room);
    end;
    Move(buf[pos], Result[at], k);
    Inc(pos, k); Inc(at, k);
  end;
  SetLength(Result, count);
end;

{ record i }
procedure TDecoder.Work(t: SizeInt);
var defl: TPzaDefl; s: TBytes;
begin
  if recs[t].size = 0 then Exit;
  defl := TPzaDefl.Create(MAX_HELD);
  try
    s := nil;
    try
      recs[t].bad := not defl.Rebuild(recs[t].data, recs[t].recipe, s) or (Length(s) <> recs[t].size);
    except
      on EOutOfMemory do raise;
      { a damaged recipe may break the engine's own checks }
      on Exception do recs[t].bad := True;
    end;
    recs[t].data := s;
  finally
    defl.Free;
  end;
end;

procedure TDecoder.FlushBatch;
var i: SizeInt;
begin
  if n = 0 then Exit;
  ParallelFor(n, threads, @Work);
  for i := 0 to n - 1 do begin
    if recs[i].bad then raise EStop.Create(frData);
    if Length(recs[i].data) > 0 then o.Bytes(@recs[i].data[0], Length(recs[i].data));
    recs[i] := Default(TRec);
  end;
  n := 0; bytes := 0;
end;

procedure TDecoder.Run;
var i, p, r: SizeInt; t: Byte;
begin
  for i := 0 to 3 do if Byte1 <> MAGIC[i] then raise EStop.Create(frData);
  t := Byte1;
  if t > MAGIC[4] then raise EStop.Create(frVersion);
  if t <> MAGIC[4] then raise EStop.Create(frData);
  repeat
    t := Byte1;
    if t = TAG_END then Break;
    if t > TAG_DEFLATE then raise EStop.Create(frVersion);
    if n = Length(recs) then SetLength(recs, 2 * n + 64);
    recs[n] := Default(TRec);
    if t = TAG_RAW then begin
      p := VarInt(RAW_RUN);
      if p = 0 then raise EStop.Create(frData);
      recs[n].data := Bytes_(p);
      Inc(bytes, p);
    end else begin
      p := VarInt(MAX_HELD);
      recs[n].size := VarInt(MAX_STREAM);
      if recs[n].size = 0 then raise EStop.Create(frData);
      r := VarInt(32 + recs[n].size div 8);
      recs[n].recipe := Bytes_(r);
      if TPzaDefl.TooNew(recs[n].recipe) then raise EStop.Create(frVersion);
      recs[n].data := Bytes_(p);
      Inc(bytes, p + recs[n].size);
    end;
    Inc(n);
    if (bytes >= BATCH_BYTES) or (n >= 65536) then FlushBatch;
  until False;
  FlushBatch;
  o.Flush;
end;

function FilterDecode(rd: TFilterRead; rdCtx: Pointer; wr: TFilterWrite; wrCtx: Pointer;
  threads: Integer): TFilterResult;
var d: TDecoder;
begin
  Result := frOk;
  d := TDecoder.Create;
  try
    d.rd := rd; d.rdCtx := rdCtx;
    d.o.wr := wr; d.o.ctx := wrCtx; d.o.n := 0;
    SetLength(d.o.b, IOBUF);
    SetLength(d.buf, IOBUF);
    if threads < 1 then threads := 1;
    d.threads := threads;
    try
      d.Run;
    except
      on x: EStop do Result := x.res;
    end;
  finally
    d.Free;
  end;
end;

end.
