#!/bin/bash
# suite_ma_levels.sh <zpaq-std> <an older zpaq-std>  (sylz: codecs/ next to both)
# Every -ma codec at its first and last level and out of them: the archive of the older one, and 00759 only out of
# the range codecinfo shows; -ma twice says 00760. Last line: MALOS 0
N=$(readlink -f "$1"); O=$(readlink -f "$2"); W=$(mktemp -d); cd "$W" || exit 2; export N O
head -c 120000 "$N" > m.bin
uno() { c=$1; l=$2; d=t_${c}_$l; mkdir $d
  for a in N O; do "${!a}" a $d/$a.zpaq m.bin -ma:$c:$l -t1 -nolfast -timestamp 2026-01-01_00:00:00 -nomore </dev/null >$d/$a.l 2>&1; done
  w=$(grep -c '^00759' $d/N.l); e=0; { [ $l -lt $3 ] || [ $l -gt $4 ]; } && e=1
  if [ -s $d/N.zpaq ] && cmp -s $d/N.zpaq $d/O.zpaq && [ $w = $e ]; then echo "ok  $c:$l"; else echo "MAL $c:$l warned $w, expected $e"; fi; rm -rf $d; }
export -f uno
"$N" codecinfo -nomore | awk '$2=="stable"||$2=="experimental"{split($3,r,"-"); print $1,r[1],r[2]}' | while read c lo hi; do
  echo $c $lo $lo $hi; echo $c $hi $lo $hi; echo $c $((hi+1)) $lo $hi; echo $c 99 $lo $hi; [ $lo -gt 0 ] && echo $c $((lo-1)) $lo $hi; done | sort -u > casos
xargs -P${JOBS:-6} -L1 bash -c 'uno "$@"' _ < casos | sort > r.txt
dos() { "$N" a d$1.zpaq m.bin $2 $3 -nomore </dev/null 2>&1 | grep -c '^00760'; }
[ "$(dos 1 -ma:zstd:3 -ma:lz6:5)" = 1 ] && echo 'ok  twice' >> r.txt || echo 'MAL twice: silent' >> r.txt
[ "$(dos 2 -ma:zstd:3 -ma:zstd:3)" = 0 ] && echo 'ok  twice the same' >> r.txt || echo 'MAL twice the same: warned' >> r.txt
grep '^MAL' r.txt; echo "$(grep -c . r.txt) cases"; m=$(grep -c '^MAL' r.txt); rm -rf "$W"; echo "MALOS $m"; [ $m = 0 ]
