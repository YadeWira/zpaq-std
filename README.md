# zpaq-std

**A fork by [YadeWira](https://github.com/YadeWira), based on `fcorbelli/zpaqfranz` 66.2.**

A deduplicated, multi-version archiver (originally [zpaq](http://mattmahoney.net/dc/zpaq.html) by Matt Mahoney, with most of the code coming via Franco Corbelli's `zpaqfranz`), with **23 bundled, swappable compression libraries** (30 `-ma` switches, every one of them opening in any zpaq), lossless **JPEG, JPEG-LS and JPEG 2000** recompression with `-sa`, and **zero system dependencies**.

Think of it as a single-file "Time Machine": every run only adds the deltas, so 5 daily backups of the same data cost roughly **the same space as 1**. The archive is **append-only**, so `rsync --append` over a slow link only transfers what was added.

More documentation: the **[wiki](https://github.com/YadeWira/zpaq-std/wiki)**. Releases: **[Releases](https://github.com/YadeWira/zpaq-std/releases)**.

| Component | Status |
|---|---|
| CI | [![CI][ciBadge]][ciLink] |
| Latest release | [![Release][relBadge]][relLink] |

## Platforms

| OS | Architectures | State |
|---|---|---|
| Windows (7 and later) | x86-64 | release binary; built and tested in CI, and on Windows 7 before each release |
| Windows (7 and later) | x86 | release binary; built and tested in CI, and on Windows 7 before each release |
| Linux | x86-64 | release binary; built and tested in CI and on the host (full test battery) |
| Linux | x86 (32-bit) | release binary; built and tested in CI and on the host |
| Linux | AArch64 | release binary; built and tested in CI; archives byte-identical to x86-64 |
| macOS (11 and later) | AArch64 | release binary (from CI); built and tested in CI; archives byte-identical to Linux x86-64 |

In CI every built-in method (`-m1`..`-m5` and every `-ma` switch that is not
plugin-only) compresses, extracts and tests on each platform, and the archives are
compared byte for byte: Linux and macOS with Linux x86-64, Windows x86 with Windows
x86-64 (on Windows the archive also stores each file's creation and access dates). The
32-bit builds write other, equally valid, bytes for four methods: `-ma:brotli`,
`-ma:lz6hc:0`, `-ma:lz4f` and `-ma:lz5f`. Every platform reads what any other writes.

---

## Defaults and languages

- **Without `-m`, `a` writes `-m8l`** (since 2.15.0, as zpaqfranz 65.22; `-m8` from
  2.0.0 to 2.14.0): zstd blocks with their ZPAQL decoder, so any zpaq extracts them, very
  fast to extract. The `l` is zstd's long distance matching: the repetitions far apart
  in a block. `-m1`..`-m5` are as ever; `-m7` and `-m9` are two zstd levels by name.
  Before 2.0.0 the default was `-m1`.
- **The levels have names** (since 2.8.0, as zpaqfranz 65.18): `-lean` (`-m80`, two
  threads: weak hardware), `-fast` (`-m80`), `-normal` (`-m8l`, the default), `-good`
  (`-m9`), `-better` (`-m7`), `-ultra` (`-m6`), `-max` (`-m5`) and, since 2.15.0, `-xl`
  (`-m86l`: virtual machines, disk images, big files). One level only, and
  not with `-m`. **`-fast` changed its meaning in 2.8.0**: it was the switch that stores
  the history for a fast `l` (the default, so it was rarely written); that one is now
  `-lfast`, and `-nofast` still works as the old name of `-nolfast`.
- **Franzen** (since 2.8.0): `-franzen <password>` (or the `FRANZFRANZEN` variable)
  encrypts the archive with ChaCha20-Poly1305, as `archive.zpaq.franzen`, and the
  `franzen` command encrypts and decrypts single files; zpaqfranz 65.18 reads and
  writes the same files. Its cryptography, franzsodium, is built in: nothing to
  install. `-key` (AES) is as before, and the two can be used together.
- **From zpaqfranz 65.21** (since 2.12.0): **`-wim`** (Windows, NTFS, with `-image` or
  `ac`): the daily image of a drive no longer reads the blocks that did not change since
  the run before, and `-wimcheck` reads them anyway and compares; **`-json`**: stdout is
  one JSON object per line, for a program that reads it; **`x -listfrom thefile`**: the
  names to extract come from a file; `x` obeys `-mindate`, `-maxdate`, `-minsize` and
  `-maxsize` (it ignored them and extracted everything).
- **From zpaqfranz 65.22** (since 2.15.0): **`-compress X`**, a method for each kind of
  file (`-compress "text:5;media:0;packed:0;*:8"`, by group, extension or size), with a
  table at the end that says what each group did; the last line of `a` says how much
  was written and how big the archive is.
- **A JIT for ARM64** (since 2.15.0, Linux and macOS): the model of `-m3`..`-m5` and every
  ZPAQL decoder are turned into ARM64 code, as libzpaq does on x86: about 1.5 to 2 times
  faster there, the same archives. `-nojit` turns the JIT off (it did nothing before).
- **The help in five languages**: English, Italian, Russian, Spanish (neutral Latin
  American) and Portuguese (Brazil), with `-eng`, `-it`, `-ru`, `-es`, `-pt`, the
  `ZPAQFRANZ_LANG` variable (`en it ru es pt`), or the system's language.

## What it does

- **Deduplicated** — identical blocks across files and versions are stored once
- **Versioned** — each run is a new "snapshot" inside the same `.zpaq` file
- **Compressed** — zpaq's internal codecs, or an external compressor chosen per archive (`-ma`)
- **Append-only** — never modifies existing data; ideal for incremental cloud sync
- **Self-verifying** — CRC-32, XXHASH64 and SHA-1 per block, optionally SHA-2/SHA-3/Whirlpool/BLAKE3
- **One archive file** — no repositories, no databases, no temp files

---

## External compression: `-ma:algo:N`

Pick **which algorithm compresses each block**, with nothing to install: everything
is bundled under `compressors/`. Every block carries its own decoder written in
ZPAQL, so **any zpaq extracts the archive** (zpaq 7.15, zpaqfranz); zpaq-std decodes
natively, at full speed. Details: [wiki: Portable codecs](https://github.com/YadeWira/zpaq-std/wiki/Portable-codecs).

```bash
zpaq-std a backup.zpaq /data -ma:zstd:3          # fast, balanced
zpaq-std a docs.zpaq ~/Documents -ma:brotli:11   # best ratio on text
zpaq-std a media.zpaq /photos -ma:flzma2:9       # strong LZMA2
```

| Switch | Library | Levels | Default |
|---|---|---|---|
| `-ma:zstd:N` | [zstd](https://github.com/facebook/zstd) 1.6.0 | 1–22 | 3 |
| `-ma:brotli:N` | [brotli](https://github.com/google/brotli) 1.2.1 | 0–11 | 11 |
| `-ma:lzma:N` | [LZMA SDK](https://www.7-zip.org/sdk.html) 26.06 | 0–9 | 6 |
| `-ma:flzma2:N` | [fast-lzma2](https://github.com/YadeWira/ultra-fast-lzma2/tree/master/fast-lzma2) 1.2.1 | 1–10 | 5 |
| `-ma:uflzma2:N` | [ultra-fast-lzma2](https://github.com/YadeWira/ultra-fast-lzma2) 1.7.0 | 1–11 | 5 |
| `-ma:lz:N` | [lzlib](https://www.nongnu.org/lzip/lzlib.html) 1.16 | 0–9 | 6 |
| `-ma:bzip2:N` | [bzip2](https://sourceware.org/bzip2/) 1.0.8 | 1–9 | 9 |
| `-ma:deflate:N` | [libdeflate](https://github.com/ebiggers/libdeflate) 1.27 | 0–12 | 6 |
| `-ma:lizard:N` | [lizard-ex](https://github.com/YadeWira/lizard-ex) 2.4.0 (Lizard 2.1's format) | 10–49 | 17 |
| `-ma:lz5:N` / `lz5hc` / `lz5f` | [lz5-ex](https://github.com/YadeWira/lz5-ex) 1.5.6 | 1–15 | 9 |
| `-ma:snappy:N` | [Snappy](https://github.com/google/snappy) 1.3.1 | 1–2 | 2 |
| `-ma:lzfse` | [lzfse-ex](https://github.com/YadeWira/lzfse-ex) 1.0.4 | 0–1 | 1 |
| `-ma:hs:N` | [heatshrink-ex](https://github.com/YadeWira/heatshrink-ex) 0.7.2 | 0–2 | 1 |
| `-ma:bzip3:N` | [bzip3](https://github.com/iczelia/bzip3) 1.5.5 | 1–9 | 9 |
| `-ma:bsc:N` | [libbsc](https://github.com/IlyaGrebnov/libbsc) 3.4.1 (1–9: sort transform; 10: BWT) | 1–10 | 3 |
| `-ma:lzh:N` | [lzham-ex](https://github.com/YadeWira/lzham-ex) 1.1.1 (LZHAM 1.0) | 1–4 | 4 |
| `-ma:ppmd:N` / `ppmd:N:M` | PPMd var.H ([7-Zip SDK](https://www.7-zip.org/sdk.html)); N is the model order, M its memory in MB (1–1024, 64 unless told) | 2–32 | 6 |
| `-ma:kanzi:N` | [kanzi](https://github.com/flanglet/kanzi-cpp) 2.6.0 | 1–9 | 2 |
| `-ma:zxc:N` | [zxc](https://github.com/hellobertrand/zxc) 1.1.0 | 1–7 | 3 |
| `-ma:lz6:N` / `lz6hc` | [lz6](https://github.com/YadeWira/lz6) 2.3.0: `lz6` is its seq engine (since 2.10.0; other zpaqs need 64 MiB a block to extract), `lz6hc` its LZ5 v1.5 profile (0 fast, 1–15 HC: what `-ma:lz6` was up to 2.9.0) | 1–13 / 0–15 | 7 / 0 |
| `-ma:lz6hc2:N` | [lz6](https://github.com/YadeWira/lz6) 2.3.0: its hc v2 format (since 2.23.0), a byte-aligned LZ made for decoding speed; other zpaqs need 64 MiB a block to extract | 1–15 | 9 |
| `-ma:lz4:N` / `lz4hc` / `lz4f` | [LZ4](https://github.com/lz4/lz4) 1.11.1 | 1–12 | 9 |
| `-ma:lzav:N` | [LZAV](https://github.com/avaneev/lzav) 7.2 | 0–1 | 1 |
| `-ma:sylz:N` / `sylzec` | [sylz](https://github.com/YadeWira/syc) (syc v1.0.0), plugin only: `sylz` is format v4, `sylzec` its Huffman-coded literals (format v5; both in sylz.dll) | 0–10 | 1 |

#### Experimental

Their **encoder** may still change between releases; what is already written stays
readable. See [issue #3](https://github.com/YadeWira/zpaq-std/issues/3).

| Switch | Library | Levels | Default |
|---|---|---|---|
| `-ma:bz2:N` | [bz2-ng](https://github.com/tfenne/bz2-ng) 517948e | 1–9 | 9 |

What each codec's levels mean, and notes on some of them (kanzi, lzh, bz2):
[wiki: Usage](https://github.com/YadeWira/zpaq-std/wiki/Usage#codec-notes). `codecinfo` lists them all; `codecinfo <codec>`
shows its card (author, repository, version, hashes).

---

## Specific Algorithms: `-sa`

`-sa` stands for *specific algorithms*: zpaq-std's codecs for specific formats.

```bash
zpaq-std a photos.zpaq /photos -sa                   # every codec: PJA's family (JPEG...) and PPA's (PNG, JNG)
zpaq-std a photos.zpaq /photos -sa:pja               # PJA's family: pjax78, pja78, pjall8, pjals8, pjalsx8, pja2k
zpaq-std a photos.zpaq /photos -sa:pjals8 -ma:zstd   # only JPEG-LS; the rest with zstd
```

#### Stable

Since 2.6.0 (PJA 0.9.6, whose codecs are frozen: names, streams and ZPAQL decoders).

| Switch | Library | Takes | Levels | Default |
|---|---|---|---|---|
| `-sa:pja` / `pjax78` / `pja78` / `pjall8` / `pjals8` / `pjalsx8` / `pja2k` | [PJA](https://github.com/YadeWira/PJA) 0.9.18, plugin only (`pja.dll` or `.so`) | JPEG, lossless JPEG, JPEG-LS, JPEG 2000 | 2 | 2 |

`pja` is the family: its six codecs, tried in this order. Each name alone is that codec:

- `pjax78`: JPEG that needs PJA's format v6: MPO and Ultra HDR (big JPEGs after the EOI), 12 bits, DNL, DRI without RST;
- `pja78`: JPEG: baseline, progressive, arithmetic-coded;
- `pjall8`: lossless JPEG (SOF3): 2 to 16 bits, predictors 1–7;
- `pjals8`: JPEG-LS;
- `pjalsx8`: JPEG-LS with subsampled components;
- `pja2k`: JPEG 2000: JP2, JPX, JPM, Motion JPEG 2000 and codestreams (HTJ2K stays as bytes).

Since 2.24.0, PPA too (0.9.0; `ppa1` and `ppa2` frozen).

| Switch | Library | Takes | Levels | Default |
|---|---|---|---|---|
| `-sa:ppa` / `ppa1` / `ppa2` | [PPA](https://github.com/YadeWira/PPA) 0.9.0, plugin only (`ppa.dll` or `.so`), since 2.9.0 (`ppa2` since 2.24.0) | `ppa1`: PNG, APNG and MNG whose images are 8-bit gray, gray+alpha, RGB or RGBA (Adam7 too), up to 7 MiB of image a file; `ppa2`: JNG, and MNG with JNG | 1 | 1 |

`ppa1` rebuilds the file's deflate streams, so the PNG comes back byte for byte
(20 photos as PNG: 65.6% of their size, against 100% with `-m1` and 96.3% with
`-m5`). `ppa2` takes a JNG's JPEG with PJA's model and the rest with `ppa1`'s.
Their formats and ZPAQL decoders are frozen. Without the plugin any zpaq runs
its ZPAQL decoder, slowly, so a group of its files is kept to 7 MiB of image.
`-sa` alone uses every codec whose plugin is in `codecs/`, and says which plugin
is not there; a codec that is written (`-sa:ppa`) needs its plugin.

Files are chosen by their contents, never by name; the rest is compressed as
`-m`/`-ma` say. The files a codec takes share a block, whatever lies between them:
the other files wait until it is full (JPEGs from the same camera and settings are
put next to each other first), and where it takes
fewer bytes the block also goes through an LZ77 that finds what repeats across
them (the same picture saved again: 244 arithmetic-coded JPEGs to 18.6% of their
size, against 71% without it). Since 2.1.0 JPEG goes with PJA's stream v7 (`pja7`,
`pjax7`): 1–3% smaller and faster both ways; archives made with `pja` and `pjax`
are still read. JPEG 2000 is slow: the plugin writes and reads about 0.3 MB/s, and
without the plugin any zpaq runs its ZPAQL decoder several times slower still. Every
block is decoded back by the plugin before it is written (`-sat` also runs the ZPAQL).
The plugin comes in the `extra-codecs` download. More:
[wiki: Usage](https://github.com/YadeWira/zpaq-std/wiki/Usage#specific-algorithms--sa).

**`-jpg` (Komla, from zpaqfranz 66.2) or `-sa`?** Since 2.22.0 zpaq-std also has
zpaqfranz's `-jpg`, experimental there: each JPEG stored as `x.jpg.komla`, made by
Komla strong. It is about as small as `-sa` (151 photos: 56.1 MB with `-jpg`,
57.1 MB with `-sa`; 86 varied JPEGs: 62.1 and 61.8), but `-sa` extracts 1.2 to 2.3
times as fast, and every zpaq gives back the JPEG of its blocks; the `.komla` comes
back as a JPEG only with `x -jpg` of zpaq-std 2.22.0+ or zpaqfranz 66.2+. **For
JPEG, use `-sa`.**

#### `+rcmd`: the codec recommends the method of the files it does not take

```bash
zpaq-std a photos.zpaq /photos -sa:pja+rcmd      # for PJA's codecs (also -sa:pja+2+rcmd)
zpaq-std a photos.zpaq /photos -sa -rcmd -m5     # -rcmd: for every codec of -sa
```

Since 2.9.0, and only when asked for. A codec knows its format: a JPEG that PJA
does not take (damaged, or of a kind it does not handle) is still a JPEG, and
PJA says which method suits it best. With `+rcmd` the files of a codec's format
that it does not take go to blocks of their own, with the first method of the
codec's list that this zpaq-std has: an `-ma` codec first, else an `-m` level
(`codecinfoex` shows both lists). So do the files it would take that are partly
in the archive already, and a group it takes that gives no gain. Every other
file keeps the `-m`/`-ma` of the command.

The recommendation holds even when the command has `-m` or `-ma`. A recommended
`-ma` is used only if its output and its ZPAQL decoder together are smaller than
the block; else the block goes as the command says. With a strong `-m` it may
trade size for time: on a 127 MB mix with PNGs that are not taken, `-m5` with
`+rcmd` was 0.4% bigger and took 87 s instead of 197 s; with no `-m`, 0.6% smaller.
Whoever wants the smallest archive with `-m5` leaves it out. `-sat` says what
each file and each block got.

---

## The library: `libzpaqstd` (experimental, since 2.19.0)

zpaq-std's compressor inside another program: a stream in, a stream out, with zpaq's levels
(`-m0` to `-m5`) and the `-ma` codecs written in C or C++. It is the compressor only: no
archive, no versions, none of the commands.

```c
int zpaqstd_run(int argc, char **argv, intptr_t in, intptr_t out, intptr_t err);
const char *zpaqstd_version(void);
```

`c -m3 -t8` compresses what it reads from `in` to `out`, `d` gives it back; `in`, `out` and
`err` are file descriptors (Linux) or handles (Windows), pipes too. It returns a code (0 right,
4 damaged data) and never ends the process. What it writes is a standard ZPAQ stream, which any
zpaq reads, the same bytes whatever the threads and the platform. Each release has it for Linux
and Windows, x64 and x86 (`...-lib.zip`; the Windows DLLs need nothing but Windows, from
Windows 7), and the same without bzip3 (`...-lib-nobzip3.zip`), whose codecs are all under
permissive licenses, for a program that links the library into itself. Experimental: the stream is settled, an argument or a return code may still change.
More: [lib/README.md](lib/README.md).

---

## Build

Only a C++ compiler (g++, clang++) and GNU make; no library to install. On macOS,
also `llvm-objcopy` (`brew install llvm`).

```bash
make                                      # optimized build
make CROSS_COMPILE=x86_64-w64-mingw32-    # 64-bit Windows
make CROSS_COMPILE=i686-w64-mingw32-      # 32-bit Windows (Windows 7 and later)
make m32                                  # 32-bit Linux (needs g++-multilib)
make CROSS_COMPILE=aarch64-linux-gnu-     # Linux AArch64
make plugins                              # program + every codec as a plugin (make clean first)
make lib                                  # libzpaqstd (LIBTARGET=linux64|linux86|win64|win32; make clean after)
make install                              # to /usr/local/bin (or PREFIX=/opt)
```

Each release has, per platform, the full program and `extra-codecs.zip` (the codecs
that are only plugins: sylz, sylzec and pja, to put in `codecs/` next to the program),
and, except on macOS, `plugins.zip` (a small
program and the codecs as plugins; zstd, which the default method uses, stays in the
program). Targets, plugins and
cross-compiling: [wiki: Building](https://github.com/YadeWira/zpaq-std/wiki/Building).

---

## Usage

- `a` archive files into the .zpaq
- `x` extract (`-until N` picks a version, `-to dir/` renames)
- `l` list contents of a version
- `i` show all versions and their stats
- `t` test the archive
- `version` how this zpaq-std was built, what is inside and where it runs, with the
  SHA-256 of the executable (also `-v` or `--version`): the lines to paste when reporting
  a problem
- `codecinfo` the codecs at a glance; `codecinfo <codec>` its card
- `scanfiles <folder>` what kinds of files a folder holds, how many and how big, by their
  contents (`-fastsf`: by extension only, faster; `-t0`: every core), with the `-sa` codec
  that would try each kind and the files whose extension says another kind

The built-in help documents **66** commands (`zpaq-std h <command>`), and
`zpaq-std h voodoo` lists every switch. `-popgui` shows a native progress window on
Windows (for installers); `pakka`, `-catpaqmode` and `-json` are for GUIs. More:
[wiki: Usage](https://github.com/YadeWira/zpaq-std/wiki/Usage).

---

## Verification

The test harness is in **`test/testlab/`**: round trips over every codec and
command, damaged archives, archives of published releases (golden), comparisons
between versions, Windows 7. On every push, CI (`.github/workflows/ci.yml`, with
`test/ci/`) builds the six platforms above and runs every built-in method on each.
See [wiki: Verification](https://github.com/YadeWira/zpaq-std/wiki/Verification).

---

## Why a fork

The original zpaq 7.15 (Matt Mahoney, 2009–2016) is unmaintained. This fork keeps the archive format and the dependency-free build of its upstream lineage and adds the **bundled-compressor** philosophy: pick the algorithm at archive time, no host setup needed. See [CONTRIBUTORS](CONTRIBUTORS) for full attributions.

**Version numbers** are `MAJOR.MINOR.PATCH` (details on the [wiki](https://github.com/YadeWira/zpaq-std/wiki)).

---

## License

MIT (see `LICENSE` and `COPYING`). Third-party libraries in `compressors/` keep their original licenses (BSD, MIT, Apache 2.0, LGPL-3.0 for bzip3, public domain), each in its folder.

[`THIRD-PARTY-LICENSES.txt`](THIRD-PARTY-LICENSES.txt) lists everything from other authors that the release binaries contain, with the full text of each license. It is attached to every release; redistribute it with the binaries. `python3 tools/third_party_licenses.py > THIRD-PARTY-LICENSES.txt` rebuilds it.

[ciBadge]: https://github.com/YadeWira/zpaq-std/actions/workflows/ci.yml/badge.svg "Continuous Integration"
[ciLink]: https://github.com/YadeWira/zpaq-std/actions/workflows/ci.yml
[relBadge]: https://img.shields.io/github/v/release/YadeWira/zpaq-std "Latest release"
[relLink]: https://github.com/YadeWira/zpaq-std/releases/latest
