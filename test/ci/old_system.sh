#!/bin/bash
# Runs a Linux zpaq-std inside an older system (Docker): it must start, compress and extract.
#   old_system.sh <zpaq-std> [image]...      default image: debian:12 (glibc 2.36, GCC 12)
# With a codecs/ folder next to the program its plugins are used too (-ma:kanzi, -ma:snappy, -sa).
P=$(readlink -f "$1"); shift
[ $# -gt 0 ] || set -- debian:12
bad=0
for image in "$@"; do
  echo "== $image"
  docker run --rm --network none -v "$(dirname "$P")":/p:ro -e Z="/p/$(basename "$P")" "$image" bash -c '
    ldd --version | head -1
    mkdir -p /tmp/t/in; cd /tmp/t
    sums() { (cd "$1" && find . -type f -print0 | sort -z | xargs -0 sha256sum); }   # Rocky Linux has no diff
    cp -rL /etc in/ 2>/dev/null
    head -c 3000000 "$Z" > in/program
    sa=; [ -f "$(dirname "$Z")/codecs/pja.so" ] && sa=-sa
    for m in -m1 -m3 -m5 -ma:zstd -ma:kanzi:3 -ma:snappy -ma:lzh $sa; do
      rm -rf a.zpaq out
      "$Z" a a.zpaq in $m -nomore > a.log 2>&1 || { echo "BAD $m: a"; tail -n 5 a.log; exit 1; }
      "$Z" x a.zpaq -to out -nomore > x.log 2>&1 || { echo "BAD $m: x"; tail -n 5 x.log; exit 1; }
      d=out; [ -d out/in ] && d=out/in
      [ "$(sums in)" = "$(sums "$d")" ] || { echo "BAD $m: not the same files"; exit 1; }
      echo "ok  $m $(stat -c%s a.zpaq)"
    done' || bad=1
done
exit $bad
