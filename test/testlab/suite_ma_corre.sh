#!/bin/bash
# ============================================================================
# suite_ma_corre.sh -- cada codec -ma tiene que CORRER, no solo ser reversible.
#
# POR QUE EXISTE: -ma:bzip3 no comprimio NUNCA, desde el commit inicial, y
# suite_core lo daba verde en sus 263 casos. Un codec que no hace nada pasa
# todas las pruebas de ida y vuelta, porque guardar el bloque en nativo tambien
# es reversible. El bug estaba en un "size_t bz3out=0" que libbz3 lee como
# capacidad del buffer: bz3_compress fallaba siempre y el bloque caia al
# metodo nativo sin avisar.
#
# Lo que mide: sobre texto compresible, cada switch (lizard:45 = los niveles con
# Huffman, ZPAQLIZARDH, que el nivel por defecto no toca) tiene que
# (1) dejar su comentario zpaqstd-ma:<algo>: en el archivo -- prueba de que el
# codec escribio el bloque -- y (2) volver con los bytes exactos. Ademas, (3)
# -turbo (add2, la copia de upstream de add) tiene que dar el MISMO archivo byte
# a byte: hasta 65.3y-pre33 add2 no tenia ninguna rama -ma.
#
#   uso: suite_ma_corre.sh          (usa Z=... o el binario del repo)
# ============================================================================
set -u
Z=${Z:-/home/forum/git/zpaq-std/zpaq-std}
W=/mnt/IA_LAB/agentes/ZPAQ-STD/testlab
RUN=${RUN:-ma_corre}
OUT=$W/$RUN; rm -rf "$OUT"; mkdir -p "$OUT/src"
CSV=$OUT/ma_corre.csv
echo "codec,marca,ida_vuelta,zpaq715,turbo,resultado" > "$CSV"
# texto compresible, sin aleatorio: cualquier codec tiene que ganarle al original
python3 -c "
import random; random.seed(11); w='alfa beta gamma delta epsilon zeta eta theta iota kappa'.split()
open('$OUT/src/t.txt','w').write(' '.join(random.choice(w) for _ in range(120000)))"
REF=$(sha256sum < "$OUT/src/t.txt" | cut -d' ' -f1)
ALGOS="lz4 lz4hc lz4f zstd flzma2 lz5 lz5hc lz5f lz6 lz6hc1 lz6hc lz6hc:1 lz6hc:15 lz6hc2 lzma lizard lizard:45 bzip2 bzip3 brotli snappy deflate lz lzav hs lzfse bsc bsc:10 lzh ppmd ppmd:10:256 ppmd:8:16 uflzma2 uflzma2:11 kanzi kanzi:1 kanzi:3 kanzi:4 kanzi:5 kanzi:6 kanzi:7 kanzi:8 kanzi:9 zxc:1 zxc zxc:5 zxc:7"
malos=0
for a in $ALGOS; do
  arch=$OUT/$a.zpaq; rm -f "$arch"
  timeout 300 "$Z" a "$arch" "$OUT/src" -t1 -ma:$a -timestamp 2026-01-01_00:00:00 </dev/null >/dev/null 2>&1
  # "zpaqstd-ma2:" = bloque que lleva su propio decodificador ZPAQL (ZPAQLZ5).
  # lz6 se etiqueta "zpaqstd-ma2:lz5-lz6:" (formato LZ5, compresor lz6), de ahi
  # el prefijo opcional; "lz5" no calza con "lz5-lz6:".
  # zxc lleva el formato en la etiqueta (zxc9), como sylz (sylz2); lzh tambien desde
  # 1.6.0 (lzh10 = LZHAM 1.0; "lzh:" era el formato alpha)
  ta=${a/#zxc/zxc9}; ta=${ta/#lzh/lzh10}
  # 2.10.0: -ma:lz6 es el motor seq (etiqueta lz6seq); 2.25.0: -ma:lz6hc1 el perfil LZ5 (etiqueta lz6), -ma:lz6hc el hc v2 (etiqueta lz6hc2)
  case "$a" in lz6) ta=lz6seq;; lz6hc1) ta=lz6;; lz6hc|lz6hc:*|lz6hc2) ta=lz6hc2;; esac
  # 2.13.1: -ma:ppmd:<orden>:<MB>; la etiqueta lleva solo el orden
  case "$a" in ppmd:*:*) ta=${a%:*};; esac
  n=$(strings -a "$arch" 2>/dev/null | grep -cE "zpaqstd-ma2?:([a-z0-9]+-)?$ta:")
  # lz (lzlib) se guarda como el LZMA de adentro del miembro lzip, con la etiqueta
  # de -ma:lzma (ZPAQLZIP): "zpaqstd-ma2:lzma:<nivel>:<tamano>:lzip".
  [ "$a" = lz ] && n=$(strings -a "$arch" 2>/dev/null | grep -cE "zpaqstd-ma2:lzma:[0-9]+:[0-9]+:lzip")
  # lz4/lz4hc/lz4f/lzav no llevan etiqueta zpaqstd-ma: sus bloques son los de LZ4/LZAV con su
  # ZPAQL congelado (los -m6/-m7 de zpaqfranz 65.3-65.4; desde 2.0.0 códecs propios, método
  # interno L/V). La prueba de que corrieron: con -debug, ma_alias_m6m7 dice 02125 "... is -mL..." / "-mV..."
  case "$a" in lz4|lz4hc|lz4f|lzav)
    rm -f "$OUT/eq.zpaq"
    n=$(timeout 300 "$Z" a "$OUT/eq.zpaq" "$OUT/src" -t1 -ma:$a -debug -timestamp 2026-01-01_00:00:00 </dev/null 2>&1 | grep -cE "02125: -ma:$a:[0-9-]+ is -m[LV]")
    ;;
  esac
  rm -rf "$OUT/o"; mkdir -p "$OUT/o"
  timeout 300 "$Z" x "$arch" -to "$OUT/o" -force </dev/null >/dev/null 2>&1
  g=$(find "$OUT/o" -type f -name t.txt -print -quit)
  iv=FALLA; [ -n "$g" ] && [ "$(sha256sum < "$g" | cut -d' ' -f1)" = "$REF" ] && iv=OK
  if [ "$n" -gt 0 ] && [ "$iv" = OK ]; then r=OK
  elif [ "$n" -eq 0 ]; then r=NO-CORRE; malos=$((malos+1))
  else r=FALLA; malos=$((malos+1)); fi
  # Los -ma:lz5 y -ma:lz6 llevan su decodificador ZPAQL: zpaq 7.15 TIENE que extraerlos.
  # Si esto falla, se rompio la portabilidad de ZPAQLZ5 (el programa embebido, el
  # SHA-1 del original en el segmento, o el tamano original en el comentario).
  z715="-"
  case "$a" in lz4|lz4hc|lz4f|lz5|lz5hc|lz5f|lz6|lz6hc1|lz6hc|lz6hc:*|lz6hc2|lzma|lz|flzma2|snappy|lzav|deflate|hs|lizard|lizard:45|bzip2|zstd|lzfse|brotli|bzip3|lzh|zxc|zxc:*|bsc|bsc:*|ppmd|ppmd:*)
    if command -v zpaq >/dev/null 2>&1; then
      rm -rf "$OUT/o715"; mkdir -p "$OUT/o715"
      timeout 300 zpaq x "$arch" -to "$OUT/o715/" -force </dev/null >/dev/null 2>&1
      g7=$(find "$OUT/o715" -type f -name t.txt -print -quit)
      z715=FALLA; [ -n "$g7" ] && [ "$(sha256sum < "$g7" | cut -d' ' -f1)" = "$REF" ] && z715=OK
      [ "$z715" = OK ] || { r=NO-PORTABLE; malos=$((malos+1)); }
    fi ;;
  esac
  rm -f "$OUT/turbo.zpaq"
  timeout 300 "$Z" a "$OUT/turbo.zpaq" "$OUT/src" -turbo -ma:$a -timestamp 2026-01-01_00:00:00 </dev/null >/dev/null 2>&1
  tb=OK; cmp -s "$arch" "$OUT/turbo.zpaq" || { tb=DISTINTO; [ "$r" = OK ] && { r=TURBO-DISTINTO; malos=$((malos+1)); }; }
  printf '  %-8s marca=%-2s ida_vuelta=%-5s zpaq715=%-5s turbo=%-8s %s\n' "$a" "$n" "$iv" "$z715" "$tb" "$r"
  echo "$a,$n,$iv,$z715,$tb,$r" >> "$CSV"
done
nc=$(echo $ALGOS | wc -w)
echo "--- $nc codecs, $((nc-malos)) corren y vuelven, $malos a revisar ---"
echo DONE_MA_CORRE
