# zpaq-std

**A fork by [YadeWira](https://github.com/YadeWira), based on `fcorbelli/zpaqfranz` 67.1.**

A deduplicated, multi-version archiver (originally [zpaq](http://mattmahoney.net/dc/zpaq.html) by Matt Mahoney, most of the code via Franco Corbelli's `zpaqfranz`), with **23 bundled compression libraries** you pick per archive (`-ma`), lossless recompression of **JPEG, JPEG 2000, PNG, Ogg Vorbis and MP3** (`-sa`), and **no system dependencies**.

Think of it as a single-file "Time Machine": every run adds only what changed, so 5 daily backups of the same data cost about **the same space as 1**. The archive is **append-only**, so `rsync --append` sends only what was added.

[![CI][ciBadge]][ciLink] [![Release][relBadge]][relLink]

**Documentation: the [wiki](https://github.com/YadeWira/zpaq-std/wiki)** ·
**Downloads: [Releases](https://github.com/YadeWira/zpaq-std/releases)**

## Quick start

```bash
zpaq-std a backup.zpaq /data              # add (only what changed since the last run)
zpaq-std l backup.zpaq                    # list the latest version
zpaq-std x backup.zpaq -to restore/       # extract (-until N: an older version)
zpaq-std t backup.zpaq                    # test
zpaq-std a backup.zpaq /data -ma:zstd:19  # choose the compressor
zpaq-std a photos.zpaq /photos -sa        # recompress JPEG, JPEG 2000, PNG losslessly
```

`zpaq-std h <command>` explains each of its 66 commands; `zpaq-std h voodoo` lists every
switch. The help speaks English, Italian, Russian, Spanish and Portuguese (`-eng`, `-it`,
`-ru`, `-es`, `-pt`, or the system's language).

## What it does

- **Deduplicated**: identical blocks across files and versions are stored once
- **Versioned**: each run is a new snapshot inside the same `.zpaq` file
- **Append-only**: existing data is never rewritten; ideal for incremental cloud sync
- **Self-verifying**: CRC-32, XXHASH64 and SHA-1 per block, optionally SHA-2/SHA-3/BLAKE3
- **Portable archives**: every block carries its own decoder (ZPAQL), so **any zpaq** (zpaq 7.15, zpaqfranz) extracts it, whatever compressor wrote it
- **Encryption**: `-key` (AES) and `-franzen` (ChaCha20-Poly1305, as zpaqfranz)

Without `-m`, `a` uses `-m8l` (zstd, very fast to extract). The levels also have names:
`-fast`, `-normal` (the default), `-good`, `-better`, `-ultra`, `-max`, `-xl`.
More: [wiki: Usage](https://github.com/YadeWira/zpaq-std/wiki/Usage).

## Compressors: `-ma:codec:N`

All bundled under `compressors/`, nothing to install; zpaq-std decodes them natively at full speed.

| Switch | Library | Levels | Default |
|---|---|---|---|
| `-ma:zstd` | [zstd](https://github.com/facebook/zstd) 1.6.0 | 1–22 | 3 |
| `-ma:brotli` | [brotli](https://github.com/google/brotli) 1.2.1 | 0–11 | 11 |
| `-ma:lzma` | [LZMA SDK](https://www.7-zip.org/sdk.html) 26.07 | 0–9 | 6 |
| `-ma:flzma2` | [fast-lzma2](https://github.com/YadeWira/ultra-fast-lzma2/tree/master/fast-lzma2) 1.2.2 | 1–10 | 5 |
| `-ma:uflzma2` | [ultra-fast-lzma2](https://github.com/YadeWira/ultra-fast-lzma2) 1.7.1 | 1–11 | 5 |
| `-ma:lz` | [lzlib](https://www.nongnu.org/lzip/lzlib.html) 1.16 | 0–9 | 6 |
| `-ma:bzip2` | [bzip2](https://sourceware.org/bzip2/) 1.0.8 | 1–9 | 9 |
| `-ma:bzip3` | [bzip3](https://github.com/iczelia/bzip3) 1.5.5 | 1–9 | 9 |
| `-ma:bsc` | [libbsc](https://github.com/IlyaGrebnov/libbsc) 3.4.1 | 1–10 | 3 |
| `-ma:ppmd` | PPMd var.H ([7-Zip SDK](https://www.7-zip.org/sdk.html)) | 2–32 | 6 |
| `-ma:kanzi` | [kanzi](https://github.com/flanglet/kanzi-cpp) 2.6.0 | 1–9 | 2 |
| `-ma:deflate` | [libdeflate](https://github.com/ebiggers/libdeflate) 1.27 | 0–12 | 6 |
| `-ma:lzh` | [lzham-ex](https://github.com/YadeWira/lzham-ex) 1.1.1 | 1–4 | 4 |
| `-ma:zxc` | [zxc](https://github.com/hellobertrand/zxc) 1.1.0 | 1–7 | 3 |
| `-ma:lz4` / `lz4hc` / `lz4f` | [LZ4](https://github.com/lz4/lz4) 1.12.0 | 1–12 / 1–12 / 1–15 | 9 |
| `-ma:lzav` | [LZAV](https://github.com/avaneev/lzav) 7.2 | 0–1 | 1 |
| `-ma:lz5` / `lz5hc` / `lz5f` | [lz5-ex](https://github.com/YadeWira/lz5-ex) 1.5.8 | 1–15 | 9 |
| `-ma:lz6` / `lz6hc` / `lz6hc1` | [lz6](https://github.com/YadeWira/lz6) 2.5.0 | 1–13 / 1–15 / 0–15 | 7 / 9 / 0 |
| `-ma:lizard` | [lizard-ex](https://github.com/YadeWira/lizard-ex) 2.4.0 | 10–49 | 17 |
| `-ma:snappy` | [Snappy](https://github.com/google/snappy) 1.3.1 | 1–2 | 2 |
| `-ma:lzfse` | [lzfse-ex](https://github.com/YadeWira/lzfse-ex) 1.0.4 | 0–1 | 1 |
| `-ma:hs` | [heatshrink-ex](https://github.com/YadeWira/heatshrink-ex) 0.7.2 | 0–2 | 1 |
| `-ma:sylz` / `sylzec` | [sylz](https://github.com/YadeWira/syc) (syc v1.0.0), plugin only | 0–10 | 1 |

#### Experimental

Their encoder may still change between releases; what is already written stays readable
([issue #3](https://github.com/YadeWira/zpaq-std/issues/3)).

| Switch | Library | Levels | Default |
|---|---|---|---|
| `-ma:bz2` | [bz2-ng](https://github.com/tfenne/bz2-ng) 517948e | 1–9 | 9 |

`codecinfo` lists them; `codecinfo <codec>` shows its card. What each level means:
[wiki: Usage](https://github.com/YadeWira/zpaq-std/wiki/Usage#codec-notes) and
[wiki: Portable codecs](https://github.com/YadeWira/zpaq-std/wiki/Portable-codecs).

## Specific algorithms: `-sa`

Codecs for specific formats, chosen by each file's contents. They give the file back
byte for byte, and the archive still opens in any zpaq (slowly, without the plugin).
The plugins come in the `extra-codecs` download, to put in `codecs/` next to the program.

```bash
zpaq-std a photos.zpaq /photos -sa                   # every codec whose plugin is there
zpaq-std a photos.zpaq /photos -sa:pja -ma:zstd      # only PJA's; the rest with zstd
```

| Switch | Plugin | Takes |
|---|---|---|
| `-sa:pja` | [PJA](https://github.com/YadeWira/PJA) 0.9.27 | JPEG (also MPO, Ultra HDR, arithmetic-coded), lossless JPEG, JPEG-LS, JPEG 2000 |
| `-sa:ppa` | [PPA](https://github.com/YadeWira/PPA) 0.9.5 | PNG, APNG, MNG, JNG |
| `-sa:pmpa` | [PMPA](https://github.com/YadeWira/PMPA) 0.9.6 | MP1, MP2, MP3 |

#### Experimental

| Switch | Plugin | Takes |
|---|---|---|
| `-sa:poa` | [POA](https://github.com/YadeWira/POA) 0.8.3 | Ogg Vorbis |
| `-sa:pza` | [PZA](https://github.com/YadeWira/PZA) 0.4.0 | zip (docx, jar, apk...), gzip, zlib. Very slow, so `-sa` alone leaves it out |

For JPEG, `-sa` is about as small as zpaqfranz's `-jpg` (Komla, also in zpaq-std) and
extracts faster. `scanfiles <folder>` shows which codec would take what. More:
[wiki: Usage](https://github.com/YadeWira/zpaq-std/wiki/Usage#specific-algorithms--sa).

## Platforms

| OS | Architectures |
|---|---|
| Windows 7 and later | x86-64, x86 |
| Linux (glibc 2.34 and later: Debian 12, Ubuntu 22.04, RHEL 9) | x86-64, x86, AArch64 |
| macOS 11 and later (theoretical support) | AArch64 |

Every platform reads what any other writes. CI builds and tests Windows and Linux on every
push; each release is also tested on Windows 7. macOS support is theoretical: we have no
Mac, and a release does not wait for its CI job, so treat it as untested unless the
release notes say otherwise.

## The library: `libzpaqstd` (experimental)

zpaq-std's compressor inside another program: a stream in, a stream out, any zpaq reads
the result. Linux and Windows, x64 and x86. See [lib/README.md](lib/README.md).

## Build

Only a C++ compiler (g++, clang++) and GNU make; no library to install.

```bash
make                                      # optimized build
make CROSS_COMPILE=x86_64-w64-mingw32-    # 64-bit Windows
make CROSS_COMPILE=i686-w64-mingw32-      # 32-bit Windows
make plugins                              # program + every codec as a plugin
make install                              # to /usr/local/bin (or PREFIX=/opt)
```

Other platforms, plugins and the library: [wiki: Building](https://github.com/YadeWira/zpaq-std/wiki/Building).
Tests: [wiki: Verification](https://github.com/YadeWira/zpaq-std/wiki/Verification).

## Why a fork

zpaq 7.15 (Matt Mahoney, 2009–2016) is unmaintained. This fork keeps the archive format
and the dependency-free build, and adds the bundled compressors: pick the algorithm when
you archive, with no setup on the host. Attributions: [CONTRIBUTORS](CONTRIBUTORS).
Versions are `MAJOR.MINOR.PATCH`.

## License

MIT (see `LICENSE` and `COPYING`). The libraries in `compressors/` keep their own
licenses (BSD, MIT, Apache 2.0, LGPL-3.0 for bzip3, public domain).
[`THIRD-PARTY-LICENSES.txt`](THIRD-PARTY-LICENSES.txt), attached to every release, has
the full text of each; redistribute it with the binaries.

[ciBadge]: https://github.com/YadeWira/zpaq-std/actions/workflows/ci.yml/badge.svg "Continuous Integration"
[ciLink]: https://github.com/YadeWira/zpaq-std/actions/workflows/ci.yml
[relBadge]: https://img.shields.io/github/v/release/YadeWira/zpaq-std "Latest release"
[relLink]: https://github.com/YadeWira/zpaq-std/releases/latest
