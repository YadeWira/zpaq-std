{ Written by tools/gen_zpaqspec.py from pzazpaqcfg.inc: do not edit.
  TModel.Predict and Update written out for each of PZA's models, every
  component's arguments a constant (the generic code's arithmetic, line
  for line), and TModel.Run: the HCOMP program as Pascal, an instruction
  a statement. }
{$goto on}

procedure SpecRun_M4B4BINARY(md: TModel; input: LongWord);
var ra, rb, rc, rd, t: LongWord; rf: Boolean;
begin
  with md do begin
    ra := input; rb := b; rc := c; rd := d; rf := f;
    Dec(rc); { 0: op 18 }
    mm[rc and 65535] := Byte(ra); { 1: op 104 }
    ra := ra + LongWord(255); { 2: op 135 }
    rd := ra; { 4: op 88 }
    hm[rd and 511] := rc; { 5: op 114 }
    rd := LongWord(0); { 6: op 95 }
    hm[rd and 511] := 0; { 8: op 52 }
    rd := LongWord(0); { 9: op 95 }
    rb := rc; { 11: op 74 }
    ra := hm[rd and 511]; { 12: op 70 }
    Inc(rd); { 13: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 14: op 59 }
    Inc(rb); { 15: op 9 }
    hm[rd and 511] := ra; { 16: op 112 }
    Inc(rd); { 17: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 18: op 59 }
    Inc(rb); { 19: op 9 }
    hm[rd and 511] := ra; { 20: op 112 }
    Inc(rd); { 21: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 22: op 59 }
    Inc(rb); { 23: op 9 }
    hm[rd and 511] := ra; { 24: op 112 }
    Inc(rd); { 25: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 26: op 59 }
    Inc(rb); { 27: op 9 }
    hm[rd and 511] := ra; { 28: op 112 }
    Inc(rd); { 29: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 30: op 59 }
    Inc(rb); { 31: op 9 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 32: op 59 }
    hm[rd and 511] := ra; { 33: op 112 }
    rd := LongWord(6); { 34: op 95 }
    ra := hm[rd and 511]; { 36: op 70 }
    ra := ra * LongWord(24); { 37: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 39: op 133 }
    Inc(ra); { 40: op 1 }
    hm[rd and 511] := ra; { 41: op 112 }
    begin a := ra; b := rb; c := rc; d := rd; f := rf; Exit; end; { 42: op 56 }
    ZFail('ZPAQL execution error');
  end;
end;

function SpecPredict_M4B4BINARY(md: TModel): LongInt;
var w, pq, wt: LongInt; newb: Boolean;
begin
  with md do begin
    newb := (c8 = 1) or ((c8 and $F0) = 16);
    { 0 icm }
    if newb then cmp[0].c := Find(cmp[0], 7, h[0] + AsU32(16 * c8));
    cmp[0].cxt := cmp[0].ht[cmp[0].c + LongWord(hmap4 and 15)];
    p[0] := Stretch(cmp[0].cm[cmp[0].cxt] shr 8);
    { 1 isse }
    if newb then cmp[1].c := Find(cmp[1], 13, h[1] + AsU32(16 * c8));
    cmp[1].cxt := cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)];
    p[1] := Clamp2k(SarLongint(AsI32(cmp[1].cm[cmp[1].cxt * 2]) * p[0] + AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) * 64, 16));
    { 2 isse }
    if newb then cmp[2].c := Find(cmp[2], 19, h[2] + AsU32(16 * c8));
    cmp[2].cxt := cmp[2].ht[cmp[2].c + LongWord(hmap4 and 15)];
    p[2] := Clamp2k(SarLongint(AsI32(cmp[2].cm[cmp[2].cxt * 2]) * p[1] + AsI32(cmp[2].cm[cmp[2].cxt * 2 + 1]) * 64, 16));
    { 3 isse }
    if newb then cmp[3].c := Find(cmp[3], 20, h[3] + AsU32(16 * c8));
    cmp[3].cxt := cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)];
    p[3] := Clamp2k(SarLongint(AsI32(cmp[3].cm[cmp[3].cxt * 2]) * p[2] + AsI32(cmp[3].cm[cmp[3].cxt * 2 + 1]) * 64, 16));
    { 4 isse }
    if newb then cmp[4].c := Find(cmp[4], 20, h[4] + AsU32(16 * c8));
    cmp[4].cxt := cmp[4].ht[cmp[4].c + LongWord(hmap4 and 15)];
    p[4] := Clamp2k(SarLongint(AsI32(cmp[4].cm[cmp[4].cxt * 2]) * p[3] + AsI32(cmp[4].cm[cmp[4].cxt * 2 + 1]) * 64, 16));
    { 5 isse }
    if newb then cmp[5].c := Find(cmp[5], 20, h[5] + AsU32(16 * c8));
    cmp[5].cxt := cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)];
    p[5] := Clamp2k(SarLongint(AsI32(cmp[5].cm[cmp[5].cxt * 2]) * p[4] + AsI32(cmp[5].cm[cmp[5].cxt * 2 + 1]) * 64, 16));
    { 6 match }
    if cmp[6].a = 0 then p[6] := 0
    else begin
      cmp[6].c := (cmp[6].ht[(cmp[6].limit - cmp[6].b) and 16777215] shr (7 - cmp[6].cxt)) and 1;
      p[6] := Stretch((Z_SDT2K[cmp[6].a] * (LongInt(cmp[6].c) * -2 + 1)) and 32767);
    end;
    { 7 mix }
    cmp[7].cxt := ((h[7] + LongWord(c8 and 255)) and 255) * 7;
    p[7] := Clamp2k(SarLongint(pza_mix_dot(PLongInt(@cmp[7].cm[cmp[7].cxt]), @p[0], 7), 8));
    Result := Squash(p[7]);
  end;
end;

procedure SpecUpdate_M4B4BINARY(md: TModel; y: LongInt);
var i, err, w: LongInt; pn, k: LongWord;
begin
  with md do begin
    { 0 icm }
    k := cmp[0].c + LongWord(hmap4 and 15);
    cmp[0].ht[k] := StNext(cmp[0].ht[k], y);
    pn := cmp[0].cm[cmp[0].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[0].cm[cmp[0].cxt] := pn;
    { 1 isse }
    err := y * 32767 - Squash(p[1]);
    cmp[1].cm[cmp[1].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2]) + SarLongint(err * p[0] + (1 shl 12), 13)));
    cmp[1].cm[cmp[1].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)] := StNext(cmp[1].cxt, y);
    { 2 isse }
    err := y * 32767 - Squash(p[2]);
    cmp[2].cm[cmp[2].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[2].cm[cmp[2].cxt * 2]) + SarLongint(err * p[1] + (1 shl 12), 13)));
    cmp[2].cm[cmp[2].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[2].cm[cmp[2].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[2].ht[cmp[2].c + LongWord(hmap4 and 15)] := StNext(cmp[2].cxt, y);
    { 3 isse }
    err := y * 32767 - Squash(p[3]);
    cmp[3].cm[cmp[3].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[3].cm[cmp[3].cxt * 2]) + SarLongint(err * p[2] + (1 shl 12), 13)));
    cmp[3].cm[cmp[3].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[3].cm[cmp[3].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)] := StNext(cmp[3].cxt, y);
    { 4 isse }
    err := y * 32767 - Squash(p[4]);
    cmp[4].cm[cmp[4].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[4].cm[cmp[4].cxt * 2]) + SarLongint(err * p[3] + (1 shl 12), 13)));
    cmp[4].cm[cmp[4].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[4].cm[cmp[4].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[4].ht[cmp[4].c + LongWord(hmap4 and 15)] := StNext(cmp[4].cxt, y);
    { 5 isse }
    err := y * 32767 - Squash(p[5]);
    cmp[5].cm[cmp[5].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[5].cm[cmp[5].cxt * 2]) + SarLongint(err * p[4] + (1 shl 12), 13)));
    cmp[5].cm[cmp[5].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[5].cm[cmp[5].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)] := StNext(cmp[5].cxt, y);
    { 6 match }
    with cmp[6] do begin
      if LongInt(c) <> y then a := 0;
      ht[limit and 16777215] := Byte(ht[limit and 16777215] + ht[limit and 16777215] + y);
      Inc(cxt);
      if cxt = 8 then begin
        cxt := 0;
        limit := (limit + 1) and 16777215;
        if a = 0 then begin
          b := limit - cm[h[6] and 4194303];
          if (b and 16777215) <> 0 then
            while (a < 255) and (ht[(limit - a - 1) and 16777215] = ht[(limit - a - b - 1) and 16777215]) do
              Inc(a);
        end else if a < 255 then Inc(a);
        cm[h[6] and 4194303] := limit;
      end;
    end;
    { 7 mix }
    err := SarLongint((y * 32767 - Squash(p[7])) * 24, 4);
    pza_mix_train(PLongInt(@cmp[7].cm[cmp[7].cxt]), @p[0], 7, err);
    EndBit(y);
  end;
end;

procedure SpecRun_M4B4TEXT(md: TModel; input: LongWord);
label L63, L66;
var ra, rb, rc, rd, t: LongWord; rf: Boolean;
begin
  with md do begin
    ra := input; rb := b; rc := c; rd := d; rf := f;
    Dec(rc); { 0: op 18 }
    mm[rc and 65535] := Byte(ra); { 1: op 104 }
    ra := ra + LongWord(255); { 2: op 135 }
    rd := ra; { 4: op 88 }
    hm[rd and 511] := rc; { 5: op 114 }
    rd := LongWord(0); { 6: op 95 }
    hm[rd and 511] := 0; { 8: op 52 }
    rd := LongWord(0); { 9: op 95 }
    rb := rc; { 11: op 74 }
    ra := hm[rd and 511]; { 12: op 70 }
    Inc(rd); { 13: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 14: op 59 }
    Inc(rb); { 15: op 9 }
    hm[rd and 511] := ra; { 16: op 112 }
    Inc(rd); { 17: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 18: op 59 }
    Inc(rb); { 19: op 9 }
    hm[rd and 511] := ra; { 20: op 112 }
    Inc(rd); { 21: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 22: op 59 }
    Inc(rb); { 23: op 9 }
    hm[rd and 511] := ra; { 24: op 112 }
    Inc(rd); { 25: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 26: op 59 }
    Inc(rb); { 27: op 9 }
    hm[rd and 511] := ra; { 28: op 112 }
    Inc(rd); { 29: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 30: op 59 }
    Inc(rb); { 31: op 9 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 32: op 59 }
    hm[rd and 511] := ra; { 33: op 112 }
    rd := LongWord(6); { 34: op 95 }
    ra := hm[rd and 511]; { 36: op 70 }
    ra := ra * LongWord(24); { 37: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 39: op 133 }
    Inc(ra); { 40: op 1 }
    hm[rd and 511] := ra; { 41: op 112 }
    ra := mm[rc and 65535]; { 42: op 69 }
    ra := ra and LongWord(223); { 43: op 175 }
    ra := ra - LongWord(65); { 45: op 143 }
    ra := ra and LongWord(255); { 47: op 175 }
    rf := ra < LongWord(26); { 49: op 231 }
    if not rf then goto L63; { 51: op 47 }
    rd := LongWord(7); { 53: op 95 }
    ra := hm[rd and 511]; { 55: op 70 }
    ra := ra * LongWord(20); { 56: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 58: op 133 }
    Inc(ra); { 59: op 1 }
    hm[rd and 511] := ra; { 60: op 112 }
    goto L66; { 61: op 63 }
    L63: rd := LongWord(7); { 63: op 95 }
    hm[rd and 511] := 0; { 65: op 52 }
    L66: begin a := ra; b := rb; c := rc; d := rd; f := rf; Exit; end; { 66: op 56 }
    ZFail('ZPAQL execution error');
  end;
end;

function SpecPredict_M4B4TEXT(md: TModel): LongInt;
var w, pq, wt: LongInt; newb: Boolean;
begin
  with md do begin
    newb := (c8 = 1) or ((c8 and $F0) = 16);
    { 0 icm }
    if newb then cmp[0].c := Find(cmp[0], 7, h[0] + AsU32(16 * c8));
    cmp[0].cxt := cmp[0].ht[cmp[0].c + LongWord(hmap4 and 15)];
    p[0] := Stretch(cmp[0].cm[cmp[0].cxt] shr 8);
    { 1 isse }
    if newb then cmp[1].c := Find(cmp[1], 13, h[1] + AsU32(16 * c8));
    cmp[1].cxt := cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)];
    p[1] := Clamp2k(SarLongint(AsI32(cmp[1].cm[cmp[1].cxt * 2]) * p[0] + AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) * 64, 16));
    { 2 isse }
    if newb then cmp[2].c := Find(cmp[2], 19, h[2] + AsU32(16 * c8));
    cmp[2].cxt := cmp[2].ht[cmp[2].c + LongWord(hmap4 and 15)];
    p[2] := Clamp2k(SarLongint(AsI32(cmp[2].cm[cmp[2].cxt * 2]) * p[1] + AsI32(cmp[2].cm[cmp[2].cxt * 2 + 1]) * 64, 16));
    { 3 isse }
    if newb then cmp[3].c := Find(cmp[3], 20, h[3] + AsU32(16 * c8));
    cmp[3].cxt := cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)];
    p[3] := Clamp2k(SarLongint(AsI32(cmp[3].cm[cmp[3].cxt * 2]) * p[2] + AsI32(cmp[3].cm[cmp[3].cxt * 2 + 1]) * 64, 16));
    { 4 isse }
    if newb then cmp[4].c := Find(cmp[4], 20, h[4] + AsU32(16 * c8));
    cmp[4].cxt := cmp[4].ht[cmp[4].c + LongWord(hmap4 and 15)];
    p[4] := Clamp2k(SarLongint(AsI32(cmp[4].cm[cmp[4].cxt * 2]) * p[3] + AsI32(cmp[4].cm[cmp[4].cxt * 2 + 1]) * 64, 16));
    { 5 isse }
    if newb then cmp[5].c := Find(cmp[5], 20, h[5] + AsU32(16 * c8));
    cmp[5].cxt := cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)];
    p[5] := Clamp2k(SarLongint(AsI32(cmp[5].cm[cmp[5].cxt * 2]) * p[4] + AsI32(cmp[5].cm[cmp[5].cxt * 2 + 1]) * 64, 16));
    { 6 match }
    if cmp[6].a = 0 then p[6] := 0
    else begin
      cmp[6].c := (cmp[6].ht[(cmp[6].limit - cmp[6].b) and 16777215] shr (7 - cmp[6].cxt)) and 1;
      p[6] := Stretch((Z_SDT2K[cmp[6].a] * (LongInt(cmp[6].c) * -2 + 1)) and 32767);
    end;
    { 7 icm }
    if newb then cmp[7].c := Find(cmp[7], 20, h[7] + AsU32(16 * c8));
    cmp[7].cxt := cmp[7].ht[cmp[7].c + LongWord(hmap4 and 15)];
    p[7] := Stretch(cmp[7].cm[cmp[7].cxt] shr 8);
    { 8 mix }
    cmp[8].cxt := ((h[8] + LongWord(c8 and 255)) and 255) * 8;
    p[8] := Clamp2k(SarLongint(pza_mix_dot(PLongInt(@cmp[8].cm[cmp[8].cxt]), @p[0], 8), 8));
    Result := Squash(p[8]);
  end;
end;

procedure SpecUpdate_M4B4TEXT(md: TModel; y: LongInt);
var i, err, w: LongInt; pn, k: LongWord;
begin
  with md do begin
    { 0 icm }
    k := cmp[0].c + LongWord(hmap4 and 15);
    cmp[0].ht[k] := StNext(cmp[0].ht[k], y);
    pn := cmp[0].cm[cmp[0].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[0].cm[cmp[0].cxt] := pn;
    { 1 isse }
    err := y * 32767 - Squash(p[1]);
    cmp[1].cm[cmp[1].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2]) + SarLongint(err * p[0] + (1 shl 12), 13)));
    cmp[1].cm[cmp[1].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)] := StNext(cmp[1].cxt, y);
    { 2 isse }
    err := y * 32767 - Squash(p[2]);
    cmp[2].cm[cmp[2].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[2].cm[cmp[2].cxt * 2]) + SarLongint(err * p[1] + (1 shl 12), 13)));
    cmp[2].cm[cmp[2].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[2].cm[cmp[2].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[2].ht[cmp[2].c + LongWord(hmap4 and 15)] := StNext(cmp[2].cxt, y);
    { 3 isse }
    err := y * 32767 - Squash(p[3]);
    cmp[3].cm[cmp[3].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[3].cm[cmp[3].cxt * 2]) + SarLongint(err * p[2] + (1 shl 12), 13)));
    cmp[3].cm[cmp[3].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[3].cm[cmp[3].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)] := StNext(cmp[3].cxt, y);
    { 4 isse }
    err := y * 32767 - Squash(p[4]);
    cmp[4].cm[cmp[4].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[4].cm[cmp[4].cxt * 2]) + SarLongint(err * p[3] + (1 shl 12), 13)));
    cmp[4].cm[cmp[4].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[4].cm[cmp[4].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[4].ht[cmp[4].c + LongWord(hmap4 and 15)] := StNext(cmp[4].cxt, y);
    { 5 isse }
    err := y * 32767 - Squash(p[5]);
    cmp[5].cm[cmp[5].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[5].cm[cmp[5].cxt * 2]) + SarLongint(err * p[4] + (1 shl 12), 13)));
    cmp[5].cm[cmp[5].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[5].cm[cmp[5].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)] := StNext(cmp[5].cxt, y);
    { 6 match }
    with cmp[6] do begin
      if LongInt(c) <> y then a := 0;
      ht[limit and 16777215] := Byte(ht[limit and 16777215] + ht[limit and 16777215] + y);
      Inc(cxt);
      if cxt = 8 then begin
        cxt := 0;
        limit := (limit + 1) and 16777215;
        if a = 0 then begin
          b := limit - cm[h[6] and 4194303];
          if (b and 16777215) <> 0 then
            while (a < 255) and (ht[(limit - a - 1) and 16777215] = ht[(limit - a - b - 1) and 16777215]) do
              Inc(a);
        end else if a < 255 then Inc(a);
        cm[h[6] and 4194303] := limit;
      end;
    end;
    { 7 icm }
    k := cmp[7].c + LongWord(hmap4 and 15);
    cmp[7].ht[k] := StNext(cmp[7].ht[k], y);
    pn := cmp[7].cm[cmp[7].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[7].cm[cmp[7].cxt] := pn;
    { 8 mix }
    err := SarLongint((y * 32767 - Squash(p[8])) * 24, 4);
    pza_mix_train(PLongInt(@cmp[8].cm[cmp[8].cxt]), @p[0], 8, err);
    EndBit(y);
  end;
end;

procedure SpecRun_M4B6BINARY(md: TModel; input: LongWord);
var ra, rb, rc, rd, t: LongWord; rf: Boolean;
begin
  with md do begin
    ra := input; rb := b; rc := c; rd := d; rf := f;
    Dec(rc); { 0: op 18 }
    mm[rc and 65535] := Byte(ra); { 1: op 104 }
    ra := ra + LongWord(255); { 2: op 135 }
    rd := ra; { 4: op 88 }
    hm[rd and 511] := rc; { 5: op 114 }
    rd := LongWord(0); { 6: op 95 }
    hm[rd and 511] := 0; { 8: op 52 }
    rd := LongWord(0); { 9: op 95 }
    rb := rc; { 11: op 74 }
    ra := hm[rd and 511]; { 12: op 70 }
    Inc(rd); { 13: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 14: op 59 }
    Inc(rb); { 15: op 9 }
    hm[rd and 511] := ra; { 16: op 112 }
    Inc(rd); { 17: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 18: op 59 }
    Inc(rb); { 19: op 9 }
    hm[rd and 511] := ra; { 20: op 112 }
    Inc(rd); { 21: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 22: op 59 }
    Inc(rb); { 23: op 9 }
    hm[rd and 511] := ra; { 24: op 112 }
    Inc(rd); { 25: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 26: op 59 }
    Inc(rb); { 27: op 9 }
    hm[rd and 511] := ra; { 28: op 112 }
    Inc(rd); { 29: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 30: op 59 }
    Inc(rb); { 31: op 9 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 32: op 59 }
    hm[rd and 511] := ra; { 33: op 112 }
    rd := LongWord(6); { 34: op 95 }
    ra := hm[rd and 511]; { 36: op 70 }
    ra := ra * LongWord(24); { 37: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 39: op 133 }
    Inc(ra); { 40: op 1 }
    hm[rd and 511] := ra; { 41: op 112 }
    begin a := ra; b := rb; c := rc; d := rd; f := rf; Exit; end; { 42: op 56 }
    ZFail('ZPAQL execution error');
  end;
end;

function SpecPredict_M4B6BINARY(md: TModel): LongInt;
var w, pq, wt: LongInt; newb: Boolean;
begin
  with md do begin
    newb := (c8 = 1) or ((c8 and $F0) = 16);
    { 0 icm }
    if newb then cmp[0].c := Find(cmp[0], 7, h[0] + AsU32(16 * c8));
    cmp[0].cxt := cmp[0].ht[cmp[0].c + LongWord(hmap4 and 15)];
    p[0] := Stretch(cmp[0].cm[cmp[0].cxt] shr 8);
    { 1 isse }
    if newb then cmp[1].c := Find(cmp[1], 13, h[1] + AsU32(16 * c8));
    cmp[1].cxt := cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)];
    p[1] := Clamp2k(SarLongint(AsI32(cmp[1].cm[cmp[1].cxt * 2]) * p[0] + AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) * 64, 16));
    { 2 isse }
    if newb then cmp[2].c := Find(cmp[2], 19, h[2] + AsU32(16 * c8));
    cmp[2].cxt := cmp[2].ht[cmp[2].c + LongWord(hmap4 and 15)];
    p[2] := Clamp2k(SarLongint(AsI32(cmp[2].cm[cmp[2].cxt * 2]) * p[1] + AsI32(cmp[2].cm[cmp[2].cxt * 2 + 1]) * 64, 16));
    { 3 isse }
    if newb then cmp[3].c := Find(cmp[3], 22, h[3] + AsU32(16 * c8));
    cmp[3].cxt := cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)];
    p[3] := Clamp2k(SarLongint(AsI32(cmp[3].cm[cmp[3].cxt * 2]) * p[2] + AsI32(cmp[3].cm[cmp[3].cxt * 2 + 1]) * 64, 16));
    { 4 isse }
    if newb then cmp[4].c := Find(cmp[4], 22, h[4] + AsU32(16 * c8));
    cmp[4].cxt := cmp[4].ht[cmp[4].c + LongWord(hmap4 and 15)];
    p[4] := Clamp2k(SarLongint(AsI32(cmp[4].cm[cmp[4].cxt * 2]) * p[3] + AsI32(cmp[4].cm[cmp[4].cxt * 2 + 1]) * 64, 16));
    { 5 isse }
    if newb then cmp[5].c := Find(cmp[5], 22, h[5] + AsU32(16 * c8));
    cmp[5].cxt := cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)];
    p[5] := Clamp2k(SarLongint(AsI32(cmp[5].cm[cmp[5].cxt * 2]) * p[4] + AsI32(cmp[5].cm[cmp[5].cxt * 2 + 1]) * 64, 16));
    { 6 match }
    if cmp[6].a = 0 then p[6] := 0
    else begin
      cmp[6].c := (cmp[6].ht[(cmp[6].limit - cmp[6].b) and 67108863] shr (7 - cmp[6].cxt)) and 1;
      p[6] := Stretch((Z_SDT2K[cmp[6].a] * (LongInt(cmp[6].c) * -2 + 1)) and 32767);
    end;
    { 7 mix }
    cmp[7].cxt := ((h[7] + LongWord(c8 and 255)) and 255) * 7;
    p[7] := Clamp2k(SarLongint(pza_mix_dot(PLongInt(@cmp[7].cm[cmp[7].cxt]), @p[0], 7), 8));
    Result := Squash(p[7]);
  end;
end;

procedure SpecUpdate_M4B6BINARY(md: TModel; y: LongInt);
var i, err, w: LongInt; pn, k: LongWord;
begin
  with md do begin
    { 0 icm }
    k := cmp[0].c + LongWord(hmap4 and 15);
    cmp[0].ht[k] := StNext(cmp[0].ht[k], y);
    pn := cmp[0].cm[cmp[0].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[0].cm[cmp[0].cxt] := pn;
    { 1 isse }
    err := y * 32767 - Squash(p[1]);
    cmp[1].cm[cmp[1].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2]) + SarLongint(err * p[0] + (1 shl 12), 13)));
    cmp[1].cm[cmp[1].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)] := StNext(cmp[1].cxt, y);
    { 2 isse }
    err := y * 32767 - Squash(p[2]);
    cmp[2].cm[cmp[2].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[2].cm[cmp[2].cxt * 2]) + SarLongint(err * p[1] + (1 shl 12), 13)));
    cmp[2].cm[cmp[2].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[2].cm[cmp[2].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[2].ht[cmp[2].c + LongWord(hmap4 and 15)] := StNext(cmp[2].cxt, y);
    { 3 isse }
    err := y * 32767 - Squash(p[3]);
    cmp[3].cm[cmp[3].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[3].cm[cmp[3].cxt * 2]) + SarLongint(err * p[2] + (1 shl 12), 13)));
    cmp[3].cm[cmp[3].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[3].cm[cmp[3].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)] := StNext(cmp[3].cxt, y);
    { 4 isse }
    err := y * 32767 - Squash(p[4]);
    cmp[4].cm[cmp[4].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[4].cm[cmp[4].cxt * 2]) + SarLongint(err * p[3] + (1 shl 12), 13)));
    cmp[4].cm[cmp[4].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[4].cm[cmp[4].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[4].ht[cmp[4].c + LongWord(hmap4 and 15)] := StNext(cmp[4].cxt, y);
    { 5 isse }
    err := y * 32767 - Squash(p[5]);
    cmp[5].cm[cmp[5].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[5].cm[cmp[5].cxt * 2]) + SarLongint(err * p[4] + (1 shl 12), 13)));
    cmp[5].cm[cmp[5].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[5].cm[cmp[5].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)] := StNext(cmp[5].cxt, y);
    { 6 match }
    with cmp[6] do begin
      if LongInt(c) <> y then a := 0;
      ht[limit and 67108863] := Byte(ht[limit and 67108863] + ht[limit and 67108863] + y);
      Inc(cxt);
      if cxt = 8 then begin
        cxt := 0;
        limit := (limit + 1) and 67108863;
        if a = 0 then begin
          b := limit - cm[h[6] and 16777215];
          if (b and 67108863) <> 0 then
            while (a < 255) and (ht[(limit - a - 1) and 67108863] = ht[(limit - a - b - 1) and 67108863]) do
              Inc(a);
        end else if a < 255 then Inc(a);
        cm[h[6] and 16777215] := limit;
      end;
    end;
    { 7 mix }
    err := SarLongint((y * 32767 - Squash(p[7])) * 24, 4);
    pza_mix_train(PLongInt(@cmp[7].cm[cmp[7].cxt]), @p[0], 7, err);
    EndBit(y);
  end;
end;

procedure SpecRun_M4B6TEXT(md: TModel; input: LongWord);
label L63, L66;
var ra, rb, rc, rd, t: LongWord; rf: Boolean;
begin
  with md do begin
    ra := input; rb := b; rc := c; rd := d; rf := f;
    Dec(rc); { 0: op 18 }
    mm[rc and 65535] := Byte(ra); { 1: op 104 }
    ra := ra + LongWord(255); { 2: op 135 }
    rd := ra; { 4: op 88 }
    hm[rd and 511] := rc; { 5: op 114 }
    rd := LongWord(0); { 6: op 95 }
    hm[rd and 511] := 0; { 8: op 52 }
    rd := LongWord(0); { 9: op 95 }
    rb := rc; { 11: op 74 }
    ra := hm[rd and 511]; { 12: op 70 }
    Inc(rd); { 13: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 14: op 59 }
    Inc(rb); { 15: op 9 }
    hm[rd and 511] := ra; { 16: op 112 }
    Inc(rd); { 17: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 18: op 59 }
    Inc(rb); { 19: op 9 }
    hm[rd and 511] := ra; { 20: op 112 }
    Inc(rd); { 21: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 22: op 59 }
    Inc(rb); { 23: op 9 }
    hm[rd and 511] := ra; { 24: op 112 }
    Inc(rd); { 25: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 26: op 59 }
    Inc(rb); { 27: op 9 }
    hm[rd and 511] := ra; { 28: op 112 }
    Inc(rd); { 29: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 30: op 59 }
    Inc(rb); { 31: op 9 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 32: op 59 }
    hm[rd and 511] := ra; { 33: op 112 }
    rd := LongWord(6); { 34: op 95 }
    ra := hm[rd and 511]; { 36: op 70 }
    ra := ra * LongWord(24); { 37: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 39: op 133 }
    Inc(ra); { 40: op 1 }
    hm[rd and 511] := ra; { 41: op 112 }
    ra := mm[rc and 65535]; { 42: op 69 }
    ra := ra and LongWord(223); { 43: op 175 }
    ra := ra - LongWord(65); { 45: op 143 }
    ra := ra and LongWord(255); { 47: op 175 }
    rf := ra < LongWord(26); { 49: op 231 }
    if not rf then goto L63; { 51: op 47 }
    rd := LongWord(7); { 53: op 95 }
    ra := hm[rd and 511]; { 55: op 70 }
    ra := ra * LongWord(20); { 56: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 58: op 133 }
    Inc(ra); { 59: op 1 }
    hm[rd and 511] := ra; { 60: op 112 }
    goto L66; { 61: op 63 }
    L63: rd := LongWord(7); { 63: op 95 }
    hm[rd and 511] := 0; { 65: op 52 }
    L66: begin a := ra; b := rb; c := rc; d := rd; f := rf; Exit; end; { 66: op 56 }
    ZFail('ZPAQL execution error');
  end;
end;

function SpecPredict_M4B6TEXT(md: TModel): LongInt;
var w, pq, wt: LongInt; newb: Boolean;
begin
  with md do begin
    newb := (c8 = 1) or ((c8 and $F0) = 16);
    { 0 icm }
    if newb then cmp[0].c := Find(cmp[0], 7, h[0] + AsU32(16 * c8));
    cmp[0].cxt := cmp[0].ht[cmp[0].c + LongWord(hmap4 and 15)];
    p[0] := Stretch(cmp[0].cm[cmp[0].cxt] shr 8);
    { 1 isse }
    if newb then cmp[1].c := Find(cmp[1], 13, h[1] + AsU32(16 * c8));
    cmp[1].cxt := cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)];
    p[1] := Clamp2k(SarLongint(AsI32(cmp[1].cm[cmp[1].cxt * 2]) * p[0] + AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) * 64, 16));
    { 2 isse }
    if newb then cmp[2].c := Find(cmp[2], 19, h[2] + AsU32(16 * c8));
    cmp[2].cxt := cmp[2].ht[cmp[2].c + LongWord(hmap4 and 15)];
    p[2] := Clamp2k(SarLongint(AsI32(cmp[2].cm[cmp[2].cxt * 2]) * p[1] + AsI32(cmp[2].cm[cmp[2].cxt * 2 + 1]) * 64, 16));
    { 3 isse }
    if newb then cmp[3].c := Find(cmp[3], 22, h[3] + AsU32(16 * c8));
    cmp[3].cxt := cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)];
    p[3] := Clamp2k(SarLongint(AsI32(cmp[3].cm[cmp[3].cxt * 2]) * p[2] + AsI32(cmp[3].cm[cmp[3].cxt * 2 + 1]) * 64, 16));
    { 4 isse }
    if newb then cmp[4].c := Find(cmp[4], 22, h[4] + AsU32(16 * c8));
    cmp[4].cxt := cmp[4].ht[cmp[4].c + LongWord(hmap4 and 15)];
    p[4] := Clamp2k(SarLongint(AsI32(cmp[4].cm[cmp[4].cxt * 2]) * p[3] + AsI32(cmp[4].cm[cmp[4].cxt * 2 + 1]) * 64, 16));
    { 5 isse }
    if newb then cmp[5].c := Find(cmp[5], 22, h[5] + AsU32(16 * c8));
    cmp[5].cxt := cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)];
    p[5] := Clamp2k(SarLongint(AsI32(cmp[5].cm[cmp[5].cxt * 2]) * p[4] + AsI32(cmp[5].cm[cmp[5].cxt * 2 + 1]) * 64, 16));
    { 6 match }
    if cmp[6].a = 0 then p[6] := 0
    else begin
      cmp[6].c := (cmp[6].ht[(cmp[6].limit - cmp[6].b) and 67108863] shr (7 - cmp[6].cxt)) and 1;
      p[6] := Stretch((Z_SDT2K[cmp[6].a] * (LongInt(cmp[6].c) * -2 + 1)) and 32767);
    end;
    { 7 icm }
    if newb then cmp[7].c := Find(cmp[7], 22, h[7] + AsU32(16 * c8));
    cmp[7].cxt := cmp[7].ht[cmp[7].c + LongWord(hmap4 and 15)];
    p[7] := Stretch(cmp[7].cm[cmp[7].cxt] shr 8);
    { 8 mix }
    cmp[8].cxt := ((h[8] + LongWord(c8 and 255)) and 255) * 8;
    p[8] := Clamp2k(SarLongint(pza_mix_dot(PLongInt(@cmp[8].cm[cmp[8].cxt]), @p[0], 8), 8));
    Result := Squash(p[8]);
  end;
end;

procedure SpecUpdate_M4B6TEXT(md: TModel; y: LongInt);
var i, err, w: LongInt; pn, k: LongWord;
begin
  with md do begin
    { 0 icm }
    k := cmp[0].c + LongWord(hmap4 and 15);
    cmp[0].ht[k] := StNext(cmp[0].ht[k], y);
    pn := cmp[0].cm[cmp[0].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[0].cm[cmp[0].cxt] := pn;
    { 1 isse }
    err := y * 32767 - Squash(p[1]);
    cmp[1].cm[cmp[1].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2]) + SarLongint(err * p[0] + (1 shl 12), 13)));
    cmp[1].cm[cmp[1].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)] := StNext(cmp[1].cxt, y);
    { 2 isse }
    err := y * 32767 - Squash(p[2]);
    cmp[2].cm[cmp[2].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[2].cm[cmp[2].cxt * 2]) + SarLongint(err * p[1] + (1 shl 12), 13)));
    cmp[2].cm[cmp[2].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[2].cm[cmp[2].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[2].ht[cmp[2].c + LongWord(hmap4 and 15)] := StNext(cmp[2].cxt, y);
    { 3 isse }
    err := y * 32767 - Squash(p[3]);
    cmp[3].cm[cmp[3].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[3].cm[cmp[3].cxt * 2]) + SarLongint(err * p[2] + (1 shl 12), 13)));
    cmp[3].cm[cmp[3].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[3].cm[cmp[3].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)] := StNext(cmp[3].cxt, y);
    { 4 isse }
    err := y * 32767 - Squash(p[4]);
    cmp[4].cm[cmp[4].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[4].cm[cmp[4].cxt * 2]) + SarLongint(err * p[3] + (1 shl 12), 13)));
    cmp[4].cm[cmp[4].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[4].cm[cmp[4].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[4].ht[cmp[4].c + LongWord(hmap4 and 15)] := StNext(cmp[4].cxt, y);
    { 5 isse }
    err := y * 32767 - Squash(p[5]);
    cmp[5].cm[cmp[5].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[5].cm[cmp[5].cxt * 2]) + SarLongint(err * p[4] + (1 shl 12), 13)));
    cmp[5].cm[cmp[5].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[5].cm[cmp[5].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)] := StNext(cmp[5].cxt, y);
    { 6 match }
    with cmp[6] do begin
      if LongInt(c) <> y then a := 0;
      ht[limit and 67108863] := Byte(ht[limit and 67108863] + ht[limit and 67108863] + y);
      Inc(cxt);
      if cxt = 8 then begin
        cxt := 0;
        limit := (limit + 1) and 67108863;
        if a = 0 then begin
          b := limit - cm[h[6] and 16777215];
          if (b and 67108863) <> 0 then
            while (a < 255) and (ht[(limit - a - 1) and 67108863] = ht[(limit - a - b - 1) and 67108863]) do
              Inc(a);
        end else if a < 255 then Inc(a);
        cm[h[6] and 16777215] := limit;
      end;
    end;
    { 7 icm }
    k := cmp[7].c + LongWord(hmap4 and 15);
    cmp[7].ht[k] := StNext(cmp[7].ht[k], y);
    pn := cmp[7].cm[cmp[7].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[7].cm[cmp[7].cxt] := pn;
    { 8 mix }
    err := SarLongint((y * 32767 - Squash(p[8])) * 24, 4);
    pza_mix_train(PLongInt(@cmp[8].cm[cmp[8].cxt]), @p[0], 8, err);
    EndBit(y);
  end;
end;

procedure SpecRun_M5B4BINARY(md: TModel; input: LongWord);
label L27, L30;
var ra, rb, rc, rd, t: LongWord; rf: Boolean;
begin
  with md do begin
    ra := input; rb := b; rc := c; rd := d; rf := f;
    Dec(rc); { 0: op 18 }
    mm[rc and 65535] := Byte(ra); { 1: op 104 }
    ra := ra + LongWord(255); { 2: op 135 }
    rd := ra; { 4: op 88 }
    hm[rd and 511] := rc; { 5: op 114 }
    ra := mm[rc and 65535]; { 6: op 69 }
    ra := ra and LongWord(223); { 7: op 175 }
    ra := ra - LongWord(65); { 9: op 143 }
    ra := ra and LongWord(255); { 11: op 175 }
    rf := ra < LongWord(26); { 13: op 231 }
    if not rf then goto L27; { 15: op 47 }
    rd := LongWord(0); { 17: op 95 }
    ra := hm[rd and 511]; { 19: op 70 }
    ra := ra * LongWord(20); { 20: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 22: op 133 }
    Inc(ra); { 23: op 1 }
    hm[rd and 511] := ra; { 24: op 112 }
    goto L30; { 25: op 63 }
    L27: rd := LongWord(0); { 27: op 95 }
    hm[rd and 511] := 0; { 29: op 52 }
    L30: rd := LongWord(0); { 30: op 95 }
    rb := rc; { 32: op 74 }
    ra := hm[rd and 511]; { 33: op 70 }
    Inc(rd); { 34: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 35: op 59 }
    hm[rd and 511] := ra; { 36: op 112 }
    rd := LongWord(2); { 37: op 95 }
    hm[rd and 511] := 0; { 39: op 52 }
    rd := LongWord(3); { 40: op 95 }
    hm[rd and 511] := 0; { 42: op 52 }
    rd := LongWord(3); { 43: op 95 }
    rb := rc; { 45: op 74 }
    ra := hm[rd and 511]; { 46: op 70 }
    Inc(rd); { 47: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 48: op 59 }
    Inc(rb); { 49: op 9 }
    hm[rd and 511] := ra; { 50: op 112 }
    Inc(rd); { 51: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 52: op 59 }
    Inc(rb); { 53: op 9 }
    hm[rd and 511] := ra; { 54: op 112 }
    Inc(rd); { 55: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 56: op 59 }
    Inc(rb); { 57: op 9 }
    hm[rd and 511] := ra; { 58: op 112 }
    Inc(rd); { 59: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 60: op 59 }
    Inc(rb); { 61: op 9 }
    hm[rd and 511] := ra; { 62: op 112 }
    Inc(rd); { 63: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 64: op 59 }
    Inc(rb); { 65: op 9 }
    hm[rd and 511] := ra; { 66: op 112 }
    Inc(rd); { 67: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 68: op 59 }
    Inc(rb); { 69: op 9 }
    hm[rd and 511] := ra; { 70: op 112 }
    Inc(rd); { 71: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 72: op 59 }
    Inc(rb); { 73: op 9 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 74: op 59 }
    hm[rd and 511] := ra; { 75: op 112 }
    rd := LongWord(11); { 76: op 95 }
    ra := hm[rd and 511]; { 78: op 70 }
    ra := ra * LongWord(24); { 79: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 81: op 133 }
    Inc(ra); { 82: op 1 }
    hm[rd and 511] := ra; { 83: op 112 }
    rd := LongWord(12); { 84: op 95 }
    hm[rd and 511] := 0; { 86: op 52 }
    ra := rc; { 87: op 66 }
    ra := ra and LongWord(1); { 88: op 175 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 90: op 60 }
    rb := rc; { 91: op 74 }
    Inc(rb); { 92: op 9 }
    ra := mm[rb and 65535]; { 93: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 94: op 60 }
    rd := LongWord(12); { 95: op 95 }
    rb := rc; { 97: op 74 }
    ra := hm[rd and 511]; { 98: op 70 }
    Inc(rd); { 99: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 100: op 59 }
    hm[rd and 511] := ra; { 101: op 112 }
    rd := LongWord(14); { 102: op 95 }
    hm[rd and 511] := 0; { 104: op 52 }
    ra := rc; { 105: op 66 }
    if LongWord(3) <> 0 then ra := ra mod LongWord(3) else ra := 0; { 106: op 167 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 108: op 60 }
    rb := rc; { 109: op 74 }
    Inc(rb); { 110: op 9 }
    Inc(rb); { 111: op 9 }
    ra := mm[rb and 65535]; { 112: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 113: op 60 }
    rd := LongWord(14); { 114: op 95 }
    rb := rc; { 116: op 74 }
    ra := hm[rd and 511]; { 117: op 70 }
    Inc(rd); { 118: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 119: op 59 }
    hm[rd and 511] := ra; { 120: op 112 }
    rd := LongWord(16); { 121: op 95 }
    hm[rd and 511] := 0; { 123: op 52 }
    ra := rc; { 124: op 66 }
    ra := ra and LongWord(3); { 125: op 175 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 127: op 60 }
    rb := rc; { 128: op 74 }
    Inc(rb); { 129: op 9 }
    Inc(rb); { 130: op 9 }
    Inc(rb); { 131: op 9 }
    ra := mm[rb and 65535]; { 132: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 133: op 60 }
    rd := LongWord(16); { 134: op 95 }
    rb := rc; { 136: op 74 }
    ra := hm[rd and 511]; { 137: op 70 }
    Inc(rd); { 138: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 139: op 59 }
    hm[rd and 511] := ra; { 140: op 112 }
    rd := LongWord(19); { 141: op 95 }
    hm[rd and 511] := 0; { 143: op 52 }
    rb := rc; { 144: op 74 }
    ra := 0; { 145: op 4 }
    ra := ra shl (LongWord(8) and 31); { 146: op 207 }
    ra := ra + LongWord(mm[rb and 65535]); { 148: op 132 }
    ra := ra shl (LongWord(8) and 31); { 149: op 207 }
    hm[rd and 511] := ra; { 151: op 112 }
    rd := LongWord(21); { 152: op 95 }
    hm[rd and 511] := 0; { 154: op 52 }
    rb := rc; { 155: op 74 }
    ra := 0; { 156: op 4 }
    ra := ra shl (LongWord(8) and 31); { 157: op 207 }
    ra := ra + LongWord(mm[rb and 65535]); { 159: op 132 }
    Inc(rb); { 160: op 9 }
    ra := ra shl (LongWord(8) and 31); { 161: op 207 }
    ra := ra + LongWord(mm[rb and 65535]); { 163: op 132 }
    ra := ra shr (LongWord(5) and 31); { 164: op 215 }
    ra := ra shl (LongWord(8) and 31); { 166: op 207 }
    hm[rd and 511] := ra; { 168: op 112 }
    begin a := ra; b := rb; c := rc; d := rd; f := rf; Exit; end; { 169: op 56 }
    ZFail('ZPAQL execution error');
  end;
end;

function SpecPredict_M5B4BINARY(md: TModel): LongInt;
var w, pq, wt: LongInt; newb: Boolean;
begin
  with md do begin
    newb := (c8 = 1) or ((c8 and $F0) = 16);
    { 0 icm }
    if newb then cmp[0].c := Find(cmp[0], 20, h[0] + AsU32(16 * c8));
    cmp[0].cxt := cmp[0].ht[cmp[0].c + LongWord(hmap4 and 15)];
    p[0] := Stretch(cmp[0].cm[cmp[0].cxt] shr 8);
    { 1 isse }
    if newb then cmp[1].c := Find(cmp[1], 20, h[1] + AsU32(16 * c8));
    cmp[1].cxt := cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)];
    p[1] := Clamp2k(SarLongint(AsI32(cmp[1].cm[cmp[1].cxt * 2]) * p[0] + AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) * 64, 16));
    { 2 cm }
    cmp[2].cxt := h[2] xor LongWord(hmap4);
    p[2] := Stretch(cmp[2].cm[cmp[2].cxt and 511] shr 17);
    { 3 icm }
    if newb then cmp[3].c := Find(cmp[3], 7, h[3] + AsU32(16 * c8));
    cmp[3].cxt := cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)];
    p[3] := Stretch(cmp[3].cm[cmp[3].cxt] shr 8);
    { 4 isse }
    if newb then cmp[4].c := Find(cmp[4], 13, h[4] + AsU32(16 * c8));
    cmp[4].cxt := cmp[4].ht[cmp[4].c + LongWord(hmap4 and 15)];
    p[4] := Clamp2k(SarLongint(AsI32(cmp[4].cm[cmp[4].cxt * 2]) * p[3] + AsI32(cmp[4].cm[cmp[4].cxt * 2 + 1]) * 64, 16));
    { 5 isse }
    if newb then cmp[5].c := Find(cmp[5], 19, h[5] + AsU32(16 * c8));
    cmp[5].cxt := cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)];
    p[5] := Clamp2k(SarLongint(AsI32(cmp[5].cm[cmp[5].cxt * 2]) * p[4] + AsI32(cmp[5].cm[cmp[5].cxt * 2 + 1]) * 64, 16));
    { 6 isse }
    if newb then cmp[6].c := Find(cmp[6], 20, h[6] + AsU32(16 * c8));
    cmp[6].cxt := cmp[6].ht[cmp[6].c + LongWord(hmap4 and 15)];
    p[6] := Clamp2k(SarLongint(AsI32(cmp[6].cm[cmp[6].cxt * 2]) * p[5] + AsI32(cmp[6].cm[cmp[6].cxt * 2 + 1]) * 64, 16));
    { 7 isse }
    if newb then cmp[7].c := Find(cmp[7], 20, h[7] + AsU32(16 * c8));
    cmp[7].cxt := cmp[7].ht[cmp[7].c + LongWord(hmap4 and 15)];
    p[7] := Clamp2k(SarLongint(AsI32(cmp[7].cm[cmp[7].cxt * 2]) * p[6] + AsI32(cmp[7].cm[cmp[7].cxt * 2 + 1]) * 64, 16));
    { 8 isse }
    if newb then cmp[8].c := Find(cmp[8], 20, h[8] + AsU32(16 * c8));
    cmp[8].cxt := cmp[8].ht[cmp[8].c + LongWord(hmap4 and 15)];
    p[8] := Clamp2k(SarLongint(AsI32(cmp[8].cm[cmp[8].cxt * 2]) * p[7] + AsI32(cmp[8].cm[cmp[8].cxt * 2 + 1]) * 64, 16));
    { 9 isse }
    if newb then cmp[9].c := Find(cmp[9], 20, h[9] + AsU32(16 * c8));
    cmp[9].cxt := cmp[9].ht[cmp[9].c + LongWord(hmap4 and 15)];
    p[9] := Clamp2k(SarLongint(AsI32(cmp[9].cm[cmp[9].cxt * 2]) * p[8] + AsI32(cmp[9].cm[cmp[9].cxt * 2 + 1]) * 64, 16));
    { 10 isse }
    if newb then cmp[10].c := Find(cmp[10], 20, h[10] + AsU32(16 * c8));
    cmp[10].cxt := cmp[10].ht[cmp[10].c + LongWord(hmap4 and 15)];
    p[10] := Clamp2k(SarLongint(AsI32(cmp[10].cm[cmp[10].cxt * 2]) * p[9] + AsI32(cmp[10].cm[cmp[10].cxt * 2 + 1]) * 64, 16));
    { 11 match }
    if cmp[11].a = 0 then p[11] := 0
    else begin
      cmp[11].c := (cmp[11].ht[(cmp[11].limit - cmp[11].b) and 16777215] shr (7 - cmp[11].cxt)) and 1;
      p[11] := Stretch((Z_SDT2K[cmp[11].a] * (LongInt(cmp[11].c) * -2 + 1)) and 32767);
    end;
    { 12 icm }
    if newb then cmp[12].c := Find(cmp[12], 15, h[12] + AsU32(16 * c8));
    cmp[12].cxt := cmp[12].ht[cmp[12].c + LongWord(hmap4 and 15)];
    p[12] := Stretch(cmp[12].cm[cmp[12].cxt] shr 8);
    { 13 isse }
    if newb then cmp[13].c := Find(cmp[13], 20, h[13] + AsU32(16 * c8));
    cmp[13].cxt := cmp[13].ht[cmp[13].c + LongWord(hmap4 and 15)];
    p[13] := Clamp2k(SarLongint(AsI32(cmp[13].cm[cmp[13].cxt * 2]) * p[12] + AsI32(cmp[13].cm[cmp[13].cxt * 2 + 1]) * 64, 16));
    { 14 icm }
    if newb then cmp[14].c := Find(cmp[14], 15, h[14] + AsU32(16 * c8));
    cmp[14].cxt := cmp[14].ht[cmp[14].c + LongWord(hmap4 and 15)];
    p[14] := Stretch(cmp[14].cm[cmp[14].cxt] shr 8);
    { 15 isse }
    if newb then cmp[15].c := Find(cmp[15], 20, h[15] + AsU32(16 * c8));
    cmp[15].cxt := cmp[15].ht[cmp[15].c + LongWord(hmap4 and 15)];
    p[15] := Clamp2k(SarLongint(AsI32(cmp[15].cm[cmp[15].cxt * 2]) * p[14] + AsI32(cmp[15].cm[cmp[15].cxt * 2 + 1]) * 64, 16));
    { 16 icm }
    if newb then cmp[16].c := Find(cmp[16], 16, h[16] + AsU32(16 * c8));
    cmp[16].cxt := cmp[16].ht[cmp[16].c + LongWord(hmap4 and 15)];
    p[16] := Stretch(cmp[16].cm[cmp[16].cxt] shr 8);
    { 17 isse }
    if newb then cmp[17].c := Find(cmp[17], 20, h[17] + AsU32(16 * c8));
    cmp[17].cxt := cmp[17].ht[cmp[17].c + LongWord(hmap4 and 15)];
    p[17] := Clamp2k(SarLongint(AsI32(cmp[17].cm[cmp[17].cxt * 2]) * p[16] + AsI32(cmp[17].cm[cmp[17].cxt * 2 + 1]) * 64, 16));
    { 18 mix }
    cmp[18].cxt := ((h[18] + LongWord(c8 and 255)) and 255) * 18;
    p[18] := Clamp2k(SarLongint(pza_mix_dot(PLongInt(@cmp[18].cm[cmp[18].cxt]), @p[0], 18), 8));
    { 19 mix }
    cmp[19].cxt := ((h[19] + LongWord(c8 and 255)) and 65535) * 19;
    p[19] := Clamp2k(SarLongint(pza_mix_dot(PLongInt(@cmp[19].cm[cmp[19].cxt]), @p[0], 19), 8));
    { 20 mix2 }
    cmp[20].cxt := (h[20] + LongWord(c8 and 255)) and 255;
    w := cmp[20].a16[cmp[20].cxt];
    p[20] := SarLongint(w * p[19] + (65536 - w) * p[18], 16);
    { 21 sse }
    cmp[21].cxt := (h[21] + LongWord(c8)) * 32;
    pq := p[20] + 992;
    if pq < 0 then pq := 0;
    if pq > 1983 then pq := 1983;
    wt := pq and 63;
    pq := pq shr 6;
    cmp[21].cxt := cmp[21].cxt + LongWord(pq);
    p[21] := Stretch(LongInt(((cmp[21].cm[cmp[21].cxt and 16777215] shr 10) * LongWord(64 - wt) +
                       (cmp[21].cm[(cmp[21].cxt + 1) and 16777215] shr 10) * LongWord(wt)) shr 13));
    cmp[21].cxt := cmp[21].cxt + LongWord(wt shr 5);
    { 22 mix2 }
    cmp[22].cxt := (h[22] + LongWord(c8 and 255)) and 0;
    w := cmp[22].a16[cmp[22].cxt];
    p[22] := SarLongint(w * p[21] + (65536 - w) * p[20], 16);
    Result := Squash(p[22]);
  end;
end;

procedure SpecUpdate_M5B4BINARY(md: TModel; y: LongInt);
var i, err, w: LongInt; pn, k: LongWord;
begin
  with md do begin
    { 0 icm }
    k := cmp[0].c + LongWord(hmap4 and 15);
    cmp[0].ht[k] := StNext(cmp[0].ht[k], y);
    pn := cmp[0].cm[cmp[0].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[0].cm[cmp[0].cxt] := pn;
    { 1 isse }
    err := y * 32767 - Squash(p[1]);
    cmp[1].cm[cmp[1].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2]) + SarLongint(err * p[0] + (1 shl 12), 13)));
    cmp[1].cm[cmp[1].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)] := StNext(cmp[1].cxt, y);
    { 2 cm }
    Train(cmp[2], y);
    { 3 icm }
    k := cmp[3].c + LongWord(hmap4 and 15);
    cmp[3].ht[k] := StNext(cmp[3].ht[k], y);
    pn := cmp[3].cm[cmp[3].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[3].cm[cmp[3].cxt] := pn;
    { 4 isse }
    err := y * 32767 - Squash(p[4]);
    cmp[4].cm[cmp[4].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[4].cm[cmp[4].cxt * 2]) + SarLongint(err * p[3] + (1 shl 12), 13)));
    cmp[4].cm[cmp[4].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[4].cm[cmp[4].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[4].ht[cmp[4].c + LongWord(hmap4 and 15)] := StNext(cmp[4].cxt, y);
    { 5 isse }
    err := y * 32767 - Squash(p[5]);
    cmp[5].cm[cmp[5].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[5].cm[cmp[5].cxt * 2]) + SarLongint(err * p[4] + (1 shl 12), 13)));
    cmp[5].cm[cmp[5].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[5].cm[cmp[5].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)] := StNext(cmp[5].cxt, y);
    { 6 isse }
    err := y * 32767 - Squash(p[6]);
    cmp[6].cm[cmp[6].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[6].cm[cmp[6].cxt * 2]) + SarLongint(err * p[5] + (1 shl 12), 13)));
    cmp[6].cm[cmp[6].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[6].cm[cmp[6].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[6].ht[cmp[6].c + LongWord(hmap4 and 15)] := StNext(cmp[6].cxt, y);
    { 7 isse }
    err := y * 32767 - Squash(p[7]);
    cmp[7].cm[cmp[7].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[7].cm[cmp[7].cxt * 2]) + SarLongint(err * p[6] + (1 shl 12), 13)));
    cmp[7].cm[cmp[7].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[7].cm[cmp[7].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[7].ht[cmp[7].c + LongWord(hmap4 and 15)] := StNext(cmp[7].cxt, y);
    { 8 isse }
    err := y * 32767 - Squash(p[8]);
    cmp[8].cm[cmp[8].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[8].cm[cmp[8].cxt * 2]) + SarLongint(err * p[7] + (1 shl 12), 13)));
    cmp[8].cm[cmp[8].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[8].cm[cmp[8].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[8].ht[cmp[8].c + LongWord(hmap4 and 15)] := StNext(cmp[8].cxt, y);
    { 9 isse }
    err := y * 32767 - Squash(p[9]);
    cmp[9].cm[cmp[9].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[9].cm[cmp[9].cxt * 2]) + SarLongint(err * p[8] + (1 shl 12), 13)));
    cmp[9].cm[cmp[9].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[9].cm[cmp[9].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[9].ht[cmp[9].c + LongWord(hmap4 and 15)] := StNext(cmp[9].cxt, y);
    { 10 isse }
    err := y * 32767 - Squash(p[10]);
    cmp[10].cm[cmp[10].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[10].cm[cmp[10].cxt * 2]) + SarLongint(err * p[9] + (1 shl 12), 13)));
    cmp[10].cm[cmp[10].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[10].cm[cmp[10].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[10].ht[cmp[10].c + LongWord(hmap4 and 15)] := StNext(cmp[10].cxt, y);
    { 11 match }
    with cmp[11] do begin
      if LongInt(c) <> y then a := 0;
      ht[limit and 16777215] := Byte(ht[limit and 16777215] + ht[limit and 16777215] + y);
      Inc(cxt);
      if cxt = 8 then begin
        cxt := 0;
        limit := (limit + 1) and 16777215;
        if a = 0 then begin
          b := limit - cm[h[11] and 4194303];
          if (b and 16777215) <> 0 then
            while (a < 255) and (ht[(limit - a - 1) and 16777215] = ht[(limit - a - b - 1) and 16777215]) do
              Inc(a);
        end else if a < 255 then Inc(a);
        cm[h[11] and 4194303] := limit;
      end;
    end;
    { 12 icm }
    k := cmp[12].c + LongWord(hmap4 and 15);
    cmp[12].ht[k] := StNext(cmp[12].ht[k], y);
    pn := cmp[12].cm[cmp[12].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[12].cm[cmp[12].cxt] := pn;
    { 13 isse }
    err := y * 32767 - Squash(p[13]);
    cmp[13].cm[cmp[13].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[13].cm[cmp[13].cxt * 2]) + SarLongint(err * p[12] + (1 shl 12), 13)));
    cmp[13].cm[cmp[13].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[13].cm[cmp[13].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[13].ht[cmp[13].c + LongWord(hmap4 and 15)] := StNext(cmp[13].cxt, y);
    { 14 icm }
    k := cmp[14].c + LongWord(hmap4 and 15);
    cmp[14].ht[k] := StNext(cmp[14].ht[k], y);
    pn := cmp[14].cm[cmp[14].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[14].cm[cmp[14].cxt] := pn;
    { 15 isse }
    err := y * 32767 - Squash(p[15]);
    cmp[15].cm[cmp[15].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[15].cm[cmp[15].cxt * 2]) + SarLongint(err * p[14] + (1 shl 12), 13)));
    cmp[15].cm[cmp[15].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[15].cm[cmp[15].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[15].ht[cmp[15].c + LongWord(hmap4 and 15)] := StNext(cmp[15].cxt, y);
    { 16 icm }
    k := cmp[16].c + LongWord(hmap4 and 15);
    cmp[16].ht[k] := StNext(cmp[16].ht[k], y);
    pn := cmp[16].cm[cmp[16].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[16].cm[cmp[16].cxt] := pn;
    { 17 isse }
    err := y * 32767 - Squash(p[17]);
    cmp[17].cm[cmp[17].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[17].cm[cmp[17].cxt * 2]) + SarLongint(err * p[16] + (1 shl 12), 13)));
    cmp[17].cm[cmp[17].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[17].cm[cmp[17].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[17].ht[cmp[17].c + LongWord(hmap4 and 15)] := StNext(cmp[17].cxt, y);
    { 18 mix }
    err := SarLongint((y * 32767 - Squash(p[18])) * 24, 4);
    pza_mix_train(PLongInt(@cmp[18].cm[cmp[18].cxt]), @p[0], 18, err);
    { 19 mix }
    err := SarLongint((y * 32767 - Squash(p[19])) * 24, 4);
    pza_mix_train(PLongInt(@cmp[19].cm[cmp[19].cxt]), @p[0], 19, err);
    { 20 mix2 }
    err := SarLongint((y * 32767 - Squash(p[20])) * 24, 5);
    w := cmp[20].a16[cmp[20].cxt];
    w := w + SarLongint(err * (p[19] - p[18]) + (1 shl 12), 13);
    if w < 0 then w := 0;
    if w > 65535 then w := 65535;
    cmp[20].a16[cmp[20].cxt] := w;
    { 21 sse }
    Train(cmp[21], y);
    { 22 mix2 }
    err := SarLongint((y * 32767 - Squash(p[22])) * 24, 5);
    w := cmp[22].a16[cmp[22].cxt];
    w := w + SarLongint(err * (p[21] - p[20]) + (1 shl 12), 13);
    if w < 0 then w := 0;
    if w > 65535 then w := 65535;
    cmp[22].a16[cmp[22].cxt] := w;
    EndBit(y);
  end;
end;

procedure SpecRun_M5B4TEXT(md: TModel; input: LongWord);
label L34, L42, L58;
var ra, rb, rc, rd, t: LongWord; rf: Boolean;
begin
  with md do begin
    ra := input; rb := b; rc := c; rd := d; rf := f;
    Dec(rc); { 0: op 18 }
    mm[rc and 65535] := Byte(ra); { 1: op 104 }
    ra := ra + LongWord(255); { 2: op 135 }
    rd := ra; { 4: op 88 }
    hm[rd and 511] := rc; { 5: op 114 }
    ra := mm[rc and 65535]; { 6: op 69 }
    ra := ra and LongWord(223); { 7: op 175 }
    ra := ra - LongWord(65); { 9: op 143 }
    ra := ra and LongWord(255); { 11: op 175 }
    rf := ra < LongWord(26); { 13: op 231 }
    if not rf then goto L34; { 15: op 47 }
    rd := LongWord(0); { 17: op 95 }
    ra := hm[rd and 511]; { 19: op 70 }
    ra := ra * LongWord(20); { 20: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 22: op 133 }
    Inc(ra); { 23: op 1 }
    hm[rd and 511] := ra; { 24: op 112 }
    Inc(rd); { 25: op 25 }
    ra := hm[rd and 511]; { 26: op 70 }
    ra := ra * LongWord(20); { 27: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 29: op 133 }
    Inc(ra); { 30: op 1 }
    hm[rd and 511] := ra; { 31: op 112 }
    goto L42; { 32: op 63 }
    L34: rd := LongWord(0); { 34: op 95 }
    ra := hm[rd and 511]; { 36: op 70 }
    Inc(rd); { 37: op 25 }
    hm[rd and 511] := ra; { 38: op 112 }
    rd := LongWord(0); { 39: op 95 }
    hm[rd and 511] := 0; { 41: op 52 }
    L42: rd := LongWord(2); { 42: op 95 }
    hm[rd and 511] := 0; { 44: op 52 }
    ra := LongWord(255); { 45: op 71 }
    ra := ra + LongWord(10); { 47: op 135 }
    rd := ra; { 49: op 88 }
    ra := hm[rd and 511]; { 50: op 70 }
    ra := ra - rc; { 51: op 138 }
    rf := ra > LongWord(255); { 52: op 239 }
    if not rf then goto L58; { 54: op 47 }
    ra := LongWord(255); { 56: op 71 }
    L58: rd := LongWord(2); { 58: op 95 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 60: op 60 }
    rb := rc; { 61: op 74 }
    ra := mm[rb and 65535]; { 62: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 63: op 60 }
    rd := LongWord(2); { 64: op 95 }
    rb := rc; { 66: op 74 }
    ra := hm[rd and 511]; { 67: op 70 }
    Inc(rd); { 68: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 69: op 59 }
    hm[rd and 511] := ra; { 70: op 112 }
    rd := LongWord(4); { 71: op 95 }
    hm[rd and 511] := 0; { 73: op 52 }
    rd := LongWord(5); { 74: op 95 }
    hm[rd and 511] := 0; { 76: op 52 }
    rd := LongWord(5); { 77: op 95 }
    rb := rc; { 79: op 74 }
    ra := hm[rd and 511]; { 80: op 70 }
    Inc(rd); { 81: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 82: op 59 }
    Inc(rb); { 83: op 9 }
    hm[rd and 511] := ra; { 84: op 112 }
    Inc(rd); { 85: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 86: op 59 }
    Inc(rb); { 87: op 9 }
    hm[rd and 511] := ra; { 88: op 112 }
    Inc(rd); { 89: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 90: op 59 }
    Inc(rb); { 91: op 9 }
    hm[rd and 511] := ra; { 92: op 112 }
    Inc(rd); { 93: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 94: op 59 }
    Inc(rb); { 95: op 9 }
    hm[rd and 511] := ra; { 96: op 112 }
    Inc(rd); { 97: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 98: op 59 }
    Inc(rb); { 99: op 9 }
    hm[rd and 511] := ra; { 100: op 112 }
    Inc(rd); { 101: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 102: op 59 }
    Inc(rb); { 103: op 9 }
    hm[rd and 511] := ra; { 104: op 112 }
    Inc(rd); { 105: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 106: op 59 }
    Inc(rb); { 107: op 9 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 108: op 59 }
    hm[rd and 511] := ra; { 109: op 112 }
    rd := LongWord(13); { 110: op 95 }
    ra := hm[rd and 511]; { 112: op 70 }
    ra := ra * LongWord(24); { 113: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 115: op 133 }
    Inc(ra); { 116: op 1 }
    hm[rd and 511] := ra; { 117: op 112 }
    rd := LongWord(14); { 118: op 95 }
    hm[rd and 511] := 0; { 120: op 52 }
    ra := rc; { 121: op 66 }
    ra := ra and LongWord(1); { 122: op 175 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 124: op 60 }
    rb := rc; { 125: op 74 }
    Inc(rb); { 126: op 9 }
    ra := mm[rb and 65535]; { 127: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 128: op 60 }
    rd := LongWord(14); { 129: op 95 }
    rb := rc; { 131: op 74 }
    ra := hm[rd and 511]; { 132: op 70 }
    Inc(rd); { 133: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 134: op 59 }
    hm[rd and 511] := ra; { 135: op 112 }
    rd := LongWord(16); { 136: op 95 }
    hm[rd and 511] := 0; { 138: op 52 }
    ra := rc; { 139: op 66 }
    if LongWord(3) <> 0 then ra := ra mod LongWord(3) else ra := 0; { 140: op 167 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 142: op 60 }
    rb := rc; { 143: op 74 }
    Inc(rb); { 144: op 9 }
    Inc(rb); { 145: op 9 }
    ra := mm[rb and 65535]; { 146: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 147: op 60 }
    rd := LongWord(16); { 148: op 95 }
    rb := rc; { 150: op 74 }
    ra := hm[rd and 511]; { 151: op 70 }
    Inc(rd); { 152: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 153: op 59 }
    hm[rd and 511] := ra; { 154: op 112 }
    rd := LongWord(18); { 155: op 95 }
    hm[rd and 511] := 0; { 157: op 52 }
    ra := rc; { 158: op 66 }
    ra := ra and LongWord(3); { 159: op 175 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 161: op 60 }
    rb := rc; { 162: op 74 }
    Inc(rb); { 163: op 9 }
    Inc(rb); { 164: op 9 }
    Inc(rb); { 165: op 9 }
    ra := mm[rb and 65535]; { 166: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 167: op 60 }
    rd := LongWord(18); { 168: op 95 }
    rb := rc; { 170: op 74 }
    ra := hm[rd and 511]; { 171: op 70 }
    Inc(rd); { 172: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 173: op 59 }
    hm[rd and 511] := ra; { 174: op 112 }
    rd := LongWord(21); { 175: op 95 }
    hm[rd and 511] := 0; { 177: op 52 }
    rb := rc; { 178: op 74 }
    ra := 0; { 179: op 4 }
    ra := ra shl (LongWord(8) and 31); { 180: op 207 }
    ra := ra + LongWord(mm[rb and 65535]); { 182: op 132 }
    ra := ra shl (LongWord(8) and 31); { 183: op 207 }
    hm[rd and 511] := ra; { 185: op 112 }
    rd := LongWord(23); { 186: op 95 }
    hm[rd and 511] := 0; { 188: op 52 }
    rb := rc; { 189: op 74 }
    ra := 0; { 190: op 4 }
    ra := ra shl (LongWord(8) and 31); { 191: op 207 }
    ra := ra + LongWord(mm[rb and 65535]); { 193: op 132 }
    Inc(rb); { 194: op 9 }
    ra := ra shl (LongWord(8) and 31); { 195: op 207 }
    ra := ra + LongWord(mm[rb and 65535]); { 197: op 132 }
    ra := ra shr (LongWord(5) and 31); { 198: op 215 }
    ra := ra shl (LongWord(8) and 31); { 200: op 207 }
    hm[rd and 511] := ra; { 202: op 112 }
    begin a := ra; b := rb; c := rc; d := rd; f := rf; Exit; end; { 203: op 56 }
    ZFail('ZPAQL execution error');
  end;
end;

function SpecPredict_M5B4TEXT(md: TModel): LongInt;
var w, pq, wt: LongInt; newb: Boolean;
begin
  with md do begin
    newb := (c8 = 1) or ((c8 and $F0) = 16);
    { 0 icm }
    if newb then cmp[0].c := Find(cmp[0], 20, h[0] + AsU32(16 * c8));
    cmp[0].cxt := cmp[0].ht[cmp[0].c + LongWord(hmap4 and 15)];
    p[0] := Stretch(cmp[0].cm[cmp[0].cxt] shr 8);
    { 1 isse }
    if newb then cmp[1].c := Find(cmp[1], 20, h[1] + AsU32(16 * c8));
    cmp[1].cxt := cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)];
    p[1] := Clamp2k(SarLongint(AsI32(cmp[1].cm[cmp[1].cxt * 2]) * p[0] + AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) * 64, 16));
    { 2 icm }
    if newb then cmp[2].c := Find(cmp[2], 19, h[2] + AsU32(16 * c8));
    cmp[2].cxt := cmp[2].ht[cmp[2].c + LongWord(hmap4 and 15)];
    p[2] := Stretch(cmp[2].cm[cmp[2].cxt] shr 8);
    { 3 isse }
    if newb then cmp[3].c := Find(cmp[3], 20, h[3] + AsU32(16 * c8));
    cmp[3].cxt := cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)];
    p[3] := Clamp2k(SarLongint(AsI32(cmp[3].cm[cmp[3].cxt * 2]) * p[2] + AsI32(cmp[3].cm[cmp[3].cxt * 2 + 1]) * 64, 16));
    { 4 cm }
    cmp[4].cxt := h[4] xor LongWord(hmap4);
    p[4] := Stretch(cmp[4].cm[cmp[4].cxt and 511] shr 17);
    { 5 icm }
    if newb then cmp[5].c := Find(cmp[5], 7, h[5] + AsU32(16 * c8));
    cmp[5].cxt := cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)];
    p[5] := Stretch(cmp[5].cm[cmp[5].cxt] shr 8);
    { 6 isse }
    if newb then cmp[6].c := Find(cmp[6], 13, h[6] + AsU32(16 * c8));
    cmp[6].cxt := cmp[6].ht[cmp[6].c + LongWord(hmap4 and 15)];
    p[6] := Clamp2k(SarLongint(AsI32(cmp[6].cm[cmp[6].cxt * 2]) * p[5] + AsI32(cmp[6].cm[cmp[6].cxt * 2 + 1]) * 64, 16));
    { 7 isse }
    if newb then cmp[7].c := Find(cmp[7], 19, h[7] + AsU32(16 * c8));
    cmp[7].cxt := cmp[7].ht[cmp[7].c + LongWord(hmap4 and 15)];
    p[7] := Clamp2k(SarLongint(AsI32(cmp[7].cm[cmp[7].cxt * 2]) * p[6] + AsI32(cmp[7].cm[cmp[7].cxt * 2 + 1]) * 64, 16));
    { 8 isse }
    if newb then cmp[8].c := Find(cmp[8], 20, h[8] + AsU32(16 * c8));
    cmp[8].cxt := cmp[8].ht[cmp[8].c + LongWord(hmap4 and 15)];
    p[8] := Clamp2k(SarLongint(AsI32(cmp[8].cm[cmp[8].cxt * 2]) * p[7] + AsI32(cmp[8].cm[cmp[8].cxt * 2 + 1]) * 64, 16));
    { 9 isse }
    if newb then cmp[9].c := Find(cmp[9], 20, h[9] + AsU32(16 * c8));
    cmp[9].cxt := cmp[9].ht[cmp[9].c + LongWord(hmap4 and 15)];
    p[9] := Clamp2k(SarLongint(AsI32(cmp[9].cm[cmp[9].cxt * 2]) * p[8] + AsI32(cmp[9].cm[cmp[9].cxt * 2 + 1]) * 64, 16));
    { 10 isse }
    if newb then cmp[10].c := Find(cmp[10], 20, h[10] + AsU32(16 * c8));
    cmp[10].cxt := cmp[10].ht[cmp[10].c + LongWord(hmap4 and 15)];
    p[10] := Clamp2k(SarLongint(AsI32(cmp[10].cm[cmp[10].cxt * 2]) * p[9] + AsI32(cmp[10].cm[cmp[10].cxt * 2 + 1]) * 64, 16));
    { 11 isse }
    if newb then cmp[11].c := Find(cmp[11], 20, h[11] + AsU32(16 * c8));
    cmp[11].cxt := cmp[11].ht[cmp[11].c + LongWord(hmap4 and 15)];
    p[11] := Clamp2k(SarLongint(AsI32(cmp[11].cm[cmp[11].cxt * 2]) * p[10] + AsI32(cmp[11].cm[cmp[11].cxt * 2 + 1]) * 64, 16));
    { 12 isse }
    if newb then cmp[12].c := Find(cmp[12], 20, h[12] + AsU32(16 * c8));
    cmp[12].cxt := cmp[12].ht[cmp[12].c + LongWord(hmap4 and 15)];
    p[12] := Clamp2k(SarLongint(AsI32(cmp[12].cm[cmp[12].cxt * 2]) * p[11] + AsI32(cmp[12].cm[cmp[12].cxt * 2 + 1]) * 64, 16));
    { 13 match }
    if cmp[13].a = 0 then p[13] := 0
    else begin
      cmp[13].c := (cmp[13].ht[(cmp[13].limit - cmp[13].b) and 16777215] shr (7 - cmp[13].cxt)) and 1;
      p[13] := Stretch((Z_SDT2K[cmp[13].a] * (LongInt(cmp[13].c) * -2 + 1)) and 32767);
    end;
    { 14 icm }
    if newb then cmp[14].c := Find(cmp[14], 15, h[14] + AsU32(16 * c8));
    cmp[14].cxt := cmp[14].ht[cmp[14].c + LongWord(hmap4 and 15)];
    p[14] := Stretch(cmp[14].cm[cmp[14].cxt] shr 8);
    { 15 isse }
    if newb then cmp[15].c := Find(cmp[15], 20, h[15] + AsU32(16 * c8));
    cmp[15].cxt := cmp[15].ht[cmp[15].c + LongWord(hmap4 and 15)];
    p[15] := Clamp2k(SarLongint(AsI32(cmp[15].cm[cmp[15].cxt * 2]) * p[14] + AsI32(cmp[15].cm[cmp[15].cxt * 2 + 1]) * 64, 16));
    { 16 icm }
    if newb then cmp[16].c := Find(cmp[16], 15, h[16] + AsU32(16 * c8));
    cmp[16].cxt := cmp[16].ht[cmp[16].c + LongWord(hmap4 and 15)];
    p[16] := Stretch(cmp[16].cm[cmp[16].cxt] shr 8);
    { 17 isse }
    if newb then cmp[17].c := Find(cmp[17], 20, h[17] + AsU32(16 * c8));
    cmp[17].cxt := cmp[17].ht[cmp[17].c + LongWord(hmap4 and 15)];
    p[17] := Clamp2k(SarLongint(AsI32(cmp[17].cm[cmp[17].cxt * 2]) * p[16] + AsI32(cmp[17].cm[cmp[17].cxt * 2 + 1]) * 64, 16));
    { 18 icm }
    if newb then cmp[18].c := Find(cmp[18], 16, h[18] + AsU32(16 * c8));
    cmp[18].cxt := cmp[18].ht[cmp[18].c + LongWord(hmap4 and 15)];
    p[18] := Stretch(cmp[18].cm[cmp[18].cxt] shr 8);
    { 19 isse }
    if newb then cmp[19].c := Find(cmp[19], 20, h[19] + AsU32(16 * c8));
    cmp[19].cxt := cmp[19].ht[cmp[19].c + LongWord(hmap4 and 15)];
    p[19] := Clamp2k(SarLongint(AsI32(cmp[19].cm[cmp[19].cxt * 2]) * p[18] + AsI32(cmp[19].cm[cmp[19].cxt * 2 + 1]) * 64, 16));
    { 20 mix }
    cmp[20].cxt := ((h[20] + LongWord(c8 and 255)) and 255) * 20;
    p[20] := Clamp2k(SarLongint(pza_mix_dot(PLongInt(@cmp[20].cm[cmp[20].cxt]), @p[0], 20), 8));
    { 21 mix }
    cmp[21].cxt := ((h[21] + LongWord(c8 and 255)) and 65535) * 21;
    p[21] := Clamp2k(SarLongint(pza_mix_dot(PLongInt(@cmp[21].cm[cmp[21].cxt]), @p[0], 21), 8));
    { 22 mix2 }
    cmp[22].cxt := (h[22] + LongWord(c8 and 255)) and 255;
    w := cmp[22].a16[cmp[22].cxt];
    p[22] := SarLongint(w * p[21] + (65536 - w) * p[20], 16);
    { 23 sse }
    cmp[23].cxt := (h[23] + LongWord(c8)) * 32;
    pq := p[22] + 992;
    if pq < 0 then pq := 0;
    if pq > 1983 then pq := 1983;
    wt := pq and 63;
    pq := pq shr 6;
    cmp[23].cxt := cmp[23].cxt + LongWord(pq);
    p[23] := Stretch(LongInt(((cmp[23].cm[cmp[23].cxt and 16777215] shr 10) * LongWord(64 - wt) +
                       (cmp[23].cm[(cmp[23].cxt + 1) and 16777215] shr 10) * LongWord(wt)) shr 13));
    cmp[23].cxt := cmp[23].cxt + LongWord(wt shr 5);
    { 24 mix2 }
    cmp[24].cxt := (h[24] + LongWord(c8 and 255)) and 0;
    w := cmp[24].a16[cmp[24].cxt];
    p[24] := SarLongint(w * p[23] + (65536 - w) * p[22], 16);
    Result := Squash(p[24]);
  end;
end;

procedure SpecUpdate_M5B4TEXT(md: TModel; y: LongInt);
var i, err, w: LongInt; pn, k: LongWord;
begin
  with md do begin
    { 0 icm }
    k := cmp[0].c + LongWord(hmap4 and 15);
    cmp[0].ht[k] := StNext(cmp[0].ht[k], y);
    pn := cmp[0].cm[cmp[0].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[0].cm[cmp[0].cxt] := pn;
    { 1 isse }
    err := y * 32767 - Squash(p[1]);
    cmp[1].cm[cmp[1].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2]) + SarLongint(err * p[0] + (1 shl 12), 13)));
    cmp[1].cm[cmp[1].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)] := StNext(cmp[1].cxt, y);
    { 2 icm }
    k := cmp[2].c + LongWord(hmap4 and 15);
    cmp[2].ht[k] := StNext(cmp[2].ht[k], y);
    pn := cmp[2].cm[cmp[2].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[2].cm[cmp[2].cxt] := pn;
    { 3 isse }
    err := y * 32767 - Squash(p[3]);
    cmp[3].cm[cmp[3].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[3].cm[cmp[3].cxt * 2]) + SarLongint(err * p[2] + (1 shl 12), 13)));
    cmp[3].cm[cmp[3].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[3].cm[cmp[3].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)] := StNext(cmp[3].cxt, y);
    { 4 cm }
    Train(cmp[4], y);
    { 5 icm }
    k := cmp[5].c + LongWord(hmap4 and 15);
    cmp[5].ht[k] := StNext(cmp[5].ht[k], y);
    pn := cmp[5].cm[cmp[5].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[5].cm[cmp[5].cxt] := pn;
    { 6 isse }
    err := y * 32767 - Squash(p[6]);
    cmp[6].cm[cmp[6].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[6].cm[cmp[6].cxt * 2]) + SarLongint(err * p[5] + (1 shl 12), 13)));
    cmp[6].cm[cmp[6].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[6].cm[cmp[6].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[6].ht[cmp[6].c + LongWord(hmap4 and 15)] := StNext(cmp[6].cxt, y);
    { 7 isse }
    err := y * 32767 - Squash(p[7]);
    cmp[7].cm[cmp[7].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[7].cm[cmp[7].cxt * 2]) + SarLongint(err * p[6] + (1 shl 12), 13)));
    cmp[7].cm[cmp[7].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[7].cm[cmp[7].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[7].ht[cmp[7].c + LongWord(hmap4 and 15)] := StNext(cmp[7].cxt, y);
    { 8 isse }
    err := y * 32767 - Squash(p[8]);
    cmp[8].cm[cmp[8].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[8].cm[cmp[8].cxt * 2]) + SarLongint(err * p[7] + (1 shl 12), 13)));
    cmp[8].cm[cmp[8].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[8].cm[cmp[8].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[8].ht[cmp[8].c + LongWord(hmap4 and 15)] := StNext(cmp[8].cxt, y);
    { 9 isse }
    err := y * 32767 - Squash(p[9]);
    cmp[9].cm[cmp[9].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[9].cm[cmp[9].cxt * 2]) + SarLongint(err * p[8] + (1 shl 12), 13)));
    cmp[9].cm[cmp[9].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[9].cm[cmp[9].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[9].ht[cmp[9].c + LongWord(hmap4 and 15)] := StNext(cmp[9].cxt, y);
    { 10 isse }
    err := y * 32767 - Squash(p[10]);
    cmp[10].cm[cmp[10].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[10].cm[cmp[10].cxt * 2]) + SarLongint(err * p[9] + (1 shl 12), 13)));
    cmp[10].cm[cmp[10].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[10].cm[cmp[10].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[10].ht[cmp[10].c + LongWord(hmap4 and 15)] := StNext(cmp[10].cxt, y);
    { 11 isse }
    err := y * 32767 - Squash(p[11]);
    cmp[11].cm[cmp[11].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[11].cm[cmp[11].cxt * 2]) + SarLongint(err * p[10] + (1 shl 12), 13)));
    cmp[11].cm[cmp[11].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[11].cm[cmp[11].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[11].ht[cmp[11].c + LongWord(hmap4 and 15)] := StNext(cmp[11].cxt, y);
    { 12 isse }
    err := y * 32767 - Squash(p[12]);
    cmp[12].cm[cmp[12].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[12].cm[cmp[12].cxt * 2]) + SarLongint(err * p[11] + (1 shl 12), 13)));
    cmp[12].cm[cmp[12].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[12].cm[cmp[12].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[12].ht[cmp[12].c + LongWord(hmap4 and 15)] := StNext(cmp[12].cxt, y);
    { 13 match }
    with cmp[13] do begin
      if LongInt(c) <> y then a := 0;
      ht[limit and 16777215] := Byte(ht[limit and 16777215] + ht[limit and 16777215] + y);
      Inc(cxt);
      if cxt = 8 then begin
        cxt := 0;
        limit := (limit + 1) and 16777215;
        if a = 0 then begin
          b := limit - cm[h[13] and 4194303];
          if (b and 16777215) <> 0 then
            while (a < 255) and (ht[(limit - a - 1) and 16777215] = ht[(limit - a - b - 1) and 16777215]) do
              Inc(a);
        end else if a < 255 then Inc(a);
        cm[h[13] and 4194303] := limit;
      end;
    end;
    { 14 icm }
    k := cmp[14].c + LongWord(hmap4 and 15);
    cmp[14].ht[k] := StNext(cmp[14].ht[k], y);
    pn := cmp[14].cm[cmp[14].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[14].cm[cmp[14].cxt] := pn;
    { 15 isse }
    err := y * 32767 - Squash(p[15]);
    cmp[15].cm[cmp[15].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[15].cm[cmp[15].cxt * 2]) + SarLongint(err * p[14] + (1 shl 12), 13)));
    cmp[15].cm[cmp[15].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[15].cm[cmp[15].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[15].ht[cmp[15].c + LongWord(hmap4 and 15)] := StNext(cmp[15].cxt, y);
    { 16 icm }
    k := cmp[16].c + LongWord(hmap4 and 15);
    cmp[16].ht[k] := StNext(cmp[16].ht[k], y);
    pn := cmp[16].cm[cmp[16].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[16].cm[cmp[16].cxt] := pn;
    { 17 isse }
    err := y * 32767 - Squash(p[17]);
    cmp[17].cm[cmp[17].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[17].cm[cmp[17].cxt * 2]) + SarLongint(err * p[16] + (1 shl 12), 13)));
    cmp[17].cm[cmp[17].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[17].cm[cmp[17].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[17].ht[cmp[17].c + LongWord(hmap4 and 15)] := StNext(cmp[17].cxt, y);
    { 18 icm }
    k := cmp[18].c + LongWord(hmap4 and 15);
    cmp[18].ht[k] := StNext(cmp[18].ht[k], y);
    pn := cmp[18].cm[cmp[18].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[18].cm[cmp[18].cxt] := pn;
    { 19 isse }
    err := y * 32767 - Squash(p[19]);
    cmp[19].cm[cmp[19].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[19].cm[cmp[19].cxt * 2]) + SarLongint(err * p[18] + (1 shl 12), 13)));
    cmp[19].cm[cmp[19].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[19].cm[cmp[19].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[19].ht[cmp[19].c + LongWord(hmap4 and 15)] := StNext(cmp[19].cxt, y);
    { 20 mix }
    err := SarLongint((y * 32767 - Squash(p[20])) * 24, 4);
    pza_mix_train(PLongInt(@cmp[20].cm[cmp[20].cxt]), @p[0], 20, err);
    { 21 mix }
    err := SarLongint((y * 32767 - Squash(p[21])) * 24, 4);
    pza_mix_train(PLongInt(@cmp[21].cm[cmp[21].cxt]), @p[0], 21, err);
    { 22 mix2 }
    err := SarLongint((y * 32767 - Squash(p[22])) * 24, 5);
    w := cmp[22].a16[cmp[22].cxt];
    w := w + SarLongint(err * (p[21] - p[20]) + (1 shl 12), 13);
    if w < 0 then w := 0;
    if w > 65535 then w := 65535;
    cmp[22].a16[cmp[22].cxt] := w;
    { 23 sse }
    Train(cmp[23], y);
    { 24 mix2 }
    err := SarLongint((y * 32767 - Squash(p[24])) * 24, 5);
    w := cmp[24].a16[cmp[24].cxt];
    w := w + SarLongint(err * (p[23] - p[22]) + (1 shl 12), 13);
    if w < 0 then w := 0;
    if w > 65535 then w := 65535;
    cmp[24].a16[cmp[24].cxt] := w;
    EndBit(y);
  end;
end;

procedure SpecRun_M5B6BINARY(md: TModel; input: LongWord);
label L27, L30;
var ra, rb, rc, rd, t: LongWord; rf: Boolean;
begin
  with md do begin
    ra := input; rb := b; rc := c; rd := d; rf := f;
    Dec(rc); { 0: op 18 }
    mm[rc and 65535] := Byte(ra); { 1: op 104 }
    ra := ra + LongWord(255); { 2: op 135 }
    rd := ra; { 4: op 88 }
    hm[rd and 511] := rc; { 5: op 114 }
    ra := mm[rc and 65535]; { 6: op 69 }
    ra := ra and LongWord(223); { 7: op 175 }
    ra := ra - LongWord(65); { 9: op 143 }
    ra := ra and LongWord(255); { 11: op 175 }
    rf := ra < LongWord(26); { 13: op 231 }
    if not rf then goto L27; { 15: op 47 }
    rd := LongWord(0); { 17: op 95 }
    ra := hm[rd and 511]; { 19: op 70 }
    ra := ra * LongWord(20); { 20: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 22: op 133 }
    Inc(ra); { 23: op 1 }
    hm[rd and 511] := ra; { 24: op 112 }
    goto L30; { 25: op 63 }
    L27: rd := LongWord(0); { 27: op 95 }
    hm[rd and 511] := 0; { 29: op 52 }
    L30: rd := LongWord(0); { 30: op 95 }
    rb := rc; { 32: op 74 }
    ra := hm[rd and 511]; { 33: op 70 }
    Inc(rd); { 34: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 35: op 59 }
    hm[rd and 511] := ra; { 36: op 112 }
    rd := LongWord(2); { 37: op 95 }
    hm[rd and 511] := 0; { 39: op 52 }
    rd := LongWord(3); { 40: op 95 }
    hm[rd and 511] := 0; { 42: op 52 }
    rd := LongWord(3); { 43: op 95 }
    rb := rc; { 45: op 74 }
    ra := hm[rd and 511]; { 46: op 70 }
    Inc(rd); { 47: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 48: op 59 }
    Inc(rb); { 49: op 9 }
    hm[rd and 511] := ra; { 50: op 112 }
    Inc(rd); { 51: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 52: op 59 }
    Inc(rb); { 53: op 9 }
    hm[rd and 511] := ra; { 54: op 112 }
    Inc(rd); { 55: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 56: op 59 }
    Inc(rb); { 57: op 9 }
    hm[rd and 511] := ra; { 58: op 112 }
    Inc(rd); { 59: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 60: op 59 }
    Inc(rb); { 61: op 9 }
    hm[rd and 511] := ra; { 62: op 112 }
    Inc(rd); { 63: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 64: op 59 }
    Inc(rb); { 65: op 9 }
    hm[rd and 511] := ra; { 66: op 112 }
    Inc(rd); { 67: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 68: op 59 }
    Inc(rb); { 69: op 9 }
    hm[rd and 511] := ra; { 70: op 112 }
    Inc(rd); { 71: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 72: op 59 }
    Inc(rb); { 73: op 9 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 74: op 59 }
    hm[rd and 511] := ra; { 75: op 112 }
    rd := LongWord(11); { 76: op 95 }
    ra := hm[rd and 511]; { 78: op 70 }
    ra := ra * LongWord(24); { 79: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 81: op 133 }
    Inc(ra); { 82: op 1 }
    hm[rd and 511] := ra; { 83: op 112 }
    rd := LongWord(12); { 84: op 95 }
    hm[rd and 511] := 0; { 86: op 52 }
    ra := rc; { 87: op 66 }
    ra := ra and LongWord(1); { 88: op 175 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 90: op 60 }
    rb := rc; { 91: op 74 }
    Inc(rb); { 92: op 9 }
    ra := mm[rb and 65535]; { 93: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 94: op 60 }
    rd := LongWord(12); { 95: op 95 }
    rb := rc; { 97: op 74 }
    ra := hm[rd and 511]; { 98: op 70 }
    Inc(rd); { 99: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 100: op 59 }
    hm[rd and 511] := ra; { 101: op 112 }
    rd := LongWord(14); { 102: op 95 }
    hm[rd and 511] := 0; { 104: op 52 }
    ra := rc; { 105: op 66 }
    if LongWord(3) <> 0 then ra := ra mod LongWord(3) else ra := 0; { 106: op 167 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 108: op 60 }
    rb := rc; { 109: op 74 }
    Inc(rb); { 110: op 9 }
    Inc(rb); { 111: op 9 }
    ra := mm[rb and 65535]; { 112: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 113: op 60 }
    rd := LongWord(14); { 114: op 95 }
    rb := rc; { 116: op 74 }
    ra := hm[rd and 511]; { 117: op 70 }
    Inc(rd); { 118: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 119: op 59 }
    hm[rd and 511] := ra; { 120: op 112 }
    rd := LongWord(16); { 121: op 95 }
    hm[rd and 511] := 0; { 123: op 52 }
    ra := rc; { 124: op 66 }
    ra := ra and LongWord(3); { 125: op 175 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 127: op 60 }
    rb := rc; { 128: op 74 }
    Inc(rb); { 129: op 9 }
    Inc(rb); { 130: op 9 }
    Inc(rb); { 131: op 9 }
    ra := mm[rb and 65535]; { 132: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 133: op 60 }
    rd := LongWord(16); { 134: op 95 }
    rb := rc; { 136: op 74 }
    ra := hm[rd and 511]; { 137: op 70 }
    Inc(rd); { 138: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 139: op 59 }
    hm[rd and 511] := ra; { 140: op 112 }
    rd := LongWord(19); { 141: op 95 }
    hm[rd and 511] := 0; { 143: op 52 }
    rb := rc; { 144: op 74 }
    ra := 0; { 145: op 4 }
    ra := ra shl (LongWord(8) and 31); { 146: op 207 }
    ra := ra + LongWord(mm[rb and 65535]); { 148: op 132 }
    ra := ra shl (LongWord(8) and 31); { 149: op 207 }
    hm[rd and 511] := ra; { 151: op 112 }
    rd := LongWord(21); { 152: op 95 }
    hm[rd and 511] := 0; { 154: op 52 }
    rb := rc; { 155: op 74 }
    ra := 0; { 156: op 4 }
    ra := ra shl (LongWord(8) and 31); { 157: op 207 }
    ra := ra + LongWord(mm[rb and 65535]); { 159: op 132 }
    Inc(rb); { 160: op 9 }
    ra := ra shl (LongWord(8) and 31); { 161: op 207 }
    ra := ra + LongWord(mm[rb and 65535]); { 163: op 132 }
    ra := ra shr (LongWord(5) and 31); { 164: op 215 }
    ra := ra shl (LongWord(8) and 31); { 166: op 207 }
    hm[rd and 511] := ra; { 168: op 112 }
    begin a := ra; b := rb; c := rc; d := rd; f := rf; Exit; end; { 169: op 56 }
    ZFail('ZPAQL execution error');
  end;
end;

function SpecPredict_M5B6BINARY(md: TModel): LongInt;
var w, pq, wt: LongInt; newb: Boolean;
begin
  with md do begin
    newb := (c8 = 1) or ((c8 and $F0) = 16);
    { 0 icm }
    if newb then cmp[0].c := Find(cmp[0], 22, h[0] + AsU32(16 * c8));
    cmp[0].cxt := cmp[0].ht[cmp[0].c + LongWord(hmap4 and 15)];
    p[0] := Stretch(cmp[0].cm[cmp[0].cxt] shr 8);
    { 1 isse }
    if newb then cmp[1].c := Find(cmp[1], 22, h[1] + AsU32(16 * c8));
    cmp[1].cxt := cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)];
    p[1] := Clamp2k(SarLongint(AsI32(cmp[1].cm[cmp[1].cxt * 2]) * p[0] + AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) * 64, 16));
    { 2 cm }
    cmp[2].cxt := h[2] xor LongWord(hmap4);
    p[2] := Stretch(cmp[2].cm[cmp[2].cxt and 511] shr 17);
    { 3 icm }
    if newb then cmp[3].c := Find(cmp[3], 7, h[3] + AsU32(16 * c8));
    cmp[3].cxt := cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)];
    p[3] := Stretch(cmp[3].cm[cmp[3].cxt] shr 8);
    { 4 isse }
    if newb then cmp[4].c := Find(cmp[4], 13, h[4] + AsU32(16 * c8));
    cmp[4].cxt := cmp[4].ht[cmp[4].c + LongWord(hmap4 and 15)];
    p[4] := Clamp2k(SarLongint(AsI32(cmp[4].cm[cmp[4].cxt * 2]) * p[3] + AsI32(cmp[4].cm[cmp[4].cxt * 2 + 1]) * 64, 16));
    { 5 isse }
    if newb then cmp[5].c := Find(cmp[5], 19, h[5] + AsU32(16 * c8));
    cmp[5].cxt := cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)];
    p[5] := Clamp2k(SarLongint(AsI32(cmp[5].cm[cmp[5].cxt * 2]) * p[4] + AsI32(cmp[5].cm[cmp[5].cxt * 2 + 1]) * 64, 16));
    { 6 isse }
    if newb then cmp[6].c := Find(cmp[6], 22, h[6] + AsU32(16 * c8));
    cmp[6].cxt := cmp[6].ht[cmp[6].c + LongWord(hmap4 and 15)];
    p[6] := Clamp2k(SarLongint(AsI32(cmp[6].cm[cmp[6].cxt * 2]) * p[5] + AsI32(cmp[6].cm[cmp[6].cxt * 2 + 1]) * 64, 16));
    { 7 isse }
    if newb then cmp[7].c := Find(cmp[7], 22, h[7] + AsU32(16 * c8));
    cmp[7].cxt := cmp[7].ht[cmp[7].c + LongWord(hmap4 and 15)];
    p[7] := Clamp2k(SarLongint(AsI32(cmp[7].cm[cmp[7].cxt * 2]) * p[6] + AsI32(cmp[7].cm[cmp[7].cxt * 2 + 1]) * 64, 16));
    { 8 isse }
    if newb then cmp[8].c := Find(cmp[8], 22, h[8] + AsU32(16 * c8));
    cmp[8].cxt := cmp[8].ht[cmp[8].c + LongWord(hmap4 and 15)];
    p[8] := Clamp2k(SarLongint(AsI32(cmp[8].cm[cmp[8].cxt * 2]) * p[7] + AsI32(cmp[8].cm[cmp[8].cxt * 2 + 1]) * 64, 16));
    { 9 isse }
    if newb then cmp[9].c := Find(cmp[9], 22, h[9] + AsU32(16 * c8));
    cmp[9].cxt := cmp[9].ht[cmp[9].c + LongWord(hmap4 and 15)];
    p[9] := Clamp2k(SarLongint(AsI32(cmp[9].cm[cmp[9].cxt * 2]) * p[8] + AsI32(cmp[9].cm[cmp[9].cxt * 2 + 1]) * 64, 16));
    { 10 isse }
    if newb then cmp[10].c := Find(cmp[10], 22, h[10] + AsU32(16 * c8));
    cmp[10].cxt := cmp[10].ht[cmp[10].c + LongWord(hmap4 and 15)];
    p[10] := Clamp2k(SarLongint(AsI32(cmp[10].cm[cmp[10].cxt * 2]) * p[9] + AsI32(cmp[10].cm[cmp[10].cxt * 2 + 1]) * 64, 16));
    { 11 match }
    if cmp[11].a = 0 then p[11] := 0
    else begin
      cmp[11].c := (cmp[11].ht[(cmp[11].limit - cmp[11].b) and 67108863] shr (7 - cmp[11].cxt)) and 1;
      p[11] := Stretch((Z_SDT2K[cmp[11].a] * (LongInt(cmp[11].c) * -2 + 1)) and 32767);
    end;
    { 12 icm }
    if newb then cmp[12].c := Find(cmp[12], 15, h[12] + AsU32(16 * c8));
    cmp[12].cxt := cmp[12].ht[cmp[12].c + LongWord(hmap4 and 15)];
    p[12] := Stretch(cmp[12].cm[cmp[12].cxt] shr 8);
    { 13 isse }
    if newb then cmp[13].c := Find(cmp[13], 21, h[13] + AsU32(16 * c8));
    cmp[13].cxt := cmp[13].ht[cmp[13].c + LongWord(hmap4 and 15)];
    p[13] := Clamp2k(SarLongint(AsI32(cmp[13].cm[cmp[13].cxt * 2]) * p[12] + AsI32(cmp[13].cm[cmp[13].cxt * 2 + 1]) * 64, 16));
    { 14 icm }
    if newb then cmp[14].c := Find(cmp[14], 15, h[14] + AsU32(16 * c8));
    cmp[14].cxt := cmp[14].ht[cmp[14].c + LongWord(hmap4 and 15)];
    p[14] := Stretch(cmp[14].cm[cmp[14].cxt] shr 8);
    { 15 isse }
    if newb then cmp[15].c := Find(cmp[15], 21, h[15] + AsU32(16 * c8));
    cmp[15].cxt := cmp[15].ht[cmp[15].c + LongWord(hmap4 and 15)];
    p[15] := Clamp2k(SarLongint(AsI32(cmp[15].cm[cmp[15].cxt * 2]) * p[14] + AsI32(cmp[15].cm[cmp[15].cxt * 2 + 1]) * 64, 16));
    { 16 icm }
    if newb then cmp[16].c := Find(cmp[16], 16, h[16] + AsU32(16 * c8));
    cmp[16].cxt := cmp[16].ht[cmp[16].c + LongWord(hmap4 and 15)];
    p[16] := Stretch(cmp[16].cm[cmp[16].cxt] shr 8);
    { 17 isse }
    if newb then cmp[17].c := Find(cmp[17], 22, h[17] + AsU32(16 * c8));
    cmp[17].cxt := cmp[17].ht[cmp[17].c + LongWord(hmap4 and 15)];
    p[17] := Clamp2k(SarLongint(AsI32(cmp[17].cm[cmp[17].cxt * 2]) * p[16] + AsI32(cmp[17].cm[cmp[17].cxt * 2 + 1]) * 64, 16));
    { 18 mix }
    cmp[18].cxt := ((h[18] + LongWord(c8 and 255)) and 255) * 18;
    p[18] := Clamp2k(SarLongint(pza_mix_dot(PLongInt(@cmp[18].cm[cmp[18].cxt]), @p[0], 18), 8));
    { 19 mix }
    cmp[19].cxt := ((h[19] + LongWord(c8 and 255)) and 65535) * 19;
    p[19] := Clamp2k(SarLongint(pza_mix_dot(PLongInt(@cmp[19].cm[cmp[19].cxt]), @p[0], 19), 8));
    { 20 mix2 }
    cmp[20].cxt := (h[20] + LongWord(c8 and 255)) and 255;
    w := cmp[20].a16[cmp[20].cxt];
    p[20] := SarLongint(w * p[19] + (65536 - w) * p[18], 16);
    { 21 sse }
    cmp[21].cxt := (h[21] + LongWord(c8)) * 32;
    pq := p[20] + 992;
    if pq < 0 then pq := 0;
    if pq > 1983 then pq := 1983;
    wt := pq and 63;
    pq := pq shr 6;
    cmp[21].cxt := cmp[21].cxt + LongWord(pq);
    p[21] := Stretch(LongInt(((cmp[21].cm[cmp[21].cxt and 16777215] shr 10) * LongWord(64 - wt) +
                       (cmp[21].cm[(cmp[21].cxt + 1) and 16777215] shr 10) * LongWord(wt)) shr 13));
    cmp[21].cxt := cmp[21].cxt + LongWord(wt shr 5);
    { 22 mix2 }
    cmp[22].cxt := (h[22] + LongWord(c8 and 255)) and 0;
    w := cmp[22].a16[cmp[22].cxt];
    p[22] := SarLongint(w * p[21] + (65536 - w) * p[20], 16);
    Result := Squash(p[22]);
  end;
end;

procedure SpecUpdate_M5B6BINARY(md: TModel; y: LongInt);
var i, err, w: LongInt; pn, k: LongWord;
begin
  with md do begin
    { 0 icm }
    k := cmp[0].c + LongWord(hmap4 and 15);
    cmp[0].ht[k] := StNext(cmp[0].ht[k], y);
    pn := cmp[0].cm[cmp[0].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[0].cm[cmp[0].cxt] := pn;
    { 1 isse }
    err := y * 32767 - Squash(p[1]);
    cmp[1].cm[cmp[1].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2]) + SarLongint(err * p[0] + (1 shl 12), 13)));
    cmp[1].cm[cmp[1].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)] := StNext(cmp[1].cxt, y);
    { 2 cm }
    Train(cmp[2], y);
    { 3 icm }
    k := cmp[3].c + LongWord(hmap4 and 15);
    cmp[3].ht[k] := StNext(cmp[3].ht[k], y);
    pn := cmp[3].cm[cmp[3].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[3].cm[cmp[3].cxt] := pn;
    { 4 isse }
    err := y * 32767 - Squash(p[4]);
    cmp[4].cm[cmp[4].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[4].cm[cmp[4].cxt * 2]) + SarLongint(err * p[3] + (1 shl 12), 13)));
    cmp[4].cm[cmp[4].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[4].cm[cmp[4].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[4].ht[cmp[4].c + LongWord(hmap4 and 15)] := StNext(cmp[4].cxt, y);
    { 5 isse }
    err := y * 32767 - Squash(p[5]);
    cmp[5].cm[cmp[5].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[5].cm[cmp[5].cxt * 2]) + SarLongint(err * p[4] + (1 shl 12), 13)));
    cmp[5].cm[cmp[5].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[5].cm[cmp[5].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)] := StNext(cmp[5].cxt, y);
    { 6 isse }
    err := y * 32767 - Squash(p[6]);
    cmp[6].cm[cmp[6].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[6].cm[cmp[6].cxt * 2]) + SarLongint(err * p[5] + (1 shl 12), 13)));
    cmp[6].cm[cmp[6].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[6].cm[cmp[6].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[6].ht[cmp[6].c + LongWord(hmap4 and 15)] := StNext(cmp[6].cxt, y);
    { 7 isse }
    err := y * 32767 - Squash(p[7]);
    cmp[7].cm[cmp[7].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[7].cm[cmp[7].cxt * 2]) + SarLongint(err * p[6] + (1 shl 12), 13)));
    cmp[7].cm[cmp[7].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[7].cm[cmp[7].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[7].ht[cmp[7].c + LongWord(hmap4 and 15)] := StNext(cmp[7].cxt, y);
    { 8 isse }
    err := y * 32767 - Squash(p[8]);
    cmp[8].cm[cmp[8].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[8].cm[cmp[8].cxt * 2]) + SarLongint(err * p[7] + (1 shl 12), 13)));
    cmp[8].cm[cmp[8].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[8].cm[cmp[8].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[8].ht[cmp[8].c + LongWord(hmap4 and 15)] := StNext(cmp[8].cxt, y);
    { 9 isse }
    err := y * 32767 - Squash(p[9]);
    cmp[9].cm[cmp[9].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[9].cm[cmp[9].cxt * 2]) + SarLongint(err * p[8] + (1 shl 12), 13)));
    cmp[9].cm[cmp[9].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[9].cm[cmp[9].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[9].ht[cmp[9].c + LongWord(hmap4 and 15)] := StNext(cmp[9].cxt, y);
    { 10 isse }
    err := y * 32767 - Squash(p[10]);
    cmp[10].cm[cmp[10].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[10].cm[cmp[10].cxt * 2]) + SarLongint(err * p[9] + (1 shl 12), 13)));
    cmp[10].cm[cmp[10].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[10].cm[cmp[10].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[10].ht[cmp[10].c + LongWord(hmap4 and 15)] := StNext(cmp[10].cxt, y);
    { 11 match }
    with cmp[11] do begin
      if LongInt(c) <> y then a := 0;
      ht[limit and 67108863] := Byte(ht[limit and 67108863] + ht[limit and 67108863] + y);
      Inc(cxt);
      if cxt = 8 then begin
        cxt := 0;
        limit := (limit + 1) and 67108863;
        if a = 0 then begin
          b := limit - cm[h[11] and 16777215];
          if (b and 67108863) <> 0 then
            while (a < 255) and (ht[(limit - a - 1) and 67108863] = ht[(limit - a - b - 1) and 67108863]) do
              Inc(a);
        end else if a < 255 then Inc(a);
        cm[h[11] and 16777215] := limit;
      end;
    end;
    { 12 icm }
    k := cmp[12].c + LongWord(hmap4 and 15);
    cmp[12].ht[k] := StNext(cmp[12].ht[k], y);
    pn := cmp[12].cm[cmp[12].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[12].cm[cmp[12].cxt] := pn;
    { 13 isse }
    err := y * 32767 - Squash(p[13]);
    cmp[13].cm[cmp[13].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[13].cm[cmp[13].cxt * 2]) + SarLongint(err * p[12] + (1 shl 12), 13)));
    cmp[13].cm[cmp[13].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[13].cm[cmp[13].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[13].ht[cmp[13].c + LongWord(hmap4 and 15)] := StNext(cmp[13].cxt, y);
    { 14 icm }
    k := cmp[14].c + LongWord(hmap4 and 15);
    cmp[14].ht[k] := StNext(cmp[14].ht[k], y);
    pn := cmp[14].cm[cmp[14].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[14].cm[cmp[14].cxt] := pn;
    { 15 isse }
    err := y * 32767 - Squash(p[15]);
    cmp[15].cm[cmp[15].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[15].cm[cmp[15].cxt * 2]) + SarLongint(err * p[14] + (1 shl 12), 13)));
    cmp[15].cm[cmp[15].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[15].cm[cmp[15].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[15].ht[cmp[15].c + LongWord(hmap4 and 15)] := StNext(cmp[15].cxt, y);
    { 16 icm }
    k := cmp[16].c + LongWord(hmap4 and 15);
    cmp[16].ht[k] := StNext(cmp[16].ht[k], y);
    pn := cmp[16].cm[cmp[16].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[16].cm[cmp[16].cxt] := pn;
    { 17 isse }
    err := y * 32767 - Squash(p[17]);
    cmp[17].cm[cmp[17].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[17].cm[cmp[17].cxt * 2]) + SarLongint(err * p[16] + (1 shl 12), 13)));
    cmp[17].cm[cmp[17].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[17].cm[cmp[17].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[17].ht[cmp[17].c + LongWord(hmap4 and 15)] := StNext(cmp[17].cxt, y);
    { 18 mix }
    err := SarLongint((y * 32767 - Squash(p[18])) * 24, 4);
    pza_mix_train(PLongInt(@cmp[18].cm[cmp[18].cxt]), @p[0], 18, err);
    { 19 mix }
    err := SarLongint((y * 32767 - Squash(p[19])) * 24, 4);
    pza_mix_train(PLongInt(@cmp[19].cm[cmp[19].cxt]), @p[0], 19, err);
    { 20 mix2 }
    err := SarLongint((y * 32767 - Squash(p[20])) * 24, 5);
    w := cmp[20].a16[cmp[20].cxt];
    w := w + SarLongint(err * (p[19] - p[18]) + (1 shl 12), 13);
    if w < 0 then w := 0;
    if w > 65535 then w := 65535;
    cmp[20].a16[cmp[20].cxt] := w;
    { 21 sse }
    Train(cmp[21], y);
    { 22 mix2 }
    err := SarLongint((y * 32767 - Squash(p[22])) * 24, 5);
    w := cmp[22].a16[cmp[22].cxt];
    w := w + SarLongint(err * (p[21] - p[20]) + (1 shl 12), 13);
    if w < 0 then w := 0;
    if w > 65535 then w := 65535;
    cmp[22].a16[cmp[22].cxt] := w;
    EndBit(y);
  end;
end;

procedure SpecRun_M5B6TEXT(md: TModel; input: LongWord);
label L34, L42, L58;
var ra, rb, rc, rd, t: LongWord; rf: Boolean;
begin
  with md do begin
    ra := input; rb := b; rc := c; rd := d; rf := f;
    Dec(rc); { 0: op 18 }
    mm[rc and 65535] := Byte(ra); { 1: op 104 }
    ra := ra + LongWord(255); { 2: op 135 }
    rd := ra; { 4: op 88 }
    hm[rd and 511] := rc; { 5: op 114 }
    ra := mm[rc and 65535]; { 6: op 69 }
    ra := ra and LongWord(223); { 7: op 175 }
    ra := ra - LongWord(65); { 9: op 143 }
    ra := ra and LongWord(255); { 11: op 175 }
    rf := ra < LongWord(26); { 13: op 231 }
    if not rf then goto L34; { 15: op 47 }
    rd := LongWord(0); { 17: op 95 }
    ra := hm[rd and 511]; { 19: op 70 }
    ra := ra * LongWord(20); { 20: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 22: op 133 }
    Inc(ra); { 23: op 1 }
    hm[rd and 511] := ra; { 24: op 112 }
    Inc(rd); { 25: op 25 }
    ra := hm[rd and 511]; { 26: op 70 }
    ra := ra * LongWord(20); { 27: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 29: op 133 }
    Inc(ra); { 30: op 1 }
    hm[rd and 511] := ra; { 31: op 112 }
    goto L42; { 32: op 63 }
    L34: rd := LongWord(0); { 34: op 95 }
    ra := hm[rd and 511]; { 36: op 70 }
    Inc(rd); { 37: op 25 }
    hm[rd and 511] := ra; { 38: op 112 }
    rd := LongWord(0); { 39: op 95 }
    hm[rd and 511] := 0; { 41: op 52 }
    L42: rd := LongWord(2); { 42: op 95 }
    hm[rd and 511] := 0; { 44: op 52 }
    ra := LongWord(255); { 45: op 71 }
    ra := ra + LongWord(10); { 47: op 135 }
    rd := ra; { 49: op 88 }
    ra := hm[rd and 511]; { 50: op 70 }
    ra := ra - rc; { 51: op 138 }
    rf := ra > LongWord(255); { 52: op 239 }
    if not rf then goto L58; { 54: op 47 }
    ra := LongWord(255); { 56: op 71 }
    L58: rd := LongWord(2); { 58: op 95 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 60: op 60 }
    rb := rc; { 61: op 74 }
    ra := mm[rb and 65535]; { 62: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 63: op 60 }
    rd := LongWord(2); { 64: op 95 }
    rb := rc; { 66: op 74 }
    ra := hm[rd and 511]; { 67: op 70 }
    Inc(rd); { 68: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 69: op 59 }
    hm[rd and 511] := ra; { 70: op 112 }
    rd := LongWord(4); { 71: op 95 }
    hm[rd and 511] := 0; { 73: op 52 }
    rd := LongWord(5); { 74: op 95 }
    hm[rd and 511] := 0; { 76: op 52 }
    rd := LongWord(5); { 77: op 95 }
    rb := rc; { 79: op 74 }
    ra := hm[rd and 511]; { 80: op 70 }
    Inc(rd); { 81: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 82: op 59 }
    Inc(rb); { 83: op 9 }
    hm[rd and 511] := ra; { 84: op 112 }
    Inc(rd); { 85: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 86: op 59 }
    Inc(rb); { 87: op 9 }
    hm[rd and 511] := ra; { 88: op 112 }
    Inc(rd); { 89: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 90: op 59 }
    Inc(rb); { 91: op 9 }
    hm[rd and 511] := ra; { 92: op 112 }
    Inc(rd); { 93: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 94: op 59 }
    Inc(rb); { 95: op 9 }
    hm[rd and 511] := ra; { 96: op 112 }
    Inc(rd); { 97: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 98: op 59 }
    Inc(rb); { 99: op 9 }
    hm[rd and 511] := ra; { 100: op 112 }
    Inc(rd); { 101: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 102: op 59 }
    Inc(rb); { 103: op 9 }
    hm[rd and 511] := ra; { 104: op 112 }
    Inc(rd); { 105: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 106: op 59 }
    Inc(rb); { 107: op 9 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 108: op 59 }
    hm[rd and 511] := ra; { 109: op 112 }
    rd := LongWord(13); { 110: op 95 }
    ra := hm[rd and 511]; { 112: op 70 }
    ra := ra * LongWord(24); { 113: op 151 }
    ra := ra + LongWord(mm[rc and 65535]); { 115: op 133 }
    Inc(ra); { 116: op 1 }
    hm[rd and 511] := ra; { 117: op 112 }
    rd := LongWord(14); { 118: op 95 }
    hm[rd and 511] := 0; { 120: op 52 }
    ra := rc; { 121: op 66 }
    ra := ra and LongWord(1); { 122: op 175 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 124: op 60 }
    rb := rc; { 125: op 74 }
    Inc(rb); { 126: op 9 }
    ra := mm[rb and 65535]; { 127: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 128: op 60 }
    rd := LongWord(14); { 129: op 95 }
    rb := rc; { 131: op 74 }
    ra := hm[rd and 511]; { 132: op 70 }
    Inc(rd); { 133: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 134: op 59 }
    hm[rd and 511] := ra; { 135: op 112 }
    rd := LongWord(16); { 136: op 95 }
    hm[rd and 511] := 0; { 138: op 52 }
    ra := rc; { 139: op 66 }
    if LongWord(3) <> 0 then ra := ra mod LongWord(3) else ra := 0; { 140: op 167 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 142: op 60 }
    rb := rc; { 143: op 74 }
    Inc(rb); { 144: op 9 }
    Inc(rb); { 145: op 9 }
    ra := mm[rb and 65535]; { 146: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 147: op 60 }
    rd := LongWord(16); { 148: op 95 }
    rb := rc; { 150: op 74 }
    ra := hm[rd and 511]; { 151: op 70 }
    Inc(rd); { 152: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 153: op 59 }
    hm[rd and 511] := ra; { 154: op 112 }
    rd := LongWord(18); { 155: op 95 }
    hm[rd and 511] := 0; { 157: op 52 }
    ra := rc; { 158: op 66 }
    ra := ra and LongWord(3); { 159: op 175 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 161: op 60 }
    rb := rc; { 162: op 74 }
    Inc(rb); { 163: op 9 }
    Inc(rb); { 164: op 9 }
    Inc(rb); { 165: op 9 }
    ra := mm[rb and 65535]; { 166: op 68 }
    hm[rd and 511] := (hm[rd and 511] + ra + 512) * 773; { 167: op 60 }
    rd := LongWord(18); { 168: op 95 }
    rb := rc; { 170: op 74 }
    ra := hm[rd and 511]; { 171: op 70 }
    Inc(rd); { 172: op 25 }
    ra := (ra + mm[rb and 65535] + 512) * 773; { 173: op 59 }
    hm[rd and 511] := ra; { 174: op 112 }
    rd := LongWord(21); { 175: op 95 }
    hm[rd and 511] := 0; { 177: op 52 }
    rb := rc; { 178: op 74 }
    ra := 0; { 179: op 4 }
    ra := ra shl (LongWord(8) and 31); { 180: op 207 }
    ra := ra + LongWord(mm[rb and 65535]); { 182: op 132 }
    ra := ra shl (LongWord(8) and 31); { 183: op 207 }
    hm[rd and 511] := ra; { 185: op 112 }
    rd := LongWord(23); { 186: op 95 }
    hm[rd and 511] := 0; { 188: op 52 }
    rb := rc; { 189: op 74 }
    ra := 0; { 190: op 4 }
    ra := ra shl (LongWord(8) and 31); { 191: op 207 }
    ra := ra + LongWord(mm[rb and 65535]); { 193: op 132 }
    Inc(rb); { 194: op 9 }
    ra := ra shl (LongWord(8) and 31); { 195: op 207 }
    ra := ra + LongWord(mm[rb and 65535]); { 197: op 132 }
    ra := ra shr (LongWord(5) and 31); { 198: op 215 }
    ra := ra shl (LongWord(8) and 31); { 200: op 207 }
    hm[rd and 511] := ra; { 202: op 112 }
    begin a := ra; b := rb; c := rc; d := rd; f := rf; Exit; end; { 203: op 56 }
    ZFail('ZPAQL execution error');
  end;
end;

function SpecPredict_M5B6TEXT(md: TModel): LongInt;
var w, pq, wt: LongInt; newb: Boolean;
begin
  with md do begin
    newb := (c8 = 1) or ((c8 and $F0) = 16);
    { 0 icm }
    if newb then cmp[0].c := Find(cmp[0], 22, h[0] + AsU32(16 * c8));
    cmp[0].cxt := cmp[0].ht[cmp[0].c + LongWord(hmap4 and 15)];
    p[0] := Stretch(cmp[0].cm[cmp[0].cxt] shr 8);
    { 1 isse }
    if newb then cmp[1].c := Find(cmp[1], 22, h[1] + AsU32(16 * c8));
    cmp[1].cxt := cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)];
    p[1] := Clamp2k(SarLongint(AsI32(cmp[1].cm[cmp[1].cxt * 2]) * p[0] + AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) * 64, 16));
    { 2 icm }
    if newb then cmp[2].c := Find(cmp[2], 19, h[2] + AsU32(16 * c8));
    cmp[2].cxt := cmp[2].ht[cmp[2].c + LongWord(hmap4 and 15)];
    p[2] := Stretch(cmp[2].cm[cmp[2].cxt] shr 8);
    { 3 isse }
    if newb then cmp[3].c := Find(cmp[3], 22, h[3] + AsU32(16 * c8));
    cmp[3].cxt := cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)];
    p[3] := Clamp2k(SarLongint(AsI32(cmp[3].cm[cmp[3].cxt * 2]) * p[2] + AsI32(cmp[3].cm[cmp[3].cxt * 2 + 1]) * 64, 16));
    { 4 cm }
    cmp[4].cxt := h[4] xor LongWord(hmap4);
    p[4] := Stretch(cmp[4].cm[cmp[4].cxt and 511] shr 17);
    { 5 icm }
    if newb then cmp[5].c := Find(cmp[5], 7, h[5] + AsU32(16 * c8));
    cmp[5].cxt := cmp[5].ht[cmp[5].c + LongWord(hmap4 and 15)];
    p[5] := Stretch(cmp[5].cm[cmp[5].cxt] shr 8);
    { 6 isse }
    if newb then cmp[6].c := Find(cmp[6], 13, h[6] + AsU32(16 * c8));
    cmp[6].cxt := cmp[6].ht[cmp[6].c + LongWord(hmap4 and 15)];
    p[6] := Clamp2k(SarLongint(AsI32(cmp[6].cm[cmp[6].cxt * 2]) * p[5] + AsI32(cmp[6].cm[cmp[6].cxt * 2 + 1]) * 64, 16));
    { 7 isse }
    if newb then cmp[7].c := Find(cmp[7], 19, h[7] + AsU32(16 * c8));
    cmp[7].cxt := cmp[7].ht[cmp[7].c + LongWord(hmap4 and 15)];
    p[7] := Clamp2k(SarLongint(AsI32(cmp[7].cm[cmp[7].cxt * 2]) * p[6] + AsI32(cmp[7].cm[cmp[7].cxt * 2 + 1]) * 64, 16));
    { 8 isse }
    if newb then cmp[8].c := Find(cmp[8], 22, h[8] + AsU32(16 * c8));
    cmp[8].cxt := cmp[8].ht[cmp[8].c + LongWord(hmap4 and 15)];
    p[8] := Clamp2k(SarLongint(AsI32(cmp[8].cm[cmp[8].cxt * 2]) * p[7] + AsI32(cmp[8].cm[cmp[8].cxt * 2 + 1]) * 64, 16));
    { 9 isse }
    if newb then cmp[9].c := Find(cmp[9], 22, h[9] + AsU32(16 * c8));
    cmp[9].cxt := cmp[9].ht[cmp[9].c + LongWord(hmap4 and 15)];
    p[9] := Clamp2k(SarLongint(AsI32(cmp[9].cm[cmp[9].cxt * 2]) * p[8] + AsI32(cmp[9].cm[cmp[9].cxt * 2 + 1]) * 64, 16));
    { 10 isse }
    if newb then cmp[10].c := Find(cmp[10], 22, h[10] + AsU32(16 * c8));
    cmp[10].cxt := cmp[10].ht[cmp[10].c + LongWord(hmap4 and 15)];
    p[10] := Clamp2k(SarLongint(AsI32(cmp[10].cm[cmp[10].cxt * 2]) * p[9] + AsI32(cmp[10].cm[cmp[10].cxt * 2 + 1]) * 64, 16));
    { 11 isse }
    if newb then cmp[11].c := Find(cmp[11], 22, h[11] + AsU32(16 * c8));
    cmp[11].cxt := cmp[11].ht[cmp[11].c + LongWord(hmap4 and 15)];
    p[11] := Clamp2k(SarLongint(AsI32(cmp[11].cm[cmp[11].cxt * 2]) * p[10] + AsI32(cmp[11].cm[cmp[11].cxt * 2 + 1]) * 64, 16));
    { 12 isse }
    if newb then cmp[12].c := Find(cmp[12], 22, h[12] + AsU32(16 * c8));
    cmp[12].cxt := cmp[12].ht[cmp[12].c + LongWord(hmap4 and 15)];
    p[12] := Clamp2k(SarLongint(AsI32(cmp[12].cm[cmp[12].cxt * 2]) * p[11] + AsI32(cmp[12].cm[cmp[12].cxt * 2 + 1]) * 64, 16));
    { 13 match }
    if cmp[13].a = 0 then p[13] := 0
    else begin
      cmp[13].c := (cmp[13].ht[(cmp[13].limit - cmp[13].b) and 67108863] shr (7 - cmp[13].cxt)) and 1;
      p[13] := Stretch((Z_SDT2K[cmp[13].a] * (LongInt(cmp[13].c) * -2 + 1)) and 32767);
    end;
    { 14 icm }
    if newb then cmp[14].c := Find(cmp[14], 15, h[14] + AsU32(16 * c8));
    cmp[14].cxt := cmp[14].ht[cmp[14].c + LongWord(hmap4 and 15)];
    p[14] := Stretch(cmp[14].cm[cmp[14].cxt] shr 8);
    { 15 isse }
    if newb then cmp[15].c := Find(cmp[15], 21, h[15] + AsU32(16 * c8));
    cmp[15].cxt := cmp[15].ht[cmp[15].c + LongWord(hmap4 and 15)];
    p[15] := Clamp2k(SarLongint(AsI32(cmp[15].cm[cmp[15].cxt * 2]) * p[14] + AsI32(cmp[15].cm[cmp[15].cxt * 2 + 1]) * 64, 16));
    { 16 icm }
    if newb then cmp[16].c := Find(cmp[16], 15, h[16] + AsU32(16 * c8));
    cmp[16].cxt := cmp[16].ht[cmp[16].c + LongWord(hmap4 and 15)];
    p[16] := Stretch(cmp[16].cm[cmp[16].cxt] shr 8);
    { 17 isse }
    if newb then cmp[17].c := Find(cmp[17], 21, h[17] + AsU32(16 * c8));
    cmp[17].cxt := cmp[17].ht[cmp[17].c + LongWord(hmap4 and 15)];
    p[17] := Clamp2k(SarLongint(AsI32(cmp[17].cm[cmp[17].cxt * 2]) * p[16] + AsI32(cmp[17].cm[cmp[17].cxt * 2 + 1]) * 64, 16));
    { 18 icm }
    if newb then cmp[18].c := Find(cmp[18], 16, h[18] + AsU32(16 * c8));
    cmp[18].cxt := cmp[18].ht[cmp[18].c + LongWord(hmap4 and 15)];
    p[18] := Stretch(cmp[18].cm[cmp[18].cxt] shr 8);
    { 19 isse }
    if newb then cmp[19].c := Find(cmp[19], 22, h[19] + AsU32(16 * c8));
    cmp[19].cxt := cmp[19].ht[cmp[19].c + LongWord(hmap4 and 15)];
    p[19] := Clamp2k(SarLongint(AsI32(cmp[19].cm[cmp[19].cxt * 2]) * p[18] + AsI32(cmp[19].cm[cmp[19].cxt * 2 + 1]) * 64, 16));
    { 20 mix }
    cmp[20].cxt := ((h[20] + LongWord(c8 and 255)) and 255) * 20;
    p[20] := Clamp2k(SarLongint(pza_mix_dot(PLongInt(@cmp[20].cm[cmp[20].cxt]), @p[0], 20), 8));
    { 21 mix }
    cmp[21].cxt := ((h[21] + LongWord(c8 and 255)) and 65535) * 21;
    p[21] := Clamp2k(SarLongint(pza_mix_dot(PLongInt(@cmp[21].cm[cmp[21].cxt]), @p[0], 21), 8));
    { 22 mix2 }
    cmp[22].cxt := (h[22] + LongWord(c8 and 255)) and 255;
    w := cmp[22].a16[cmp[22].cxt];
    p[22] := SarLongint(w * p[21] + (65536 - w) * p[20], 16);
    { 23 sse }
    cmp[23].cxt := (h[23] + LongWord(c8)) * 32;
    pq := p[22] + 992;
    if pq < 0 then pq := 0;
    if pq > 1983 then pq := 1983;
    wt := pq and 63;
    pq := pq shr 6;
    cmp[23].cxt := cmp[23].cxt + LongWord(pq);
    p[23] := Stretch(LongInt(((cmp[23].cm[cmp[23].cxt and 16777215] shr 10) * LongWord(64 - wt) +
                       (cmp[23].cm[(cmp[23].cxt + 1) and 16777215] shr 10) * LongWord(wt)) shr 13));
    cmp[23].cxt := cmp[23].cxt + LongWord(wt shr 5);
    { 24 mix2 }
    cmp[24].cxt := (h[24] + LongWord(c8 and 255)) and 0;
    w := cmp[24].a16[cmp[24].cxt];
    p[24] := SarLongint(w * p[23] + (65536 - w) * p[22], 16);
    Result := Squash(p[24]);
  end;
end;

procedure SpecUpdate_M5B6TEXT(md: TModel; y: LongInt);
var i, err, w: LongInt; pn, k: LongWord;
begin
  with md do begin
    { 0 icm }
    k := cmp[0].c + LongWord(hmap4 and 15);
    cmp[0].ht[k] := StNext(cmp[0].ht[k], y);
    pn := cmp[0].cm[cmp[0].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[0].cm[cmp[0].cxt] := pn;
    { 1 isse }
    err := y * 32767 - Squash(p[1]);
    cmp[1].cm[cmp[1].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2]) + SarLongint(err * p[0] + (1 shl 12), 13)));
    cmp[1].cm[cmp[1].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[1].cm[cmp[1].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[1].ht[cmp[1].c + LongWord(hmap4 and 15)] := StNext(cmp[1].cxt, y);
    { 2 icm }
    k := cmp[2].c + LongWord(hmap4 and 15);
    cmp[2].ht[k] := StNext(cmp[2].ht[k], y);
    pn := cmp[2].cm[cmp[2].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[2].cm[cmp[2].cxt] := pn;
    { 3 isse }
    err := y * 32767 - Squash(p[3]);
    cmp[3].cm[cmp[3].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[3].cm[cmp[3].cxt * 2]) + SarLongint(err * p[2] + (1 shl 12), 13)));
    cmp[3].cm[cmp[3].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[3].cm[cmp[3].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[3].ht[cmp[3].c + LongWord(hmap4 and 15)] := StNext(cmp[3].cxt, y);
    { 4 cm }
    Train(cmp[4], y);
    { 5 icm }
    k := cmp[5].c + LongWord(hmap4 and 15);
    cmp[5].ht[k] := StNext(cmp[5].ht[k], y);
    pn := cmp[5].cm[cmp[5].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[5].cm[cmp[5].cxt] := pn;
    { 6 isse }
    err := y * 32767 - Squash(p[6]);
    cmp[6].cm[cmp[6].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[6].cm[cmp[6].cxt * 2]) + SarLongint(err * p[5] + (1 shl 12), 13)));
    cmp[6].cm[cmp[6].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[6].cm[cmp[6].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[6].ht[cmp[6].c + LongWord(hmap4 and 15)] := StNext(cmp[6].cxt, y);
    { 7 isse }
    err := y * 32767 - Squash(p[7]);
    cmp[7].cm[cmp[7].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[7].cm[cmp[7].cxt * 2]) + SarLongint(err * p[6] + (1 shl 12), 13)));
    cmp[7].cm[cmp[7].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[7].cm[cmp[7].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[7].ht[cmp[7].c + LongWord(hmap4 and 15)] := StNext(cmp[7].cxt, y);
    { 8 isse }
    err := y * 32767 - Squash(p[8]);
    cmp[8].cm[cmp[8].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[8].cm[cmp[8].cxt * 2]) + SarLongint(err * p[7] + (1 shl 12), 13)));
    cmp[8].cm[cmp[8].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[8].cm[cmp[8].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[8].ht[cmp[8].c + LongWord(hmap4 and 15)] := StNext(cmp[8].cxt, y);
    { 9 isse }
    err := y * 32767 - Squash(p[9]);
    cmp[9].cm[cmp[9].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[9].cm[cmp[9].cxt * 2]) + SarLongint(err * p[8] + (1 shl 12), 13)));
    cmp[9].cm[cmp[9].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[9].cm[cmp[9].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[9].ht[cmp[9].c + LongWord(hmap4 and 15)] := StNext(cmp[9].cxt, y);
    { 10 isse }
    err := y * 32767 - Squash(p[10]);
    cmp[10].cm[cmp[10].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[10].cm[cmp[10].cxt * 2]) + SarLongint(err * p[9] + (1 shl 12), 13)));
    cmp[10].cm[cmp[10].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[10].cm[cmp[10].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[10].ht[cmp[10].c + LongWord(hmap4 and 15)] := StNext(cmp[10].cxt, y);
    { 11 isse }
    err := y * 32767 - Squash(p[11]);
    cmp[11].cm[cmp[11].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[11].cm[cmp[11].cxt * 2]) + SarLongint(err * p[10] + (1 shl 12), 13)));
    cmp[11].cm[cmp[11].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[11].cm[cmp[11].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[11].ht[cmp[11].c + LongWord(hmap4 and 15)] := StNext(cmp[11].cxt, y);
    { 12 isse }
    err := y * 32767 - Squash(p[12]);
    cmp[12].cm[cmp[12].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[12].cm[cmp[12].cxt * 2]) + SarLongint(err * p[11] + (1 shl 12), 13)));
    cmp[12].cm[cmp[12].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[12].cm[cmp[12].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[12].ht[cmp[12].c + LongWord(hmap4 and 15)] := StNext(cmp[12].cxt, y);
    { 13 match }
    with cmp[13] do begin
      if LongInt(c) <> y then a := 0;
      ht[limit and 67108863] := Byte(ht[limit and 67108863] + ht[limit and 67108863] + y);
      Inc(cxt);
      if cxt = 8 then begin
        cxt := 0;
        limit := (limit + 1) and 67108863;
        if a = 0 then begin
          b := limit - cm[h[13] and 16777215];
          if (b and 67108863) <> 0 then
            while (a < 255) and (ht[(limit - a - 1) and 67108863] = ht[(limit - a - b - 1) and 67108863]) do
              Inc(a);
        end else if a < 255 then Inc(a);
        cm[h[13] and 16777215] := limit;
      end;
    end;
    { 14 icm }
    k := cmp[14].c + LongWord(hmap4 and 15);
    cmp[14].ht[k] := StNext(cmp[14].ht[k], y);
    pn := cmp[14].cm[cmp[14].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[14].cm[cmp[14].cxt] := pn;
    { 15 isse }
    err := y * 32767 - Squash(p[15]);
    cmp[15].cm[cmp[15].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[15].cm[cmp[15].cxt * 2]) + SarLongint(err * p[14] + (1 shl 12), 13)));
    cmp[15].cm[cmp[15].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[15].cm[cmp[15].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[15].ht[cmp[15].c + LongWord(hmap4 and 15)] := StNext(cmp[15].cxt, y);
    { 16 icm }
    k := cmp[16].c + LongWord(hmap4 and 15);
    cmp[16].ht[k] := StNext(cmp[16].ht[k], y);
    pn := cmp[16].cm[cmp[16].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[16].cm[cmp[16].cxt] := pn;
    { 17 isse }
    err := y * 32767 - Squash(p[17]);
    cmp[17].cm[cmp[17].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[17].cm[cmp[17].cxt * 2]) + SarLongint(err * p[16] + (1 shl 12), 13)));
    cmp[17].cm[cmp[17].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[17].cm[cmp[17].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[17].ht[cmp[17].c + LongWord(hmap4 and 15)] := StNext(cmp[17].cxt, y);
    { 18 icm }
    k := cmp[18].c + LongWord(hmap4 and 15);
    cmp[18].ht[k] := StNext(cmp[18].ht[k], y);
    pn := cmp[18].cm[cmp[18].cxt];
    pn := pn + AsU32(SarLongint(y * 32767 - LongInt(pn shr 8), 2));
    cmp[18].cm[cmp[18].cxt] := pn;
    { 19 isse }
    err := y * 32767 - Squash(p[19]);
    cmp[19].cm[cmp[19].cxt * 2] := AsU32(Clamp512k(AsI32(cmp[19].cm[cmp[19].cxt * 2]) + SarLongint(err * p[18] + (1 shl 12), 13)));
    cmp[19].cm[cmp[19].cxt * 2 + 1] := AsU32(Clamp512k(AsI32(cmp[19].cm[cmp[19].cxt * 2 + 1]) + SarLongint(err + 16, 5)));
    cmp[19].ht[cmp[19].c + LongWord(hmap4 and 15)] := StNext(cmp[19].cxt, y);
    { 20 mix }
    err := SarLongint((y * 32767 - Squash(p[20])) * 24, 4);
    pza_mix_train(PLongInt(@cmp[20].cm[cmp[20].cxt]), @p[0], 20, err);
    { 21 mix }
    err := SarLongint((y * 32767 - Squash(p[21])) * 24, 4);
    pza_mix_train(PLongInt(@cmp[21].cm[cmp[21].cxt]), @p[0], 21, err);
    { 22 mix2 }
    err := SarLongint((y * 32767 - Squash(p[22])) * 24, 5);
    w := cmp[22].a16[cmp[22].cxt];
    w := w + SarLongint(err * (p[21] - p[20]) + (1 shl 12), 13);
    if w < 0 then w := 0;
    if w > 65535 then w := 65535;
    cmp[22].a16[cmp[22].cxt] := w;
    { 23 sse }
    Train(cmp[23], y);
    { 24 mix2 }
    err := SarLongint((y * 32767 - Squash(p[24])) * 24, 5);
    w := cmp[24].a16[cmp[24].cxt];
    w := w + SarLongint(err * (p[23] - p[22]) + (1 shl 12), 13);
    if w < 0 then w := 0;
    if w > 65535 then w := 65535;
    cmp[24].a16[cmp[24].cxt] := w;
    EndBit(y);
  end;
end;

{ the written-out predictor for a header known here, else nil }
procedure SpecFor(const hdr: TBytes; out pr: TSpecPredict; out up: TSpecUpdate; out ru: TSpecRun);
begin
  pr := nil; up := nil; ru := nil;
  if (Length(hdr) = 78) and CompareMem(@hdr[0], @ZHDR_M4B4BINARY[0], 78) then begin
    pr := @SpecPredict_M4B4BINARY; up := @SpecUpdate_M4B4BINARY; ru := @SpecRun_M4B4BINARY; Exit;
  end;
  if (Length(hdr) = 104) and CompareMem(@hdr[0], @ZHDR_M4B4TEXT[0], 104) then begin
    pr := @SpecPredict_M4B4TEXT; up := @SpecUpdate_M4B4TEXT; ru := @SpecRun_M4B4TEXT; Exit;
  end;
  if (Length(hdr) = 78) and CompareMem(@hdr[0], @ZHDR_M4B6BINARY[0], 78) then begin
    pr := @SpecPredict_M4B6BINARY; up := @SpecUpdate_M4B6BINARY; ru := @SpecRun_M4B6BINARY; Exit;
  end;
  if (Length(hdr) = 104) and CompareMem(@hdr[0], @ZHDR_M4B6TEXT[0], 104) then begin
    pr := @SpecPredict_M4B6TEXT; up := @SpecUpdate_M4B6TEXT; ru := @SpecRun_M4B6TEXT; Exit;
  end;
  if (Length(hdr) = 257) and CompareMem(@hdr[0], @ZHDR_M5B4BINARY[0], 257) then begin
    pr := @SpecPredict_M5B4BINARY; up := @SpecUpdate_M5B4BINARY; ru := @SpecRun_M5B4BINARY; Exit;
  end;
  if (Length(hdr) = 296) and CompareMem(@hdr[0], @ZHDR_M5B4TEXT[0], 296) then begin
    pr := @SpecPredict_M5B4TEXT; up := @SpecUpdate_M5B4TEXT; ru := @SpecRun_M5B4TEXT; Exit;
  end;
  if (Length(hdr) = 257) and CompareMem(@hdr[0], @ZHDR_M5B6BINARY[0], 257) then begin
    pr := @SpecPredict_M5B6BINARY; up := @SpecUpdate_M5B6BINARY; ru := @SpecRun_M5B6BINARY; Exit;
  end;
  if (Length(hdr) = 296) and CompareMem(@hdr[0], @ZHDR_M5B6TEXT[0], 296) then begin
    pr := @SpecPredict_M5B6TEXT; up := @SpecUpdate_M5B6TEXT; ru := @SpecRun_M5B6TEXT; Exit;
  end;
end;
