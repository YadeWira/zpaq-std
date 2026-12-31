{ The info provider (pzainfo) of the files PZA looks into: zip, gzip, a
  bare zlib stream, PDF and SWF. It names the container and counts what it holds, with
  no contents and no names: a zip's entries by method (from its central
  directory), a gzip's first header's fields (present or not). Which
  streams PZA takes is DescribeAction's (it runs the codec). }
unit pzainfodefl;

{$I pza.inc}
{$ifopt R-}{$fatal pzainfodefl: range checks ($R+) are mandatory}{$endif}
{$ifopt Q-}{$fatal pzainfodefl: overflow checks ($Q+) are mandatory}{$endif}

interface

uses SysUtils, pzainfo, pzacodec;

function ProbeDefl(const d: TBytes): Boolean;
procedure DescribeDefl(const d: TBytes; n: TInfoNode);

implementation

function U16(const a: TBytes; p: SizeInt): LongWord;
begin
  Result := a[p] or (LongWord(a[p + 1]) shl 8);
end;

function U32(const a: TBytes; p: SizeInt): LongWord;
begin
  Result := U16(a, p) or (U16(a, p + 2) shl 16);
end;

function IsGzip(const d: TBytes): Boolean;
begin
  Result := (Length(d) >= 18) and (d[0] = $1F) and (d[1] = $8B);
end;

function IsZip(const d: TBytes): Boolean;
begin
  Result := (Length(d) >= 30) and (d[0] = $50) and (d[1] = $4B) and (d[2] = 3) and (d[3] = 4);
end;

{ a zlib header with a 32 KiB window (the codec tries any window; info
  names only the usual one, which plain text seldom starts with) }
function IsZlib(const d: TBytes): Boolean;
begin
  Result := (Length(d) >= 2) and (d[0] = $78) and ((((LongWord(d[0]) shl 8) or d[1]) mod 31) = 0);
end;

function ProbeDefl(const d: TBytes): Boolean;
begin
  Result := IsGzip(d) or IsZip(d) or IsZlib(d) or IsSwfZlib(d) or (PdfHeader(d) >= 0);
end;

function MethodName(m: LongWord): string;
begin
  case m of
    0: Result := 'stored';
    1: Result := 'shrunk';
    6: Result := 'imploded';
    8: Result := 'deflate';
    9: Result := 'deflate64';
    12: Result := 'bzip2';
    14: Result := 'lzma';
    93: Result := 'zstd';
    95: Result := 'xz';
    99: Result := 'aes';
  else Result := 'method ' + IntToStr(m);
  end;
end;

{ the central directory: the end record's last signature, then its entries }
procedure DescribeZip(const d: TBytes; c: TInfoNode);
var p, q, k: SizeInt; cd, cdEnd, total, enc: Int64; meth: array of record m: LongWord; n: Int64; end;
    m, fl: LongWord; found: Boolean; e: TInfoNode;
begin
  p := Length(d) - 22;
  while (p >= 0) and (p >= Length(d) - 22 - 65535) do begin
    if (d[p] = $50) and (d[p + 1] = $4B) and (d[p + 2] = 5) and (d[p + 3] = 6) then Break;
    Dec(p);
  end;
  if (p < 0) or (p < Length(d) - 22 - 65535) then begin
    c.Str('central_directory', 'not found');
    Exit;
  end;
  cd := U32(d, p + 16);
  cdEnd := cd + Int64(U32(d, p + 12));
  if (cd > p) or (cdEnd > p) then begin
    c.Str('central_directory', 'not where its end record says (zip64, or data before the archive)');
    Exit;
  end;
  total := 0; enc := 0; meth := nil;
  q := SizeInt(cd);
  while (q + 46 <= cdEnd) and (d[q] = $50) and (d[q + 1] = $4B) and (d[q + 2] = 1) and (d[q + 3] = 2) do begin
    fl := U16(d, q + 8);
    m := U16(d, q + 10);
    Inc(total);
    if (fl and 1) <> 0 then Inc(enc);
    found := False;
    for k := 0 to High(meth) do
      if meth[k].m = m then begin Inc(meth[k].n); found := True; Break; end;
    if not found then begin
      SetLength(meth, Length(meth) + 1);
      meth[High(meth)].m := m; meth[High(meth)].n := 1;
    end;
    q := q + 46 + SizeInt(U16(d, q + 28)) + SizeInt(U16(d, q + 30)) + SizeInt(U16(d, q + 32));
  end;
  c.Num('entries', total);
  if enc > 0 then c.Num('encrypted_entries', enc);
  e := c.Obj('entries_by_method');
  for k := 0 to High(meth) do e.Num(MethodName(meth[k].m), meth[k].n);
  c.Num('comment_bytes', U16(d, p + 20));
end;

procedure DescribeGzip(const d: TBytes; c: TInfoNode);
var flg: Byte;
begin
  flg := d[3];
  c.Num('method', d[2]);
  c.Bool('name', (flg and 8) <> 0);
  c.Bool('comment', (flg and 16) <> 0);
  c.Bool('extra', (flg and 4) <> 0);
  c.Bool('header_crc', (flg and 2) <> 0);
  c.Num('os', d[9]);
end;

{ the header's version: digits and a point, nothing else of the file's }
procedure DescribePdf(const d: TBytes; c: TInfoNode);
var p: SizeInt; s: string;
begin
  p := PdfHeader(d) + 5;
  s := '';
  while (p < Length(d)) and (Length(s) < 4) and (Chr(d[p]) in ['0'..'9', '.']) do begin
    s := s + Chr(d[p]);
    Inc(p);
  end;
  c.Str('version', s);
  c.Num('header_at', PdfHeader(d));
end;

procedure DescribeDefl(const d: TBytes; n: TInfoNode);
var c: TInfoNode;
begin
  if IsGzip(d) then n.Str('format', 'gzip')
  else if IsZip(d) then n.Str('format', 'zip')
  else if IsZlib(d) then n.Str('format', 'zlib')
  else if IsSwfZlib(d) then n.Str('format', 'swf')
  else n.Str('format', 'pdf');
  n.Num('size', Length(d));
  c := n.Obj('container');
  if IsGzip(d) then DescribeGzip(d, c)
  else if IsZip(d) then DescribeZip(d, c)
  else if not IsZlib(d) then begin
    if IsSwfZlib(d) then c.Num('version', d[3]) else DescribePdf(d, c);
  end else begin
    c.Num('window_log2', (d[0] shr 4) + 8);
    c.Num('level_hint', d[1] shr 6);
  end;
end;

initialization
  RegisterInfoProvider('deflate', @ProbeDefl, @DescribeDefl);
end.
