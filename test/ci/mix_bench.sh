#!/bin/bash
# CI, information only: how the JIT trains a MIX on this runner's CPU. ZS_MIX picks the
# code: scalar (one weight at a time, as libzpaq), sse41 (four, the default) and avx2
# (eight, only when asked). The three must make the same archive; the times say whether
# AVX2 should be the default on newer CPUs than the Xeon E5 v4 where it lost (2.16.1).
#   test/ci/mix_bench.sh <zpaq-std binary>
set -u
Z=$1
W=ci-mix; rm -rf "$W"; mkdir -p "$W"
head -c 2000000 zpaq-std.cpp > "$W/f2"
head -c 700000 zpaq-std.cpp > "$W/f1"
cd "$W" || exit 1
ms() { date +%s%3N; }
grep -m1 'model name' /proc/cpuinfo 2>/dev/null || true
grep -o -m1 -w 'avx2\|avx512f' /proc/cpuinfo 2>/dev/null | sort -u | tr '\n' ' '; echo
bad=0
for m in -m3 -m4 -m5; do
  f=f2; [ $m = -m5 ] && f=f1
  line="$m -t1 $(wc -c < $f) bytes:"
  for v in scalar sse41 avx2; do
    best=999999; bx=999999
    for i in 1 2; do
      rm -f "$v.zpaq"; s=$(ms)
      ZS_MIX=$v "$Z" a "$v.zpaq" $f $m -t1 -nolfast -timestamp 20260101000000 >/dev/null 2>&1
      e=$(( $(ms)-s )); [ $e -lt $best ] && best=$e
      s=$(ms); ZS_MIX=$v "$Z" t "$v.zpaq" -t1 >/dev/null 2>&1 || { echo "t failed: $m $v"; bad=$((bad+1)); }
      e=$(( $(ms)-s )); [ $e -lt $bx ] && bx=$e
    done
    line="$line  $v a ${best} t ${bx} ms"
  done
  echo "$line"
  cmp -s scalar.zpaq sse41.zpaq && cmp -s scalar.zpaq avx2.zpaq || { echo "DIFFERENT archives: $m"; bad=$((bad+1)); }
done
exit $bad
