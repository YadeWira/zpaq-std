# PZA as a zpaq-std plugin: codec `pza1`

`pas/plugin/build.sh <out dir>` builds `pza.so` (on Windows, or with `FPC`
and `CC` set to cross compilers, `pza.dll` or `pza32.dll`). zpaq-std (2.19.0 or
later) loads it from `codecs/` next to its binary:

    zpaq-std a archive.zpaq files... -sae:pza:pza1     (or -sat: a test archive)

| codec | takes | stream | ZPAQL |
|---|---|---|---|
| `pza1` | gzip, zip and zlib files with at least one deflate stream zlib wrote (kind 0: zlib's parameters, levels 1 to 9) | `pzapza1`'s, version 1: the raw bytes, and each such stream as the bytes it holds and its parameters; every other stream as raw bytes | `PZA1_ZPAQL` (`pza1zpaql.inc`): zpaq -m5's text model, and a PCOMP that deflates the streams again (PPA's `deflate.zl`) |

- The ZPAQL has a model, so zpaq-std compresses each block twice, with it
  and as `-m` says, and keeps the smaller one ("zpaqsam").
- `query(ZS_QUERY_ZPAQL_ARGS)` gives `$3 | $4 << 8 | $5 << 16`: log2 of the
  PCOMP's H in words and of its M in bytes, and the MATCH's hash table.
- `query(ZS_QUERY_SEGMENTS)` is 1: the decoder starts afresh after each
  segment, so several files share a block.
- What the streams of a file hold is kept up to 16 times the file + 1 MiB,
  and 256 MiB in all; what passes it stays as raw bytes, and is never held
  in memory. `query(ZS_QUERY_WEIGHT)` is about what a file holds, and a
  block's files hold 64 MiB together at most
  (`query(ZS_QUERY_GROUP_WEIGHT)`), since any zpaq extracts a block on one
  thread.
- The files it does not take go, with `+rcmd`, to the card's `fallback_ma`
  or `fallback_m`.
- `detect` runs the whole segment search (a file it takes and `compress()`
  refuses would send its whole group to `-m`).
- Every block carries its decoder: any zpaq extracts it without the plugin
  (checked with zpaq 7.15).

Streams of other encoders (GNU gzip, Info-ZIP, 7-Zip, kinds 1 to 3) are
kept as raw bytes in `pza1`: their recipes need PPA's predictor, which has
no ZPAQL. The `pza` command rebuilds them all.

`tools/zpaqstd_tarball.sh` makes the sources zpaq-std vendors (`VENDOR.md`).

The name is frozen with its stream and decoder: a new stream or decoder is
a new codec name, and `pza1` stays to read. `tools/gen_pzadec.py --check`
(CI) fails when `pza1zpaql.inc` is not what its sources make; the compiler
(`vendor/pja`) and `deflate.zl` (`vendor/ppa/zpaql`) are pinned.
