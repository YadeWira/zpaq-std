#!/bin/bash
# What the released Linux binaries ask of the system (see PORTABLE in the Makefile): glibc 2.34 at
# most and no libstdc++. Built on a new system without PORTABLE=1 they ask for glibc 2.38 and GCC
# 14's libstdc++, and do not start on Debian 12 or Ubuntu 22.04.
#   glibc_check.sh <file or directory>...      exit 1 if any ELF file asks for more, or if there is none
export LC_ALL=C
MAX=${GLIBC_MAX:-2.34}
bad=0; n=0
while IFS= read -r -d '' f; do
  [ "$(head -c 4 "$f" | tail -c 3 | tr -d '\0')" = ELF ] || continue
  readelf -h "$f" 2>/dev/null | grep -qE 'Type: +(EXEC|DYN)' || continue
  n=$((n+1))
  d=$(readelf -W --version-info --dynamic "$f" 2>/dev/null)
  v=$(grep -oE 'Name: GLIBC_[0-9.]+' <<<"$d" | sed 's/.*_//' | sort -Vu | tail -n 1)
  why=
  [ -n "$v" ] && [ "$(printf '%s\n%s\n' "$v" "$MAX" | sort -V | tail -n 1)" != "$MAX" ] && why="glibc $v: $(readelf -W --dyn-syms "$f" | grep -oE "[^ ]+@GLIBC_${v//./\\.}\b" | sort -u | tr '\n' ' ')"
  grep -q 'NEEDED.*libstdc++' <<<"$d" && why="$why libstdc++ shared"
  if [ -n "$why" ]; then echo "BAD $f: $why"; bad=$((bad+1)); else echo "ok  $f: glibc ${v:-none}"; fi
done < <(find "$@" -type f -print0)
echo "glibc_check: $n files, $bad bad"
[ $n -gt 0 ] && [ $bad = 0 ]
