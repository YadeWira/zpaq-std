{ A deflate stream read without keeping anything: where it ends, how many
  bytes it holds and in how many blocks. pzadefl reads a stream this way
  before the parser (vendor/ppa's ppadeflate) does, which keeps the bytes
  and some 400 more for each block: a stream made to take all the memory
  costs its own length in time, no more.

  It is a filter, not a check: every stream the parser takes passes, and
  one that passes may still be refused by it (distances are not looked at). }
unit pzaskim;

{$I pza.inc}
{$ifopt R-}{$fatal pzaskim: range checks ($R+) are mandatory}{$endif}
{$ifopt Q-}{$fatal pzaskim: overflow checks ($Q+) are mandatory}{$endif}

interface

uses SysUtils;

{ a[start .. start+n): a bare deflate stream, maybe followed by other bytes.
  used: the bytes read, the stream's length when True. False: not deflate,
  cut short, or more than maxPlain bytes held. }
function SkimDeflate(const a: TBytes; start, n, maxPlain: SizeInt; out used, plain, blocks: SizeInt): Boolean;

implementation

const
  FAST = 9;
  LEN_BASE: array[0..28] of Word = (3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59,
    67, 83, 99, 115, 131, 163, 195, 227, 258);
  LEN_EXTRA: array[0..28] of Byte = (0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3,
    4, 4, 4, 4, 5, 5, 5, 5, 0);
  ORDER: array[0..18] of Byte = (16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15);

type
  TLens = array[0..319] of Byte;
  TCode = record
    count: array[0..15] of LongInt;
    symbol: array[0..319] of Word;
    { the next FAST bits -> symbol shl 4 or its length; 0: a longer code }
    quick: array[0..(1 shl FAST) - 1] of Word;
  end;

{ the code of lens[from .. from+n); False when over-subscribed }
function Build(out h: TCode; const lens: TLens; from, n: LongInt): Boolean;
var offs, next: array[0..15] of LongInt; i, k, l, c, r, left: LongInt;
begin
  FillChar(h, SizeOf(h), 0);
  for i := 0 to n - 1 do Inc(h.count[lens[from + i]]);
  h.count[0] := 0;
  left := 1; c := 0;
  offs[0] := 0; next[0] := 0;
  for l := 1 to 15 do begin
    left := 2 * left - h.count[l];
    if left < 0 then Exit(False);
    offs[l] := offs[l - 1] + h.count[l - 1];
    c := (c + h.count[l - 1]) shl 1;
    next[l] := c;
  end;
  for i := 0 to n - 1 do begin
    l := lens[from + i];
    if l = 0 then Continue;
    h.symbol[offs[l]] := i;
    Inc(offs[l]);
    if l > FAST then Continue;
    c := next[l];
    Inc(next[l]);
    r := 0;
    for k := 1 to l do begin r := (r shl 1) or (c and 1); c := c shr 1; end;
    while r < 1 shl FAST do begin
      h.quick[r] := (i shl 4) or l;
      Inc(r, 1 shl l);
    end;
  end;
  Result := True;
end;

function SkimDeflate(const a: TBytes; start, n, maxPlain: SizeInt; out used, plain, blocks: SizeInt): Boolean;
var
  p, stop: SizeInt; buf: QWord; cnt: LongInt; short: Boolean;
  lit, dist: TCode; lens: TLens;
  final, kind, hlit, hdist, i, k, rep, sym: LongInt; v: Byte;

  { None of these is inline: FreePascal 3.2.2's -O2 and -O3 give wrong
    code for Bits inlined (their common subexpressions; right with
    -OoNOCSE). .github/test.sh compares this unit with the parser as the
    release is built. }

  { at least 32 bits in buf, zeros past the end }
  procedure Need;
  begin
    while cnt < 32 do begin
      if p < stop then buf := buf or (QWord(a[p]) shl cnt);
      Inc(p); Inc(cnt, 8);
    end;
  end;
  function Bits(count: LongInt): LongInt;
  begin
    Result := LongInt(buf and ((QWord(1) shl count) - 1));
    buf := buf shr count;
    Dec(cnt, count);
  end;
  function Symbol(const h: TCode): LongInt;
  var e, l, code, first, index: LongInt;
  begin
    e := h.quick[buf and ((1 shl FAST) - 1)];
    if e <> 0 then begin
      buf := buf shr (e and 15);
      Dec(cnt, e and 15);
      Exit(e shr 4);
    end;
    code := 0; first := 0; index := 0;
    for l := 1 to 15 do begin
      code := code or LongInt((buf shr (l - 1)) and 1);
      if code - h.count[l] < first then begin
        buf := buf shr l;
        Dec(cnt, l);
        Exit(h.symbol[index + code - first]);
      end;
      Inc(index, h.count[l]);
      first := (first + h.count[l]) shl 1;
      code := code shl 1;
    end;
    Result := -1;
  end;
  { whether bits past the end were used }
  function Past: Boolean;
  begin
    Result := p - (cnt shr 3) > stop;
  end;

begin
  used := 0; plain := 0; blocks := 0;
  Result := False;
  if (start < 0) or (n <= 0) or (start > Length(a) - n) then Exit;
  p := start; stop := start + n;
  buf := 0; cnt := 0;
  short := False;
  try
    repeat
      Need;
      final := Bits(1);
      kind := Bits(2);
      if Past or (kind = 3) then Exit;
      Inc(blocks);
      if kind = 0 then begin
        Bits(cnt and 7);
        Need;
        k := Bits(16);
        if (k xor Bits(16)) <> $FFFF then Exit;
        { back to whole bytes }
        Dec(p, cnt shr 3);
        buf := 0; cnt := 0;
        if (p > stop) or (k > stop - p) then begin p := stop; Exit; end;
        Inc(p, k);
        Inc(plain, k);
        if plain > maxPlain then Exit;
        Continue;      { (to `until`) }
      end;
      if kind = 1 then begin
        if not short then begin
          for i := 0 to 287 do
            if i < 144 then lens[i] := 8 else if i < 256 then lens[i] := 9
            else if i < 280 then lens[i] := 7 else lens[i] := 8;
          Build(lit, lens, 0, 288);
          for i := 0 to 31 do lens[i] := 5;
          Build(dist, lens, 0, 32);
          short := True;
        end;
      end else begin
        short := False;
        hlit := Bits(5) + 257;
        hdist := Bits(5) + 1;
        k := Bits(4) + 4;
        FillChar(lens, SizeOf(lens), 0);
        for i := 0 to k - 1 do begin Need; lens[ORDER[i]] := Bits(3); end;
        if not Build(lit, lens, 0, 19) then Exit;
        i := 0;
        while i < hlit + hdist do begin
          Need;
          sym := Symbol(lit);
          if (sym < 0) or Past then Exit;
          if sym < 16 then begin lens[i] := sym; Inc(i); Continue; end;
          v := 0;
          case sym of
            16: begin if i = 0 then Exit; v := lens[i - 1]; rep := 3 + Bits(2); end;
            17: rep := 3 + Bits(3);
          else rep := 11 + Bits(7);
          end;
          if i + rep > hlit + hdist then Exit;
          for k := 1 to rep do begin lens[i] := v; Inc(i); end;
        end;
        if not Build(lit, lens, 0, hlit) or not Build(dist, lens, hlit, hdist) then Exit;
      end;
      repeat
        Need;
        sym := Symbol(lit);
        if sym < 256 then begin
          if sym < 0 then Exit;
          Inc(plain);
        end else begin
          if sym = 256 then Break;
          Dec(sym, 257);
          if sym > 28 then Exit;
          Inc(plain, LEN_BASE[sym] + Bits(LEN_EXTRA[sym]));
          Need;
          sym := Symbol(dist);
          if (sym < 0) or (sym > 29) then Exit;
          if sym > 3 then Bits(sym shr 1 - 1);
        end;
        if (plain > maxPlain) or Past then Exit;
      until False;
      if Past then Exit;
    until final = 1;
    Result := True;
  finally
    p := p - (cnt shr 3);
    if p > stop then p := stop;
    used := p - start;
  end;
end;

end.
