#!/bin/bash
# The tests of the JIT (test/jitfuzz/README.md) over many seeds, in parallel.
#   test/jitfuzz/run.sh <test build of zpaq-std> <first seed> <seeds> <count> [jobs] [JITTEST|JITFUZZ]
# Prints one line per seed and, at the end, the seeds that found a difference or crashed.
set -u
Z=$1; FIRST=$2; N=$3; COUNT=$4; JOBS=${5:-8}; T=${6:-JITFUZZ}
OUT=${OUT:-jitfuzz-out}; mkdir -p "$OUT"
seq "$FIRST" $((FIRST+N-1)) | xargs -P "$JOBS" -I{} bash -c \
  "env ZS_$T={},$COUNT \"$Z\" > \"$OUT/$T.{}.txt\" 2>&1; echo \"rc=\$?\" >> \"$OUT/$T.{}.txt\""
bad=0
for f in "$OUT"/$T.*.txt; do
  if ! grep -q ' 0 DIFFERENT' "$f" || ! grep -q '^rc=0$' "$f"; then
    echo "SEED ${f##*/}: $(grep -E 'DIFFERENT|rc=' "$f" | tr '\n' ' ')"; bad=$((bad+1))
  fi
done
echo "$T: $N seeds x $COUNT from seed $FIRST, $bad bad"
[ $bad = 0 ]
