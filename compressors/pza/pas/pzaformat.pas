{ The .pza file: header and payload.

  Format 1 (not frozen: it may change until a 0.9.x freezes it, see the
  family's doc/STABILITY.md model in PJA):

    offset  size  field
         0     4  magic 'P' 'Z' 'A' $1A
         4     1  format (PZA_FORMAT)
         5     1  flags: bit 0 = stored (the payload is the original as it is)
         6     8  original size, little endian
        14    16  BLAKE3-128 of the original
        30     -  payload

  Flag 0: the payload is pzacodec's (a file's segments: its deflate
  streams as the bytes they hold and their recipes, the rest as it is,
  all through the model; a file with no stream is coded as one raw
  segment). An empty file, or one whose coded payload would not be
  smaller, is stored. }
unit pzaformat;

{$I pza.inc}
{$ifopt R-}{$fatal pzaformat: range checks ($R+) are mandatory}{$endif}
{$ifopt Q-}{$fatal pzaformat: overflow checks ($Q+) are mandatory}{$endif}

interface

uses SysUtils, pzablake3, pzacodec, pzazpaq;

const
  PZA_FORMAT = 1;
  PZA_HEADER = 4 + 1 + 1 + 8 + 16;
  PZA_MAGIC: array[0..3] of Byte = (Ord('P'), Ord('Z'), Ord('A'), $1A);
  { header flags: bit 0, the original stored as it is }
  PZA_FLAG_STORED = 1;

type
  { a damaged or foreign .pza }
  EPdaFormat = class(Exception);
  { written by a later PZA: a format, a codec version, a model or a recipe
    this one does not know }
  EPdaLater = class(EPdaFormat);
  { its streams hold more than PdaDecode's caller allows (pzacodec.CodecKeep) }
  EPdaLimit = class(EPdaFormat);

  { What the coder saw: pzacodec's, and the bytes of a file stored whole }
  TPdaStats = record
    Streams: SizeInt;
    StoredBytes: QWord;
    codec: TCodecStats;
  end;

{ The .pza bytes for a file. Does not verify: the caller decodes and
  compares before writing anything. level: the model's, ZLEVEL_STRONG (zpaq
  -m5's, the default), ZLEVEL_FAST (-m4's: about 3 times as fast) or
  ZLEVEL_BEST (-m5's in blocks of 64 MiB, not 16: a few percent smaller
  above 16 MiB, on fewer threads). }
function PdaEncode(const a: TBytes; out st: TPdaStats; level: Integer = ZLEVEL_STRONG): TBytes;

{ The original file. Raises EPdaFormat on a damaged or foreign input;
  checks the size and the BLAKE3 stored in the header. }
function PdaDecode(const c: TBytes): TBytes;

function PdaIsPda(const c: TBytes): Boolean;

{ What the payload decodes to, without checking the size or the BLAKE3 the
  header declares (the caller does: x --keep-corrupt keeps what does not
  match). Raises EPdaFormat on a header it does not know, a damaged
  payload, or an output that would pass cap bytes. Stored: the payload as
  it is. }
function PdaDecodeData(const c: TBytes; cap: QWord; anyData: Boolean = False): TBytes;

implementation

procedure Wr64(var b: TBytes; p: SizeInt; v: QWord);
var i: Integer;
begin
  for i := 0 to 7 do begin b[p + i] := Byte(v and $FF); v := v shr 8; end;
end;

function Rd64(const b: TBytes; p: SizeInt): QWord;
var i: Integer;
begin
  Result := 0;
  for i := 7 downto 0 do Result := (Result shl 8) or b[p + i];
end;

function PdaIsPda(const c: TBytes): Boolean;
begin
  Result := (Length(c) >= PZA_HEADER) and (c[0] = PZA_MAGIC[0]) and (c[1] = PZA_MAGIC[1]) and
            (c[2] = PZA_MAGIC[2]) and (c[3] = PZA_MAGIC[3]);
end;

function PdaEncode(const a: TBytes; out st: TPdaStats; level: Integer): TBytes;
var h: THash16; i: Integer; payload: TBytes; coded: Boolean;
begin
  st := Default(TPdaStats);
  h := Blake3_128(a);
  { coded only when smaller than the file: else it goes as it is }
  coded := CodecEncode(a, payload, st.codec, level) and (Length(payload) < Length(a));
  st.Streams := st.codec.Streams;
  if not coded then begin
    payload := a;
    st.StoredBytes := QWord(Length(a));
  end;
  SetLength(Result, PZA_HEADER + Length(payload));
  FillChar(Result[0], PZA_HEADER, 0);
  for i := 0 to 3 do Result[i] := PZA_MAGIC[i];
  Result[4] := PZA_FORMAT;
  if not coded then Result[5] := PZA_FLAG_STORED;
  Wr64(Result, 6, QWord(Length(a)));
  for i := 0 to 15 do Result[14 + i] := h[i];
  if Length(payload) > 0 then Move(payload[0], Result[PZA_HEADER], Length(payload));
end;

function PdaDecodeData(const c: TBytes; cap: QWord; anyData: Boolean): TBytes;
begin
  if not PdaIsPda(c) then raise EPdaFormat.Create('not a .pza file');
  if c[4] <> PZA_FORMAT then
    raise EPdaLater.Create('a .pza of format ' + IntToStr(c[4]) + ', which this version does not read (it reads ' +
                            IntToStr(PZA_FORMAT) + ')');
  if (c[5] and not PZA_FLAG_STORED) <> 0 then raise EPdaFormat.Create('damaged header (flags)');
  if (c[5] and PZA_FLAG_STORED) = 0 then begin
    try
      Result := CodecDecode(Copy(c, PZA_HEADER, Length(c) - PZA_HEADER), cap, anyData);
    except
      on e: ECodecLater do raise EPdaLater.Create(e.Message);
      on e: ECodecLimit do raise EPdaLimit.Create(e.Message);
      on e: ECodec do raise EPdaFormat.Create(e.Message);
    end;
    Exit;
  end;
  if QWord(Length(c) - PZA_HEADER) > cap then raise EPdaFormat.Create('damaged: longer than its declared size');
  Result := Copy(c, PZA_HEADER, Length(c) - PZA_HEADER);
end;

function PdaDecode(const c: TBytes): TBytes;
var size: QWord; h, actual: THash16; i: Integer;
begin
  if not PdaIsPda(c) then raise EPdaFormat.Create('not a .pza file');
  size := Rd64(c, 6);
  for i := 0 to 15 do h[i] := c[14 + i];
  Result := PdaDecodeData(c, size);
  if QWord(Length(Result)) <> size then raise EPdaFormat.Create('damaged: the size differs from the declared one');
  actual := Blake3_128(Result);
  if not CompareMem(@actual[0], @h[0], SizeOf(THash16)) then
    raise EPdaFormat.Create('damaged: the BLAKE3-128 differs from the declared one');
end;

end.
