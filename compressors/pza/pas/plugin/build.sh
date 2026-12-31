#!/bin/sh
# PZA as a zpaq-std plugin (pza_zpaqstd.pas), codec pza1, as a shared library
# for one target a call (as POA's pas/plugin/build.sh):
#   pas/plugin/build.sh <out dir>   -> <out dir>/pza.so, and prints its path
# FPC and CC choose the target (both for the same one), and FPC may carry its
# own options (units, -n):
#   FPC="fpc -Twin64 -Px86_64"      CC=x86_64-w64-mingw32-gcc -> pza.dll
#   FPC="ppc386 -Twin32 -n -Fu..."  CC=i686-w64-mingw32-gcc   -> pza32.dll
#   FPC="ppc386 -n -Fu..."          CC="gcc -m32"             -> pza.so (32 bits)
#   on Windows itself, the same names; on macOS a .dylib's contents in pza.so
# zpaq-std loads it from the codecs folder next to its binary. PZA_COMMIT
# (the commit the plugin's card names) is git's when it is not given.
set -eu
OUT=${1:?usage: build.sh <out dir>}
# an absolute path FPC takes: on Windows (Git Bash) /d/a/... is D:/a/...
apath() {
  p=$(cd "$1" && pwd)
  case "$(uname -s)" in MINGW*|MSYS*|CYGWIN*) p=$(echo "$p" | sed -E 's|^/([A-Za-z])/|\1:/|') ;; esac
  echo "$p"
}
HERE=$(apath "$(dirname "$0")"); PAS=$(dirname "$HERE"); ROOT=$(dirname "$PAS")
PPA=$ROOT/vendor/ppa/pas; PJA=$ROOT/vendor/pja/pas   # (PJA: pjareserve.pas alone)
FPC=${FPC:-fpc}
CC=${CC:-cc}
# a compiler given by its full path (MSYS2's on Windows) needs its folder on PATH
case $CC in /*) PATH=$(dirname "$CC"):$PATH; export PATH ;; esac
PZA_COMMIT=${PZA_COMMIT:-$(git -C "$ROOT" describe --always --dirty --abbrev=7 2> /dev/null || true)}
export PZA_COMMIT
rm -rf "$OUT/build"
mkdir -p "$OUT/build/c" "$OUT/build/u"
OUT=$(apath "$OUT"); B=$OUT/build
WIN=; case "$(uname -s)" in MINGW*|MSYS*|CYGWIN*) WIN=1 ;; esac
case "$CC $FPC" in *mingw*|*-Twin*) WIN=1 ;; esac
# -Cg, -fPIC: position-independent code, which a Unix shared library needs
if [ -n "$WIN" ]; then
  PIC=; CG=; NAME=pza.dll
  case "$CC $FPC" in *i686*|*i386*|*ppc386*|*-Twin32*|*-m32*|*mingw32/bin*) NAME=pza32.dll ;; esac
else PIC=-fPIC; CG=-Cg; NAME=pza.so; fi
CC="$CC" sh "$PAS/build_c.sh" "$B/c" $PIC
MSYS_NO_PATHCONV=1 MSYS2_ARG_CONV_EXCL='*' $FPC -B -O3 -dPZA_FAST -dPPA_FAST $CG \
  -Fu"$PAS" -Fi"$PAS" -Fu"$HERE" -Fi"$HERE" -Fu"$PPA" -Fi"$PPA" -Fu"$PJA" \
  -Fo"$B/c" -FU"$B/u" -o"$OUT/$NAME" "$HERE/pza_zpaqstd.pas" > "$B/fpc.log" 2>&1 \
  || { cat "$B/fpc.log"; exit 1; }
echo "$OUT/$NAME"
