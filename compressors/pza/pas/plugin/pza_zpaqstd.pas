{ pza_zpaqstd: PZA as a zpaq-std plugin for -sa / -sat / -sae (codecs for
  specific formats), on zpaq-std's plugin ABI 1 (compressors/plug/
  zs_codec.h in YadeWira/zpaq-std). Shaped as PPA's and PJA's plugins.

    pas/plugin/build.sh <out dir>   -> pza.so, pza.dll (64 bits), pza32.dll

  zpaq-std looks for codecs/pza.so (codecs\pza.dll) next to its binary.

  One codec, pza1 (0): a gzip, zip or zlib file as pzapza1's stream: its
  deflate streams of kind 0 (zlib's parameters) as the bytes they hold and
  those parameters, everything else as it is. Its name is frozen with that
  stream and its ZPAQL: a new stream or a new decoder is a new name, and
  pza1 stays here to read.

  Its ZPAQL (data(ZS_DATA_ZPAQL_ARGS), pza1zpaql.inc, from tools/
  gen_pzadec.py) has a model, zpaq -m5's for text: zpaq-std (2.19.0 and
  later) compresses the codec's stream with it ("zpaqsam") and the file as
  -m says, and keeps the smaller block. Its PCOMP writes the file again:
  the raw bytes, and each stream deflated by PPA's deflate.zl. $3, $4 and
  $5 (PCOMP's H and M, the MATCH's size) come from
  query(ZS_QUERY_ZPAQL_ARGS); data(ZS_DATA_ZPAQL) is NULL, so that a
  zpaq-std that cannot fill them uses none. The decoder starts afresh after
  each segment: query(ZS_QUERY_SEGMENTS) says 1.

  compress() does not verify: zpaq-std decodes every block and compares
  (-sa: with decompress(), -sat: also with the ZPAQL). A file with no
  stream of kind 0 is refused (ZS_ERR_DATA): zpaq-std compresses it as -m
  says; detect runs the same search, so that it takes only the files
  compress() takes (a refused file sends its whole group to -m).

  Levels: one stream, so one level (1); the level zpaq-std passes is not
  looked at.

  CONTRACT with zpaq-std: the library field starts with "pza1: PZA stream
  v1" for as long as this codec writes and reads that stream. }
library pza_zpaqstd;

{$mode objfpc}{$H+}

uses
  {$ifdef unix}cthreads,{$endif}{$ifdef windows}pzaheap,{$endif}
  SysUtils, pzacodec, pzapza1, pzasysinfo, pjareserve;

const
  ZS_CODEC_ABI = 1;
  ZS_ERR_DATA = -1;
  ZS_ERR_MEMORY = -2;
  ZS_QUERY_ZPAQL_ARGS = 2;
  ZS_QUERY_SEGMENTS = 3;
  ZS_QUERY_WEIGHT = 4;
  ZS_QUERY_GROUP_WEIGHT = 5;
  ZS_DATA_ZPAQL = 2;
  ZS_DATA_INFO = 3;
  ZS_DATA_ZPAQL_ARGS = 4;
  { zpaq-std hands the codecs files up to 64 MB and groups of 32 MB; above
    this, refuse }
  MAX_BLOCK = SizeUInt(1) shl 30;
  PZA1_LEVEL = 1;
  { the most a block's files may hold inflated, together: a zpaq without
    the plugin extracts a block on one thread, at the model's speed }
  PZA1_GROUP_WEIGHT = 64 shl 20;

type
  {$packrecords c}
  TBoundFn      = function(n: SizeUInt; level: LongInt): SizeUInt; cdecl;
  TCompressFn   = function(src: Pointer; n: SizeUInt; dst: Pointer; cap: SizeUInt;
                           level: LongInt): Int64; cdecl;
  TDecompressFn = function(src: Pointer; n: SizeUInt; dst: Pointer; cap: SizeUInt;
                           param: LongInt): Int64; cdecl;
  TQueryFn      = function(what: LongInt; src: Pointer; n: SizeUInt): Int64; cdecl;
  TDataFn       = function(what: LongInt; size: PSizeUInt): Pointer; cdecl;

  TZsCodec = record
    abi: LongInt;
    name: PChar;
    library_: PChar;
    min_level, max_level: LongInt;
    bound: TBoundFn;
    compress_: TCompressFn;
    decompress_: TDecompressFn;
    query: TQueryFn;
    data: TDataFn;
  end;
  PZsCodec = ^TZsCodec;
  {$packrecords default}

function Bytes(src: Pointer; n: SizeUInt): TBytes;
begin
  Result := nil;
  SetLength(Result, n);
  if n > 0 then Move(src^, Result[0], n);
end;

{ The stream holds the file's raw bytes and its streams' plain bytes, which
  deflate made smaller (text: 3 to 20 times; zlib's best case 1032).
  compress() keeps within the bound (the streams past it go as raw bytes),
  so the bound is only what zpaq-std sets aside: 16 times the file. }
function CodecBound(n: SizeUInt; level: LongInt): SizeUInt; cdecl;
begin
  if n > MAX_BLOCK then Exit(0);
  Result := 16 * n + 1048576;
  if Result > P1_MAX_WRITTEN then Result := P1_MAX_WRITTEN;
end;

function DoCompress(src: Pointer; n: SizeUInt; dst: Pointer; cap: SizeUInt; level: LongInt): Int64;
var s: TBytes; st: TCodecStats;
begin
  if (n > MAX_BLOCK) or (src = nil) then Exit(ZS_ERR_DATA);
  try
    if not Pza1Encode(Bytes(src, n), s, st, cap) then Exit(ZS_ERR_DATA);
    if Pza1Args(s) < 0 then Exit(ZS_ERR_DATA);
    if SizeUInt(Length(s)) > cap then Exit(ZS_ERR_DATA);
    if Length(s) > 0 then Move(s[0], dst^, Length(s));
    Result := Length(s);
  except
    on EOutOfMemory do Result := ZS_ERR_MEMORY;
    on Exception do Result := ZS_ERR_DATA;
  end;
end;

function DoDecompress(src: Pointer; n: SizeUInt; dst: Pointer; cap: SizeUInt; param: LongInt): Int64;
var data: TBytes;
begin
  if (n > MAX_BLOCK) or (cap > MAX_BLOCK) or (src = nil) then Exit(ZS_ERR_DATA);
  try
    data := Pza1Decode(Bytes(src, n), cap);
    if SizeUInt(Length(data)) <> cap then Exit(ZS_ERR_DATA);
    if Length(data) > 0 then Move(data[0], dst^, Length(data));
    Result := Length(data);
  except
    on EOutOfMemory do Result := ZS_ERR_MEMORY;
    on Exception do Result := ZS_ERR_DATA;
  end;
end;

{ what zpaq-std calls: a call's own memory first, with no arrays among its
  variables, which would use it before (pjareserve.RoomForCall) }
function CodecCompress(src: Pointer; n: SizeUInt; dst: Pointer; cap: SizeUInt; level: LongInt): Int64; cdecl;
begin
  if not RoomForCall then Exit(ZS_ERR_MEMORY);
  Result := DoCompress(src, n, dst, cap, level);
end;

function CodecDecompress(src: Pointer; n: SizeUInt; dst: Pointer; cap: SizeUInt; param: LongInt): Int64; cdecl;
begin
  if not RoomForCall then Exit(ZS_ERR_MEMORY);
  Result := DoDecompress(src, n, dst, cap, param);
end;

{ A file's weight: about what it holds inflated, by the sizes it declares
  (gzip's ISIZE, zip's central directory; 4 times a zlib file), and never
  more than its stream can be. A size that lies costs a smaller or larger
  group, nothing else. }
function Weight(p: PByte; n: SizeUInt): Int64;
var i: SizeUInt; w, most: QWord;

  function U32(at: SizeUInt): QWord;
  begin
    Result := QWord(p[at]) or (QWord(p[at + 1]) shl 8) or (QWord(p[at + 2]) shl 16) or (QWord(p[at + 3]) shl 24);
  end;

begin
  w := n; most := CodecBound(n, PZA1_LEVEL);
  if n >= 18 then
    if (p[0] = $1F) and (p[1] = $8B) then w := w + U32(n - 4)
    else if (p[0] = $50) and (p[1] = $4B) then begin
      i := 0;
      while (i + 46 <= n) and (w < most) do
        if (p[i] = $50) and (p[i + 1] = $4B) and (p[i + 2] = 1) and (p[i + 3] = 2) then begin
          if (p[i + 10] = 8) and (p[i + 11] = 0) then w := w + U32(i + 24);
          Inc(i, 46);
        end else
          Inc(i);
    end else
      w := 4 * w;
  if w > most then w := most;
  Result := w;
end;

{ query(ZS_QUERY_ZPAQL_ARGS): for compress()'s output, $3 | $4 << 8 | $5 <<
  16, or negative; query(ZS_QUERY_SEGMENTS): 1, several files a block;
  query(ZS_QUERY_WEIGHT) and query(ZS_QUERY_GROUP_WEIGHT): above }
function ZpaqlArgs(src: Pointer; n: SizeUInt): Int64;
begin
  try
    Result := Pza1Args(Bytes(src, n));
  except
    Result := -1;
  end;
end;

function CodecQuery(what: LongInt; src: Pointer; n: SizeUInt): Int64; cdecl;
begin
  Result := -1;
  if what = ZS_QUERY_SEGMENTS then Exit(1);
  if what = ZS_QUERY_GROUP_WEIGHT then Exit(PZA1_GROUP_WEIGHT);
  if what = ZS_QUERY_WEIGHT then begin
    if (src = nil) or (n = 0) or (n > MAX_BLOCK) then Exit(0);
    Exit(Weight(src, n));
  end;
  if (what <> ZS_QUERY_ZPAQL_ARGS) or (n > MAX_BLOCK) or (src = nil) then Exit;
  if RoomForCall then Result := ZpaqlArgs(src, n);
end;

{ 1: pza1 takes the file (a gzip, zip or zlib file with at least one
  deflate stream of kind 0); 2: a gzip, zip or zlib file it does not take
  (for +rcmd); 0: anything else. It runs the whole segment search, as
  compress() does again: a file that detect takes and compress() refuses
  would send its whole group of files to -m. }
function DoDetect(codecName: PChar; src: Pointer; n: SizeUInt): LongInt;
var p: PByte; b0, b1: Byte; s: TBytes; st: TCodecStats;
begin
  Result := 0;
  if (codecName = nil) or (src = nil) or (n < 18) then Exit;
  if StrComp(codecName, 'pza1') <> 0 then Exit;
  p := src;
  b0 := p[0]; b1 := p[1];
  if not (((b0 = $1F) and (b1 = $8B) and (p[2] = 8)) or
          ((b0 = $50) and (b1 = $4B) and (p[2] = 3) and (p[3] = 4)) or
          (((b0 and $0F) = 8) and ((b0 shr 4) <= 7) and ((b1 and $20) = 0) and
           (((LongWord(b0) shl 8) or b1) mod 31 = 0))) then Exit;
  Result := 2;
  if n > MAX_BLOCK then Exit;
  try
    if Pza1Encode(Bytes(src, n), s, st, CodecBound(n, PZA1_LEVEL)) and (Pza1Args(s) >= 0) then Result := 1;
  except
    Result := 2;
  end;
end;

function zpaqstd_detect_v1(codecName: PChar; src: Pointer; n: SizeUInt): LongInt; cdecl;
begin
  if not RoomForCall then Exit(0);
  Result := DoDetect(codecName, src, n);
end;

const
  { the card zpaq-std shows in codecinfoex: key=value lines. The commit is
    the one build.sh sets in PZA_COMMIT, empty when built otherwise }
  PZA1_INFO: AnsiString =
    'name=pza1'#10 +
    'version=' + PZA_VERSION + ' (stream v1)'#10 +
    'author=Yade Bravo (YadeWira)'#10 +
    'repo=https://github.com/YadeWira/PZA'#10 +
    'license=MIT'#10 +
    'commit=' + {$I %PZA_COMMIT%} + #10 +
    'format=PZA stream v1 of a gzip, zip or zlib file: its deflate streams of zlib''s parameters as ' +
    'the bytes they hold, everything else as it is'#10 +
    'notes=lossless: the original rebuilt byte for byte (its deflate streams written again with their ' +
    'zlib parameters, PPA''s deflate.zl); ZPAQL: zpaq -m5''s text model, comp 9 16 $3 $4 25 ' +
    '(PCOMP''s H and M and the MATCH from the query)'#10 +
    'status=experimental'#10 +
    'fallback_ma=uflzma2:11,flzma2:10,zstd:19,deflate:12,lzma:9'#10 +
    'fallback_m=4,5,3,1,2'#10;

function CodecData(what: LongInt; size: PSizeUInt): Pointer; cdecl;
begin
  if what = ZS_DATA_ZPAQL_ARGS then begin
    if size <> nil then size^ := Length(PZA1_ZPAQL) + 1;
    Exit(PAnsiChar(PZA1_ZPAQL));
  end;
  if what = ZS_DATA_INFO then begin
    if size <> nil then size^ := Length(PZA1_INFO);
    Exit(PAnsiChar(PZA1_INFO));
  end;
  if size <> nil then size^ := 0;
  Result := nil;
end;

const
  ZsCodec: TZsCodec = (
    abi: ZS_CODEC_ABI;
    name: 'pza1';
    library_: 'pza1: PZA stream v1, zpaq -m5 text model (YadeWira/PZA)';
    min_level: PZA1_LEVEL;
    max_level: PZA1_LEVEL;
    bound: @CodecBound;
    compress_: @CodecCompress;
    decompress_: @CodecDecompress;
    query: @CodecQuery;
    data: @CodecData
  );

function zpaqstd_codec_v1: PZsCodec; cdecl;
begin
  Result := @ZsCodec;
end;

function zpaqstd_codecs_v1(i: LongInt): PZsCodec; cdecl;
begin
  if i = 0 then Result := @ZsCodec else Result := nil;
end;

{ FPC 3.2.2 exports these names as written on Darwin too, where the C
  symbol of dlsym("zpaqstd_codecs_v1") is "_zpaqstd_codecs_v1" }
{$ifdef darwin}
exports
  zpaqstd_codec_v1 name '_zpaqstd_codec_v1',
  zpaqstd_codecs_v1 name '_zpaqstd_codecs_v1',
  zpaqstd_detect_v1 name '_zpaqstd_detect_v1';
{$else}
exports
  zpaqstd_codec_v1 name 'zpaqstd_codec_v1',
  zpaqstd_codecs_v1 name 'zpaqstd_codecs_v1',
  zpaqstd_detect_v1 name 'zpaqstd_detect_v1';
{$endif}

begin
  InstallReserve({$ifdef windows}True{$endif});
  IsMultiThread := True;
end.
