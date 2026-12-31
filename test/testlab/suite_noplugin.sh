#!/bin/bash
# suite_noplugin.sh <zpaq-std, full, with codecs/sylz> <the program of the plugins download, alone in its folder>
# Every -ma codec must come back without its plugin, by the ZPAQL decoder in the block. Last line: MALOS 0
Z=$(readlink -f "$1"); K=$(readlink -f "$2"); W=$(mktemp -d); cd "$W" || exit 2; export Z K
[ -e "$(dirname "$K")/codecs" ] && { echo "codecs/ next to $K: nothing to test"; exit 2; }
head -c 2000000 "$Z" > in.bin; head -c 1000000 /dev/zero >> in.bin
uno() { n=${1//:/_}; mkdir $n; "$Z" a $n/a.zpaq in.bin -ma:$1 -t1 -nomore </dev/null >/dev/null 2>&1
  "$K" x $n/a.zpaq -to $n/s/ -t1 -nomore </dev/null >/dev/null 2>&1; r=$?
  if [ $r = 0 ] && cmp -s "$(find $n/s -type f | head -1)" in.bin; then echo "ok  $1"; else echo "MAL $1 rc=$r"; fi; }
export -f uno
printf '%s\n' zstd:3 flzma2:5 uflzma2:5 kanzi:{1,2,3,4,5,6,7,8} lz5:9 lz5hc:9 lz5f:1 lzma:6 lizard:{17,39} bzip2:9 bz2:9 bzip3:9 brotli:9 snappy:2 deflate:6 lz:6 hs:1 lzfse:1 bsc:{3,10} lzh:{1,4} ppmd:6 zxc:{3,7} lz6:7 lz6hc:9 lz6hc1:0 sylz:1 sylzec:1 lz4:9 lz4hc:9 lz4f:1 lzav:1 | xargs -P${JOBS:-8} -I{} bash -c 'uno {}' | sort > r.txt
cat r.txt; m=$(grep -c '^MAL' r.txt); n=$(grep -c . r.txt); rm -rf "$W"; echo "$n codecs"; echo "MALOS $m"; [ $m = 0 ] && [ $n = 42 ]
