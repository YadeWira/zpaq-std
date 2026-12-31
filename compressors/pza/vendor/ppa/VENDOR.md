# PPA 0.9.4: the deflate engine, vendored

PPA (https://github.com/YadeWira/PPA), tag `v0.9.4`, commit `56db30a`:
the deflate engine (doc/PREFLATE.md of PPA, here as `PREFLATE.md`) and the
PNG codec,
copied as it is, not renamed, so that PPA's fixes come over as a clean
diff. MIT (`LICENSE`); `NOTICE` has the third-party notes (zlib,
miniz, libdeflate, zlib-ng, zopfli, preflate's ideas).

- `pas/`: ppapreflate and what it uses (ppadeflate, ppazlib, ppacorr,
  ppaminiz, ppalibdeflate, ppazlibng, ppazopfli, ppacrc, ppaarith, ppathreads,
  ppajoin), `ppa.inc`, their C (`ppadeflatec.c ppazlibc.c ppacorrc.c
  ppaminizc.c ppaldfc.c ppazngc.c ppazopc.c ppamemc.c`,
  `ppazngmangle.h`) and PPA's `build_c.sh`
  (PZA builds these objects with the same flags, from `pas/build_c.sh`).
- `vendor/libdeflate`, `vendor/zlib-ng`, `vendor/zopfli`: as PPA vendors them.
- `tests/recipes`: the recipes' golden vectors.
- `zpaql/deflate.zl` (PPA's `pas/plugin/zpaql/deflate.zl`): zlib's deflate
  (kind 0) in zpaqlc's language, which PZA's zpaq-std codec compiles into
  its ZPAQL decoder (with PJA's zpaqlc, `vendor/pja`).

Not taken: ppadeflctx (what is behind libppa's `ppa_deflate_*`); PZA does
its own over ppapreflate.

Nothing here is edited. To update: copy the same files from a newer tag
and change this file.
