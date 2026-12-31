# PZA: the zpaq-std plugin, codec `pza1`

PZA (https://github.com/YadeWira/PZA), commit `50dc8e2` (tag `v0.3.0`). Only the
sources the plugin is built from, made by `tools/zpaqstd_tarball.sh`. MIT
(`LICENSE`); `NOTICE` has the third-party notes (PPA's deflate engine, MIT,
same author, with libdeflate's, zopfli's and zlib-ng's compressors; libzpaq,
public domain; PJA's ZPAQL compiler, MIT). Nothing GPL. Experimental.

## The codec

One codec, index 0 of `zpaqstd_codecs_v1` (and `zpaqstd_codec_v1`), ABI 1:

| codec | takes | stream | ZPAQL |
|---|---|---|---|
| `pza1` | a gzip, zip or zlib file with at least one deflate stream of zlib's parameters (levels 1 to 9) | version 1 (`pas/pzapza1.pas`): those streams as the bytes they hold and their parameters, every other byte as it is | `PZA1_ZPAQL` (`pas/plugin/pza1zpaql.inc`), 8853 bytes of PCOMP: zpaq -m5's text model, `comp 9 16 $3 $4 25`, and a PCOMP that deflates the streams again |

- `query(ZS_QUERY_ZPAQL_ARGS)` gives `$3 | $4 << 8 | $5 << 16`.
  `query(ZS_QUERY_SEGMENTS)` = 1. `query(ZS_QUERY_WEIGHT)` = about what the
  file holds inflated, `query(ZS_QUERY_GROUP_WEIGHT)` = 64 MiB.
- **Expansion**: a stream holds at most 16 times the file + 1 MiB, and never
  more than 256 MiB (so `$4` is at most 28). A deflate stream that would pass
  that is given up while it is inflated and stays as raw bytes; if none is
  left, the file is refused.
- **Memory**, in the calling thread, all freed when the call returns:
  compress() and detect about 4 to 7 times what the largest stream holds,
  on top of the stream itself; decompress() about 3 times the stream.
  Nothing is kept per thread.
- `zpaqstd_detect_v1`: 1 if pza1 takes the file (it runs the whole search,
  as compress() does), 2 for a gzip, zip or zlib file it does not take (for
  `+rcmd`: the card has `fallback_ma` and `fallback_m`), else 0. By the bytes
  only; no global state.
- compress() does not verify: zpaq-std decodes every block.
- The ZPAQL is handed out as `ZS_DATA_ZPAQL_ARGS` only.
- `pza1` is frozen since PZA 0.1.0: its stream and its ZPAQL byte for byte.
  A change to either is a new codec name; `pza1` stays in the plugin to read.
- No library and no C runtime. On Windows it takes its memory from the
  process heap (`pas/pzaheap.pas`).
- With no memory left a call gives `ZS_ERR_MEMORY` (detect 0), and neither
  ends the host nor damages its heap (`vendor/pja/pas/pjareserve.pas`, PJA's;
  PZA 0.2.1 and earlier could do both).

## Building

FreePascal 3.2.2 and a C compiler for the same target. From this directory,
one target a call:

```sh
sh pas/plugin/build.sh out                                              # out/pza.so
FPC="fpc -Twin64 -Px86_64" CC=x86_64-w64-mingw32-gcc sh pas/plugin/build.sh out   # out/pza.dll
FPC="ppc386 -Twin32 -n -Fu<rtl>" CC=i686-w64-mingw32-gcc sh pas/plugin/build.sh out  # out/pza32.dll
FPC="ppc386 -n -Fu<rtl>" CC="gcc -m32" sh pas/plugin/build.sh out       # out/pza.so, 32 bits
FPC="ppca64 -n -Fu<rtl>" CC=aarch64-linux-gnu-gcc sh pas/plugin/build.sh out      # out/pza.so, arm64
```

`FPC` may carry its own options (units, `-n`). `PZA_COMMIT=50dc8e2` puts
the commit in the codec's card (outside PZA's repository git cannot tell).
zpaq-std loads `codecs/pza.so` (`codecs\pza.dll`) next to its binary.

## SHA-256 of the files

`SHA256SUMS` beside this file.
