{ libzpaq's context-mixing model in FreePascal: what compresses the bytes
  PZA's streams hold, the same model zpaq-std's -m4 and -m5 use.

  A port of libzpaq 7.12 (zpaq 7.15; Matt Mahoney, public domain: see
  NOTICE), cut down to what one block with one segment needs, without JIT
  and without a PCOMP: the ZPAQL machine that runs the HCOMP program (the
  contexts), the components (CONST, CM, ICM, MATCH, AVG, MIX2, MIX, ISSE,
  SSE), the predictor that chains them, and the arithmetic coder. The
  output is a zpaq block byte for byte as libzpaq's Compressor writes it
  (startBlock with the compiled header, one segment with no name, no
  comment and no SHA-1, endBlock), so zpaq and zpaq-std read it too, and
  tests compare it with libzpaq's.

  Arithmetic: ZPAQL's registers and memory and the model's 32-bit words are
  modulo 2^32 by the ZPAQ specification, and libzpaq's int products may
  wrap (CM's train): overflow checks are off here, and every such
  operation is written in LongWord. C's >> on an int is an arithmetic
  shift: SarLongint. Every index into a table is masked by its size (a
  power of 2), as libzpaq's Array::operator() does. The model is checked
  against libzpaq itself: the same block, byte for byte (tests). }
unit pzazpaq;

{$I pza.inc}
{ ZPAQ's arithmetic is modulo 2^32 and FreePascal evaluates LongWord sums in
  64 bits, so a range check fires on every wrap: both checks are off in
  this unit, in every build. What they would guard is kept by hand: every
  index into a table is masked by its size or bounded by the model's
  header, checked when it is read (TModel.Create). }
{$Q-}{$R-}

interface

uses SysUtils;

type
  EZpaq = class(Exception);

{ data -> a zpaq block with the model in hdr (a compiled ZPAQL header: hsize
  hh hm ph pm n, the components, 0, the HCOMP program, 0, as libzpaq's
  ZPAQL::write gives it; no PCOMP). }
function ZpaqCompress(const hdr, data: TBytes): TBytes;

{ A block ZpaqCompress made -> the data. maxOut caps it. Raises EZpaq on a
  block it does not take (another layout, a PCOMP, damage) or past
  maxOut. own: also on a model that is not one of ZpaqModelHeader's: a
  block made by hand may ask for gigabytes, or never end. }
function ZpaqDecompress(const blk: TBytes; maxOut: SizeInt; own: Boolean = False): TBytes;

const
  ZLEVEL_FAST = 4;     { zpaq-std's -m4 }
  ZLEVEL_STRONG = 5;   { zpaq-std's -m5 }
  { -m5's model too, in blocks 4 times as large (pzacodec): zpaq's own
    -m5 blocks, of 64 MiB }
  ZLEVEL_BEST = 6;

{ The model PZA compresses data with at a level: zpaq-std's -m4 or -m5,
  blocks of 16 MiB (data up to that) or 64 MiB, its text variant when the
  data look like text (LooksLikeText). }
function ZpaqModelHeader(level: Integer; const data: TBytes): TBytes;

{ zpaq's test for text, on fragments of 64 KiB: letters, digits, '.' and
  ',' followed by spaces in the order-1 predictions, no control bytes nor
  invalid UTF-8 (zpaq 7.15's, its fragments content-defined; here fixed,
  so that the choice is the same everywhere). Text when more than half of
  the fragments are. }
function LooksLikeText(const data: TBytes): Boolean;

{ For the tests: a model's header by name (m4b4binary ... m5b6text) }
var
  { For the tests: True, the generic predictor even for a header
    pzazpaqspec.inc knows (test_zpaq checks both against libzpaq) }
  ZpaqGenericOnly: Boolean = False;

function ZpaqConfigByName(const name: string): TBytes;

implementation

{$I pzazpaqtab.inc}

{ pzazpaqc.c: the MIX's loops, vectorized by the C compiler }
{$L pzazpaqc.o}
function pza_mix_dot(w, p: PLongInt; n: LongInt): LongInt; cdecl; external name 'pza_mix_dot';
procedure pza_mix_train(w, p: PLongInt; n, err: LongInt); cdecl; external name 'pza_mix_train';
{$I pzazpaqcfg.inc}

const
  T_CONS = 1; T_CM = 2; T_ICM = 3; T_MATCH = 4; T_AVG = 5; T_MIX2 = 6; T_MIX = 7; T_ISSE = 8; T_SSE = 9;
  COMPSIZE: array[0..9] of Integer = (0, 2, 3, 2, 3, 4, 6, 6, 3, 5);

type
  TComponent = record
    { the component's type and arguments, from COMP (read once): src1 and
      src2 its inputs, nin a MIX's count of them, rate its learning rate
      (AVG: the weight), sel the bits of c8 in its context, bits a table's
      size }
    typ: Byte;
    src1, src2, nin, rate, sel, bits: LongInt;
    limit, cxt, a, b, c: LongWord;
    cm: array of LongWord; cmMask: LongWord;
    ht: array of Byte; htMask: LongWord;
    a16: array of Word;
  end;

  TModel = class;
  { a predictor written out for one header (pzazpaqspec.inc) }
  TSpecPredict = function(md: TModel): LongInt;
  TSpecUpdate = procedure(md: TModel; y: LongInt);
  TSpecRun = procedure(md: TModel; input: LongWord);

  { the ZPAQL machine (HCOMP only) and the predictor over it }
  TModel = class
    { the header: comp[0..cend) (hsize hh hm ph pm n, components, 0) and
      the HCOMP program hcode[0..hlen) (with its final 0) }
    comp: TBytes;
    hcode: TBytes;
    { machine }
    a, b, c, d: LongWord;
    f: Boolean;
    pc: SizeInt;
    r: array[0..255] of LongWord;
    hm: array of LongWord; hMask: LongWord;
    mm: array of Byte; mMask: LongWord;
    { predictor }
    c8, hmap4: LongInt;
    p: array[0..255] of LongInt;
    h: array[0..255] of LongWord;
    cmp: array[0..255] of TComponent;
    n: Integer;
    squasht: array[0..4095] of Word;
    stretcht: array[0..32767] of SmallInt;
    { for a header pzazpaqspec.inc knows (all of PZA's), its written-out
      Predict, Update and Run, else nil }
    specPredict: TSpecPredict;
    specUpdate: TSpecUpdate;
    specRun: TSpecRun;
    constructor Create(const hdr: TBytes);
    procedure Run(input: LongWord);
    function Predict: LongInt;
    procedure Update(y: LongInt);
  private
    procedure InitTables;
    procedure InitComponents;
    function Squash(x: LongInt): LongInt; inline;
    function Stretch(x: LongInt): LongInt; inline;
    function Find(var cr: TComponent; sizebits: Integer; cx: LongWord): LongWord;
    procedure Train(var cr: TComponent; y: LongInt); inline;
    procedure EndBit(y: LongInt); inline;
  end;

{ the same 32 bits read as the other type (libzpaq's int and U32 share
  words): no range check on the reinterpretation itself }
{$push}{$R-}
function AsU32(x: LongInt): LongWord; inline;
begin
  Result := LongWord(x);
end;

function AsI32(x: LongWord): LongInt; inline;
begin
  Result := LongInt(x);
end;
{$pop}

procedure ZFail(const why: string);
begin
  raise EZpaq.Create(why);
end;

function Clamp2k(x: LongInt): LongInt; inline;
begin
  if x < -2048 then Result := -2048 else if x > 2047 then Result := 2047 else Result := x;
end;

function Clamp512k(x: LongInt): LongInt; inline;
begin
  if x < -(1 shl 19) then Result := -(1 shl 19)
  else if x >= (1 shl 19) then Result := (1 shl 19) - 1
  else Result := x;
end;

function StNext(state, y: LongInt): Byte; inline;
begin
  Result := Z_SNS[state * 4 + y];
end;

function CmInit(state: LongInt): LongWord;
begin
  Result := LongWord(((LongInt(Z_SNS[state * 4 + 3]) * 2 + 1) shl 22) div
                     (LongInt(Z_SNS[state * 4 + 2]) + Z_SNS[state * 4 + 3] + 1));
end;

{$I pzazpaqspec.inc}

{ ---- the header ---- }

constructor TModel.Create(const hdr: TBytes);
var hsize, cend, i, t: SizeInt;
begin
  inherited Create;
  if Length(hdr) < 8 then ZFail('a ZPAQL header too short');
  hsize := hdr[0] or (SizeInt(hdr[1]) shl 8);
  if hsize + 2 <> Length(hdr) then ZFail('a ZPAQL header of the wrong size');
  cend := 7;
  n := hdr[6];
  for i := 1 to n do begin
    if cend >= Length(hdr) then ZFail('COMP overflows the header');
    t := hdr[cend];
    if (t < 1) or (t > 9) then ZFail('an unknown component type');
    if cend + COMPSIZE[t] > hsize then ZFail('COMP overflows the header');
    Inc(cend, COMPSIZE[t]);
  end;
  if (cend >= Length(hdr)) or (hdr[cend] <> 0) then ZFail('missing COMP END');
  Inc(cend);
  if hdr[High(hdr)] <> 0 then ZFail('missing HCOMP END');
  if cend >= Length(hdr) then ZFail('missing HCOMP');
  comp := Copy(hdr, 0, cend);
  hcode := Copy(hdr, cend, Length(hdr) - cend);
  { the HCOMP machine: H of 2^hh words, M of 2^hm bytes }
  if (comp[2] > 32) or (comp[3] > 32) then ZFail('H or M too big');
  if (comp[2] > 30) or (comp[3] > 32) then ZFail('H too big for this build');
  SetLength(hm, SizeInt(1) shl comp[2]); hMask := LongWord(Length(hm) - 1);
  SetLength(mm, SizeInt(1) shl comp[3]); mMask := LongWord(Length(mm) - 1);
  a := 0; b := 0; c := 0; d := 0; f := False; pc := 0;
  FillChar(r, SizeOf(r), 0);
  if n = 0 then ZFail('an unmodeled block (no components)');
  InitTables;
  InitComponents;
  c8 := 1; hmap4 := 1;
  if ZpaqGenericOnly then begin specPredict := nil; specUpdate := nil; specRun := nil; end
  else SpecFor(hdr, specPredict, specUpdate, specRun);
end;

procedure TModel.InitTables;
var i, j, k: LongInt;
begin
  FillChar(squasht[0], 1376 * 2, 0);
  for i := 0 to 1343 do squasht[1376 + i] := Z_SSQUASHT[i];
  for i := 2720 to 4095 do squasht[i] := 32767;
  k := 16384;
  for i := 0 to 711 do
    for j := Z_STDT[i] downto 1 do begin
      stretcht[k] := i;
      Inc(k);
    end;
  if k <> 32768 then ZFail('stretch table');
  for i := 0 to 16383 do stretcht[i] := -stretcht[32767 - i];
end;

function TModel.Squash(x: LongInt): LongInt;
begin
  Result := squasht[x + 2048];
end;

function TModel.Stretch(x: LongInt): LongInt;
begin
  Result := stretcht[x];
end;

procedure SizeCm(var cr: TComponent; count: SizeInt);
begin
  SetLength(cr.cm, count);
  cr.cmMask := LongWord(count - 1);
end;

procedure SizeHt(var cr: TComponent; count: SizeInt);
begin
  SetLength(cr.ht, count);
  cr.htMask := LongWord(count - 1);
end;

procedure TModel.InitComponents;
var i, cp, m: Integer; j, q: SizeInt; sse32: array[0..31] of LongWord;
begin
  FillChar(p, SizeOf(p), 0);
  FillChar(h, SizeOf(h), 0);
  cp := 7;
  for i := 0 to n - 1 do begin
    cmp[i] := Default(TComponent);
    with cmp[i] do begin
      typ := comp[cp];
      if COMPSIZE[typ] > 1 then bits := comp[cp + 1];
      case typ of
        T_AVG: begin src1 := comp[cp + 1]; src2 := comp[cp + 2]; rate := comp[cp + 3]; end;
        T_MIX2: begin src1 := comp[cp + 2]; src2 := comp[cp + 3]; rate := comp[cp + 4]; sel := comp[cp + 5]; end;
        T_MIX: begin src1 := comp[cp + 2]; nin := comp[cp + 3]; rate := comp[cp + 4]; sel := comp[cp + 5]; end;
        T_ISSE, T_SSE: src1 := comp[cp + 2];
      end;
    end;
    with cmp[i] do
      case comp[cp] of
        T_CONS: p[i] := (LongInt(comp[cp + 1]) - 128) * 4;
        T_CM: begin
          if comp[cp + 1] > 30 then ZFail('a CM too big for this build');
          SizeCm(cmp[i], SizeInt(1) shl comp[cp + 1]);
          limit := LongWord(comp[cp + 2]) * 4;
          FillDWord(cm[0], Length(cm), $80000000);
        end;
        T_ICM: begin
          if comp[cp + 1] > 26 then ZFail('max size for ICM is 26');
          limit := 1023;
          SizeCm(cmp[i], 256);
          SizeHt(cmp[i], SizeInt(64) shl comp[cp + 1]);
          for j := 0 to 255 do cm[j] := CmInit(j);
        end;
        T_MATCH: begin
          if (comp[cp + 1] > 30) or (comp[cp + 2] > 30) then ZFail('a MATCH too big for this build');
          SizeCm(cmp[i], SizeInt(1) shl comp[cp + 1]);
          SizeHt(cmp[i], SizeInt(1) shl comp[cp + 2]);
          ht[0] := 1;
        end;
        T_AVG: begin
          if comp[cp + 1] >= i then ZFail('AVG j >= i');
          if comp[cp + 2] >= i then ZFail('AVG k >= i');
        end;
        T_MIX2: begin
          if comp[cp + 1] > 30 then ZFail('a MIX2 too big for this build');
          if comp[cp + 3] >= i then ZFail('MIX2 k >= i');
          if comp[cp + 2] >= i then ZFail('MIX2 j >= i');
          c := LongWord(1) shl comp[cp + 1];
          SetLength(a16, SizeInt(1) shl comp[cp + 1]);
          FillWord(a16[0], Length(a16), 32768);
        end;
        T_MIX: begin
          if comp[cp + 1] > 24 then ZFail('a MIX too big for this build');
          if comp[cp + 2] >= i then ZFail('MIX j >= i');
          m := comp[cp + 3];
          if (m < 1) or (m > i - comp[cp + 2]) then ZFail('MIX m not in 1..i-j');
          c := LongWord(1) shl comp[cp + 1];
          SizeCm(cmp[i], SizeInt(m) shl comp[cp + 1]);
          { not a power of 2 when m is not: indexed directly, never masked }
          FillDWord(cm[0], Length(cm), LongWord(65536 div m));
        end;
        T_ISSE: begin
          if comp[cp + 1] > 26 then ZFail('an ISSE too big for this build');
          if comp[cp + 2] >= i then ZFail('ISSE j >= i');
          SizeHt(cmp[i], SizeInt(64) shl comp[cp + 1]);
          SizeCm(cmp[i], 512);
          for j := 0 to 255 do begin
            cm[j * 2] := 1 shl 15;
            cm[j * 2 + 1] := AsU32(Clamp512k(Stretch(CmInit(j) shr 8) * 1024));
          end;
        end;
        T_SSE: begin
          if comp[cp + 1] > 25 then ZFail('an SSE too big for this build');
          if comp[cp + 2] >= i then ZFail('SSE j >= i');
          if comp[cp + 3] > LongInt(comp[cp + 4]) * 4 then ZFail('SSE start > limit*4');
          SizeCm(cmp[i], SizeInt(32) shl comp[cp + 1]);
          limit := LongWord(comp[cp + 4]) * 4;
          for q := 0 to 31 do sse32[q] := (LongWord(Squash(q * 64 - 992)) shl 17) or comp[cp + 3];
          for q := 0 to Length(cm) div 32 - 1 do Move(sse32[0], cm[q * 32], SizeOf(sse32));
        end;
      else
        ZFail('unknown component type');
      end;
    Inc(cp, COMPSIZE[comp[cp]]);
  end;
end;

{ ---- the ZPAQL machine ---- }

procedure TModel.Run(input: LongWord);
var op: Byte; t: LongWord;
  function Imm: LongWord; inline;
  begin
    Result := hcode[pc]; Inc(pc);
  end;
  procedure Divide(x: LongWord); inline;
  begin
    if x <> 0 then a := a div x else a := 0;
  end;
  procedure Modulo(x: LongWord); inline;
  begin
    if x <> 0 then a := a mod x else a := 0;
  end;
  procedure Jump; inline;
  begin
    pc := pc + ((LongInt(hcode[pc]) + 128) and 255) - 127;
  end;
begin
  if specRun <> nil then begin specRun(Self, input); Exit; end;
  pc := 0;
  a := input;
  repeat
    if (pc < 0) or (pc >= Length(hcode)) then ZFail('ZPAQL execution error');
    op := hcode[pc]; Inc(pc);
    case op of
      1: Inc(a); 2: Dec(a); 3: a := not a; 4: a := 0;
      7: a := r[Imm];
      8: begin t := a; a := b; b := t; end;
      9: Inc(b); 10: Dec(b); 11: b := not b; 12: b := 0;
      15: b := r[Imm];
      16: begin t := a; a := c; c := t; end;
      17: Inc(c); 18: Dec(c); 19: c := not c; 20: c := 0;
      23: c := r[Imm];
      24: begin t := a; a := d; d := t; end;
      25: Inc(d); 26: Dec(d); 27: d := not d; 28: d := 0;
      31: d := r[Imm];
      32: begin t := mm[b and mMask]; mm[b and mMask] := Byte(a); a := (a and not LongWord(255)) or t; end;
      33: Inc(mm[b and mMask]); 34: Dec(mm[b and mMask]);
      35: mm[b and mMask] := not mm[b and mMask]; 36: mm[b and mMask] := 0;
      39: if f then Jump else Inc(pc);
      40: begin t := mm[c and mMask]; mm[c and mMask] := Byte(a); a := (a and not LongWord(255)) or t; end;
      41: Inc(mm[c and mMask]); 42: Dec(mm[c and mMask]);
      43: mm[c and mMask] := not mm[c and mMask]; 44: mm[c and mMask] := 0;
      47: if not f then Jump else Inc(pc);
      48: begin t := hm[d and hMask]; hm[d and hMask] := a; a := t; end;
      49: Inc(hm[d and hMask]); 50: Dec(hm[d and hMask]);
      51: hm[d and hMask] := not hm[d and hMask]; 52: hm[d and hMask] := 0;
      55: r[Imm] := a;
      56: Exit;
      57: ;  { OUT: no output from HCOMP }
      59: a := (a + mm[b and mMask] + 512) * 773;
      60: hm[d and hMask] := (hm[d and hMask] + a + 512) * 773;
      63: Jump;
      64: ; 65: a := b; 66: a := c; 67: a := d;
      68: a := mm[b and mMask]; 69: a := mm[c and mMask]; 70: a := hm[d and hMask]; 71: a := Imm;
      72: b := a; 73: ; 74: b := c; 75: b := d;
      76: b := mm[b and mMask]; 77: b := mm[c and mMask]; 78: b := hm[d and hMask]; 79: b := Imm;
      80: c := a; 81: c := b; 82: ; 83: c := d;
      84: c := mm[b and mMask]; 85: c := mm[c and mMask]; 86: c := hm[d and hMask]; 87: c := Imm;
      88: d := a; 89: d := b; 90: d := c; 91: ;
      92: d := mm[b and mMask]; 93: d := mm[c and mMask]; 94: d := hm[d and hMask]; 95: d := Imm;
      96: mm[b and mMask] := Byte(a); 97: mm[b and mMask] := Byte(b); 98: mm[b and mMask] := Byte(c);
      99: mm[b and mMask] := Byte(d); 100: ; 101: mm[b and mMask] := mm[c and mMask];
      102: mm[b and mMask] := Byte(hm[d and hMask]); 103: mm[b and mMask] := Byte(Imm);
      104: mm[c and mMask] := Byte(a); 105: mm[c and mMask] := Byte(b); 106: mm[c and mMask] := Byte(c);
      107: mm[c and mMask] := Byte(d); 108: mm[c and mMask] := mm[b and mMask]; 109: ;
      110: mm[c and mMask] := Byte(hm[d and hMask]); 111: mm[c and mMask] := Byte(Imm);
      112: hm[d and hMask] := a; 113: hm[d and hMask] := b; 114: hm[d and hMask] := c;
      115: hm[d and hMask] := d; 116: hm[d and hMask] := mm[b and mMask];
      117: hm[d and hMask] := mm[c and mMask]; 118: ; 119: hm[d and hMask] := Imm;
      128: a := a + a; 129: a := a + b; 130: a := a + c; 131: a := a + d;
      132: a := a + mm[b and mMask]; 133: a := a + mm[c and mMask]; 134: a := a + hm[d and hMask]; 135: a := a + Imm;
      136: a := 0; 137: a := a - b; 138: a := a - c; 139: a := a - d;
      140: a := a - mm[b and mMask]; 141: a := a - mm[c and mMask]; 142: a := a - hm[d and hMask]; 143: a := a - Imm;
      144: a := a * a; 145: a := a * b; 146: a := a * c; 147: a := a * d;
      148: a := a * mm[b and mMask]; 149: a := a * mm[c and mMask]; 150: a := a * hm[d and hMask]; 151: a := a * Imm;
      152: Divide(a); 153: Divide(b); 154: Divide(c); 155: Divide(d);
      156: Divide(mm[b and mMask]); 157: Divide(mm[c and mMask]); 158: Divide(hm[d and hMask]); 159: Divide(Imm);
      160: Modulo(a); 161: Modulo(b); 162: Modulo(c); 163: Modulo(d);
      164: Modulo(mm[b and mMask]); 165: Modulo(mm[c and mMask]); 166: Modulo(hm[d and hMask]); 167: Modulo(Imm);
      168: ; 169: a := a and b; 170: a := a and c; 171: a := a and d;
      172: a := a and mm[b and mMask]; 173: a := a and mm[c and mMask]; 174: a := a and hm[d and hMask];
      175: a := a and Imm;
      176: a := 0; 177: a := a and not b; 178: a := a and not c; 179: a := a and not d;
      180: a := a and not LongWord(mm[b and mMask]); 181: a := a and not LongWord(mm[c and mMask]);
      182: a := a and not hm[d and hMask]; 183: a := a and not Imm;
      184: ; 185: a := a or b; 186: a := a or c; 187: a := a or d;
      188: a := a or mm[b and mMask]; 189: a := a or mm[c and mMask]; 190: a := a or hm[d and hMask];
      191: a := a or Imm;
      192: a := 0; 193: a := a xor b; 194: a := a xor c; 195: a := a xor d;
      196: a := a xor mm[b and mMask]; 197: a := a xor mm[c and mMask]; 198: a := a xor hm[d and hMask];
      199: a := a xor Imm;
      200: a := a shl (a and 31); 201: a := a shl (b and 31); 202: a := a shl (c and 31); 203: a := a shl (d and 31);
      204: a := a shl (mm[b and mMask] and 31); 205: a := a shl (mm[c and mMask] and 31);
      206: a := a shl (hm[d and hMask] and 31); 207: a := a shl (Imm and 31);
      208: a := a shr (a and 31); 209: a := a shr (b and 31); 210: a := a shr (c and 31); 211: a := a shr (d and 31);
      212: a := a shr (mm[b and mMask] and 31); 213: a := a shr (mm[c and mMask] and 31);
      214: a := a shr (hm[d and hMask] and 31); 215: a := a shr (Imm and 31);
      216: f := True; 217: f := a = b; 218: f := a = c; 219: f := a = d;
      220: f := a = mm[b and mMask]; 221: f := a = mm[c and mMask]; 222: f := a = hm[d and hMask]; 223: f := a = Imm;
      224: f := False; 225: f := a < b; 226: f := a < c; 227: f := a < d;
      228: f := a < mm[b and mMask]; 229: f := a < mm[c and mMask]; 230: f := a < hm[d and hMask]; 231: f := a < Imm;
      232: f := False; 233: f := a > b; 234: f := a > c; 235: f := a > d;
      236: f := a > mm[b and mMask]; 237: f := a > mm[c and mMask]; 238: f := a > hm[d and hMask]; 239: f := a > Imm;
      255: begin
        if pc + 1 >= Length(hcode) then ZFail('ZPAQL execution error');
        pc := hcode[pc] + 256 * SizeInt(hcode[pc + 1]);
        if pc >= Length(hcode) then ZFail('ZPAQL execution error');
      end;
    else
      ZFail('ZPAQL execution error');
    end;
  until False;
end;

{ ---- the predictor ---- }

procedure TModel.Train(var cr: TComponent; y: LongInt);
var pn, count: LongWord; err: LongInt;
begin
  pn := cr.cm[cr.cxt and cr.cmMask];
  count := pn and $3FF;
  err := y * 32767 - LongInt(pn shr 17);
  { libzpaq: pn += (error*dt[count] & -1024) + (count < limit), the product
    in a 32-bit int (it may wrap) }
  pn := pn + ((AsU32(err) * LongWord(Z_SDT[count])) and $FFFFFC00) + LongWord(Ord(count < cr.limit));
  cr.cm[cr.cxt and cr.cmMask] := pn;
end;

function TModel.Find(var cr: TComponent; sizebits: Integer; cx: LongWord): LongWord;
var chk: Byte; h0, h1, h2: LongWord;
begin
  chk := Byte((cx shr sizebits) and 255);
  h0 := (cx * 16) and (LongWord(Length(cr.ht)) - 16);
  if cr.ht[h0] = chk then Exit(h0);
  h1 := h0 xor 16;
  if cr.ht[h1] = chk then Exit(h1);
  h2 := h0 xor 32;
  if cr.ht[h2] = chk then Exit(h2);
  if (cr.ht[h0 + 1] <= cr.ht[h1 + 1]) and (cr.ht[h0 + 1] <= cr.ht[h2 + 1]) then Result := h0
  else if cr.ht[h1 + 1] < cr.ht[h2 + 1] then Result := h1
  else Result := h2;
  { the slot's 16 bytes to 0 (Result is a multiple of 16, inside ht) }
  PQWord(@cr.ht[Result])[0] := 0;
  PQWord(@cr.ht[Result])[1] := 0;
  cr.ht[Result] := chk;
end;

function TModel.Predict: LongInt;
var i, j, w, pq, wt: LongInt; s: LongInt; pw: PLongInt; pp: PLongInt;
begin
  if specPredict <> nil then Exit(specPredict(Self));
  for i := 0 to n - 1 do
    with cmp[i] do
      case typ of
        T_CONS: ;
        T_CM: begin
          cxt := h[i] xor LongWord(hmap4);
          p[i] := Stretch(cm[cxt and cmMask] shr 17);
        end;
        T_ICM: begin
          if (c8 = 1) or ((c8 and $F0) = 16) then c := Find(cmp[i], bits + 2, h[i] + AsU32(16 * c8));
          cxt := ht[c + LongWord(hmap4 and 15)];
          p[i] := Stretch(cm[cxt and cmMask] shr 8);
        end;
        T_MATCH: begin
          if a = 0 then p[i] := 0
          else begin
            c := (ht[(limit - b) and htMask] shr (7 - cxt)) and 1;
            p[i] := Stretch((Z_SDT2K[a] * (LongInt(c) * -2 + 1)) and 32767);
          end;
        end;
        T_AVG: p[i] := SarLongint(p[src1] * rate + p[src2] * (256 - rate), 8);
        T_MIX2: begin
          cxt := (h[i] + LongWord(c8 and sel)) and (c - 1);
          w := a16[cxt];
          p[i] := SarLongint(w * p[src1] + (65536 - w) * p[src2], 16);
        end;
        T_MIX: begin
          cxt := h[i] + LongWord(c8 and sel);
          cxt := (cxt and (c - 1)) * LongWord(nin);
          { the weights cm[cxt ..] and the inputs p[src1 ..], nin of each
            (InitComponents sized cm so: no index passes it) }
          pw := PLongInt(@cm[cxt]);
          pp := @p[src1];
          s := pza_mix_dot(pw, pp, nin);
          p[i] := Clamp2k(SarLongint(s, 8));
        end;
        T_ISSE: begin
          if (c8 = 1) or ((c8 and $F0) = 16) then c := Find(cmp[i], bits + 2, h[i] + AsU32(16 * c8));
          cxt := ht[c + LongWord(hmap4 and 15)];
          p[i] := Clamp2k(SarLongint(AsI32(cm[cxt * 2]) * p[src1] + AsI32(cm[cxt * 2 + 1]) * 64, 16));
        end;
        T_SSE: begin
          cxt := (h[i] + LongWord(c8)) * 32;
          pq := p[src1] + 992;
          if pq < 0 then pq := 0;
          if pq > 1983 then pq := 1983;
          wt := pq and 63;
          pq := pq shr 6;
          cxt := cxt + LongWord(pq);
          p[i] := Stretch(LongInt(((cm[cxt and cmMask] shr 10) * LongWord(64 - wt) +
                                   (cm[(cxt + 1) and cmMask] shr 10) * LongWord(wt)) shr 13));
          cxt := cxt + LongWord(wt shr 5);
        end;
      end;
  Result := Squash(p[n - 1]);
end;

{ after each bit: the next bit's context, and after a byte the HCOMP's }
procedure TModel.EndBit(y: LongInt);
var i: Integer;
begin
  c8 := c8 + c8 + y;
  if c8 >= 256 then begin
    Run(LongWord(c8 - 256));
    hmap4 := 1;
    c8 := 1;
    for i := 0 to n - 1 do h[i] := hm[LongWord(i) and hMask];
  end else if (c8 >= 16) and (c8 < 32) then
    hmap4 := ((hmap4 and $F) shl 5) or (y shl 4) or 1
  else
    hmap4 := (hmap4 and $1F0) or (((hmap4 and $F) * 2 + y) and $F);
end;

procedure TModel.Update(y: LongInt);
var i, j, err, w: LongInt; pn: LongWord; k: LongWord; pw, pp: PLongInt;
begin
  if specUpdate <> nil then begin specUpdate(Self, y); Exit; end;
  for i := 0 to n - 1 do
    with cmp[i] do
      case typ of
        T_CONS: ;
        T_CM: Train(cmp[i], y);
        T_ICM: begin
          k := c + LongWord(hmap4 and 15);
          ht[k] := StNext(ht[k], y);
          pn := cm[cxt and cmMask];
          pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
          cm[cxt and cmMask] := pn;
        end;
        T_MATCH: begin
          if LongInt(c) <> y then a := 0;
          ht[limit and htMask] := Byte(ht[limit and htMask] + ht[limit and htMask] + y);
          Inc(cxt);
          if cxt = 8 then begin
            cxt := 0;
            Inc(limit);
            limit := limit and htMask;
            if a = 0 then begin
              b := limit - cm[h[i] and cmMask];
              if (b and htMask) <> 0 then
                while (a < 255) and (ht[(limit - a - 1) and htMask] = ht[(limit - a - b - 1) and htMask]) do
                  Inc(a);
            end else if a < 255 then Inc(a);
            cm[h[i] and cmMask] := limit;
          end;
        end;
        T_AVG: ;
        T_MIX2: begin
          err := SarLongint((y * 32767 - Squash(p[i])) * rate, 5);
          w := a16[cxt];
          w := w + SarLongint(err * (p[src1] - p[src2]) + (1 shl 12), 13);
          if w < 0 then w := 0;
          if w > 65535 then w := 65535;
          a16[cxt] := w;
        end;
        T_MIX: begin
          err := SarLongint((y * 32767 - Squash(p[i])) * rate, 4);
          pw := PLongInt(@cm[cxt]);
          pp := @p[src1];
          pza_mix_train(pw, pp, nin, err);
        end;
        T_ISSE: begin
          err := y * 32767 - Squash(p[i]);
          cm[cxt * 2] := AsU32(Clamp512k(AsI32(cm[cxt * 2]) + SarLongint(err * p[src1] + (1 shl 12), 13)));
          cm[cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cm[cxt * 2 + 1]) + SarLongint(err + 16, 5)));
          ht[c + LongWord(hmap4 and 15)] := StNext(cxt, y);
        end;
        T_SSE: Train(cmp[i], y);
      end;
  EndBit(y);
end;

{ ---- the model's choice ---- }

function LooksLikeText(const data: TBytes): Boolean;
const FRAG = 64 * 1024;
var o1: array[0..255] of Byte; start, e, i, frags, texts, t1: SizeInt; c1: Byte;
begin
  frags := 0; texts := 0; start := 0;
  while start < Length(data) do begin
    e := start + FRAG;
    if e > Length(data) then e := Length(data);
    FillChar(o1, SizeOf(o1), 0);
    c1 := 0;
    for i := start to e - 1 do begin
      o1[c1] := data[i];
      c1 := data[i];
    end;
    t1 := 0;
    for i := 0 to 255 do begin
      if (o1[i] = 32) and (Chr(i) in ['0'..'9', 'A'..'Z', 'a'..'z', '.', ',']) then Inc(t1);
      if (o1[i] <> 0) and ((i < 9) or (i = 11) or (i = 12) or ((i >= 14) and (i <= 31)) or (i >= 240)) then Dec(t1);
      if (i >= 192) and (i < 240) and (o1[i] <> 0) and ((o1[i] < 128) or (o1[i] >= 192)) then Dec(t1);
    end;
    Inc(frags);
    if t1 >= 3 then Inc(texts);
    start := e;
  end;
  Result := texts * 2 > frags;
end;

function CopyArr(const a: array of Byte): TBytes;
begin
  Result := nil;
  SetLength(Result, Length(a));
  Move(a[0], Result[0], Length(a));
end;

function ZpaqConfigByName(const name: string): TBytes;
begin
  case name of
    'm4b4binary': Result := CopyArr(ZHDR_M4B4BINARY);
    'm4b4text': Result := CopyArr(ZHDR_M4B4TEXT);
    'm4b6binary': Result := CopyArr(ZHDR_M4B6BINARY);
    'm4b6text': Result := CopyArr(ZHDR_M4B6TEXT);
    'm5b4binary': Result := CopyArr(ZHDR_M5B4BINARY);
    'm5b4text': Result := CopyArr(ZHDR_M5B4TEXT);
    'm5b6binary': Result := CopyArr(ZHDR_M5B6BINARY);
    'm5b6text': Result := CopyArr(ZHDR_M5B6TEXT);
  else
    Result := nil;
  end;
end;

function ZpaqModelHeader(level: Integer; const data: TBytes): TBytes;
var big, txt: Boolean;
begin
  big := Length(data) > 16 * 1024 * 1024;
  txt := LooksLikeText(data);
  if level = ZLEVEL_FAST then begin
    if big then begin
      if txt then Result := CopyArr(ZHDR_M4B6TEXT) else Result := CopyArr(ZHDR_M4B6BINARY);
    end else
      if txt then Result := CopyArr(ZHDR_M4B4TEXT) else Result := CopyArr(ZHDR_M4B4BINARY);
  end else begin
    if big then begin
      if txt then Result := CopyArr(ZHDR_M5B6TEXT) else Result := CopyArr(ZHDR_M5B6BINARY);
    end else
      if txt then Result := CopyArr(ZHDR_M5B4TEXT) else Result := CopyArr(ZHDR_M5B4BINARY);
  end;
end;

{ ---- the block ---- }

type
  TOut = record
    b: TBytes;
    n: SizeInt;
    procedure Put(v: Byte); inline;
  end;

procedure TOut.Put(v: Byte);
begin
  if n = Length(b) then SetLength(b, 2 * n + 4096);
  b[n] := v;
  Inc(n);
end;

function ZpaqCompress(const hdr, data: TBytes): TBytes;
var o: TOut; md: TModel; lo, hi, mid: LongWord; i, k: SizeInt; ch, bit, pr: LongInt;
  procedure Encode(y, p16: LongInt);
  begin
    mid := lo + LongWord((QWord(hi - lo) * QWord(LongWord(p16))) shr 16);
    if y <> 0 then hi := mid else lo := mid + 1;
    while (hi xor lo) < $1000000 do begin
      o.Put(Byte(hi shr 24));
      hi := (hi shl 8) or 255;
      lo := lo shl 8;
      if lo = 0 then lo := 1;
    end;
  end;
  procedure CompressByte(cc: LongInt);
  var bi: LongInt;
  begin
    if cc = -1 then Encode(1, 0)
    else begin
      Encode(0, 0);
      for bi := 7 downto 0 do begin
        pr := md.Predict * 2 + 1;
        bit := (cc shr bi) and 1;
        Encode(bit, pr);
        md.Update(bit);
      end;
    end;
  end;
begin
  o := Default(TOut);
  SetLength(o.b, Length(data) div 2 + Length(hdr) + 4096);
  md := TModel.Create(hdr);
  try
    o.Put(Ord('z')); o.Put(Ord('P')); o.Put(Ord('Q'));
    o.Put(1); o.Put(1);
    for k := 0 to High(hdr) do o.Put(hdr[k]);
    { the segment: no name, no comment, the reserved byte }
    o.Put(1); o.Put(0); o.Put(0); o.Put(0);
    lo := 1; hi := $FFFFFFFF;
    { no PCOMP }
    CompressByte(0);
    for i := 0 to High(data) do begin
      ch := data[i];
      CompressByte(ch);
    end;
    CompressByte(-1);
    o.Put(0); o.Put(0); o.Put(0); o.Put(0);
    o.Put(254);
    o.Put(255);
  finally
    md.Free;
  end;
  SetLength(o.b, o.n);
  Result := o.b;
end;

function ZpaqDecompress(const blk: TBytes; maxOut: SizeInt; own: Boolean): TBytes;
var sp: TSpecPredict; su: TSpecUpdate; sr: TSpecRun;
  pos, hsize, outN: SizeInt; hdr: TBytes; md: TModel; lo, hi, mid, curr: LongWord; cc: LongInt;
  function Get: LongWord;
  begin
    if pos >= Length(blk) then ZFail('damaged: a zpaq block cut short');
    Result := blk[pos];
    Inc(pos);
  end;
  function Decode(p16: LongInt): LongInt;
  begin
    if (curr < lo) or (curr > hi) then ZFail('damaged: a zpaq block');
    mid := lo + LongWord((QWord(hi - lo) * QWord(LongWord(p16))) shr 16);
    if curr <= mid then begin Result := 1; hi := mid; end
    else begin Result := 0; lo := mid + 1; end;
    while (hi xor lo) < $1000000 do begin
      hi := (hi shl 8) or 255;
      lo := lo shl 8;
      if lo = 0 then lo := 1;
      curr := (curr shl 8) or Get;
    end;
  end;
  function DecompressByte: LongInt;
  var c: LongInt;
  begin
    if Decode(0) <> 0 then begin
      if curr <> 0 then ZFail('damaged: a zpaq block (end of stream)');
      Exit(-1);
    end;
    c := 1;
    while c < 256 do begin
      c := c + c + Decode(md.Predict * 2 + 1);
      md.Update(c and 1);
    end;
    Result := c - 256;
  end;
  procedure Put(v: Byte);
  begin
    if outN >= maxOut then ZFail('damaged: a zpaq block longer than its declared size');
    if outN = Length(Result) then SetLength(Result, 2 * outN + 4096);
    Result[outN] := v;
    Inc(outN);
  end;
begin
  Result := nil; outN := 0; pos := 0;
  if (Length(blk) < 13) or (blk[0] <> Ord('z')) or (blk[1] <> Ord('P')) or (blk[2] <> Ord('Q')) or
     (blk[3] <> 1) or (blk[4] <> 1) then ZFail('not a zpaq block this version reads');
  hsize := blk[5] or (SizeInt(blk[6]) shl 8);
  if 5 + 2 + hsize > Length(blk) then ZFail('damaged: a zpaq block cut short');
  hdr := Copy(blk, 5, hsize + 2);
  pos := 5 + 2 + hsize;
  if own then begin
    SpecFor(hdr, sp, su, sr);
    if sr = nil then ZFail('a zpaq model PZA does not write');
  end;
  md := TModel.Create(hdr);
  try
    if (Get <> 1) or (Get <> 0) or (Get <> 0) or (Get <> 0) then ZFail('a zpaq segment this version does not read');
    lo := 1; hi := $FFFFFFFF; curr := 0;
    curr := (Get shl 24); curr := curr or (Get shl 16); curr := curr or (Get shl 8); curr := curr or Get;
    if DecompressByte <> 0 then ZFail('a zpaq block with a PCOMP');
    repeat
      cc := DecompressByte;
      if cc >= 0 then Put(Byte(cc));
    until cc < 0;
    if (Get <> 254) or (Get <> 255) or (pos <> Length(blk)) then ZFail('damaged: the end of a zpaq block');
  finally
    md.Free;
  end;
  SetLength(Result, outN);
end;

end.
