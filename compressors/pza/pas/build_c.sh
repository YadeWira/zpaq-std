#!/bin/sh
# The C part PZA links: pzazpaqc.c (the model's mixer loops) and PPA's
# deflate engine (vendor/ppa/pas: zlib's
# longest_match, the deflate parser's loops, the predictor's, miniz's,
# libdeflate's, zlib-ng's and zopfli's compressors, the memory functions), built with
# PPA's own flags (vendor/ppa/pas/build_c.sh), into objects that FreePascal
# finds through -Fo<dir>.
#
#   pas/build_c.sh <out dir> [extra C flags]
#
# CC picks the compiler (cc by default), as PPA's.
set -eu
OUT=${1:?usage: build_c.sh <out dir> [extra C flags]}
shift
HERE=$(cd "$(dirname "$0")" && pwd)
V=$HERE/../vendor/ppa
CC=${CC:-cc}
FLAGS="-O3 -fwrapv -ffp-contract=off -fno-stack-protector"
if $CC --version 2>/dev/null | grep -qi clang; then
  FLAGS="$FLAGS -fno-builtin"
else
  FLAGS="$FLAGS -fno-tree-loop-distribute-patterns"
fi
case "$CC $*" in
  *-m32*|*i686*|*i386*) FLAGS="$FLAGS -fno-pic" ;;
esac
mkdir -p "$OUT"
# shellcheck disable=SC2086
$CC $FLAGS "$@" -c "$HERE/pzazpaqc.c" -o "$OUT/pzazpaqc.o"
for f in ppazlibc ppadeflatec ppacorrc ppaminizc ppamemc; do
  # shellcheck disable=SC2086
  $CC $FLAGS "$@" -c "$V/pas/$f.c" -o "$OUT/$f.o"
done
# shellcheck disable=SC2086
$CC $FLAGS "$@" -I"$V/vendor/libdeflate" -c "$V/pas/ppaldfc.c" -o "$OUT/ppaldfc.o"
ZF=; case "$CC $*" in *-m32*|*i686*|*i386*|*i586*) ZF="-msse2 -mfpmath=sse" ;; esac
# shellcheck disable=SC2086
$CC $FLAGS "$@" $ZF -I"$V/vendor/zopfli" -c "$V/pas/ppazopc.c" -o "$OUT/ppazopc.o"
# zlib-ng (vendor/zlib-ng, unmodified: its deflate and generic C), its
# headers made from their templates, its names under a prefix of PPA's
# (ppazngmangle.h). As PPA's build_c.sh does it, the Windows x64 flags too.
ZNG=$V/vendor/zlib-ng
mkdir -p "$OUT/zng-gen"
sed 's/@ZLIB_SYMBOL_PREFIX@//g' "$ZNG/zlib-ng.h.in" > "$OUT/zng-gen/zlib-ng.h"
cp "$ZNG/zconf-ng.h.in" "$OUT/zng-gen/zconf-ng.h"
cp "$ZNG/zlib_name_mangling.h.empty" "$OUT/zng-gen/zlib_name_mangling-ng.h"
ZNGF="-DDISABLE_RUNTIME_CPU_DETECTION -include $V/pas/ppazngmangle.h -I$OUT/zng-gen -I$ZNG"
# shellcheck disable=SC2086
case "$($CC -dumpmachine 2>/dev/null)" in x86_64-*mingw*|x86_64-*windows*)
  ZNGF="$ZNGF -mcmodel=small"
  case "$($CC --version 2>/dev/null)" in *clang*) ZNGF="$ZNGF -fno-auto-import" ;; esac ;;
esac
for f in deflate deflate_fast deflate_huff deflate_medium deflate_quick deflate_rle deflate_slow deflate_stored \
         trees insert_string insert_string_roll adler32 zutil \
         arch/generic/adler32_c arch/generic/adler32_fold_c arch/generic/compare256_c arch/generic/slide_hash_c; do
  # shellcheck disable=SC2086
  $CC $FLAGS "$@" $ZNGF -c "$ZNG/$f.c" -o "$OUT/zng_$(basename "$f").o"
done
# shellcheck disable=SC2086
$CC $FLAGS "$@" $ZNGF -I"$V/pas" -c "$V/pas/ppazngc.c" -o "$OUT/ppazngc.o"
