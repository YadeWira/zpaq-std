### [2.28.3] - 2027-01-01

**The Linux downloads start again on Debian 12, Ubuntu 22.04 and RHEL 9**

- **The Linux binaries and `libzpaqstd.so` ask for glibc 2.34 and no `libstdc++`.** The ones of 2.28.2 ask for glibc 2.38 and GCC 14's `libstdc++`, because of the system they are built on: on Debian 12 and Ubuntu 22.04 they ended with "version `GLIBC_2.38' not found", and the library and `codecs/kanzi.so` did not load. Reported by ytool. Nothing changes in the archives, on Windows, or for who builds zpaq-std from source.
- **`make PORTABLE=1`** is how they are built; `test/ci/glibc_check.sh` says what a binary asks for, and CI starts the Linux ones on Debian 12.

#### Checked

- **Older systems:** the x64 program, the plugins download and both libraries on Debian 12, Ubuntu 22.04 and Rocky Linux 9, and the x86 ones on Debian 12, compress and give back the same data. The ARM64 program does on Debian 12, in CI.
- **The archives:** 80 combinations of method and data on Linux x64, `-sa` included, and 36 calls of the library on x64 and x86 write the same bytes as 2.28.2.
- **The battery** on the release's binary, plugins and libraries, Linux x86 and arm64 (emulated), and Windows 7: what 2.28.2 gave.
- **CI:** every check passes. The macOS binary and plugins come from it; nobody has run them on another Mac.

### [2.28.2] - 2027-01-01

**A damaged archive no longer keeps a core busy for ever; `-ma:flzma2` and `-ma:uflzma2` no longer hang on some healthy data**

- **`-ma` says what it does with a level that its codec does not have** (00759): `-ma:zstd:99` is 22, as before, but it was silent. The levels are the ones `codecinfo` shows; `-ma:lz4f` has 15, not 12 (both tables were wrong).
- **`-ma` written more than once** (00760): the last one wins, as before, and now it says so.
- **Damaged `-ma` data whose ZPAQL decoder lost or gained a byte is an error at once** (`libzpaqstd`, `t`, `x`): it could run for ever, a core at 100%. Every block carries its decoder; with one byte less all that follows is shifted, and it was not taken for a damaged copy of ours, so it was run. Reported by ytool. The blocks without a tag of zpaq-std (`-m1` to `-m5`, `-ma:lz4`, `-ma:lzav`) had the same problem, from zpaq: when their decoder is nearly a known one but not the same, it runs with a limit of steps. Healthy archives are read as before. `test/testlab/suite_damaged_program.py`: `-m1`, `-m2` and 30 codecs, a byte taken away, added or changed.
- **fast-lzma2 1.2.2 and ultra-fast-lzma2 1.7.1** (from 1.2.1 and 1.7.0): `a -ma:flzma2` and `-ma:uflzma2` could run for ever on healthy data, when a two byte repeat began just before a block of the dictionary ended (seen in 2.28.1 at level 1; every earlier version has it). The archives already made are fine, and the format is the same.
- **PJA 0.9.27** (from 0.9.26): a small damaged stream no longer keeps a core busy for seconds. The same codecs, streams and ZPAQL.

#### Checked

- **The archives:** `-m0` to `-m5`, `-m8`, `-m8l`, every `-ma` codec at its first and its default level, and `-sa` on JPEG, PNG, JNG, Ogg, MPEG audio and zip write the same bytes as 2.28.1 on Linux x64. They are read at the same speed.
- **Damaged decoders:** 1,248 cases on Linux x64: none hangs, none is taken for good. Of 500 other blocks, 40 did not end with 2.28.1. On Windows 7, 120 of them, those 40 included, x64 and x86: the same.
- **`-ma:flzma2` and `-ma:uflzma2`:** the data that hung 2.28.1 is compressed and comes back.
- **The battery** on the release's binary, plugins and libraries, Linux x86 and arm64 (emulated), and Windows 7: what 2.28.1 gave.
- **CI:** every check passes. The macOS binary and plugins come from it; nobody has run them on another Mac.

### [2.28.1] - 2026-12-31

**A source folder that is not there is not marked as deleted; `-ma:lzh` archives without its plugin are read again**

- **`a` no longer marks as deleted a source folder that is not there** (a disk that is not mounted, whose folder goes away with it): what the archive has of it stays, `a` says so (00741) and ends with 1, as before. With `-ignore` it ends with 0. A single file that is not there is still marked as deleted, and so is what is gone from a folder that is there. **To record that a whole folder was deleted**, add the folder it was in, or leave it there, empty. For the same reason, a disk that is not mounted but leaves its folder there, empty, still counts as deleted.
- **`-ma:lzh` archives with the plugins download, without `codecs/lzh`:** `x` and `t` said that the archive was damaged (since 1.6.0). It was not: they did not run the decoder that every block carries. Now they do. The full program, zpaq 7.15 and zpaqfranz always read them.
- **PPA 0.9.5, PMPA 0.9.6, POA 0.8.3** (from 0.9.4, 0.9.5, 0.8.2): two more cases of no memory left are errors in PPA. The same codecs, streams and ZPAQL.

#### Checked

- **The archives:** `-m0` to `-m5`, `-m8`, `-m8l`, 27 `-ma` codecs and `-sa` on eight sets (JPEG, PNG, JNG, Ogg, MPEG audio, zip) write the same bytes as 2.28.0 on Linux x64.
- **A source folder that is not there:** 17 cases on Linux and on Windows x64 (Wine); on Windows 7, x64 and x86, relative and absolute. 2.28.0 marked those files as deleted. A mount point that stays there, empty, still counts as an emptied folder.
- **Every `-ma` codec without its plugin:** 42 cases on Linux x64; on Windows 7, `lzh` and four more, x64 and x86.
- **The battery** on the release's binary, plugins and libraries, Linux x86 and arm64 (emulated), and Windows 7, with little memory too: what 2.28.0 gave.
- **CI:** every check passes. The macOS binary and plugins come from it; nobody has run them on another Mac.

### [2.28.0] - 2026-12-31

**zpaqfranz 67.1: what cannot be read is not marked as deleted; `repack` changes hashes and saves the good part of a damaged archive; long names on Windows**

- **zpaqfranz 67.1** (from 66.7: 66.8 and 67.1), its open source merged:
  - **`a` no longer marks as deleted what it cannot read:** a denied folder and, on Windows, a drive letter that is not there or a share that does not answer. A folder that does not exist still counts as deleted: on Linux, that is also a disk that is not mounted.
  - **Long names on Windows:** `-longpath` made again, on shares too; with `-vss` and `q`, files with a path over 250 characters no longer come and go at every run.
  - **`repack`:** `-rehash` (or `-blake3`, `-sha256`...) changes the hashes of the files, and `-force` saves what is good of a damaged archive.
  - **`-to` has one rule:** one `/` between it and the rest of the name, however they are written. **`a dir/ -to copy` now stores `copy/file.txt`; it was `copyfile.txt`.** One file extracted to a folder that is there goes into it (it was an error), and `a -vss` no longer ignores `-to`.
  - **On Linux and macOS, a disk that fills up while extracting is an error;** `x` could leave empty files and say all was well.
  - **Faster:** `-key` with the CPU's AES instructions; `-ssd` with many small files, except in `a -sa`, where it changes nothing. The archives are the same.
  - **The progress of `a`, `t` and `x`** moves inside the blocks too, `-m5` included.
  - **`dir name /s`** finds a file everywhere; **`b -all`** says which cores are fast; **`testbackup`** no longer asks for the password.
  - **Linux with two processors:** all the cores are used, it was half of them.
  - Spanish and Portuguese help for the new and changed lines.
- **`-jitarm` is accepted and not needed:** the JIT for ARM64 of zpaq-std is always on (`-nojit` turns it off).
- **PJA 0.9.26, POA 0.8.2, PZA 0.4.0** (from 0.9.25, 0.8.1, 0.3.0): two more cases of no memory left are errors in PJA. The same codecs, streams and ZPAQL.

#### Checked

- **The archives:** 33 methods (`-m`, `-ma`), with and without `-ssd`, and `-sa` on six sets (photos, MPO, JPEG variants, Ogg, zip with gzip) write the same bytes as 2.27.1 on Linux x64. With `-key`, each version reads what the other writes.
- **`x -stdout`:** 297 cases on Linux x64, every byte right.
- **`repack`:** 2.27.1 reads what it writes with `-rehash`, `-sha256 -quick`, `-m5` and `-ma:zstd`, and from an encrypted multipart; from a damaged archive `-force` saved 48 files of 49.
- **What cannot be read:** a denied folder stays in the archive on Linux and on Windows 7; 2.27.1 marked it as deleted. A drive letter or a share that is not there was not tried.
- **Paths over 260 characters** with `-longpath` on Windows 7, x64 and x86: there and back. Not on a share, nor with `-vss` or `q`.
- **The battery** on the release's binary, plugins and libraries, Linux x86 and arm64 (emulated), and Windows 7, with little memory too: what 2.27.1 gave.
- **CI:** every check passes. The macOS binary and plugins come from it; nobody has run them on another Mac.

### [2.27.1] - 2026-12-30

**`x -stdout` gives every byte; the `-sa` plugins hold when the memory runs out; LZ4 1.12.0**

- **`x -stdout` could give wrong data, with exit code 0** (from zpaqfranz 67.1, [#396](https://github.com/fcorbelli/zpaqfranz/issues/396)): long runs of zeros were left out, and a file that mixes new data with data already in the archive could come out in the wrong order. **The archives are good**; extract again what you restored through `-stdout`. Now a write that fails, or a size that is not the file's, is an error (exit code 2), and `-nomore` on 64 bit Windows no longer puts a line of text before the data.
- **PJA 0.9.25, PPA 0.9.4, PMPA 0.9.5, POA 0.8.1, PZA 0.3.0** (from 0.9.24, 0.9.3, 0.9.3, 0.7.2, 0.2.0): with no memory left, a plugin returns its error. Before, it could end zpaq-std and, on Windows, write outside a block of the heap. The same codecs, streams and ZPAQL.
- **`pmpa1` (`-sa:pmpa`: MP1, MP2, MP3) is stable:** `-sa` no longer warns about it (00737).
- **LZ4 1.12.0** (from 1.11.1; `-ma:lz4`, `lz4hc`, `lz4f`): its many fixes; LZ4 announces security advisories for 1.11.1 and earlier. The format is the same; levels 9 and 10 choose some matches otherwise (+0.003 % on our test set).
- **LZMA SDK 26.07** (from 26.06; `-ma:lzma`): the same bytes.
- **README:** the base is zpaqfranz 66.7; it still said 66.2.

#### Checked

- **`x -stdout`:** 33 files made for it (zeros, pieces already in the archive, text), 297 cases on Linux x64: every byte right; 2.27.0 gives 16 of the 33 wrong. On Windows 7, x64 and x86, 20 of 20 right; 11 of 20 were wrong.
- **Little memory on Windows 7:** `-sa` with the five plugins, x64 and x86, under 12 limits from 20 to 100 MB (120 cases): each one finishes, and its file comes back, or ends with an error. 2.27.0 crashed in one.
- **The archives:** `-sa` on seven sets (photos, JPEG variants, PNG, JNG, Ogg, MPEG, and zip with gzip) and the `-ma` methods write the same bytes as 2.27.0 on Linux x64, but for LZ4's levels 9 and 10; 2.27.0 and zpaq 7.15 read those.
- **The battery** on the release's binary, plugins and libraries, Linux x86 and arm64 (emulated), and Windows 7: what 2.27.0 gave.
- **CI:** every check passes. The macOS binary and plugins come from it; nobody has run them on another Mac.

### [2.27.0] - 2026-12-26

**Less memory with `-sa`; `-sa:pza` for zip and gzip files**

- **`a -sa` takes 31 to 39 % less RAM** with 4 threads or more, for the same archive (Linux x64): 28 photos (102 MB) with `-t4`, 904 to 557 MB, with `-t16`, 1124 to 702 MB; 68 photos (266 MB) with `-t8`, 1619 to 1060 MB. The read buffers (192 MB) no longer take their RAM before they are used, the queue holds only the groups the threads can work on, buffers are freed sooner, and PJA takes less for each photo.
- **PJA 0.9.24** (from 0.9.22): the same codecs, streams and ZPAQL, in less memory; on Linux, `-sa` no longer ends abruptly when the plugin runs out of memory.
- **POA 0.7.2** (from 0.6.1): `poa1` writes the same stream; no memory left is an error, not the end of the program. In the 32 bit x86 plugin it needs SSE2.
- **`-sa:pza`** (new, experimental): `pza1`, from [PZA](https://github.com/YadeWira/PZA) 0.2.0, for zip files (docx, xlsx, jar, apk, epub...), gzip and zlib whose deflate zlib wrote. It stores what the streams hold, with a model like `-m5`'s, and any zpaq rebuilds the file byte for byte. 61 files (23 MB): `-m1` 19.9 MB, `-m5` 19.4 MB, `pza1` 15.0 MB. It is **very slow**, about 90 KB/s to add and to extract, so `-sa` alone never uses it: name it, alone or with others (`-sa:pja:pza`). The plugin is in the extra-codecs download.

#### Checked

- **The archives:** 35 methods, and `-sa` on five sets (28 photos, JPEG variants, PNG, Ogg, MPEG), write the same bytes as 2.26.1 on Linux x64, and every `-sa` set comes back.
- **`-sa:pza`:** Linux x64, x86 and arm64 write the same archive; 22 zip, gzip and zlib files come back on each of them and on Windows 7, x64 and x86, across the two, with the plugin and, by the ZPAQL, without it (zpaq 7.15 too).
- **Little memory:** one photo with `-sa -t4` under 41 limits from 100 to 900 MB (Linux x64): 37 finish, 4 end with an error, none abruptly.
- **Time:** 68 photos with `-sa -t8`, 39.0 s with 2.26.1 and 40.2 s with 2.27.0, on a machine with other work.
- **The battery** on the release's binary, plugins and libraries gives what 2.26.1's gave; the platforms (Linux x64, x86, and arm64 emulated) too.
- **Windows 7, x64 and x86,** with the release's binaries, plugins and libraries: what 2.26.1 gave.
- **CI:** every check passes. The macOS binary and plugins come from it; nobody has run them on another Mac.

### [2.26.1] - 2026-12-23

**Less memory with `-sa`; the whole help in Spanish and Portuguese on Windows too**

- **PJA 0.9.22** (from 0.9.21): `-sa` extracts photos in less memory, 28 photos (106 MB) with `-t16`, 1.07 to 0.65 GB. The same codecs, streams and ZPAQL.
- **POA 0.6.1** (from 0.6.0): about speed; `poa1` writes the same stream.
- **lz5-ex 1.5.8** (from 1.5.6): in the 32 bit programs, `-ma:lz5:1` to `:4` and `-ma:lz5f` could crash while compressing, when the block lay in the first 4 MB of memory; an old bug, never seen in zpaq-std. A damaged block with an offset of 0 is refused. The same archives.
- **Help in Spanish and Portuguese, on Windows:** 43 lines that came out in English are translated (`ac` and `xc` with `-tar`, `-thunderbird`, `-firefox`, `-chrome`, `-edge`, `-dropbox`, `-frugal`, `fix`, `image`), and 3 made from an older English are up to date. Linux's help had none missing.
- **`a -sa` takes about 10 % less RAM on Linux** (glibc), in the same time and for the same archive: 28 photos (106 MB) with `-t16`, 1.21 to 1.08 GB; MPO and a mixed set, 1.26 to 1.15 GB.
- **CI:** `-helpcheck` runs on every platform, and a missing or old translation is a failure.
- **macOS support is now theoretical:** GitHub's macOS machines are saturated and we have no Mac, so a release no longer waits for that job.

#### Checked

- **lz5-ex 1.5.8:** the crash was reproduced on Windows 7 with 1.5.6's compressor, called alone on a block at a low address, and is gone with 1.5.8. All 35 methods write the same bytes as 2.26.0 on Linux x64, and lz5's on x86 too.
- **The archives:** `-sa` writes the same bytes as 2.26.0 on five sets (28 photos, JPEG variants, PNG, Ogg, MPEG), and every set comes back.
- **The battery** on the release's binary, plugins and libraries gives what 2.26.0's gave; the platforms (Linux x64, x86, arm64: 306 cross extractions right) too.
- **Windows 7, x64 and x86,** with the release's binaries, plugins and libraries: what 2.26.0 gave.
- **The help:** no line missing or old in the four languages, on Linux and Windows.
- **CI,** Windows, Linux and the library's four targets: every check passes. The macOS job passed too this time, and its binary and plugins come from it; nobody has run them on another Mac.

### [2.26.0] - 2026-12-22

**zpaqfranz 66.7: `-jit2` and the new `-jpg`; `-sa:pmpa1` for MP3; less memory with `-sa`**

- **zpaqfranz 66.7** (from 66.6), its open source merged:
  - **`-jit2`** (new): `-m3`, `-m4` and `-m5` compress faster on x86-64 with SSE4.1 or AVX2, and write the same archive (12 MB of text with `-m5`: 35 to 23 s). Elsewhere it says so and goes on with the usual JIT.
  - **`-jpg` has a new format:** the photo is stored as `x.jpg` (no more `x.jpg.komla`), in blocks that carry their own ZPAQL decoder. Any zpaq extracts them, slowly; zpaq-std and zpaqfranz 66.7 with native code, with or without `-jpg` at `x`. 28 photos made by zpaqfranz 66.7 extract in 10 s instead of 192 s with 2.25.0.
  - Spanish and Portuguese help for the new and changed lines.
- **The old `x.jpg.komla`** (zpaq-std 2.22.0 to 2.25.0, zpaqfranz 66.2 to 66.6) are still given back, by `x -jpg` and by `work komla2jpg`; zpaqfranz 66.7 dropped them. `work jpg2komla`, which made them, is gone, as in zpaqfranz.
- **`-jpg` with `-sa`:** `-sa` takes the JPEG and `-jpg` is ignored, with a warning (`00746`); until now `-jpg` won. With `-ma`, a block of JPEG that `-jpg` does not make smaller goes to the `-ma` codec.
- **`-sa:pmpa1`** (new, experimental, PMPA 0.9.3): MP1, MP2 and MP3, with a ZPAQL decoder of 33,771 bytes, so any zpaq extracts them. Files up to 63 MB; the cover art is not recompressed. `-sa` alone uses it too. 157 files of a corpus (68.5 MB): 66.3 MB with `-m1`, 61.0 with `-m5` (274 s), 52.7 with `pmpa1` (24 s). Built only as a plugin (extra-codecs).
- **PJA 0.9.21** (from 0.9.19): about 18 MB that each finished thread left behind are freed. 28 photos (106 MB) with `-sa -t8` take 1.05 GB of RAM instead of 1.99, for the same archive.
- **PPA 0.9.3** (from 0.9.2): the same for the 26 MB of each thread that extracted a JNG (`ppa2`).
- **POA 0.6.0** (from 0.4.0): `poa1` compresses faster, and refuses a Speex or damaged Ogg without an internal error. All three write the same bytes as before.
- **`scanfiles`** knows MP1, MP2 and MP3 (`pmpa1`); MP1 and MP2 also by their content.
- **Windows x86** also finds a plugin named `<name>32.dll` in `codecs`, the name of PJA's, PPA's, POA's and PMPA's own 32 bit downloads.

#### Checked

- **The fusion:** 31 methods (`-m0` to `-m8`, `-ma`, `-sa`, `+rcmd`, `-compress`) write the same bytes as 2.25.0. `-jit2` writes the same archive as the usual JIT.
- **`-jpg`:** alone and with `-m5`, `-ma:zstd:3` and `-m3 -jit2`, the photos come back with zpaq-std (with and without `-jpg` at `x`), with 2.25.0 and with zpaq 7.15; archives cross with zpaqfranz 66.7 both ways; an archive of 2.25.0 with `.jpg.komla` comes back with `x -jpg` and `work komla2jpg`.
- **The plugins:** PJA, PPA, POA and PMPA write the same bytes as the ones before them on eight sets (JPEG, PNG, JNG, Ogg, MPEG), and every set comes back with the plugin and without it (its ZPAQL).
- **`pmpa1`:** the same bytes on Linux x64, x86 and arm64; on Windows 7 x64 and x86 every cross extraction is right, and Linux and zpaq 7.15 read Windows 7's archive.
- **The battery** on the release's binary, plugins and libraries gives what 2.25.0's gave; the platforms (306 cross extractions right) and the hard link cases too.
- **Windows 7, x64 and x86,** with the release's binaries, plugins and libraries: what 2.25.0 gave.
- **CI,** the six platforms and the library's four targets: every check passes; macOS's binary and plugins (PMPA's too) come from it.

### [2.25.0] - 2026-12-21

**zpaqfranz 66.6; `-sa:ppa3` and `-sa:poa1`; lz6's new names**

- **zpaqfranz 66.6** (from 66.2), its open source merged:
  - `password` adds, changes or removes the AES and Franzen passwords of any archive: single, multipart (`-chunk` too) or backup. The output is `-to`, of the same kind; the source is not touched.
  - **`makebackup`** (new): any archive becomes a backup (parts, index, `_backup.txt`), or the index and the `_backup.txt` of a backup are made again in place (`-force`).
  - **One report for every test** (`t`, `pp`, `p`, `tw`, `v`, `c`, `sync`, `testbackup`), the verdict on its last line. It replaces our `VERDICT: WITH ERRORS` line; the exit codes are the same (0 good, 2 damaged).
  - `-wim` reads only the last version of the index; `pp` and `tw` with little memory on Linux; the 32 bit Windows build shows local time; `-fastadd` with `-image` fixes; `mount` reviewed; `-ramsize`; the help's Manager category.
  - Spanish and Portuguese help for the new and changed lines.
- **`-sa:ppa3`** (new, in PPA 0.9.2, stable): the same PNG, APNG and MNG files as `ppa1`, each image with PPA's static or fast model, whichever is smaller (up to 6 MiB of image a file; bigger ones go to `ppa1`). `-sa` and `-sa:ppa` try it before `ppa1`. `ppa1` and `ppa2` write the same bytes as 2.24.0.
- **`-sa:poa1`** (new, experimental, POA 0.4.0): Ogg files with Vorbis audio, with a ZPAQL decoder of 33,114 bytes (slow without the plugin, about 66 KB/s in zpaq 7.15, so a group is kept to 4 MiB). Other Ogg (Opus, FLAC, Speex, Theora) is left to `-m`. Built only as a plugin (extra-codecs).
- **lz6's names:** `-ma:lz6hc` is now the hc v2 format (until now `-ma:lz6hc2`, still accepted), and the LZ5 v1.5 profile is `-ma:lz6hc1` (until now `-ma:lz6hc`). Only the switch names change: the same bytes, and every archive reads as before. In a plugin's `+rcmd` list the names keep their old meaning.
- **lz6 2.5.0** (from 2.3.0): `-ma:lz6hc` levels 11 to 14 write smaller blocks; everything else the same bytes.
- **PJA 0.9.19** (from 0.9.18): the same codecs, streams and ZPAQL; less memory to extract.
- **`scanfiles`** knows Ogg with Vorbis (`poa1`) and names `ppa3` for PNG and MNG.

#### Checked

- **The fusion:** 25 methods (`-m0` to `-m8`, `-ma`, `-sa` with pja, poa1, ppa3 and `+rcmd`, `-compress`) write the same bytes as before it; `password` on a multipart, a `-chunk` multipart and a backup with Franzen, and `makebackup -verify`, extract the originals; `t` on a good, damaged and truncated archive gives 0, 2 and 2 on Linux x64, x86, arm64 and Windows x64, x86. ZF checked hard links, `password`, `makebackup`, `-tar` and 30 old bug cases: no difference but the banner.
- **lz6's names** write the bytes of their old names, in the full build, the plugins and the library; zpaq 7.15 reads them.
- **`ppa3`:** extracts with the plugin, without it (its ZPAQL) and with zpaq 7.15; the same bytes on Linux x64, x86, arm64 and Windows 7 x64, x86.
- **`poa1`:** 18 Ogg files from a corpus (10 taken, 8.94 to 7.58 MB) come back with the plugin, without it (its ZPAQL) and with zpaq 7.15; the same bytes on Linux x64, x86 and arm64, and on Windows 7 x64 and x86 every cross extraction is right and Linux and zpaq 7.15 read Windows 7's archive.
- **The battery** on the release's binary, plugins and libraries gives what 2.24.0's gave (`suite_sa` 25/25, `suite_peso` 7/7, `suite_robust` and `suite_cmds` with the new report, `suite_lib` and `lib_par` normal and without bzip3: 0 wrong; plzo's model 5/5); the platforms (306 cross extractions right), `-jpg` and the hard link cases too. PNG with `-sa`: 1,282,681 bytes with 2.24.0, 1,158,062 with `ppa3`.
- **Windows 7, x64 and x86,** with the release's binaries, plugins and libraries: what 2.24.0 gave.
- **CI,** the six platforms and the library's four targets: every check passes; macOS's binary and plugins (POA's too) come from it.

### [2.24.0] - 2026-12-19

**`-sa`: JNG with PPA's `ppa2`, PPA stable, a faster LZ77**

- **`-sa:ppa2`** (new, in PPA 0.9.0): JNG (PNG outside, JPEG inside) and MNG files holding a JNG. The JPEG goes with PJA's model, the rest with `ppa1`'s, in one ZPAQL decoder (51,009 bytes of PCOMP), so any zpaq extracts them. `-sa` and `-sa:ppa` use it; `ppa1` hands those files to it. 13 JNG made from photos (792 KB): 74.9 %. Small JNG (a few KB) do not pay for the decoder and go as `-m` says.
- **PPA is no longer experimental:** `ppa1` and `ppa2` are frozen (stream, what they take, ZPAQL), and `-sa` no longer warns about them (`00737`).
- **PPA 0.9.0** (from 0.7.3): `ppa1` writes the same bytes, with the same ZPAQL; it now answers 2 ("mine, not mine to take") for JNG. Its tarball adds zlib-ng 2.3.3's deflate (zlib license), which neither codec calls.
- **`-sa`'s LZ77 over a group's segments** (the "z" codecs) about 4 times faster, writing the same bytes: the hash table grows with the group, the hash rolls and its head is prefetched ahead, and matches compare 8 bytes at a time. 78 photos (33 MB), `-sa -t8`: compressed in 11.5 s instead of 16.2 s; the LZ77 alone 7.5 s to 1.7 s.
- **`scanfiles`** knows `.jng` and its signature, and shows an MNG holding a JNG as `ppa2`'s.

#### Checked

- **Same bytes as 2.23.0** with `-sa` on PJA's five test sets (arith, corpus, gen, mpo, photos) and 78 photos, and on 3,054 synthetic cases of the LZ77 alone (also under ASan and UBSan).
- **`ppa2`:** a mix of 36 files (JNG, MNG with JNG, JPEG, PNG) comes back with the plugin, without it (its ZPAQL) and with zpaq 7.15; the same bytes on Linux x64, x86 and arm64; on Windows 7 x64 and x86 it extracts the same everywhere and Linux and zpaq 7.15 read Windows 7's archive. `ppa1` writes the same bytes as with PPA 0.7.3's plugin.
- **The battery** on the release's binary, plugins and libraries gives what 2.23.0's gave (`suite_sa` 25/25, `suite_peso` 7/7, `suite_lib` and `lib_par` normal and without bzip3: 0 wrong); the platforms (306 cross extractions right), `-jpg` and the hard link cases too.
- **Windows 7, x64 and x86,** with the release's binaries, plugins and libraries: what 2.23.0 gave.
- **CI,** the six platforms and the library's four targets: every check passes; macOS's binary and plugins come from it.

### [2.23.0] - 2026-12-17

**`-ma:lz6hc2`: lz6's hc v2 format; codecs up to date**

- **`-ma:lz6hc2:N`** (new, levels 1 to 15, 9 by default): lz6's hc v2 format (lz6 2.2.0 and later, `lz6_HC2_format.md`, frozen), a byte-aligned LZ with repeat offsets made for decoding speed. Blocks of up to 16 MiB, each decoded by its own ZPAQL program, ZPAQLZ6HC2, so any zpaq extracts them (other zpaqs need 64 MiB a block). 240 MB (silesia.tar and 27 MB of other data), one thread: `lz6hc2:9` 74.8 MB, compressed in 8.5 s and extracted in 0.68 s; `lz6hc:9` 76.2 MB, 11.1 s, 0.77 s; `lz6:7` 58.9 MB, 31.1 s, 0.87 s; `zstd:3` 69.5 MB, 2.7 s, 0.91 s. zpaq 7.15 extracts it by its ZPAQL in 3.2 s.
- **lz6 2.3.0** (from 2.1.0): `-ma:lz6` (its seq engine) writes smaller blocks at every level (0.6 to 1.5 %), same format, same ZPAQL; `-ma:lz6hc` writes the same bytes.
- **zxc 1.1.0** (from 1.0.3): levels 3 to 7 write smaller blocks, same format 9 and ZPAQL; 1 and 2 the same bytes.
- **fast-lzma2 1.2.1, ultra-fast-lzma2 1.7.0, lizard-ex 2.4.0, lz5-ex 1.5.6:** fixes outside what zpaq-std calls; every level writes the same bytes as 2.22.3.
- **PJA 0.9.18** (from 0.9.15): the same streams and ZPAQL; extracting a JPEG with a long trailer after its end (a camera's, a motion photo's) is faster with threads.

#### Checked

- **`-ma:lz6hc2`:** the ZPAQL decodes lz6's 110 hc v2 vectors in zpaqd (the two that need the decoded size from outside the block are caught by the SHA-1); levels 1 to 15 extracted by zpaq 7.15 and by `t`; 240 MB in 15 blocks at levels 1, 9 and 15, by zpaq 7.15; `suite_ma_corre` (also with `-turbo`) and `suite_ma_hostil`; 300 damaged archives: refused by `t`, no hang or crash in zpaq-std or zpaq 7.15.
- **Same bytes as 2.22.3:** `lz5`, `lz5hc`, `lz5f` 1-15, `lizard` 10-49, `lz6hc` 0-15, `flzma2` 1-10, `uflzma2` 1-11, `zxc` 1-2; `lz6` 1-13 and `zxc` 3-7 differ, and zpaq 7.15 extracts them.
- **libzpaqstd** decodes `-ma:lz6hc2` natively (the CI's check of its table found it missing); `lib_test` and `lib_par` have it.
- **Platforms:** `-ma:lz6hc2` at levels 1, 9 and 15 writes the same bytes on Linux x64, x86 and arm64 and on Windows 7 x64 and x86; what x64 writes extracts the same on x86 and arm64, and what Windows 7 writes is read by Linux and zpaq 7.15. The rest as 2.22.3 (306 cross extractions right).
- **The battery** on the release's binary, plugins and libraries gives what 2.22.3's gave (`suite_peso` 7/7, `suite_lib` and `lib_par` normal and without bzip3: 0 wrong; `suite_codecinfo` now counts 31 codecs); `-jpg` and the hard link cases too.
- **Windows 7, x64 and x86,** with the release's binaries, plugins and libraries: what 2.22.3 gave.
- **CI,** the six platforms and the library's four targets: every check passes; macOS's binary and plugins come from it.

### [2.22.3] - 2026-12-11

**libzpaqstd: `d -mem` no longer slower (found by ytool)**

- **`d -t<n> -mem<MiB>`** decoded the first block alone, to learn the memory of its model and the size of the blocks, and only then started the other threads: with few blocks it took up to twice as long as without `-mem` (ytool: 300 MB of a game, `-m3`, 5 blocks, 16 threads: 52 s against 28 s). Both are now read in the head of the first block, before anything is decoded (the model's sizes, and the length of the data, the first number of the segment's comment, which every block of zpaq-std and zpaq has), and every thread starts at once. Same test here, `-m3`, 300 MB, 16 threads: 6.0 s without `-mem`, 7.2 s with `-mem84000` (2.22.2: about twice). If a stream's first block cannot be read so, it is decoded alone first, as before.
- **`d` with threads, with or without `-mem`,** gives each block's output the block's size from the first block on (2.22.2: from the second): less memory (300 MB, 16 threads: `-m1` 567 MB against 739, `-m3` 788 against 870).
- The program itself (`zpaq-std`) is the same as 2.22.2's but for its version.

#### Checked

- **`d -mem`, the time:** `-m3` and `-m1`, 300 MB, 16 threads, with `-mem84000` as fast as without it (three runs each: 6 to 7.5 s both ways on a busy server).
- **`-mem`** on the release's libraries, the four targets (Linux x64 normal and without bzip3, Linux x86, Windows 7 x64 and x86): the same bytes with and without it at `c` and `d`, wrong values refused, and the peak of the process under the limit, as in 2.22.2.
- **`-progress`** on the four targets: as in 2.22.1.
- **The battery** on the release's binary, plugins and libraries gives what 2.22.2's gave (`suite_peso` 7/7, `suite_lib` and `lib_par` normal and without bzip3: 0 wrong); the platforms, `-jpg` and the hard link cases too.
- **Windows 7, x64 and x86,** with the release's binaries, plugins and libraries: what 2.22.2 gave.
- **CI,** the six platforms and the library's four targets: every check passes (macOS's job waited twice for a runner of GitHub's); macOS's binary and plugins come from it.

### [2.22.2] - 2026-12-11

**libzpaqstd: `-mem<MiB>`, the threads that fit in a memory (asked by ytool)**

- **`c ... -mem<MiB>` and `d ... -mem<MiB>`** (1 to 9999999): fewer threads than `-t` when they would not fit in that memory, never fewer than one. The output is byte for byte the same with and without it. `c` counts each thread from what was measured for its level and block (about 2 times the block at `-m0`, 6.5 at `-m1` to `-m4`, 7 with `-ma`, 12 and 110 MiB at `-m5`). `d` does not know the level or the block before reading: it decodes the first block alone, takes what its model asks for and its length, and goes on with the threads that fit. It is an estimate of the whole process (about 20 MiB above the blocks), not a hard limit. See `lib/README.md`.
- **`d` with threads uses less memory:** each piece is read where it is, without a copy, and once the first block is decoded, each block's output gets room for its size at once instead of growing by doubling.
- The program itself (`zpaq-std`) is the same as 2.22.1's but for its version.

#### Checked

- **`-mem`** on the release's libraries, the four targets: Linux x64 (normal and without bzip3), Linux x86, and Windows 7 x64 and x86, with `-m0`, `-m1`, `-m2`, `-m5`, `-ma:zstd` and `-ma:lz4`: `c` with `-mem60`, `-mem1` and `-mem100000` writes the same bytes as without it, and `d -t8` with the three gives the input back; wrong values are refused. The peak of the process (Linux x64, 16 threads, up to 1.2 GB of text, `-m1` to `-m5` and `-ma:zstd`) stays under the limit or near it, but for a limit too small for one thread.
- **`-progress`** on the four targets: as in 2.22.1.
- **The battery** on the release's binary, plugins and libraries gives what 2.22.1's gave (`suite_peso` 7/7, `suite_lib` and `lib_par` normal and without bzip3: 0 wrong); the platforms, `-jpg` and the hard link cases too.
- **Windows 7, x64 and x86,** with the release's binaries, plugins and libraries: what 2.22.1 gave.
- **CI,** the six platforms and the library's four targets: every check passes; macOS's binary and plugins come from it.

### [2.22.1] - 2026-12-10

**libzpaqstd: `-progress`, for a progress bar (asked by ytool)**

- **`c ... -progress` and `d ... -progress`** write lines `PROGRESS <done> <read>` on `err` while they work: every half second at most, and once at the end with the totals. `<read>` is the bytes of `in` read so far; with `c`, `<done>` is the bytes of `in` whose blocks are compressed and written, with `d` the bytes written to `out`. `c` moves `<done>` a whole block at a time (16 MiB with `-m0` and `-m1`, 64 MiB above them, unless the block size is given) and with threads reads ahead, a block for each one. The output is byte for byte the same with and without it; an error still ends with its one line. See `lib/README.md`.
- The program itself (`zpaq-std`) is the same as 2.22.0's but for its version.

#### Checked

- **`-progress`** on the release's libraries, the four targets: Linux x64 (normal and without bzip3) with `-m0` to `-m5`, `-ma:zstd`, `-ma:lz4`, one thread and eight; Linux x86 and Windows 7 x64 and x86 with five methods. The output is byte for byte the same with and without it, `d` (one thread and four) gives the input back, the lines grow and the last one is the totals; with a damaged stream the error line comes after them; a wrong option is still refused.
- **The battery** on the release's binary, plugins and libraries gives what 2.22.0's gave (`suite_peso` 7/7, `suite_lib` and `lib_par` normal and without bzip3: 0 wrong); the platforms, `-jpg` and the hard link cases too.
- **Windows 7, x64 and x86,** with the release's binaries, plugins and libraries: what 2.22.0 gave.
- **CI,** the six platforms and the library's four targets: every check passes (macOS's job waited twice for a runner of GitHub's); macOS's binary and plugins come from it.

### [2.22.0] - 2026-12-09

**zpaqfranz 66.2 merged: `-tar` hard links (issue 388), `-tar` with `-crc32`, `-index` in the archive's folder, `-always`, and Komla for JPEG (`-jpg`, experimental: for JPEG zpaq-std recommends `-sa`). `a` with threads faster (`-turbo` in a chain). A fix to the x86 JIT.**

- **Merge of zpaqfranz 66.2** (66.2u, 2026-12-08; was 66.1). From its open build:
  - **`-tar` and hard links** (*nix, issue 388, found by zpaq-std's agent ZF): zpaqfranz's own fix, beside zpaq-std's of 2.20.1, which stays (it also puts right, at the next `a -tar`, an archive written before either fix). A case still wrong in 2.20.1, two files of their own and then one made a hard link of the other, now comes back as one inode. On an archive made with the defect, `x -tar` says so (64407!, exit code 1). **zpaq-std's own message of 2.20.1 is now 64401** (it was 64407, the number zpaqfranz took).
  - **`-tar` with `-crc32` or `-nochecksum`** kept no metadata (owner, mode, hard links): it uses the default hash now, and says so.
  - **`-index` goes in the folder of the archive.** An index somewhere else is refused (46474!, exit code 2) instead of starting a new, empty one: move it beside the archive. `-index` with `-chunk` keeps a registry of the parts beside the index; a run with nothing new writes nothing.
  - **`-always` wins over everything** (`-only`, `-not`, `-minsize`, the dates, the automatic exclusions) where taking more is safe; never in the commands that delete.
  - `-wim` (Windows): the state of the last run in blocks of its own, read in a moment, and a `-wimcheck` case that kept old bytes in the image.
  - **Komla for JPEG: `a -jpg`, `x -jpg`, `work jpg2komla` / `komla2jpg`** (Komla strong, MIT, ported to C++ by Franco Corbelli; experimental in zpaqfranz, which says it could be removed). Each JPEG is stored as `x.jpg.komla`, after it was decoded back and found identical; else as it is. Any zpaq reads the archive, but gives back the `.komla`: the JPEG comes back only with `x -jpg` of zpaq-std 2.22.0+ or zpaqfranz 66.2+. **For JPEG, zpaq-std recommends `-sa`** (PJA), and its help says so beside `-jpg`: about as small (151 photos: `-jpg` 56.1 MB, `-sa` 57.1 MB; 86 varied JPEGs of the corpus: 62.1 and 61.8), extracts 1.2 to 2.3 times as fast, and every zpaq gives back the JPEG of its blocks (their ZPAQL decoders). `-jpg` decodes its priors with zstd: zpaq-std's own (`compressors/zstd`) serves it.
  - The `cloud` commands (`cloudbackup`, `cloudimage`, `cloudtar`), SFTP, Proxmox and ZFS are of zpaqfranz's full build, not in zpaq-std.
  - Help in Spanish and Portuguese for the new and changed lines; "zpaqfranz 66" is kept as it is in the help (the help writes zpaq-std for zpaqfranz).
- **`a` with threads, faster: `-turbo` in a chain.** While a batch goes to the blocks, another thread cuts the next one (the scan of its pieces and the chain) and the reader reads the one after: three buffers instead of two, one more batch of RAM (about 68 MB). And a whole 64 KB of the archive is written from where it is, without the copy into the output buffer (not with `-key`, which encrypts that buffer in place). The same fragments in the same order: archives byte for byte the same. With 2 GB in memory, on a busy 64-core server: `-m0` +21 to +33 %, `-m8` +8 to +19 %, `-ma:zstd:1` +13 %, `-m1` up to +7 %.
- **x86 JIT fix**, inherited from libzpaq: it joined a comparison to the jump after it even when another instruction, read from the same bytes, could fall onto that jump, which then tested flags no comparison had set (a loop that ends in the interpreter never ended in the JIT). No program that zpaq, zpaqfranz or zpaq-std writes is built that way: no archive changes. Found by `ZS_JITFUZZ` (`jit/zs_jittest.inc`, test builds only): whole random blocks, compressed and decompressed with the JIT and with the interpreter.
- CI: `test/ci/mix_bench.sh` measures the JIT's mixer training (scalar, SSE4.1, AVX2) on each runner. AVX2 was within −2 and +1 % of SSE4.1 on Zen 3 and Zen 4: SSE4.1 stays.

#### Checked

- **The merge:** 30 methods (`-m0` to `-m8`, `-ma` codecs, `-blake3`, `-sha256`) write archives byte for byte the same as 2.21.0's with the same date (`-timestamp`); 2.21.0 reads the new ones and the new binary reads 2.21.0's. `suite_tar` 10 of 10; zpaq-std's hard link cases all right, the one of two files made one link now one inode (two in 2.21.0).
- **`-turbo` in a chain:** 30 shapes (`-m0` to `-m8`, `-ma`, `-key` and `-franzen` with `-debug4`, `-sa`, multipart `-chunk`, batches of 1 MB, empty and exact-size files, many small files) give the archive of 2.21.0; ASan clean.
- **x86 JIT:** 9.6 million random programs and 1.9 million random blocks, JIT against the interpreter: no difference after the fix (one before); on the phone (Android, AArch64) the same tests of the AArch64 JIT.
- **`-jpg`:** 105 files of the corpus (88 real JPEGs) with no method, `-m5` and `-ma:zstd:3`: each comes back byte for byte with `x -jpg`; without `-jpg` and with zpaq 7.15 the 105 `.komla`; `t` all OK; a random file named `.jpg` stored as it is; `work jpg2komla` then `komla2jpg` gives the file back. With `-sa` too: `-jpg` takes the JPEGs, the archive is that of `-jpg` alone.
- **The battery** on the release's binary and plugins gives what 2.21.0's gave (`suite_peso` 7/7, `suite_lib` and `lib_par` on the release's libraries, normal and without bzip3: 0 wrong).
- **Platforms:** on Linux x86 and AArch64 every method runs and every cross extraction is right; the same four methods as in 2.21.0 write other bytes on 32 bits.
- **Windows 7, x64 and x86,** with the release's binaries, plugins and libraries: what 2.21.0 gave; `-jpg` there: 31 JPEGs back byte for byte, the `.komla` the same as on Linux (the archives differ only in Windows' attributes), and each side extracts the other's.
- **testillo**, 19 cases on the Linux x64 binary: five "possible bugs", all wrong and the same one (`h` followed by a word that is no command shows the list of commands, exit code 0: it asks for help).
- **CI,** the six platforms and the library's four targets: every check passes (one job ran again after a network error of GitHub's while it downloaded the artifacts); macOS's binary and plugins come from that run.

### [2.21.0] - 2026-12-03

**libzpaqstd: calls at the same time from several threads, and `-ma:lz4`, `lz4hc`, `lz4f` and `lzav`. `a` faster with threads (CRC-32 by the processor). PPA 0.7.3.**

- **Calls at the same time** from several threads of one process work now (before, the library said to make them one after another). Two things were shared between calls: the text of the last error, written by every call that failed, and the counters of memory for the program's last line, added to by every allocation. In the library neither is written now (the error text) or both are atomic (the counters): ThreadSanitizer saw 293 data races with 6 threads at once before, and none after. Each call gives the same bytes as alone; an error in one does not touch the others.
- **`-ma:lz4`, `lz4hc`, `lz4f` and `lzav`** in the library, written as zpaq-std writes them (its LZ4 and LZAV blocks, with their frozen ZPAQL decoders: zpaq 7.15 reads them). As in zpaq-std, a block they do not make smaller is stored. `d` decodes them by the codec.
- `lib/nativi_check.py`, in CI: every tag zpaq-std writes on a `-ma` block has its line in the library's table of codecs, so that `d` decodes it by the codec and not by its ZPAQL program (right too, tens of times slower). sylz and sylzec are left out on purpose (Rust, plugins only).
- **PPA 0.7.3** (`-sa:ppa`, experimental; was 0.7.2): its command refuses an output that is its own input, and two rare cases are faster and use less memory. ppa1 (its stream, its ZPAQL decoder) is unchanged and writes the same bytes. Its card (`codecinfoex ppa`) said source `ec136d0` since 2.20.0, 0.7.0's commit: it says 0.7.3's, `7f4d371`.
- `lib/lib_par.c`, in CI on Linux x64 and x86 and on Windows x64 and x86: 8 threads at once over every method, right streams and damaged ones.
- **`a` faster with threads: CRC-32 by the processor.** The CRC-32 of every file (and of every fragment with `-verify`) is libdeflate's now (folding with PCLMULQDQ on x86, PMULL on ARM, chosen at run time; tables on a processor without them), 3-4 times as fast as the table of 16 bytes it was, and the same values. `-turbo`'s reader takes the CRC-32 of the whole file in one thread, and at 2.7 GB/s it was the ceiling of `a` with threads: on a 64-core Xeon, 2 GB in memory, `-m0` 986 MB/s before, 1110 after; `-ma:zstd:1` 964 / 1107, `-m8` 904 / 1040. Archives byte for byte the same. `t`, `x` and `sum -crc32` use it too.

#### Checked

- **Calls at the same time:** 16 threads, 31 methods each, 1984 calls, all right (each stream the same as alone, each file back); with a byte changed in every third stream, every damaged one refused (or decoded right, when the byte was one the codec does not read) and every other right. The same with the library and every codec built with `-fsanitize=thread`: no report.
- **Windows 7, x64 and x86, the libraries whole and without bzip3:** 8 threads at once, right and damaged streams, all right; 50 calls with `-ma:lz4` and the library unloaded after them: the same bytes as on Linux, no handle or memory left behind. Linux x86: 8 threads, all right.
- **lz4 and lzav:** `lib_test.py` with six levels of them, the same bytes with 1 and 4 threads, and 1000 damaged streams refused or right; zpaqd 7.15 decodes their streams.
- **PPA 0.7.3:** 150 PNG files of the corpus with `-sa:ppa`: the same archive, byte for byte, as with 0.7.2's plugin; it comes back right with 0.7.2's plugin and without a plugin.
- **CRC-32:** the same values as zlib's and as before; archives written with `-verify` byte for byte the same as 2.20.1's, which `t` reads all OK and `x` gives back.
- **The battery** on the release's binary and plugins gives what 2.20.1's gave, with `suite_lib` larger (43 checks, 45 without bzip3, all right) and `lib_par` on the release's libraries (8 threads, two rounds, right and damaged streams, normal and without bzip3: 0 wrong). The archives of every method are 2.20.1's byte for byte with the same date (`-timestamp`).
- **Platforms:** on Linux x86 and AArch64 every method runs, 297 cross extractions are right, the same four methods write other bytes on 32 bits; `-sa` writes the same archive on x64, x86 and AArch64.
- **Windows 7, x64 and x86,** with the release's binaries, plugins and libraries (whole and without bzip3): what 2.20.1 gave, and the libraries called from 8 threads at once, right and damaged streams: 0 wrong.
- **Known, not new:** `-ma:lz4` levels 1-4 write other bytes on 32 bits (LZ4's fast mode hashes 4 bytes there and 5 on 64 bits), in the library as in the program and as in 2.20.1; CI now leaves them out when it compares the library's archives on Windows x86 with Linux x64's.
- **testillo**, 19 cases on the Linux x64 binary: one "possible bug", wrong (it took `list carpeta/` for listing a folder: `list` reads an archive, and "Archive not found: carpeta/.zpaq", exit code 2, is right).
- **CI,** the six platforms and the library's four targets: every check passes, macOS's binary and plugins come from that run.

### [2.20.1] - 2026-12-02

**`x -tar` gave back the wrong data for a file that joined or left a hard link group (*nix). lizard-ex 2.3.3.**

- **Two cases restored silently wrong**, in every zpaq-std back to 2.15.2 at least and in zpaqfranz from 65.12 to 66.1 (whose code this is), found by zpaq-std's agent ZF: with `-tar`, between two versions,
  - a file that became a hard link of another one with other data (`rm c; ln b c`, when `c` had the date and size of `b`, as two files made in the same second have) came back from `x -tar` as a file of its own **with its data of the version before**;
  - a hard link replaced by a file with other data and the same date and size came back **with the data of its old group**.

  `x` ended with exit code 0 and `t` said all OK. Both times the add, seeing the same date and size, wrote again only the entry's metadata (the change of group, zpaqfranz's fix of issue #382), on the belief that the data were the same. Now, when the group of a file changes with the same date and size, the file is read again if its data in the archive may not be its own: a link now whose stored data are not those of the first name of its group, or a link before that is a file of its own now. The data are deduplicated: nothing is stored twice, and a run with nothing changed adds nothing. With `-verbose` it says so (64407).
  - Archives written before: the version made with such a change keeps the wrong data for that file. **The next `a -tar` of 2.20.1 puts it right** (it looks at every hard link whose stored data are not those of its first name, and reads it again), so from that version on the file comes back right. Archives without such a link: nothing is added (checked on archives of 2.19.0, 2.15.2 and zpaqfranz 65.23).
  - Windows' `-tar` (its own code) was not checked for this.
- `suite_tar`: the two cases (10 checks; 2.20.0 fails the two new ones).
- **lizard-ex 2.3.3** (`-ma:lizard`; was 2.3.2): its LIZv1 decoder read the bytes of a match length extension without checking that they are inside the input, and a damaged block could make it read up to 2 bytes past its buffer (found by lizard-ex's fuzzer). Format and output unchanged.

#### Checked

- **The two cases** come back right, contents and hard links (`suite_tar`, now 10 checks: 2.20.0 fails the two new ones, 2.20.1 passes all). An archive written by 2.20.0 with such a link comes back right after the next `a -tar` of 2.20.1. With nothing changed, a run adds nothing, also on archives with hard link groups written by 2.19.0, 2.15.2 and zpaqfranz 65.23.
- **The same archives as 2.20.0** when no hard link changes: seven methods, `-tar` among them, and `-ma:lizard` at levels 10, 17, 25, 30, 39 and 49 with lizard-ex 2.3.3, byte for byte; 2.20.1 reads 2.20.0's.
- **The battery** on the release's binary and plugins gives what 2.20.0's gave, but `suite_tar` (10 checks now, all right) and `suite_peso`'s size check (right again: 2.20.0 and 2.20.1 write the same history line).
- **Platforms:** on Linux x86 and AArch64 every method runs, 297 cross extractions are right, the same four methods write other bytes on 32 bits; `-sa` writes the same archive on x64, x86 and AArch64.
- **Windows 7, x64 and x86,** with the release's binaries, plugins and libraries (whole and without bzip3): what 2.20.0 gave.
- **Not checked:** Windows' `-tar` for this (its own code).
- **CI,** the six platforms and the library's four targets: every check passes, macOS's binary and plugins come from that run.

### [2.20.0] - 2026-12-02

**zpaqfranz 66.1. libzpaqstd without bzip3. libdeflate 1.27, zxc 1.0.3, BLAKE3 1.8.9, PPA 0.7.2.**

- **Base: zpaqfranz 66.1** (66.1a). Everything of its open build since 65.24 is in; its release notes have the whole list (https://github.com/fcorbelli/zpaqfranz/releases/tag/66.1). Among them:
  - **Fixes that matter** (from zpaqfranz's "serious ones", those of commands in its open build): `x ... -to` on Windows with names that Windows changes while extracting (`./data`, `dir:1`) wrote in place of `-to`, and with `-force` over today's files (`w` too; the same with `-flat` and `-nopath` everywhere); `r -kill` could empty the slave when the master could not be read (a symlink on *nix, a path with `.zfs` in it), and a master inside its slave is refused; `a folder -norecursion` on Windows stored nothing with exit code 0, and `-only` found nothing with `-norecursion`; a backup in a folder with `.tmp` or `.franzen` in its name failed, and `backup -chunk` in a folder named `something.zpaq` named its parts wrong; after a disk got full during an `a` with Franzen or `-index`, everything is put back as it was.
  - `x -tar` on Windows gives back the dates of a folder that has an alternate data stream, and of the root of what was added (issue #386, reported from zpaq-std); `-wim` on volumes whose `$MFT` is in many pieces (#385); `-index` with `-wim` and `-tar` keeps the state of the last run; `-tar` reads the metadata with 4 threads under `-ssd`; faster `a -turbo` on long runs of zeros.
  - `-timestamp` gives the same archive to the byte, run after run: the time of the run is left out of the version's history line (zpaq-std wrote 0 there since 2.17; zpaqfranz's way is in its place now).
  - zpaqfranz 66.1 moves to zstd 1.6.0, which zpaq-std has had since 2.16.0 (its own copy, `compressors/zstd`, stays): the archives of `-m8` and `-m8l` are 2.19.0's.
  - Not here, as they are of zpaqfranz's full build, with their fixes: the SFX modules, `ac -tar`, `xc`, `fix`, `sftp` and `rsync`, `mysqldump` and `mysqlrestore`, the ZFS and Proxmox commands, `cloud`.
- **`libzpaqstd` without bzip3** (`-lib-nobzip3.zip`, the four platforms): bzip3 is the one codec of zpaq-std under the LGPL; without it every codec in the library is under a permissive license (its own THIRD-PARTY-LICENSES.txt says which), for a program that links the library into itself (ytool's "everything included" build). `-ma:bzip3` is refused there (1), a bzip3 block is still read by its ZPAQL, and `zpaqstd_version()` ends with "without bzip3". `LIBWITHOUT=bzip3 lib/build_lib.sh <target>` builds it.
- **The Linux library exports its two functions only.** It exported the symbols of every codec inside it (about 2,300), which a program that has its own copy of one of them could take for its own; a version script keeps `zpaqstd_run` and `zpaqstd_version`.
- **libdeflate 1.27** (`-ma:deflate`; was 1.26): faster, the same compressed output (its notes; checked: levels 1, 6, 9 and 12 write 2.19.0's archives).
- **zxc 1.0.3** (`-ma:zxc`; was 1.0.2): a maintenance release, format 9; the seven levels write 2.19.0's bytes.
- **BLAKE3 1.8.9** (the SIMD code of `-blake3`; was 1.8.2): its AVX2 and AVX-512 assembly no longer reads past the end of its input (the bytes were thrown away, but a read past the last readable page can crash).
- **PPA 0.7.2** (`-sa:ppa`, experimental; was 0.7.0): fixes inside the plugin's sources, found by fuzzing (a read past the end of an array, memory of zopfli, a damaged deflate refused where it breaks); ppa1's stream and ZPAQL are 0.7.0's.

#### Checked

- **The same archives as 2.19.0:** on Linux x64, 30 methods (the `-m` levels and `-m8l`, `-ma:deflate` at levels 1, 6, 9 and 12 with libdeflate 1.27, `-ma:zxc` at its seven levels with zxc 1.0.3, other `-ma` codecs, `-blake3` with BLAKE3 1.8.9) write 2.19.0's archive byte for byte (`-nolfast -timestamp`), and each version extracts the other's. With the version's history line (no `-nolfast`) an archive made with `-timestamp` is 6 bytes shorter than 2.19.0's: the time of the run is left out of it now (zpaqfranz 66.1).
- **The battery** on the release's binary and plugins gives what 2.19.0's gave, line by line, but for those 6 bytes (two size checks); every suite with nothing to review. New in it: the library without bzip3 (39 checks), and both Linux libraries export two functions.
- **The library without bzip3:** on Linux x64 the whole check, a bzip3 stream of the whole library read by its ZPAQL, `-ma:bzip3` refused, the version string; on Windows 7, x64 and x86, its DLLs write the archives of the whole ones in 13 cases each, 200 calls, 100 runs that unload the DLL and 100 that end with it loaded; their license list has no LGPL. The whole libraries: as in 2.19.0.
- **Platforms:** on Linux x86 and AArch64 every method runs, 297 cross extractions are right, the same four methods write other bytes on 32 bits; `-sa` writes the same archive on x64, x86 and AArch64.
- **Windows 7, x64 and x86,** with the release's binaries and plugins: the six sets of 2.19.0 give what they gave.
- **Hard links in `-tar`:** the suite gives 7 of 7. **One case is restored wrong, silently:** two different files, then the second one made a hard link to the first (`rm c; ln b c`); `x -tar` gives back the second file as a file of its own **with the data of the version before**, exit code 0, and `t` says all OK (found here, measured by zpaq-std's agent ZF). The same in every zpaq-std back to 2.15.2 at least and in zpaqfranz 65.12 to 66.1, whose code it is: not new in 2.20.0. It goes to zpaqfranz's author.
- **The command line**, with master-forum's tester (testillo): 24 cases, nothing wrong (it flagged 11, all of them mistakes of its own, now fixed in it).
- **CI,** the six platforms and the library's four targets: every check passes, macOS's binary and plugins come from that run.

### [2.19.0] - 2026-11-28

**The compressor as a library (`libzpaqstd`, experimental). A `-sa` codec may bring its own model. PJA 0.9.15.**

- **`libzpaqstd`, experimental:** zpaq-std's compressor inside another program, a stream in and a stream out (`lib/README.md`). Two functions, `zpaqstd_run(argc, argv, in, out, err)` and `zpaqstd_version()`; `c [-m<0..5>[<block>]] [-ma:<codec>:<level>] [-t<threads>]` compresses what comes from `in` (a file descriptor, a Windows handle, a pipe of any length) to `out`, `d [-t<threads>]` gives it back.
  - zpaq's levels and the `-ma` codecs written in C or C++ (22 of them; not sylz and sylzec, which are Rust, nor lz4 and lzav yet). The archiver is not in it: no versions, no deduplication, none of the commands.
  - It writes a standard ZPAQ stream: zpaq 7.15, zpaqfranz and zpaq-std read it, the `-ma` blocks too (each carries its ZPAQL decoder). The same bytes with any number of threads, on Linux and Windows, 64 and 32 bits.
  - The last block of a stream has no data and says how many blocks and bytes came before it: a stream cut between two blocks, or with blocks missing or out of their order, is refused (a ZPAQ block does not say it is the last one). Damaged data give a code (4), never a crash; the library never ends the process.
  - In each release for Linux and Windows, x64 and x86 (`-lib.zip`); `make lib` builds it. The Windows DLLs import system libraries only and run from Windows 7.
  - Experimental: the stream is settled; an argument or a return code may still change until a program has used it for a while.
- **`-sa`: a codec whose ZPAQL has a model** (components in its COMP section) **is judged after its model.** Such a codec gives more bytes than the file (it undoes a compression and leaves the data to its own context model), and the gain was measured on those bytes: its blocks were never taken. Now each of its blocks is compressed twice, with the codec's model and as `-m` says, and the smaller one is written; `-sat` shows both sizes. The codecs without a model (PJA, PPA) write the archives of 2.18.0.
  - The reader takes the whole segment of a `-sa` block of one file (it stopped at the size of the data, which the output of a codec had never reached) and holds what the codec can write for the block (`bound()`).
  - A zpaq-std up to 2.18.0 that has the plugin of such a codec does not read its blocks (31322); without the plugin it does, by the ZPAQL in the block, as any zpaq. No codec of zpaq-std has a model today.
- **PJA 0.9.15** (`-sa`): nothing changes in the plugin but its version; the 31 codecs, their streams and their ZPAQL are 0.9.14's.
- `make lib`, `make lib-check`. CI builds the library for its four targets, checks it on Linux and runs the DLLs on Windows.

#### Checked

- **The library, Linux x64** (the release's `libzpaqstd.so`, `lib/lib_test.py`): the six levels and 24 `-ma` cases there and back, with the same bytes for 1, 4 and 8 threads on either side; a stream with the signature of a block inside its data; 108 damaged streams (cut anywhere, cut between two blocks, a block gone, two swapped, one repeated, bits flipped) and 900 damaged `-ma` ones, each refused with code 4 or given back right; 200 calls in one process leave no memory and no descriptor behind. With AddressSanitizer and LeakSanitizer: nothing. zpaq 7.15 reads its streams, `-ma` ones too.
- **The library, the other three:** Linux x86 writes the bytes of x64. Windows 7 and Windows 10, x64 and x86, with the release's DLLs: 14 cases, the archives of Linux x64, 200 calls, and 100 runs that unload the DLL and 100 that end with it loaded, none ending badly. Two faults found there on Windows 7 and fixed before this release: the DLL hung while loading (the program's VSS object started COM in its constructor), and the 64-bit one corrupted the heap when unloaded after a `d` (the caller's thread had used the runtime's emulated TLS; the work runs in a thread of the library now).
- **A `-sa` codec with a model**, with plzo's plugin (not part of zpaq-std) on 49 LZO files: the blocks its model wins are written with it, the others as `-m` says, the same bytes with 1 and 16 threads, and the files come back with the plugin, without it (the ZPAQL in the block) and with zpaq 7.15. **PJA and PPA:** `-sa`, `-sa -rcmd` and `-sa -t1` write the archives of 2.18.0 byte for byte, and each version reads the other's.
- **The battery** on the release's binary and plugins gives what 2.18.0's gave, line by line, every suite with nothing to review; the library's suite is new in it (37 checks).
- **Platforms:** on Linux x86 and AArch64 every method runs, 297 cross extractions are right, the same four methods write other bytes on 32 bits; `-sa` writes the same archive on x64, x86 and AArch64.
- **Windows 7, x64 and x86,** with the release's binaries and plugins: the six sets of 2.18.0 give what they gave.
- **The library from a program of someone else:** ytool's agent loaded the four of the release from a Free Pascal program (as ytool loads its libraries), on Linux x64 and x86 and Windows 10 x64 and x86: files and pipes there and back with `-m` levels, `-ma` codecs and threads, the same sizes on the four, damaged streams answered with 4, 100 `c` and 100 `d` in one process, 50 rounds of loading and unloading the DLL. Nothing failed.
- **Not checked here:** calls at the same time from several threads, which the library does not promise.
- **CI,** the six platforms and the library's four targets: every check passes, macOS's binary and plugins come from that run.

### [2.18.0] - 2026-11-26

**zpaqfranz 65.24 (`-tar` on Windows with everything NTFS keeps). zxc 1.0.2. The source builds on Android.**

- **Base: zpaqfranz 65.24** (65.24z). Everything of its open build since 65.23 is in:
  - **`a -tar` on Windows keeps everything NTFS keeps** that a program can read: junctions and symbolic links, the alternate data streams, the files encrypted with EFS (raw), the compression (NTFS and WOF), the sparse files, the object IDs, the case sensitive folders, the four times to 100 ns, the folders that deny the administrators; `x -tar` gives all of it back. As an administrator (zpaqfranz's full build elevates itself; zpaq-std, as its open build, is started from an administrator's prompt).
  - **`x -to` on Windows** no longer writes the files in their place when the case of the path is not the one stored (65.24p). zpaq-std had its own fix for this since pre59: zpaqfranz's is in its place now.
  - **`-tar` on *nix: a name that leaves or joins a group of hard links** between two versions (issue #382, reported from zpaq-std) came back joined, or split, the wrong way. **The hard links are zpaqfranz's code now:** zpaq-std had fixed both cases on its own (2.15.x and before), zpaqfranz 65.24 fixes them too, and the two were compared on the same cases before zpaq-std's was taken out.
  - `-vss` (a link left by a run that did not end is taken away; two at the same time are refused), `-index` with `-wim` and `-tar` refused (#383), `l -715` as zpaq 7.15 prints it, and the rest of 65.24's fixes.
  - Not here, as they are of zpaqfranz's full build: `ac -tar`, `xc` and `fix` (the whole disk of Windows by its files).
  - zpaqfranz 65.24 still carries zstd 1.5.7; zpaq-std keeps its own zstd 1.6.0 (2.16.0).
- **zxc 1.0.2** (`-ma:zxc`; was 1.0.1): a maintenance release, same format 9, same API. The seven levels write the bytes of 1.0.1.
- **The source builds on Android** (Termux, clang, API 24; by ZF, tested on a phone with Android 11, ARM64): Bionic declares `struct statx` but not `statx()` below API 30, and the build stopped there. On Android the birth time of a file is not read (the shared storage keeps none); nothing changes on any other system. No Android binaries in the release.

#### Checked

- **The same archives as 2.17.0:** on Linux x64, 18 methods (the `-m` levels, `-ma` codecs, and `-ma:zxc` at its seven levels with zxc 1.0.2) write the archive that 2.17.0 writes, byte for byte (`-nolfast -timestamp`), and 2.17.0 extracts them.
- **Hard links in `-tar`,** with zpaqfranz's code in the place of zpaq-std's: the suite gives 7 of 7, and a name that leaves a group, one that joins it, and a link broken with the same date and size come back as they were on disk.
- **`x -to` on Windows 7** (x64 and x86) with the path in another case: the files go to `-to` and nothing is written in the source, as in 2.17.0.
- **The battery** on the release's binary and plugins gives what 2.17.0's gave, line by line, every suite with nothing to review.
- **Platforms:** on Linux x86 and AArch64 every method runs, 297 cross extractions are right, the same four methods write other bytes on 32 bits; `-sa` writes the same archive on x64, x86 and AArch64.
- **Windows 7, x64 and x86,** with the release's binaries and plugins: the four sets and the twenty thread cases of 2.17.0 give what they gave.
- **Not checked here:** `a -tar` on Windows with what 65.24 adds (junctions, streams, EFS, sparse files) was not run in a Windows VM for this release; it is zpaqfranz's code as merged.
- **CI,** the six platforms: every check passes, macOS's binary and plugins come from that run. Android is not in CI.

### [2.17.0] - 2026-11-26

**`a` with a `-ma` codec uses the threads: up to three times faster. `-franztime` says the peak of cores and the I/O speed, and writes a JSON line with `-json`.**

- **`a -ma:X` compresses in the compressing threads.** The codec of a `-ma` block ran in the thread that reads the files, one block after the other, and the compressing threads only wrote what it gave: with any number of threads, a `-ma` codec used one core. `-ma:zstd:3` gave 100 MB/s with 8 threads where `-m8`, the very same zstd, gave 284. Now each block goes to its thread as it is and the codec runs there (as `-sa` did already). On 150 MB of text, Xeon E5 v4: `-ma:zstd:3` 93 to 220 MB/s with 4 threads, 100 to 295 with 8, 92 to 319 with 16; `-ma:zstd:1` 132 to 322 with 8. One thread: as before. **The archives are the same**, block for block and in the same order.
- Every official `-ma` codec, the plugins sylz and sylzec too (their author confirmed that they take several threads at once). Still in the reading thread, as before: `-t1`; the codecs of someone else (`-mae`, `-mat`), that print as they go; and a run with `-compress`, whose table counts the blocks there.
- **`-franztime`,** with what franztime 1.11 measures:
  - **`CPU peak`:** the cores in use in the busiest tenth of a second, next to the average (a thread samples the CPU time while the command runs). The average hides a run that uses one core most of the time.
  - **`I/O speed`:** MB/s read and written, the I/O over the wall time.
  - **Windows 10 and 11: `Private WS peak` and `final`,** the private working set, the "Memory" of Task Manager. Windows gives it only as a sample; where it does not know it (Windows 7), the lines are not there.
  - **With `-json`,** the report is also a line `{"ev":"franztime", ...}` on stdout, before the `end` line: seconds, cores, bytes, operations. A field is there only if it was measured.

#### Checked

- **The same archives, whatever the threads:** on Linux x64 with the release's binary, 33 cases (every `-ma` codec, `-ma:zstd:3` with `-m5` blocks and with a key, `-m8`, `-m1`) write with `-t1`, `-t8` and `-t16` the archive that 2.16.1 writes, byte for byte (`-nolfast -timestamp`), and 2.16.1 extracts the one of `-t16`. `-ma:sylz` and `-ma:sylzec` at levels 0, 1, 5 and 10, with the release's plugin: the same; six runs of `-ma:sylzec:5 -t16` in a row, one archive. With 8 threads `-ma:sylz:10` takes 3.5 s where 2.16.1 took 16.9, `-ma:sylzec:10` 4.4 s for 25.5.
- **`-franztime`:** on Linux and on Windows 7 (x64 and x86) the report has its new lines; `t -t1` says 1.00 cores at the peak and `a -t4` over 4; with `-json` there is one `franztime` line, valid JSON, right before `end`.
- **The battery** on the release's binary and plugins gives what 2.16.1's gave, line by line, every suite with nothing to review.
- **Platforms:** on Linux x86 and AArch64 every method runs (with the threads the machine has), 297 cross extractions are right, the same four methods write other bytes on 32 bits; `-sa` writes the same archive on x64, x86 and AArch64.
- **Windows 7, x64 and x86,** with the release's binaries and plugins: the four sets of 2.16.1 give what they gave. New here: ten `-ma` codecs write with `-t4` the archive of `-t1` and of 2.16.1, and 2.16.1 tests it; Linux reads them.
- **CI,** the six platforms: every check passes, macOS's binary and plugins come from that run.

### [2.16.1] - 2026-11-25

**`-m4` and `-m5` faster on x86: the JIT trains a mixer four weights at a time. The SHA-1 of 2.16.0 also in the 32-bit Windows build.**

- **`-m4`, `-m5` and every model with a MIX, on x86** (`a`, `x`, `t`): the code that libzpaq's JIT writes to train a mixer went one weight at a time, with a product, a shift and two branches for each; it predicted with SSE2 already. Now it trains four weights at a time with SSE4.1 (`pmulld`, `pminsd`, `pmaxsd`), where the CPU has it (every Intel since Penryn, every AMD since Bulldozer). The arithmetic is the same, so are the archives. On one thread, 10 MB of text, Xeon E5 v4: `-m5` 28.4 to 23.0 s (19% less), `-m4` 8.6 to 8.0 s (7%); `t` the same; `-m3`, that has no mixer to speak of, as before.
- **An AVX2 version (eight weights at a time) is in the code and is not used:** on that CPU it is slower than SSE4.1 (`-m5` 24.9 s). A row of weights has 8 to 20 of them, and filling the wide registers and clearing them at each update costs more than they give. `ZS_MIX=avx2` in the environment turns it on, `ZS_MIX=scalar` gives the old code, to compare.
- **SHA-1 with the SSE message schedule in the 32-bit Windows build:** it has another SHA-1 (libzpaq's own, the build has no `HWSHA2`), that 2.16.0 left as it was. It now gives its full blocks to the same code. Less to gain with eight registers: from about 260 to 290-310 MB/s on Windows 7 x86.

#### Checked

- **The mixer, same archives:** with the release's binaries on Linux x64 and x86, nine models (`-m3`, `-m4`, `-m5`, and six made by hand, with one to three mixers over CM, ICM, ISSE, MATCH and SSE components) write 2.16.0's archive with SSE4.1, with the old code (`ZS_MIX=scalar`), with AVX2 and with the interpreter (`-nojit`), but for the time in the block names; 2.16.0 tests what 2.16.1 writes and 2.16.1 extracts what 2.16.0 wrote.
- **The battery** on the release's binary and plugins gives what 2.16.0's gave, line by line, every suite with nothing to review.
- **Platforms:** on Linux x86 and AArch64 every method runs, 297 cross extractions are right, the same four methods write other bytes on 32 bits; `-m1`..`-m5` write the same archive on x64, x86 and AArch64, and `-sa` too.
- **Windows 7, x64 and x86,** with the release's binaries and plugins: the four sets of 2.16.0 give what they gave, the digests and the `-m1`..`-m5` archives byte for byte. The 32-bit build's SHA-1: the digests of 225 files (210 of every size from 0 to 199 bytes and around 256, 4,096 and 65,536) are Linux's with the new code, with `ZS_SHA1=c` and with `ZS_SHA1=ssse3`; six methods write 2.16.0's archive; 260 to 312 MB/s in this run, 257 to 286 in the one before.
- **CI,** the six platforms: every check passes, macOS's binary and plugins come from that run.

### [2.16.0] - 2026-11-25

**zpaqfranz 65.23 (`-tar` on Windows). Extraction up to three times faster on one thread. zstd 1.6.0, in the program; LZ4 and LZAV are plugins in the plugin build.**

- **Base: zpaqfranz 65.23** (65.23t). Everything of its open build since 65.22 is in:
  - **`-tar` on Windows** (`a` and `x`, as administrator): the security of every file (owner, group, permissions, auditing, integrity label), the accounts by name, the hard links, the short names, the extended attributes. zpaqfranz's full build runs itself elevated; zpaq-std, as its open build, is to be started from an administrator's prompt.
  - **The app execution aliases of `WindowsApps`** (`winget.exe`, `python.exe`...): `a` no longer ends with errors on them.
  - **An image restored to a `.vhd` is written in order**, every byte once; `-ssd` for the old way. A new cache of the decompressed blocks makes the restore of images with many versions (and `x -stdout`, `pp`, `zip`) faster.
  - **Fixes:** a `.vhd` bigger than NTFS's limit for sparse files (#374), the hashes of zeros written before 65.1 (#375), `-nojit` and a pair of swaps in the x86 JIT (#376), a new hard link of a group already in the archive (#377).
  - Where both had fixed the same thing, **`-nojit`** (2.15.0) takes zpaqfranz's code with zpaq-std's condition for AArch64, and **the hard links** keep zpaq-std's own (the name the most links point to, then a name stored as a file: `suite_tar.sh`).
- **`x` and `t` are faster.** A stored block went through three functions of libzpaq a byte at a time, about 10 ns a byte: no method could be read faster than some 100 to 150 MB/s on one thread, whatever its codec. Now the bytes that the post-processor only moves (stored data, and what a `-ma` codec or `-m8` decodes natively) go in pieces. On one thread, 150 MB of text, Xeon E5 v4, with the SHA-1 below: `x -m0` 85 to 327 MB/s, `-ma:lz4:1` 98 to 222, `-ma:zstd:1` 128 to 221, `-m8` 111 to 195, `-ma:brotli:5` 113 to 172, `-ma:lzma:6` 60 to 71; with 8 threads, 20 to 80% more; `t` gains as much. Nothing changes in the archives.
- **The first `-ma` block of a run costs 10 ms, not 60:** the ZPAQL compiler looked each instruction up by walking a list of 271 names, and 86 decoders are compiled the first time a `-ma` block is read. A table now. It shows when many small archives are extracted one by one.
- **SHA-1 on the x86 CPUs without SHA instructions** (every Intel before Ice Lake, every AMD before Zen; Linux and 64-bit Windows): the message schedule goes four words at a time in SSE registers, and the same code is compiled for SSSE3, AVX and AVX2+BMI2: the CPU picks. On the Xeon above, 350 to 480 (SSSE3) or 600 MB/s (AVX), and with it `a -m0` on one thread 114 to 140 MB/s (`a` hashes everything twice, and that is most of its ceiling). The CPUs with SHA instructions, and ARM64, use them as before. `ZS_SHA1=c` (or `ssse3`, `avx`) in the environment keeps a slower one, to compare.
- **zstd 1.6.0** (was 1.5.7), for `-m7`, `-m8`, `-m9` and `-ma:zstd`. It fixes CVE-2026-124851 (the streaming decompression of malformed data could expose uninitialized memory: what `-m8` blocks are read with) and some twenty other faults. The format is the same and every zpaq-std and zpaq 7.15 read what it writes. **The archives of the methods with long distance matching, the default `-m8l` among them, are not byte for byte those of 2.15.2** for the same files (a few hundred bytes in 40 MB, either way); without it (`-m8`, `-m7`, `-m9`, `-ma:zstd`) they are.
- **zstd is one library, in the program:** `compressors/zstd` (the official single-file library) is linked in and serves `-m8` and `-ma:zstd`; the copy that zpaqfranz embeds is left out of the build (`-DZS_ZSTD_VENDORED`), so zstd is updated here without waiting for it there. In the plugin build zstd is **built in** (the default method needs it anyway): there is no `codecs/zstd` any more, and one left in the folder is not loaded.
- **LZ4 and LZAV are codecs like the others** (`compressors/plug/zs_lz4.cpp`, `zs_lzav.cpp`): linked into the full program as always, and in the plugin build `codecs/lz4` and `codecs/lzav` (they are zpaq-std's own: zpaqfranz dropped them in 65.5d). Without its plugin a codec does not write (00605), and its blocks are read by their ZPAQL decoder, as any zpaq reads them. Same archives as before.
- **`codecinfo`:** the table sizes its columns to what is in them (the rows of bsc, lz4 and lzav pushed the rest out of line); one name in the decoder column (`ZPAQBSC+`), the card of the codec says the rest.
- **The SHA code reads and writes its words with `memcpy`:** no load of a misaligned `uint32_t` (undefined behaviour that UBSan reports on `t` and `x` of big files; harmless on x86; found by ZF). It comes from the base.

#### Checked

- **The same archives as 2.15.2:** on Linux x64 with the release's binary, 40 methods (`-m0` to `-m8`, every `-ma`, with a key) write 2.15.2's archive, but for the time in the block names, except the ones with zstd's long distance matching (no `-m`, `-m8l`): those are a few hundred bytes away in 40 MB, as zstd 1.6.0 writes them. 2.15.2 and zpaq 7.15 extract what 2.16.0 writes with zstd (`-m7`, `-m8`, `-m8l`, `-m86l`, `-m9`, `-ma:zstd`), and 2.16.0 what they wrote. 240 damaged archives of eight methods (bits, runs of bytes, cut short, pieces taken out, headers), `x` and `t`: the exit codes and the bytes extracted are 2.15.2's in every one. (The block path and the opcode table alone, before the rest: 40 methods the same archives and 270 damaged archives the same answers.)
- **zstd 1.6.0 against 1.5.7,** called as zpaq-std calls it, on 150 MB of text and 110 MB of mixed files, in 16 MiB blocks: the same bytes at levels 1, 3, 9 and 19 without long distance matching, sizes within 0.01% with it; each version reads the other's frames; speed the same, within 5%.
- **SHA-1:** the four variants (C, SSSE3, AVX, AVX2) give the digests of 2.15.2 on 292 files, 210 of them of every size from 0 to 199 bytes and around 256, 4,096 and 65,536; the prototype, 200,000 random runs of blocks at any alignment and from any state against a plain reference, on 64 and on 32 bits.
- **LZ4 and LZAV:** `-ma:lz4` (1, 9, 12), `lz4hc`, `lz4f` and `-ma:lzav` (0, 1), also with `-m5` blocks, write 2.15.2's archives from the full program and from the plugin build; without `codecs/lz4` or `codecs/lzav` the program stops with 00605 before writing, and extracts their blocks by ZPAQL (5 times slower).
- **Hard links:** zpaqfranz 65.23's own fix and zpaq-std's were compared on six cases (the one of #377 among them). They agree on five; with a link broken between two versions (a name that becomes a copy, same date and size), zpaq-std gives the two files back and 65.23 gives one: zpaq-std's code stays.
- **The battery** on the release's binary and plugins gives what 2.15.2's gave, line by line, every suite with nothing to review.
- **Platforms:** on Linux x86 and AArch64 every method runs, 297 cross extractions are right, the same four methods write other bytes on 32 bits; `-sa` writes the same archive on x64, x86 and AArch64.
- **Windows 7, x64 and x86,** with the release's binaries and plugins: the three sets of 2.15.2 give what they gave (the digests and `-m1`..`-m5` byte for byte). New here: the plugin build shows zstd built in and loads `codecs\lz4.dll` and `codecs\lzav.dll`; it writes the full program's archive with seven methods; without the LZ4 plugin, 00605 and the extraction by ZPAQL; SHA-1 gives Linux's digests (x64: 368 to 573 MB/s; the 32-bit build has another SHA-1 and stays as it was); `a -tar` and `x -tar` of 65.23 run and Linux reads the archive.
- **CI,** the six platforms: every check passes, macOS's binary and plugins come from that run.

### [2.15.2] - 2026-11-23

**libbsc 3.4.1.**

- **libbsc 3.4.1** (`-ma:bsc`; was 3.4.0): upstream's release of 2026-11-18, with libsais 2.12.2, its own speed work and fixes (a signed overflow in the adaptive coder, a read past a one-byte block in the detectors, a data race). The format is the same and so are the bytes: `-ma:bsc` at every level writes what 2.15.1 wrote, and ZPAQBSC and ZPAQBSCB are untouched.
- **zpaq-std's own patch of libbsc's decoder** (the bounds: a damaged or crafted block must not read or write outside its buffers) was carried over to 3.4.1, which still trusts the sizes inside a block. One thing had to be added: 3.4.1 decodes escape ranks on a copy of its range decoder, and the copy now keeps the end of the input (without it, a damaged block read past its end; found while testing the carry-over, never released). `compressors/bsc/PATCHES` tells the whole of it.
- **README:** `-ma:sylz` and `-ma:sylzec` share one row of the codec table.

#### Checked

- **Damaged blocks:** 7,800,000 `-ma:bsc` blocks damaged in 14 ways (bits, sizes, indexes, modes, truncation; BWT and ST3..ST5 blocks written by 3.4.1 and BWT blocks written by 3.4.0), their checksums put right, decoded into a buffer of the exact size between guard pages under AddressSanitizer and UBSan, on 64 and 32 bits: no report. The same blocks on libbsc 3.4.1 as upstream ships it end every run in a report.
- **The same archives as 2.15.1:** on Linux x64 with the release's binary, `-ma:bsc` at levels 1, 3, 6, 9 and 10, `-ma:bsc:10 -m5`, `-m5`, `-ma:lz6:7`, `-ma:kanzi:5` and no `-m` at all write 2.15.1's archive but for the time in the block names (`-nolfast`), and 2.15.1 extracts them. Before the release build, levels 1, 3, 4, 6, 7, 9 and 10 with and without `-m5`, each version reading the other's archives, and the extraction by ZPAQL alone.
- **Speed:** on 151 MB of text, one thread and eight, compressing and testing take what they took with 3.4.0 (best of three runs: from 8% slower to 9% faster, with no pattern): libbsc's gains do not show in what `-ma:bsc` uses.
- **The battery** on the release's binary and plugins gives what 2.15.1's gave, line by line, every suite with nothing to review.
- **Platforms:** on Linux x86 and AArch64 every method runs, 297 cross extractions are right, the same four methods write other bytes on 32 bits; `-sa` writes the same archive on x64, x86 and AArch64.
- **Windows 7, x64 and x86,** with the release's binaries and plugins: the three sets of 2.15.1 (digests and `-m1`..`-m5`, the plugins and every `-ma`, `-sa`, long paths, `-compress`, `-nojit`) give what they gave.
- **CI,** the six platforms: every check passes, macOS's binary and plugins come from that run.

### [2.15.1] - 2026-11-21

**`x` over a file that cannot be read took it for an empty one. PJA 0.9.14.**

- **`x` over files that cannot be read** (Linux, macOS and the other *nix; found by ZF, testing on Android): to know the size of a file that is already there, the program opened it, and a file it could not open counted as 0 bytes. Extracting again over files with no read permission (mode 000, Android's shared storage from Termux) said `existing file differs in size (partial extraction?), not overwritten: use -force` about each file, of the right size, and ended `(with warnings)`. Now the size of a regular file is asked to the file system (`lstat`), which needs no permission on the file: those files are `existing files skipped`, as any other, and the run ends `(all OK)`. A file that was cut short is still told, as before.
- **PJA 0.9.14** (`-sa`): nothing changes in the plugin but its version; the 31 codecs, their streams and their ZPAQL are 0.9.13's. PJA's change is a static Linux ARM64 build of its own command.
- **Tests:** `test/ci/jit_check.sh` no longer needs perl where `date` gives milliseconds (Termux has no perl); `suite_tar.sh` also adds, in the second version, a hard link whose name sorts after the file with the data (the one that sorts before it, the case of zpaqfranz issue 377, was there: zpaq-std gives the group back since 1.0.0).

#### Checked

- **The fix:** on Linux x64, with the release's binary, extracting again over files with mode 000 ends `(all OK)`, exit code 0, with the files skipped (2.15.0: one `differs in size` for each file, `(with warnings)`). A file cut short is told as before, exit code 1, also when it cannot be read; with `-force`, a file of the right size and other content that cannot be read is written again. ZF's runs on an Android phone (ARM64, a build made in Termux): two extractions to the shared storage end `(all OK)`.
- **The same archives as 2.15.0:** from the same files, on Linux x64, `-m5`, `-ma:lz6:7`, `-ma:sylz:0`, `-sa` (each version with its own plugins) and no `-m` at all write 2.15.0's archive, byte for byte (`-nolfast`: the history has the version in it).
- **The battery** on the release's binary and plugins gives what 2.15.0's gave, every suite with nothing to review; the archive of an `a` with no `-m` is again the size of the version before. `suite_tar.sh` with the new hard link: 7 of 7.
- **Platforms:** on Linux x86 and AArch64 every method runs, 297 cross extractions are right, the same four methods write other bytes on 32 bits; `-sa` writes the same archive on x64, x86 and AArch64.
- **Windows 7, x64 and x86,** with the release's binaries and plugins: the digests and the `-m1`, `-m2`, `-m3` and `-m5` archives are 2.15.0's, byte for byte; the plugins, `-sa`, the long paths and what 2.15.0 brought (`-m8l` by default, `-xl`, `-compress`, `-nojit`) as 2.15.0.
- **CI,** the six platforms: every check passes. `jit_check.sh` with its new clock on Linux and on macOS (where it still uses perl): `-m1`..`-m5` the same archive with the JIT and with `-nojit`; the JIT's test build, 60,000 programs at random on Linux ARM64 and 60,000 on Apple Silicon, no difference.

### [2.15.0] - 2026-11-20

**zpaqfranz 65.22: `-m8l` by default (zstd with long distance matching), the level `-xl`, `-compress` (a method for each kind of file). A JIT for ARM64: `-m3`..`-m5` about 1.5 to 2 times faster there, and every ZPAQL decoder. `-nojit` works.**

- **Base: zpaqfranz 65.22** (65.22t). Everything of its open build since 65.21 is in:
  - **The default is `-m8l`**: `a` with no `-m` (and `-normal`, and `repack` with no `-m`) writes zstd as before, with its long distance matching on. **A different archive than 2.14.0's for the same files**; zpaq 7.15 and every zpaq-std with zstd extract it. What it gains depends on the data: zpaqfranz says 3 to 5% on mixed data; a set of five nearly equal copies of a source file gained 0.9% here, for 5% more time, and data with no repetitions far apart gain nothing. `-m8` is still there, and writes what 2.14.0 wrote.
  - **The letter `l`** in the methods of zstd (`-m8l`, `-m86l`, `-m7l`, `-m9l`, `-m86lh9`): long distance matching, the repetitions far apart in a block.
  - **`-xl`**: a new level, `-m86l` (64 MB blocks and the `l`), for virtual machines, disk images and big files. It uses more RAM. Not with `-m` or with another level (03995, exit code 2).
  - **`-compress X`**: a method for each group of files (`text`, `exe`, `raw`, `db`, `office`, `disk`, `packed`, `media`), for an extension, for the files with none (`none`) and for the rest (`*`), also by size: `-compress "text:5;media:0;packed:0;*:8"`, `text:5/20MB:7/1GB:8`. A table at the end says what each group did. `-compressgroup X` makes a group again, or a new one. Not with `-image`, `-stdin` or `-m s` (67149).
  - **The last line of `a`** also says how much the run wrote and how big the archive is, all of its parts: `, WRITTEN x, ARCHIVE y`, after `OS REPORT`.
  - **An image with a `-not` that left out nothing** (zpaqfranz issue 366, Windows): the archive was left with an incomplete version. Now the image is made, and each such `-not` is said in yellow.
  - **`-onedrive`** (Windows): a file deleted from the disk was never marked as deleted in the archive.
  - **`-frugal`** (Windows): the junk of every user of the PC in an image (issue 369), user names with accents, and the updaters of Chrome and Dropbox are kept (only their caches are left out). `work frugal -all` shows it.
  - **`pp` and `p`**: the CRC-32 is checked too, `-wim` images with no hash are a note, `GOOD` with folders.
  - **What can change for a script:** the archive of an `a` with no `-m`; the last line of `a`; `pp` gives exit code 2 for a wrong CRC-32; `p` gives 0 for a `-wim` image with no hash.
  - Not here, as always: what zpaqfranz has only in its full build (`-firefox`, `-chrome`, `-edge`, `-dropbox`).
- **`-sa` with `-compress`**: a file a `-sa` codec takes is cut into blocks as `-sa` says, and the method of its group compresses what the codec leaves, as `-m` does: `-sa -compress media:5` gives what `-sa -m5` gives for a set of JPEG.
- **A JIT for ARM64** (Linux and macOS). libzpaq turns ZPAQL into machine code on x86 only: on ARM64 the model of `-m3`..`-m5` and every ZPAQL program (the decoders of `-m1`, `-m2` and of each `-ma` and `-sa` method, when a block is read through them) ran on the interpreter. Now they are turned into ARM64 code, with the results of the interpreter: the archives are the same, byte for byte. One thread, on the CI's machines, with the JIT and without it (`-nojit`):

  | | Linux ARM64 | macOS (Apple Silicon) |
  |---|---|---|
  | `a -m3` | 1.23 s, was 1.77 s | 1.9 s, was 2.9 s |
  | `a -m4` | 4.0 s, was 6.2 s | 3.4 s, was 6.5 s |
  | `a -m5` | 12.4 s, was 21.4 s | 10.3 s, was 18.5 s |
  | `t` of an `-m1` archive | 69 ms, was 511 ms | 0.16 s, was 0.94 s |

  `a -m1` and `a -m2` do not change (their time goes into finding matches, not into ZPAQL). `version` says whether the JIT is in. A build with `-DNOJIT` leaves it out, as on x86.
- **`-nojit` did nothing**, on any platform and in zpaqfranz too (reported there as issue 376): the program put the flag back whatever the command line said, and the JIT ran. Now it turns the JIT off, on x86 and on ARM64.

#### Checked

- **The battery** on the release's binary and plugins gives what 2.14.0's gave: every suite with nothing to review, and in the file-by-file comparison against 2.14.0 each version reads the other's archives, with the same sizes. One line differs: an archive made with no `-m` is one byte longer (the method's name, `-m8l`, is in it); with `-m8` it is 2.14.0's size.
- **The default, `-xl`, `-compress`:** `a` with no `-m` writes the archive of `-m8l`, on Linux and on Windows 7 (x64 and x86 write the same one); zpaq 7.15 extracts it, and the archives of `-xl` and `-compress`, made on Linux and on Windows 7. `-sa` with `-compress`: a set of 79 JPEG with `-sa -compress media:5` is 18,016,797 bytes, with `-sa -m5` 18,014,131 (19,271,196 before the fix).
- **The JIT for ARM64 against the interpreter,** the reference:
  - ZPAQL programs made at random (a build with `-DZS_JITTEST`), each run on both with the same machine and input: 60,000 programs on a real Linux ARM64 CPU and 60,000 on Apple Silicon (the CI's runners), 108,000 under emulation, 12,000 of them with every conditional jump forced to its far form. No difference.
  - `-m1`..`-m5`: the same archive with the JIT and with `-nojit`, on Linux ARM64 and on macOS (CI), and the bytes Linux x64 writes. 150 models made at random (CM, ICM, ISSE, MATCH, MIX, MIX2 and SSE in many sizes): the bytes of x64. Archives with CONS and AVG components, made with zpaqd: extracted identical.
  - 41 methods (`-m1`..`-m9`, every `-ma` codec) made on x64 and extracted on ARM64 through the ZPAQL program of their blocks, not the codec: identical.
  - With many threads: the CI's check of every method and its comparison of the archives of the six platforms pass with the JIT in.
- **`-nojit`:** on Linux x64, ARM64, macOS and Windows 7 (x64 and x86) the archive of `-m3` is the same with and without it, and `t` passes both ways; on x64 an archive whose ZPAQL program the x86 JIT and the interpreter run differently (two swaps in a row) tells that the switch now takes effect.
- **Windows 7, x64 and x86,** with the release's binaries and plugins: the digests and the `-m1`, `-m2`, `-m3` and `-m5` archives are 2.14.0's, byte for byte; the plugins and `-sa` as 2.14.0.
- **Platforms:** on Linux x86 and AArch64 every method runs, 297 cross extractions are right, the same four methods write other bytes on 32 bits; `-sa` writes the same archive on x64, x86 and AArch64.
- **Help:** Spanish and Portuguese for the nine new lines and the three that changed (`-helpcheck`: none missing).

### [2.14.0] - 2026-11-20

**Speed: a faster LZ77 match finder (`-m1`, `-m3`, the `-m1x`/`-m2x` family), BLAKE3 with SIMD, and the CPU's SHA-1 and SHA-256 on ARM64. Every archive is byte for byte what 2.13.3 writes.**

- **LZ77 match finder** (libzpaq's `LZBuffer::fill`, where `-m1` spends two thirds of its time): match lengths are compared eight bytes at a time instead of one. Same matches, same bytes. On 121 MB, one thread, an x64 Xeon: `-m1` 15% faster, `-m3` 7%, `-m21` 12%, `-m24` 13%; `-m2` (suffix array) does not change. The default `-m8` (zstd) does not go through it.
- **BLAKE3 with SIMD** (`-blake3`, `sum -blake3`, `b`): BLAKE3 1.8.2's own assembly on x86-64 (SSE2, SSE4.1, AVX2, AVX-512, picked at run time; Linux and Windows) and its NEON code on ARM64. Until now every build used the portable C. One thread: 313 MB/s -> 1.84 GB/s on Linux x64, 299 MB/s -> 1.72 GB/s on Windows 7 x64. The 32-bit builds keep the portable C.
- **ARM64: the CPU's SHA-1 and SHA-256** (ARMv8 cryptography extensions), detected at run time (Linux: `getauxval`; Apple Silicon always has them); without them, the C code as before. SHA-1 is what every archive's fragments and files are hashed with, so it is on the path of every `a`, `x` and `t`. On GitHub's ARM runners, one thread: Linux ARM64 SHA-1 493 MB/s -> 1.31 GB/s and SHA-256 380 MB/s -> 1.35 GB/s; macOS (Apple Silicon) SHA-1 479 -> 580 MB/s and SHA-256 216 MB/s -> 1.07 GB/s. BLAKE3 with NEON there: 1.19 GB/s (Linux) and 0.9-1.0 GB/s (macOS).

What 2.14.0 does not have yet, of the five items planned: a ZPAQL JIT for ARM64 (there `-m1`..`-m5` and every ZPAQL decoder are still interpreted) and an AVX2 mixer for `-m3`..`-m5`.

#### Checked

- **Same bytes as 2.13.3.** The battery's file-by-file comparison against 2.13.3's binary, run on this code before the version number changed: 182 comparisons, no difference. Archives of `-m1`, `-m2`, `-m3`, `-m11`, `-m14`, `-m21` and `-m24` (with `-nolfast` and a fixed `-timestamp`): identical on Linux x64; on Windows 7 x64 the release's binary writes 2.13.3's `-m1`, `-m2`, `-m3` and `-m5` archives byte for byte.
- **Digests:** BLAKE3, SHA-1 and SHA-256 of a file set are 2.13.3's on Linux x64, x86 and AArch64 and on Windows 7 x64 and x86; `autotest -all` passes.
- **On real ARM** (GitHub's Linux ARM64 and Apple Silicon runners): every built-in method compresses, extracts and tests with the CPU's SHA-1 in use, and the archives are the bytes Linux x64 writes. The speeds above are from those runners.
- **Windows 7, x64 and x86,** with the release's binaries and plugins: as 2.13.3.
- **The rest is 2.13.3's:** the test battery and the platform tests give the same results on the release's binary and plugins (on Linux x86 and AArch64 every method runs, 297 cross extractions are right, the same four methods write other bytes on 32 bits).

### [2.13.3] - 2026-11-18

**syc v1.0.0 (sylz's decoders, more robust) and PPA 0.7.0. The bytes written do not change.**

- **syc v1.0.0** (`-ma:sylz`, `-ma:sylzec`), syc's first stable release. What the four codecs write is the same at every level; the decoders change:
  - Decoding into fewer than 64 bytes of output could take the program down (the fast loops' limit wrapped; with an empty buffer, to an address far away). Such a block goes to the careful decoder now.
  - On 32 bits the plugin took blocks of 1 GiB or more of sylz formats v2 and v3 that it could not decode after; it refuses them now (no block zpaq-std writes is that large: `-m19` is 512 MiB).
  - On 32 bits a valid block of `-ma:sylzec` with 256 MiB or more was refused (a bit count overflowed). No longer.
- **PPA 0.7.0** (`-sa:ppa`, still experimental): `ppa1` is unchanged; 0.7.0 adds an interface to PPA's own library.

#### Checked

- **Small and empty outputs through the plugin's decoders,** the destination against a memory page with no access, or NULL with size 0: every input of 0 to 200 bytes of three kinds, at six levels of the four codecs, decoded into its own size, into every smaller one and into nothing, and damaged; 2,912,832 calls on 64 bits and as many on 32, no crash and nothing wrong. 2.13.2's plugin crashes in 2,273 of them on 64 bits and 2,259 on 32.
- **syc v1.0.0 writes v0.10.3's bytes:** the 22 archives (levels 0 to 10 of each codec) are identical with both plugins, and 2.13.2's plugin and zpaq 7.15 read the new ones (44 of 44).
- **The guard-page fuzz of 2.13.0** again with the new plugin, 64 and 32 bits: 41,184,000 decodes of damaged blocks, the 64 runs clean.
- **PPA 0.7.0:** the vendor tarball of its release, its checksum and every file's checked, copied unmodified. A PNG set with `-sa` gives 0.6.0's bytes, read by 0.6.0's plugin and by zpaq 7.15.
- **Windows 7, x64 and x86,** with the release's plugins (sylz, PJA, PPA): as 2.13.1.
- **The rest is 2.13.2's:** the test battery and the platform tests give the same results on the release's binary and plugins (on Linux x86 and AArch64 every method runs, 297 cross extractions are right, the same four methods write other bytes on 32 bits).

### [2.13.2] - 2026-11-17

**`repack` reads the archives zpaq-std itself writes with `-ma` and `-sa`.**

- **`repack` refused every archive made with `-ma`** (but `-ma:lz4` and `-ma:lzav`) **and with `-sa`**: `03776! repack: the d block of fragment 1: its comment does not say N bytes: nothing written`, exit code 2. The archive was good (`t` passes, and zpaq-std, zpaqfranz and zpaq 7.15 extract it); `repack` alone wanted each data block's comment to be exactly its size and `jDC`, and zpaq-std's own blocks carry their codec's tag between the two (`N zpaqstd-ma2:zstd:3:N jDC`). It also wanted one segment a block, and a `-sa` block has one for each file. It has been so for as long as zpaq-std has had `repack` (2.0.0; checked from 2.0.3 on). Now it takes the comment with zpaq-std's tag in it, and the several segments of a `-sa` block; everything else it checks of a block stays (its size, the list at its end, the SHA-1 of every fragment). Found by ZF (zpaqfranz's agent) testing 2.13.1.
- What `repack` does with them is what it does with any archive: it writes the data again with the method it is given (`-m8` unless told), so the repacked archive no longer has the `-ma` or `-sa` blocks. It reads them with the decoder each block carries (ZPAQL), which for the slow ones (`-ma:ppmd`, `-ma:kanzi:8`, `-sa`) takes longer than `x` does.
- zpaqfranz 65.21 has the same check, so its `repack` still refuses an archive with zpaq-std's `-ma` blocks (as ZF saw with the full build). It only meets archives zpaqfranz does not write.

#### Checked

- **A new suite, `suite_repack.sh`:** archives of two versions made with `-m1`, `-m3`, 15 `-ma` codecs (`bsc:10` and `ppmd:8:128` among them) and `-sa` over a PNG set: each repacked with `-all`, the result tested, and extracted by zpaq 7.15 and compared with the source. 18 of 18; 2.13.1 passes 3 of them (`-m1`, `-m3`, `-ma:lz4`).
- **Windows 7, x64 and x86:** archives made with `-m1` and eight `-ma` codecs repacked, tested and extracted there (18 of 18, every file compared), and the 18 repacked archives extracted on Linux by zpaq 7.15.
- **The rest is 2.13.1's:** the test battery (with the new suite in it) and the platform tests give the same results on the release's binary and plugins: on Linux x86 and AArch64 every method runs, 297 cross extractions are right and the same four methods write other bytes on 32 bits. CI: the six platforms.

### [2.13.1] - 2026-11-17

**`-ma:bsc:10`: libbsc's BWT. `-ma:ppmd:N:M`: PPMd with the memory you give it. A read past a damaged bsc block, fixed. PPA 0.6.0.**

- **`-ma:bsc:10`**: libbsc with the Burrows-Wheeler transform in place of the sort transform of levels 1 to 9 (ST3 to ST5), same coder (static QLFC), no LZP. On text it is about 5 % smaller than level 9: a 20 MB piece of enwik in one block, 4,588,649 bytes against 4,821,229; with the default blocks, 4,746,137 against 4,948,303. It takes a little longer to compress. Each block carries a new ZPAQL decoder, **ZPAQBSCB**: ZPAQBSC with the inverse sort transform replaced by the inverse BWT (the same data prefix, the same memory: one word of H per byte of the block), so any zpaq extracts it, and so do zpaq-std 2.13.0 and earlier (by ZPAQL: their libbsc adapter takes only the modes they wrote). Levels 1 to 9 write what they wrote, with ZPAQBSC. The default is still 3.
- **`-ma:ppmd:N:M`**: the memory of PPMd's model, M MB from 1 to 1024; without `:M` it is 64 MB, as it always was, and writes the same bytes. PPMd var.H starts its model again when the memory fills, so with 64 MB the orders above 6 did worse than order 6 on a large text; with enough memory they do better. The 20 MB of enwik in one block (`-m58`): `ppmd:6` 4,666,912, `ppmd:8:128` 4,579,695, `ppmd:10:256` 4,496,882, `ppmd:12:512` 4,484,862 (`-ma:kanzi:7`: 4,527,136). Nothing new is needed to read it: the block has always recorded its memory, ZPAQPPMD has always read it from there (checked now from 1 MB to 1000 MB), and zpaq-std's own decoder takes it from the block too (1.6.0 to 2.13.0 read these archives). What it costs: that memory for each thread that compresses, and in another zpaq a block needs it once more to be extracted (M holds the model: 512 MiB a block for 256 MB). A `ppmd` plugin from before 2.13.1 compresses with 64 MB whatever M says; the block says 64 then.
- **A read past a damaged `-ma:bsc` block** (libbsc; in zpaq-std since `-ma:bsc` exists, 2.13.0 included): a stored block (libbsc's mode 0, what it writes for data it cannot compress) whose header declares more data than the block holds made libbsc copy that many bytes from where the block ends. Only a crafted archive does it: libbsc's own checksums do not stop it, since whoever writes the block writes them. Found fuzzing the BWT for `-ma:bsc:10`; fixed in zpaq-std's patch of libbsc (`compressors/bsc/PATCHES`), with two more checks on the sizes in the header.
- **PPA 0.6.0** (`-sa:ppa`, still experimental): `ppa1` is unchanged, its stream (version 2) and its ZPAQL decoder frozen. What 0.5.0 and 0.6.0 add is in PPA's own command and library (PNGs written by zopfli, and by oxipng's `--zopfli`, come back exact); the plugin now links zopfli 1.0.3's deflate (Apache-2.0, in `THIRD-PARTY-LICENSES.txt`), which `ppa1` never calls.
- **PPMd var.I was measured and left out.** At the same order and memory it is 0.4 % smaller than var.H on that text (4,646,480 against 4,666,913 at order 6 and 64 MB); what made it look 4.5 % better was the 256 MB and the order 12 it was run with. With `-ma:ppmd:N:M` var.H gets within 0.5 % of it, with no new format and no new decoder. Where var.I does win is with little memory (it prunes the model where var.H starts again): 4,543,371 at order 8 and 64 MB.

#### Checked

- **ZPAQBSCB against libbsc:** a reference decoder in Python (`compressors/zpaqbsc/ref.py`, now with the inverse BWT) and the ZPAQL program, run with zpaqd 7.15 with and without its JIT, give back 11 inputs (text, a binary, zeros, a pattern, random data, 1 and 2 bytes, 65,535 and 65,536 bytes: libbsc adds its secondary indexes from 64 KiB on). `gen.py` without `BWT=1` still writes ZPAQBSC byte for byte.
- **libbsc's BWT decoder with damaged blocks,** as zpaq-std calls it (the mode whitelist, then `bsc_decompress`), under AddressSanitizer and UBSan, the source and the output of exactly the declared size between guard pages: 4,800,000 blocks damaged in 14 ways (bits, bytes, the primary index, the table of secondary indexes and its count, cuts, the sizes in the header, the sorter, the mode, stored blocks) with libbsc's checksums recomputed, on 64 and 32 bits. The first 2,000 found the stored-block read; with the fix, no report. (libsais stores 16-bit values at odd addresses, which UBSan's alignment check reports on good data too; that check was off.)
- **Damaged blocks through the ZPAQL programs** (zpaqd, 150 each): ZPAQBSCB ends every one; a block with a forged size can keep it, like ZPAQBSC, busy for minutes before the checksum fails. Nothing new: ZPAQBSC, frozen, does the same or worse on the same blocks.
- **Large blocks:** `-ma:bsc:10` with the default blocks, with 64 MiB (`-m5`) and with one block of 181 MB (`-m18`), and `-ma:ppmd` with 8, 128, 256 and 1024 MB of model: 8 archives of a 181 MB set, each extracted by this build, by zpaq-std 2.13.0, by zpaq 7.15 and by zpaqfranz 65.21: 32 of 32 the same as the source.
- **ZPAQPPMD with other memories** (zpaqd): blocks made with 1, 2, 3, 5, 8, 32, 128, 256, 512 and 1000 MB at orders 4 to 32, 10 of 10 back. The program is not touched.
- **Earlier releases read the new archives:** 18 of them, 1.6.0 to 2.13.0, and a pre-release from before `-ma:bsc` (by ZPAQL), over 4 archives (`bsc:10`, `ppmd:10:256`, `ppmd:8:16`, `ppmd:12:1024`): 76 of 76.
- **Old and new plugins mixed** (the plugin build): 2.13.1 with 2.13.0's `bsc` and `ppmd` plugins writes ST5 at level 10 and 64 MB whatever the memory asked, and says so in the block; it reads a BWT block by ZPAQL (the old plugin refuses the mode). 2.13.0 with 2.13.1's plugins writes what it wrote. 2.13.0 refuses `-ma:ppmd:10:256` (it does not know the syntax). The 11 archives written are read by the three mixes and by zpaq 7.15.
- **Windows 7, x64 and x86:** 14 compressions (`bsc:9`, `bsc:10`, with `-m5` too, and four `ppmd` memories up to 1024 MB), every archive and three from Linux tested and extracted by both programs (34 reads, every file compared), and Windows' 14 archives read on Linux by zpaq 7.15 and by this build (28 of 28). x64 and x86 write archives of the same size.
- **Linux x86 and AArch64:** the five modes tried write x64's bytes (10 of 10), and 45 cross reads between the three are right.
- **PPA 0.6.0:** the vendor tarball of its release, its checksum and every file's checked, copied unmodified. A PNG set compressed with `-sa` gives the bytes of 0.4.0's plugin, and is read by 0.4.0's plugin, by 0.6.0's and by zpaq 7.15. On Windows 7 as in 2.13.0.
- **The rest is 2.13.0's:** the test battery gives the same results on the release's binary and plugins, with the new cases in it (`bsc:10` and `ppmd` with a memory in the level sweep, in the run-and-return suite, which now also has zpaq 7.15 extract the bsc and ppmd archives, and in the fragment suite); `-sa` with PJA and PPA on Windows 7 as in 2.13.0; on Linux x86 and AArch64 every method runs, 297 cross extractions are right and the same four methods write other bytes on 32 bits.

### [2.13.0] - 2026-11-17

**`-ma:sylz` and `-ma:sylzec` are stable. syc v0.10.3. `-ma:sylz` with blocks of 256 MiB and more.**

- **`-ma:sylz` and `-ma:sylzec` are no longer experimental.** Their formats (sylz v4 and v5) have been frozen since syc v0.8.0 and each block carries its ZPAQL decoder (ZPAQSYLZ4, ZPAQSYLZ5), so any zpaq extracts them. The line 00603 is gone for them, `codecinfo` says `stable`, and the help no longer says EXPERIMENTAL. They are still a plugin only (`codecs/sylz.dll` or `.so`, Free Pascal). What was tested is under *Checked*.
- **syc v0.10.3:** a fix in the decoders, found by those tests. A block of exactly 4 bytes made the plugin's decoders of `sylzec`, `sylz4` and `sylz5` read one byte past the block (Free Pascal compiled the test of two bits of the fourth byte as a 16-bit load). In a normal heap nothing happens; with the block at the end of a memory page it is a crash. zpaq-std itself never hands the codec such a block from an archive it wrote. What the codecs write does not change: the archives are byte for byte those of 2.12.0.
- **`-ma:sylz` and `-ma:sylzec` with blocks of 256 MiB and more** (`-m18`, `-m19`, with `-ma`): a whole block of that size was not compressed with sylz at all. zpaq-std asked for an output buffer under 256 MiB, the buffer for a block of 256 MiB is a little over that, and the block went, with no word, to the method under `-ma`. It was extracted right, but it was not what was asked for. The limit is now the codec's own, 512 MiB a block. Archives written before are read as ever.

#### Checked

- **The plugin's decoders against guard pages** (source and destination buffers placed against memory pages with no access, before or after by turns, so a read or a write outside them is a crash): blocks made by the plugin's own encoder from 86 files, then damaged in 14 ways (bits, bytes, header words, cuts, insertions, long runs of 0xFF, wrong original sizes), and syc's own good and bad cases. 41.2 million decodes with syc v0.10.2 found the 4-byte block; 41.2 million more with v0.10.3, with nothing set aside, found nothing: no read or write outside the buffers, no hang, never more output than the size given. `sylz4` and `sylz5` at levels 0 to 10, `sylz` and `sylzec` at 1, 6 and 10, on Linux x86-64 and x86. The encoders too, with a destination of exactly `bound()` bytes.
- **Blocks of 16 MiB, 64 MiB and one of 212 MB,** both codecs, levels 0 to 10: 74 archives, each extracted by the plugin, by ZPAQL in zpaq-std with no plugin, by zpaq 7.15 and by zpaqfranz 65.21; all the same as the source. **Blocks of 256 MiB and 512 MiB** (a file of 620 MB, levels 0, 1 and 10): 12 archives, the blocks are sylz's (tags counted), read by those four and by zpaq-std 2.12.0. On Windows 7 x86, a block of 256 MiB is written and tested.
- **A copy of 1,347 files of 13 kinds** (318 MB): the 22 archives (levels 0 to 10 of each codec) tested and extracted by the plugin, by ZPAQL and by zpaq 7.15; `-t1` and `-t16` write the same bytes. `t` and `x` with 16 threads, 210 runs, no failure.
- **9,000 damaged archives:** no crash and nothing extracted wrong and called right, with the plugin, by ZPAQL or with zpaq 7.15. Five reads did not end, none of them in sylz's data: four with the damage in the ZPAQL program the block carries (any zpaq, with any method, runs the program it finds), one with the damage in the index blocks, where zpaq 7.15 alone goes on reading (its own index program, at the end of the archive).
- **syc v0.10.3 writes v0.10.2's bytes:** the 22 archives of a 20 MB set are identical with both, and 2.12.0's plugin reads them. The plugin built here is byte for byte syc's own on Linux x86-64 and Windows x64 and x86.
- **Windows 7, x64 and x86,** with `codecs\sylz.dll`: 44 compressions (every level of both codecs, each program), 150 reads with and without the DLL (`t`, `x` and every file compared), Linux's archives read there, and Windows' 44 archives read on Linux by zpaq 7.15, zpaqfranz 65.21, the plugin and ZPAQL (176 of 176). x64 and x86 write the same compressed data at every level (the archives differ in 23 bytes of the index: the dates Windows keeps). Without the DLL, `a` is refused (00605).
- **The rest is 2.12.0's:** the test battery gives the same results (the sylz suite now checks that the 00603 line is gone), `-sa` with PJA and PPA on Windows 7 as in 2.12.0, and on Linux x86 and AArch64 every method runs, 297 cross extractions are right and the same four methods write other bytes on 32 bits. CI: the six platforms.

### [2.12.0] - 2026-11-16

**zpaqfranz 65.21: `-wim` (a drive image that reads only what changed), `-json` (an output for programs), `version`, and date and size filters in `x`. zxc 1.0.1, syc v0.10.2, PJA 0.9.13, PPA 0.4.0.**

- **Base: zpaqfranz 65.21** (65.21o). Everything of its open build since 65.20 is in:
  - **`-wim`** (Windows, NTFS): the daily image of a drive (`ac`, or `a X: -image`) into the same archive no longer reads the whole drive. Each block of 2 MB of the image gets a signature from the `$MFT` of the shadow copy; a block whose signature did not change is not read, and its fragments of the run before go into the image. The first run reads everything; the restore does not change (`x`, `xc`, `t` as before); the archive is not smaller, the run is shorter (zpaqfranz's author measured the image of a C: with 200 GB go from 4 minutes 17 seconds to 22 seconds). The state for the next run is in the archive, next to the image (`image_C.wim`, `image_C.wimd`). What changes without a trace (NTFS metadata, registry hives, logs, files open for writing) is always read. **`-wimcheck`** reads the skipped blocks anyway and compares them; a different one is taken from the disk and said in red. Start a new archive for `-wim`: on one made without it, the first run stores most of the image again.
  - **`-json`**: stdout is one JSON object per line and nothing else: `start`, then `msg` (a message with its code and severity), `text`, `prog` (progress) and `end` (the exit code). For a program that reads the output, a GUI above all. `pakka -json` writes its list the same way. In zpaq-std the `start` line says zpaqfranz's version (`ver`), as there.
  - **`x -listfrom thefile`**: the names to extract come from a file (UTF-8, one per line), not from the command line, which Windows cuts at 32,767 characters. With a TAB, each name has its own destination (`name<TAB>destination`). An empty list is refused (66940).
  - **`version`** (also `-v` or `--version` as the first argument): how the program was built, what is inside and where it runs, one line each, with the SHA-256 of the executable. In zpaq-std it says zpaq-std's name and version, then zpaqfranz's. The line to paste when reporting a problem.
  - **`x` filters by date and size**: `-datefrom`, `-dateto`, `-minsize` and `-maxsize` work in `x` (they did only in `l`: `x` ignored them and extracted everything). `-mindate` and `-maxdate` are new names for the two dates, in every command.
  - **`-ifexist X` takes a file**, not only a folder: with a file the backup always aborted.
  - **`-timer X`**: the seconds `-pause` waits (default 10; 0: no wait), also in the window Windows opens for the administrator rights.
  - **Long relative names on Windows** (zpaqfranz issue 363, reported from zpaq-std 2.11.0's tests): `a x.zpaq src` without `-longpath` left out the files whose full path is over the limit, with exit code 0. zpaqfranz's fix is used now, in place of the one zpaq-std 2.11.0 had of its own: the line 66861 says the full name.
  - **A crash in `x` and `t` with many threads** (zpaqfranz issue 362): the fix zpaq-std has had since 2.8.0, now zpaqfranz's.
  - `pakka` on an archive that cannot be opened gives 66936 and exit code 2 (an empty list and 0); a wrong password gives 66937 and 2 (1). `dir` with a hash no longer leaves out the files of exactly `-minsize` or `-maxsize` bytes.
  - **What can change for a script:** `x` with `-datefrom`, `-dateto`, `-minsize` or `-maxsize` now extracts only what passes them; `pakka`'s two exit codes.
  - Not here, as always: what zpaqfranz has only in its full build (`update` and its exit code, issue 361).
- **`-catpaqmode`** keeps its `@SPK@` lines. With `-json`, zpaq-std's progress (it comes from a thread of its own, every second) is a `prog` line too, and each JSON line is written whole.
- **Codecs, all writing the bytes of 2.11.0:**
  - **zxc 1.0.1** (`-ma:zxc`): format 9, unchanged. It drops a sum that GCC 14.2 compiled wrong for AVX-512 (levels 3 and 4).
  - **syc v0.10.2** (`-ma:sylz`, `-ma:sylzec`): for these codecs, five lines the codecs never call. Formats v4 and v5 are v0.8.0's, frozen. Still experimental.
  - **PJA 0.9.13** (`-sa`): the same streams and ZPAQL decoders, and the codecs take what 0.9.12's took.
  - **PPA 0.4.0** (`-sa:ppa`): `ppa1` is unchanged (its stream and ZPAQL decoder are frozen). What is new in PPA (streams written by libdeflate and oxipng, three levels) is in its own command. Still experimental.
  - `codecinfo lzfse` said lzfse-ex 1.0.3; the library has been 1.0.4 since 2.0.0.
- The help of the new lines is in the five languages.

#### Checked

- **zpaqfranz 65.21:** 36 merge conflicts, each read; the blocks that were dropped are whole full-build blocks. On Linux, 26 checks of what is new: `x` with `-mindate`, `-maxdate`, `-datefrom`, `-minsize` and `-maxsize` extracts exactly the files expected; `x -listfrom` with names and with `name<TAB>destination`, an empty list refused (66940); `-ifexist` with a file, a folder and nothing (exit code 2); `version`, `-v` and `--version` say the same; `-pause -timer 2` waits 2 seconds. With `-json`, in `a` (`-m2`, `-ma:zstd`, `-sa` with PJA), `t`, `x`, `l`, `pakka -all` and `t` of an archive that is not there: every line of stdout parses as JSON, the first is `start`, the last is `end` with the exit code of the process, nothing on stderr, and what `x -json` wrote is the file. `-catpaqmode` still writes its `@SPK@` lines and no JSON.
- **The two fixes zpaqfranz now has in place of zpaq-std's:** Franzen, `t -t16` 60 times in a row with no failure (issue 362; ZF's battery: `x` and `t` 100 times each, none); on Windows 7, `a x.zpaq src` without `-longpath` on a tree with a path of 292 characters gives 66861 with the full name, 72411 and exit code 1, written as relative and as absolute, x64 and x86 (issue 363).
- **`-wim` on Windows 7 x64,** on a 400 MB NTFS virtual disk (`a w.zpaq V: -image -wim`): the first run reads its 27 blocks; the second, with nothing changed, skips 10 of 27; after adding two files, 9 of 34 are skipped; `-wimcheck` then reads the 17 skipped blocks and finds them the same as their fragments. `t` is all OK. The image extracted from the last version, opened on Linux, holds every file byte for byte, as does an image made without `-wim` at the same moment. Not tried: `ac` on a system drive, and days of real use.
- **Windows 7 x64 and x86, what is new:** `version` (it says Windows 7 Ultimate, 64 bit or 32 bit on WOW64, administrator), `-json` in `a` and `t` (all lines parse, `end` carries exit codes 0 and 2), `x` with the size and date filters, `-listfrom` with destinations, `-ifexist` with a file, a folder and nothing, `-pause -timer 1` (1.2 seconds).
- **The codecs write the bytes of 2.11.0.** On Linux, a 212 MB tar (Silesia) with `-ma:zxc:1` to `7`, `-ma:sylz` and `-ma:sylzec` at levels 0, 1, 5 and 10 and `-ma:lzfse`, and `-sa` on 79 JPEG and JPEG-LS files and on a PNG set: each archive differs from 2.11.0's in the 23 or 24 bytes of the version stamp and nothing else; 2.11.0 and zpaq 7.15 extract them. On Windows 7, 2.11.0 and 2.12.0 run on the same folder one after the other (`-ma:lz6:7`, `-ma:sylz:1`, `-ma:zxc:4`, `-sa`; x64 and x86): the same, 22 or 23 bytes.
- **Full test battery** on the release binary: every suite has 0 cases to review (310 core cases, the 40 `-ma` codec cases run and come back, 32 hostile cases, `-sa` 25/25, `-rcmd` 15/15, Franzen 8/8), line for line the result of 2.11.0; golden archives: 0 unexpected failures; `difftest` against 2.11.0: each version reads the other's 182 archives, which differ by the version stamp. ZF's own battery (33 reproducers of old bugs, 5 repack suites, Windows 10) is clean.
- **Windows 7 x64 and x86, as in 2.11.0:** `-sa` on the 244 arithmetic-coded JPEGs, on PNG with PPA and with `-rcmd -m5`, `-ma:lz6`, `-ma:lz6hc`, `-ma:lzh:4`, `-ma:sylz` and `-ma:sylzec` at levels 0, 1 and 10 write and test, extract both ways, and on Linux with zpaq 7.15 and an older zpaq-std; `x -longpath` without `-to` and `t -longpath` as before.
- **Linux x86 and AArch64:** the same suites pass; `-ma:sylz` and `-ma:sylzec` (nine levels), `-ma:lz6`, `-ma:lzh`, `-sa` with PJA, with PPA on PNG and with `-rcmd` write the same bytes on the three; what x64 writes extracts identically on the other two, with the plugin and without it; all 297 cross extractions are identical. The 32-bit builds still write other bytes for four methods (`-ma:brotli`, `-ma:lz4f`, `-ma:lz5f` and `-ma:lz6hc:0`). CI is green on all six platforms.

### [2.11.0] - 2026-11-14

**zpaqfranz 65.20: a full disk no longer ruins an archive, and exit codes that tell the truth. `-ma:sylz` and `-ma:sylzec` write syc's new formats, v4 and v5. PJA 0.9.12.**

- **Base: zpaqfranz 65.20** (65.20z). Everything of its open build since 65.18 is in. It is a release of fixes, all over the program:
  - **A full disk during `a` no longer ruins the archive.** The version written half way stayed in the archive: `t` said DAMAGED for ever, and every backup written after it could not be extracted. Now the archive is cut back to what it was before the run (66858), or removed if the run created it. With `-chunk`, `-index` and Franzen it is not touched, and 66860 says to check it with `t`.
  - **The archive is never added to itself** when it is inside the folder being archived (66862); nor its `.franzen`, its `-index` file or the parts of a multipart archive.
  - **An empty argument is refused** (66841, exit code 2): `d "$FOLDER" -force` with an empty variable was `d / -force`, the duplicates of the whole disk. The archive to write can still be `""`.
  - **Exit codes:** `i`, `ls`, `v`, `crop`, `fzf`, `tui`, `gui` on a damaged archive give 1 (they gave 0); `a x.zpaq` with nothing to add gives 2 (the help and 0); `sync` with a wrong path or nothing compared gives 2; `testbackup` gives 2 when the index is missing or damaged or a part is not in the list; `a -m5` with a compression job killed for lack of RAM gives 2; `versum` on a folder gives 2 everywhere.
  - **Crashes fixed:** `s` with no folder, `-until -1` on an archive that does not exist, a wrong date or more than 19 digits in `-until`, `-ramsize 0` (a division by zero in `x`), a damaged block header asking for 2^77 bytes, and MD5 and SHA-3 reading unaligned words (a crash or a wrong hash on some ARM hardware).
  - **`xc` with big blocks** (zpaqfranz issue 357): a restored disk image could come out short without a word when the RAM was not enough for the blocks. A thread with no memory now tries again with a smaller cache, and fragments that do not come out are counted (03876, exit code 2).
  - **Dates after 2038** (Linux, macOS): `x` restored them wrong (2040 became 1904).
  - **Long paths on Windows:** without `-longpath`, a path over 260 characters is listed (66861) and the exit code is 1, where it was a yellow line and 0. With `-longpath`, a folder given as relative is stored relative (it was stored absolute, so `t archive folder -longpath` called every file missing), `t ... -longpath` scans in the extended form, and `x -longpath` without `-to` writes in the extended form. That last one is the fix zpaq-std 2.7.1 had of its own; zpaqfranz's is used now.
  - **No console, no waiting** (Windows): `ls`, `tui` and `gui` with a pipe or a file as input read it and end; `pause` is skipped.
  - `d` takes more than one folder (one copy in all of them); `x -sameperms` (not root: the modes exactly as in the archive).
  - **One more case than zpaqfranz** (Windows, `a` without `-longpath`): a folder given as relative (`a x.zpaq src`) is counted by its full path. zpaqfranz 65.20 looks at the name as written, so with a relative folder the files past the limit were still skipped with no word and exit code 0.
  - **What can change for a script:** the exit codes above, `""` refused, and `a` into a folder that holds the archive.
  - Not here, as always: what zpaqfranz has only in its full build (`update`, `-thunderbird`, SFTP).
- **`-ma:sylz:N` writes sylz format v4 and `-ma:sylzec:N` format v5** ([syc](https://github.com/YadeWira/syc) v0.8.0, which freezes both). The same switches and levels (0 to 10, default 1), smaller archives and a faster codec: three streams (tokens, offsets, literals), matches at the previous offset, and a token table that each chunk can change; v5 is v4 with Huffman-coded literals in eight streams. Still **experimental**.
  - On Silesia (212 MB, 64 MB blocks): `-ma:sylz:1` 90.9 MB (2.10.0: 94.5), `-ma:sylz:9` 74.1 MB (76.5), `-ma:sylzec:1` 77.5 MB (80.6), `-ma:sylzec:9` 68.7 MB (71.4).
  - Any zpaq extracts them: the blocks carry **ZPAQSYLZ4** (2,361 bytes) or **ZPAQSYLZ5** (3,234 bytes), two new ZPAQL decoders (`compressors/zpaqsylz45/`), smaller than the one before (4,488). zpaq-std 2.10.0 and older run them too. The output goes through a window of 64 KiB, so another zpaq needs little more memory than the block's compressed size.
  - **What is already written is read as before:** blocks written with `-ma:sylz` (format v2) and `-ma:sylzec` (v3) up to 2.10.0 keep their tags and decoders, and the plugin still has their codecs. The encoders may write a block in an older format where that is smaller (a small block of text), which the new decoders read.
  - **The plugin `codecs/sylz` must be this version's**: with an older one, `-ma:sylz` and `-ma:sylzec` stop with 00605 (the plugin is missing or not valid).
  - **A script that wrote `-ma:sylz` or `-ma:sylzec` now writes another format.**
- **PJA 0.9.12** (`-sa`): the same streams and ZPAQL decoders. `pja`, `pjax` and theirs take a JPEG whose sequential scan has Ss or Se other than 0 and 63 (a DICOM encoder writes Se = 0); `pjall` and theirs refuse a lossless JPEG with subsampled components or with a predictor that wraps, which go to `-m` (or to `+rcmd`). Its lists of recommended methods (`+rcmd`) for JPEG-LS and JPEG 2000 say `lz6hc:15` where they said `lz6:15`, which 2.10.0 renamed and skipped.
- The help of the new and changed lines is in the five languages.

#### Checked

- **zpaqfranz 65.20:** 26 merge conflicts, each read; the blocks that were dropped are whole full-build blocks. On Linux: `-m1`, `-m5`, `-m8`, `-ma:zstd`, `-ma:lz6` and `-ma:kanzi` write, test and extract, also with zpaq 7.15. On Windows 7: `a ""` and `a x.zpaq` alone give 66840 and exit code 2; `x -longpath` without `-to` writes the six files of a tree with paths up to 292 characters and `w -verify` finds them the same; `a src -longpath` stores relative names and `t archive src -longpath` is all OK; `a` without `-longpath` gives 66861, 72411 and exit code 1 with the folder written as absolute and, with the fix above, as relative.
- **ZPAQSYLZ4 and ZPAQSYLZ5** before they went in: 140,658 checks, none failed. syc's 59 format cases (the 25 good ones decode, the 34 damaged ones end at once with less output than the size), its 968 vectors, 12,663 blocks the plugin wrote at levels 0 to 10 (files of Silesia, inputs of 0 to 64 bytes, 4 KiB pieces, a 64 MiB piece and a 212 MB block), every size of M up to 2^31, 12,698 damaged segments (all end; the slowest in one second), 49,780 damaged blocks against syc's reference decoder (the same output wherever both accept), archives of 13 and 152 segments extracted by zpaq 7.15. The blocks covered all four formats and every literal chunk mode the decoders take. A bug in a block of one chunk with a table update, which syc's cases did not cover, was caught by its vectors; syc has added the case.
- **`-ma:sylz` and `-ma:sylzec` in zpaq-std:** levels 0 to 10 of each come back with the plugin, without it (ZPAQL) and with zpaq 7.15, and every archive is smaller than 2.10.0's; zpaq-std 2.10.0 extracts all 22; the 22 archives 2.10.0 wrote are read with the plugin and without it; blocks of 64 MB at levels 1 and 9 come back with the three.
- **PJA 0.9.12:** `-sa` on the 244 arithmetic-coded JPEGs, on the mixed set and with `-rcmd` (`suite_sa` 25/25, `suite_rcmd` 15/15).
- **Full test battery,** on the merge alone and again on the release binary: every suite has 0 cases to review (the 40 `-ma` codec cases run and come back, 32 hostile cases, Franzen 8/8); golden archives: 0 unexpected failures; `difftest` against 2.10.0: each version reads the other's 182 archives, which differ by the version stamp.
- **Linux x86 and AArch64:** the same suites pass; `-ma:sylz` and `-ma:sylzec` (nine levels), `-ma:lz6`, `-sa` with PJA, with PPA on PNG and with `-rcmd` write the same bytes on the three; what x64 writes with sylz and sylzec extracts identically on the other two, with the plugin and without it; all 297 cross extractions are identical. The 32-bit builds still write other bytes for four methods (`-ma:brotli`, `-ma:lz4f`, `-ma:lz5f` and `-ma:lz6hc:0`).
- **Windows 7 x64 and x86:** `-ma:sylz` and `-ma:sylzec` at levels 0, 1 and 10 write and test, extract both ways, and on Linux with zpaq 7.15 and zpaq-std 2.10.0; `-sa` on the 244 JPEGs, on PNG with PPA and with `-rcmd -m5`, `-ma:lz6`, `-ma:lz6hc` and `-ma:lzh:4`, as in 2.10.0. CI is green on all six platforms.

### [2.10.0] - 2026-11-13

**`-ma:lz6` is lz6's seq engine; what it was is `-ma:lz6hc`. PPA 0.2.1, syc v0.7.0 (a security fix for the 32-bit sylz plugins), PJA 0.9.10.**

- **`-ma:lz6:N` now uses lz6's seq engine** (lz6 2.1.0, levels 1 to 13, 7 by default): an LZ match finder with tANS and Huffman coding, which is what lz6 is about. Its format is frozen and every block carries its decoder.
  - Any zpaq extracts it: each block carries **ZPAQLZ6SEQ**, a new ZPAQL decoder (6,810 bytes), and zpaq-std 2.9.0 and older run it too. Another zpaq needs 64 MiB a block to extract.
  - A block is written as self-contained seq blocks of up to 16 MiB each, so the decoder's memory is bounded. zpaq-std asks lz6 for the parts of its format that the decoder covers (normal, stored and x86 blocks; literal modes 0, 1, 5, 7 and 8).
  - lz6's seq engine reads experiment switches from the environment; zpaq-std builds it so that it does not, and the bytes never depend on the environment.
- **`-ma:lz6hc:N` is what `-ma:lz6` was up to 2.9.0**: lz6's LZ5 v1.5 profile, 0 (fast, the default) and 1 to 15 (HC), the same bytes, the same ZPAQL decoder (ZPAQLZ6) and the same tag. Archives written with `-ma:lz6` by any older version are read as before.
  - **A script that wrote `-ma:lz6` now compresses with another method** (smaller and, at the default level, slower to write). `-ma:lz6:14` and `-ma:lz6:15` are taken as 13, `-ma:lz6:0` as 1.
  - The plugin of the seq engine is `codecs/lz6seq`; `codecs/lz6` stays the profile's.
- **PPA 0.2.1** (`-sa:ppa`, still experimental): `ppa1` no longer makes an animation of many small frames larger (its frames that do not beat their own deflate bytes go as bytes), so those files are taken instead of going to `-m`; an image of 64 KiB or more that its model does not shrink goes as bytes; faster. An encoder change only: `ppa1`'s stream and ZPAQL decoder are 0.2.0's, and 0.2.0's plugin reads the new blocks.
- **PJA 0.9.10** (`-sa`): the version only; its codecs, streams and ZPAQL decoders are 0.9.9's, and `-sa` writes the same archives.
- **syc v0.7.0** (`-ma:sylz`, `-ma:sylzec`): a security fix for the **32-bit** plugins (Linux x86, Windows x86). A block made on purpose could make the 32-bit decoders write before the output buffer (a length that wrapped to a negative number); such blocks are refused now. No archive syc or zpaq-std writes does it, and the 64-bit plugins were not affected. The same bytes at every level.

#### Checked

- **`-ma:lz6` (ZPAQLZ6SEQ):** the decoder on 2,578 cases before it went in (lz6's 80 test vectors: the 48 it covers decode, the 32 it does not are refused with nothing written; real blocks at levels 1 to 13; 898 damaged streams, all ending; archives extracted by zpaq 7.15). In zpaq-std: levels 1, 3, 5, 7, 9 and 13 come back; zpaq 7.15 and zpaq-std 2.9.0 extract them; blocks of 64 MB (four seq blocks each) come back with the three; 400 damaged archives all end with a clean error, and zpaq-std 2.9.0, which runs the ZPAQL, neither hangs nor crashes on them.
- **`-ma:lz6hc`:** at levels 0, 1, 5, 9, 12 and 15 the archive of 2.9.0's `-ma:lz6` to the byte; an archive written by 2.9.0 with `-ma:lz6` is read.
- **PPA 0.2.1:** the group of 9 animations that grew with 0.2.0 (1,345,329 to 1,534,422 bytes, so it went to `-m`) is taken (1,294,937); two PNG sets come back byte for byte with the plugin, without it and with zpaq 7.15; 0.2.0's plugin reads the new blocks.
- **syc v0.7.0 and PJA 0.9.10:** the 22 archives of `-ma:sylz` and `-ma:sylzec` (levels 0 to 10) and `-sa` on the 244 arithmetic-coded JPEGs are those of the versions before to the byte.
- **Full test battery:** every suite has 0 cases to review (the 40 `-ma` codec cases run and come back, `suite_sa` 25/25); golden archives: 0 unexpected failures; `difftest` against 2.9.0: each version reads the other's 182 archives, which differ by the version stamp and, for `-ma:lz6`, by the new method.
- **Linux x86 and AArch64:** the same suites pass; `-ma:lz6` (levels 1, 7, 13), `-sa` with PJA, with PPA on PNG and with `-rcmd` write the same bytes on the three, and what x64 writes extracts identically on the other two; all 297 cross extractions are identical. The 32-bit builds still write other bytes for four methods (`-ma:brotli`, `-ma:lz4f`, `-ma:lz5f` and `-ma:lz6hc:0`).
- **Windows 7 x64 and x86:** `-ma:lz6` at levels 7 and 13 and `-ma:lz6hc:9` write and test, extract both ways, and on Linux with zpaq 7.15 and 2.9.0; `-sa` on the 244 JPEGs, on PNG with PPA and with `-rcmd -m5`, and `-ma:lzh:4`, as in 2.9.0. CI is green on all six platforms.

### [2.9.0] - 2026-11-13

**PNG in `-sa`: PPA's `ppa1` (experimental). `+rcmd`: a `-sa` codec recommends the method of the files of its format that it does not take. PJA 0.9.9.**

- **`-sa:ppa` (or `-sa:ppa1`): PNG, APNG and MNG, with [PPA](https://github.com/YadeWira/PPA) 0.2.0**, a second plugin (`codecs/ppa.dll` or `.so`, in the extra-codecs download). EXPERIMENTAL in this release (00737). It takes the files whose images are 8-bit gray, gray+alpha, RGB or RGBA (Adam7 too), up to 7 MiB of image a file, rebuilds their deflate streams and gives the file back byte for byte. `ppa1` is frozen (stream, what it takes, its 19 KB ZPAQL decoder), so any zpaq extracts its blocks without the plugin.
  - `-sa` alone now means every codec whose plugin is in `codecs/`: PJA's six, then `ppa1`. A plugin that is not there is named and its codecs are left out (00788); a codec that is written needs its plugin, as before. `-sa:pja` is what `-sa` was.
  - A group of its files is kept to 7 MiB of image (the weight cap below): without the plugin its ZPAQL decoder takes time by the pixels.
  - `scanfiles` shows `ppa1` for PNG and MNG.

- **`-sa:<codec>+rcmd`, and `-rcmd` for every codec** (also with `-sae` and `-sat`). Only when asked for. The files of a codec's format that it does not take, those it would take that are partly in the archive already, and a group it takes that gives no gain go with the method the codec recommends: the first `-ma` codec of its list that this zpaq-std has, else the first `-m` level. Every other file keeps the `-m`/`-ma` of the command. The recommendation holds even when the command has `-m` or `-ma`.
  - A recommended `-ma` must pay for its ZPAQL decoder: its output and the decoder together have to be smaller than the block, else the block goes as the command says (and the command's `-ma` has to pay for its own too).
  - Those files are written after everything the codecs take, and deduplicate against it.
  - `-sat` says, file by file and block by block, what each got.
- **For plugin authors** (`compressors/plug/zs_codec.h`, `tools/plugin_example/zs_example.c`):
  - `zpaqstd_detect_v1` may answer **2**: "of my format, but I do not take it". Without `+rcmd`, and in older versions, 2 is 0.
  - The card (`ZS_DATA_INFO`) may have `fallback_ma=<codec>[:<level>],...` and `fallback_m=<n>,...`, up to five each, the best first; an entry this zpaq-std does not know is skipped.
  - **A cap on the weight of a group**: `ZS_QUERY_GROUP_WEIGHT` (5), the most "weight" a group of the codec's files may hold, and `ZS_QUERY_WEIGHT` (4), the weight of one file, in the codec's own measure. For a codec whose ZPAQL decoder takes time by something that is not the bytes of the files (the pixels of an image). The group is closed before the file that would pass the cap; a heavier file goes alone. A codec that gives no cap groups as before.
- **PJA 0.9.9** (`-sa`): its codecs answer 2 and carry their lists. The 31 codecs, streams and ZPAQL decoders are 0.9.8's: without `+rcmd` the archives are the same, byte for byte.
- **lz6 2.1.0** (`-ma:lz6`): lz6's new "format 2" is of its seq engine, which zpaq-std does not use. `-ma:lz6` keeps writing the LZ5 v1.5 portable profile: the same bytes as with 1.7.1 at its 16 levels, the same ZPAQL decoder.
  - The README and the help now say it: `-ma:lz6`'s levels (0 fast, 1 to 15 HC) are those of lz6's LZ5 v1.5 profile, not lz6's own levels 1 to 13, which are its seq engine's. The seq engine has no ZPAQL decoder yet, so it is not in `-ma`. The help also called `-ma:lz6` experimental; it has been stable since 1.9.0.
- **syc v0.6.0** (`-ma:sylz`, `-ma:sylzec`): the same bytes at every level; the decoders refuse the blocks of syc's new, still provisional formats instead of misreading them.
- Without `+rcmd` nothing changes: the archives are those of 2.8.0.

#### Checked

- **`+rcmd` and the weight cap:** `suite_rcmd` 15/15 and `suite_peso` 7/7 with the example plugin and PJA 0.9.9: without `+rcmd` the archive of before; the recommended method chosen, said and used; every file back with the plugin, without it (ZPAQL) and with zpaq 7.15; the same archive with `-t1` and `-t8`; no group over its cap. PJA's and PPA's own projects tested the release candidates with their plugins.
- **PPA 0.2.0:** `-sa` on PNG files writes `ppa1` blocks that come back byte for byte with the plugin, without it and with zpaq 7.15 and zpaq-std 2.8.0; the plugin built by zpaq-std writes the streams of PPA's own build.
- **Codecs:** `-ma:lz6` at its 16 levels with lz6 2.0.0, 2.0.1, 2.0.2 and 2.1.0, and `-ma:sylz` and `-ma:sylzec` at their 22 levels with syc v0.6.0, write the archives of the versions before to the byte.
- **Full test battery:** every suite has 0 cases to review (`suite_sa` 25/25); golden archives: 0 unexpected failures; `difftest` against 2.8.0: the 182 archives have the same size and each version reads the other's.
- **Linux x86 and AArch64:** the same suites pass; `-sa` with PJA, with PPA on PNG and with `-rcmd` writes the same bytes on the three, and what x64 writes extracts identically on the other two; all 288 cross extractions are identical.
- **Windows 7 x64 and x86:** `-sa` on the 244 arithmetic-coded JPEGs, on PNG with PPA and with `-rcmd -m5` extracts identically both ways, and on Linux with zpaq 7.15 and 2.8.0; `-ma:lzh:4` as in 2.8.0. CI is green on all six platforms.

### [2.8.0] - 2026-11-11

**zpaqfranz 65.18: Franzen encryption and the levels by name; nine codecs up to date.**

- **Base: zpaqfranz 65.18** (65.18r). Everything of its open build since 65.17 is in.
- **Franzen** (`-franzen <password>`, `-franzen2`, the `FRANZFRANZEN` variable, the `franzen` command): ChaCha20-Poly1305 encryption of the whole archive, written as `archive.zpaq.franzen`, with zpaqfranz's own cryptography (franzsodium) built in. zpaqfranz 65.18 moved it into its open build, which zpaq-std is based on, so it now works here: from 2.2.0 to 2.7.2 these switches stopped with an error (00739, 00740, 00741), since the open build had no Franzen and wrote the archive in clear. Archives are the same as zpaqfranz's: each program reads the other's. `-franzen` with no password after it is an error (00599), a wrong password ends with exit code 2.
- **The levels by name**: `-lean`, `-fast`, `-normal`, `-good`, `-better`, `-ultra`, `-max` (`-m80` with two threads, `-m80`, `-m8`, `-m9`, `-m7`, `-m6`, `-m5`). One level only, and not together with `-m` (03995).
- **`-fast` changed its meaning.** It was "store the history for a fast `l`", which is the default; it is now a level (`-m80`: a bit faster and bigger than the default). The history switch is `-lfast`, and `-nolfast` turns it off; `-nofast` keeps working as the old name of `-nolfast`. A script that wrote `-fast` now compresses with another method; the archives are read as ever.
- **Codecs**, each writing the same bytes as the version before (checked level by level):
  - **lzham-ex 1.1.1** (`-ma:lzh`): its decoder refuses invalid match distances (it could copy uninitialized memory to the output, or overlap a copy, on a damaged stream), and the data races of its match finder are fixed.
  - **fast-lzma2 1.2.0** and **ultra-fast-lzma2 1.6.5** (`-ma:flzma2`, `-ma:uflzma2`): the decoder fixes zpaq-std had reported are upstream now.
  - **LZMA SDK 26.06** (`-ma:lzma`, `-ma:ppmd`), **LZ4 1.11.1**, **lz5-ex 1.5.5**, **LZAV 7.2**.
  - **zxc 1.0.0** (`-ma:zxc`): its format, 9, is frozen. Its C API changed and zpaq-std's code follows it.
- The help of the new switches is in the five languages.
- **A crash fixed before the release:** reading a Franzen archive with several threads (`x`, `t`) ended now and then with "double free or corruption" (about one run in ten with 16 threads). Every reading thread assigned the same global string, the name of the Franzen file; zpaqfranz has the same race, but it only shows with the reference-counted strings zpaq-std is built with. It is written under a mutex now. Found by ZF's battery.

#### Checked

- **Franzen:** `a`, `x`, `t` with `-franzen` and with `FRANZFRANZEN`, `-key` together with `-franzen`, the `franzen` command, a wrong password (exit code 2, nothing extracted), no password (00599, nothing written). zpaqfranz 65.18's open build reads zpaq-std's archives and zpaq-std reads its archives. After the fix: 300 extractions with the default threads, 100 with `-t8`, and 60 of `t`, 60 of `x` and 60 of `t` with AES and Franzen on a bigger archive, none failing; a new suite, `suite_franzen` (8/8; the build before the fix fails 12 of its 120 runs).
- **ZF's battery** (the one kept for zpaqfranz): its 33 reproducers and 5 repack suites give what zpaqfranz 65.18 gives; its crash reproducer, 0 of 250 after the fix.
- **The levels:** each writes what its `-m` writes; all seven extract identically, and the default archive with zpaq 7.15.
- **Codecs:** each of the nine writes the archive of the version before to the byte: `-ma:lzh:1/4`, `flzma2:1/5/10`, `uflzma2:1/5/11`, `lzma:1/6/9`, `ppmd`, `lz4:1/9/12`, `lz4hc`, `lz4f`, `lz5:1/9/15`, `lz5f`, `lzav:0/1`, `zxc:1-7`. The seven decoder reproducers of fast-lzma2 run clean under AddressSanitizer with fast-lzma2 1.2.0 and ultra-fast-lzma2 1.6.5.
- **Full test battery:** every suite has 0 cases to review; golden archives: 0 unexpected failures; `difftest` against 2.7.2: the 182 archives have the same size and each version reads the other's.
- **Linux x86 and AArch64:** the same suites pass; `-sa` writes the same bytes on the three; all 288 cross extractions are identical.
- **Windows 7 x64 and x86:** Franzen both ways between the two, 30 extractions and 30 tests in a row on each with no failure, and zpaqfranz 65.18 on Linux reads both archives; the named levels and `-nolfast` write and test; `-sa` on the 244 arithmetic-coded JPEGs and `-ma:lzh:4` as in 2.7.2. CI is green on all six platforms.

### [2.7.2] - 2026-11-08

**PJA 0.9.8: the Windows plugin leaves room after each memory block.**

- **PJA 0.9.8** (`-sa`, `codecs/pja.dll`): FreePascal's 32-bit code may read 2 bytes past the end of an array, and the plugin's Windows heap could end a block exactly where the committed memory ended: an access violation. It was seen on Windows XP (about 60% of extractions with the 32-bit library, found by PPA); on Windows 7 x86 it never failed in our tests, but nothing ruled it out. Each block now has 16 bytes after it. No codec, stream or ZPAQL decoder changes: archives are byte for byte 2.7.1's.
- **Documentation:** the README and the wiki said, since 2.6.0, that `-sa` checks every block with its ZPAQL decoder before writing it. It checks it with the plugin (each segment decoded back and compared; a group that does not come back goes to `-m`); only `-sat` also runs the ZPAQL. JPEG 2000 writes slowly because the plugin itself runs at about 0.3 MB/s. Found by PPA.

#### Checked

- **PJA 0.9.8:** `-sa` on the 244 arithmetic-coded JPEGs and the 16 JPEG 2000 files of the test corpus writes 2.7.1's archive to the byte (only the version stamp differs). On Windows 7 x64 and x86, with the new 32-bit and 64-bit DLLs, `-sa` on the 244 JPEGs and on 9 JPEG-LS and 4 JPEG 2000 files extracts identically both ways, and on Linux with zpaq 7.15 and 2.7.1.
- **Full test battery:** every suite has 0 cases to review; golden archives: 0 unexpected failures. Linux x86 and AArch64: the same suites, `-sa` the same bytes on the three, all 288 cross extractions identical. Windows 7: `x -longpath` with no `-to` as in 2.7.1. CI is green on all six platforms.

### [2.7.1] - 2026-11-07

**`scanfiles` refuses `-to`, `x -longpath` with no `-to` on Windows, and PJA 0.9.7.**

- **`scanfiles ... -to`** is refused (00783), with a hint: it writes nothing, and `-to` is nearly always `-t0` mistyped. Before, it was taken in silence.
- **`x` (and `w`) with `-longpath` and no `-to`, on Windows:** a file whose path was longer than 260 characters failed with "the system cannot find the path" (inherited from zpaqfranz): `-longpath` only made the `-to` folder extended, so a stored path (relative, `src/...`, or `C:/...`) was written as it was. Now it is made extended too (relative to absolute, then `//?/`), as with `-to`.
- **PJA 0.9.7:** only PJA's command changes; the plugin's codecs and decoders are 0.9.6's, byte for byte.

#### Checked

- **`x -longpath` with no `-to`, Windows 7 x64 and x86:** a folder with a Unicode name and a 270-character path extracts relative to the current folder, and `w -ramdisk -test -verify -longpath` finds the 6 files the same; an archive with absolute stored paths extracts in place too. With no `-longpath` the long file still fails, as before.
- **Full test battery:** every suite has 0 cases to review (`suite_scanfiles` 7/7, with the `-to` case; `suite_sa` 25/25); golden archives: 0 unexpected failures; `difftest` against 2.7.0: only the version stamp differs.
- **Linux x86 and AArch64:** the same suites pass; `-sa` writes the same bytes on the three; all 288 cross extractions are identical. Windows 7: `-sa` on the 244 arithmetic-coded JPEGs and `-ma:lzh:4` extract identically both ways, and on Linux with zpaq 7.15 and 2.7.0. CI is green on all six platforms.

### [2.7.0] - 2026-11-07

**`scanfiles`: what kinds of files a folder holds.**

- **`scanfiles <folder>...`** counts the kinds of files in one or more folders, by their contents (the signature in the first 4 KB of each; 64 KB of a JPEG, so that MPOs are told apart): a table of kinds, files, size and share, the biggest first, with the `-sa` codec that would try each kind (`pja78`, `pjax78`, `pjall8`, `pjals8`, `pjalsx8`, `pja2k`). Then it counts the files whose extension says another kind (a PNG named `.jpg`, a text named `.jpg`...); `-verbose` lists each one. `-fastsf` goes by the extension only: much faster, less exact, and with no check of the extensions. `-t` reads the files with several threads (`-t0`: one per core). About 70 kinds are known (images, JPEG 2000, archives, executables and libraries, audio, video, fonts, documents, text, and system files such as Python bytecode, gettext catalogs and zlib streams); a file it cannot read is counted, and the command then ends with code 1. While it reads, one line shows how far it is (files, bytes, files per second); `-noeta` hides it.

- On Windows, `scanfiles` reads paths longer than 260 characters by itself, with no `-longpath` (it only reads).

#### Checked

- **`scanfiles`:** on the test corpus (40,533 files, 91 GB: 59 s cold, 0.3 s cached), `/usr` (268,635 files) and a folder of source trees and builds (144,397 files); the extension warnings were checked by hand (base64 texts named `.jpg`, password-protected `.docx` that are OLE2, a `.zip` that is an MP3). A new suite, `suite_scanfiles`, 6/6 (2.6.0, without the command, fails 5).
- **Full test battery:** every suite has 0 cases to review (`suite_sa` 25/25, `suite_scanfiles` 6/6); golden archives: 0 unexpected failures; `difftest` against 2.6.0: only the version stamp differs.
- **Linux x86 and AArch64:** the same suites pass; `-sa` writes the same bytes on the three; all 288 cross extractions are identical.
- **Windows 7 x64 and x86:** `scanfiles` on a folder with a Unicode name (`fotos ñandú €`) and a 270-character path finds all 6 files, by contents and with `-fastsf`, the same on both; `-sa` on the 244 arithmetic-coded JPEGs and `-ma:lzh:4` extract identically both ways, and on Linux with zpaq 7.15 and 2.6.0. CI is green on all six platforms.

### [2.6.0] - 2026-11-06

**`-sa` is stable, and takes JPEG 2000 too: PJA 0.9.6 with `pja2k`.**

- **`-sa` is no longer experimental.** PJA 0.9.0 froze its codecs (their names, streams and ZPAQL decoders do not change any more), so `-sa` no longer warns (00737) and its codecs are zpaq-std's stable ones. Archives written by earlier versions are read as before.
- **JPEG 2000** (`-sa`, `-sa:pja`, `-sa:pja2k`): PJA 0.9.6's new codec, `pja2k`, recompresses the JPEG 2000 family losslessly: JP2, JPX, JPM, Motion JPEG 2000 and raw codestreams (HTJ2K codestreams stay as bytes, and a file that is only HTJ2K is not taken). On the 16 JPEG 2000 files of the test corpus, 18.7 MB, it writes 9% less than `-m`. Its blocks carry its ZPAQL decoder (51.5 KB), so any zpaq extracts them, but that decoder is slow: about 30 times slower than the plugin, and `-sa` decodes every block with it before writing, so writing JPEG 2000 runs at about 0.3 MB/s. It is last in the family, after the five JPEG codecs, and has no z variant.
- **PJA 0.9.6**: the other codecs write the same bytes as with 0.8.0 (their decoders are unchanged, byte for byte); PJA's shared sources are faster, and the plugin's thread waits no longer sleep 100 ms.

#### Checked

- **JPEG 2000:** the 16 JPEG 2000 files of the test corpus (JP2, J2C, J2K, JPM, MJ2; 18.7 MB) go to 17.0 MB and extract identically with the plugin (10 s), without it through the ZPAQL (5 min) and with zpaq 7.15 (5 min); `-sa:pja2k` writes the same archive as `-sae:pja:pja2k+2`; on PJA's own small test files (65 KB) the 51.5 KB decoder does not pay and they go to `-m`.
- **PJA 0.9.6, the other codecs:** on PJA's five sets and the mixed test folder every archive has 2.5.0's size to the byte (only the version stamp differs) and extracts identically; the corpus also with zpaq 7.15. The plugin compresses 20 to 27% faster.
- **Full test battery:** every suite has 0 cases to review (`suite_sa` 25/25, with two new JPEG 2000 cases; `suite_lz4lzav` 24/24); golden archives: 0 unexpected failures. `difftest` against 2.5.0: the 182 archives differ only in the version stamp.
- **Linux x86 and AArch64:** the same suites pass; `-sa` writes the same bytes on the three, JPEG 2000 too; all 288 cross extractions are identical.
- **Windows 7 x64 and x86:** `-sa` on the 244 arithmetic-coded JPEGs and on 9 JPEG-LS and 4 JPEG 2000 files, and `-ma:lzh:4`, extract identically both ways, and on Linux with zpaq 7.15 and 2.5.0 (which runs the ZPAQL); no 00737 warning. CI is green on all six platforms.

### [2.5.0] - 2026-11-05

**LZAV 7.1: `-ma:lzav` writes LZAV's new format 4, 1-4% smaller, with a new frozen decoder; and PJA 0.8.0.**

- **LZAV 7.1** (`-ma:lzav`): LZAV 7.0 brought a new data format, 4, and no longer writes format 3, the one whose ZPAQL decoder every `-ma:lzav` block has carried since 2.0.0. So the blocks now carry a new decoder, written for format 4 (`LZAV4_PCOMP`, frozen like the others: its bytecode's SHA-1 is checked before anything is written), and zpaq-std decodes them natively; any zpaq extracts them by running it. On the test corpus `-ma:lzav:0` writes 1.4% less (19,423,994 -> 19,150,213 bytes) and `-ma:lzav:1` 0.7% less; text gains the most (2.4%). It compresses as fast or faster (`hi` 112 -> 176 MB/s on the corpus) and decompresses at the same speed.
- Archives written with `-ma:lzav` up to 2.4.0 (format 3, and zpaqfranz 65.3-65.4's `-m7`) are read as before: natively, the stream's format has to be the one its decoder reads.
- **PJA 0.8.0** (`-sa`): its 8 codecs take the place of all five in `-sa`: `pjax78`, `pja78`, `pjall8`, `pjals8` and `pjalsx8` (and their z). The same codecs and streams, with every decoder compiled with PJA's compiler at its new optimization level: 3 to 8% smaller (`pja7` 35,104 -> 32,954 bytes, `pjall` 15,058 -> 13,901) and a little faster in a zpaq without the plugin. Every block of `-sa` gains a few KB (PJA's photos set 6,599 bytes); with the plugin nothing changes. `-sa:pja7`, `pjax7`, `pjax`, `pjallo`... still work and mean the 8 codecs; archives written with the older codecs are read as before.

#### Checked

- **LZAV 7.1:** the new ZPAQL decoder (`LZAV4_PCOMP`), run with zpaqd, gives back 402 streams of LZAV 7.1 byte for byte; archives written with `-ma:lzav:0` and `:1` extract identically natively, with zpaq 7.15 and with 2.4.0 (both running the decoder), and 200 damaged streams never make it hang.
- **PJA 0.8.0:** on PJA's five sets and the mixed test folder every archive is smaller than 2.4.0's (arithmetic-coded JPEGs 2,192 bytes, corpus 5,906, generated 2,225, MPO 6,176, photos 6,599, mixed 2,225) and extracts identically; the corpus also with zpaq 7.15.
- **Full test battery:** every suite has 0 cases to review (`suite_sa` 23/23, `suite_lz4lzav` 24/24); golden archives: 0 unexpected failures. `difftest` against 2.4.0: the 182 archives differ only in the version stamp of the index.
- **Linux x86 and AArch64:** the same suites pass; `-sa` writes the same bytes on the three; all 288 cross extractions are identical.
- **Windows 7 x64 and x86:** `-sa` on the 244 arithmetic-coded JPEGs, on 9 JPEG-LS files (`pjals8` with its z), `-ma:lzh:4` and `-ma:lzav:0`/`:1` on 387 text files extract identically both ways, and on Linux with zpaq 7.15 (and 2.4.0 for `-sa`). CI is green on all six platforms.

### [2.4.0] - 2026-11-05

**PJA 0.7.0: `-sa`'s decoders for lossless JPEG and JPEG-LS, half the size and twice as fast in any zpaq.**

- **PJA 0.7.0** (`-sa`): its o codecs `pjallo`, `pjalso` and `pjalsxo` take the place of `pjall`, `pjals` and `pjalsx` in `-sa`. They are the same codecs, with the same streams and the same compression; only the ZPAQL decoder that every block carries changes: PJA had built the old ones without its compiler's optimizer, and 0.7.0 builds them with it. They take half the bytes (lossless JPEG 30,508 -> 15,058, JPEG-LS 55,989 -> 24,076, subsampled JPEG-LS 60,776 -> 25,623; the z variants `pjallzo`, `pjalszo`, `pjalsxzo` too) and a zpaq without the plugin (zpaq 7.15, or zpaq-std without `codecs/`) runs them 2.2 to 2.3 times as fast. With the plugin nothing changes: it decodes natively.
- `-sa:pjall`, `-sa:pjals` and `-sa:pjalsx` still work and mean the o codecs; archives written with the old ones are read as before (they stay in the plugin). `pjax7` and `pja7` are unchanged.
- On PJA's corpus set the archive is 8,254 bytes smaller (the JPEG-LS block's decoder); sets with no lossless JPEG or JPEG-LS write the archive of 2.3.0.

#### Checked

- **PJA 0.7.0:** on PJA's five sets (arithmetic-coded JPEGs, corpus, generated, MPO, photos) and the mixed test folder the archives are 2.3.0's, except corpus (22,556,854 -> 22,548,600 bytes); everything extracts identically, natively and with zpaq 7.15, which extracts the JPEG-LS files of the corpus in 2.1 s instead of 3.4 s. `-sa:pjals` writes the same archive as `-sa:pjalso`, and an archive of 2.3.0 extracts as before.
- **Full test battery:** every suite has 0 cases to review (`suite_sa` 23/23, with a new case for the aliases; `suite_lz4lzav` 24/24); golden archives: 0 unexpected failures. `difftest` against 2.3.0: 182 archives, 0 divergences.
- **Linux x86 and AArch64:** the same suites pass; `-sa` writes the same bytes on the three; all 288 cross extractions are identical.
- **Windows 7 x64 and x86:** `-sa` on the 244 arithmetic-coded JPEGs, on 9 JPEG-LS files (`pjalso` with its z, `pjalsxo`) and `-ma:lzh:4` extract identically both ways, and on Linux with zpaq 7.15 and 2.3.0. CI is green on all six platforms.

### [2.3.0] - 2026-11-04

**`-sa` keeps the files a codec takes in one block, and PJA 0.6.4.**

- **`-sa` groups better:** the files a codec takes share a block (one ZPAQL decoder, one LZ77 over all of them) only when they come one after the other, so any other file between two photos (zpaq adds them in name order) cut the group. Now, while a codec's block is being filled, a file it does not take (another codec takes it, or none) waits until the end: the files of each codec stay together, then the others are added, in their order. In folders where photos sit among other files `-sa` writes 1-2% less (7 folders of the test corpus, 52 MB: 33,404,771 -> 32,851,567 bytes, 21 blocks -> 2; PJA's corpus set 0.8% less); where nothing came between the photos, the archive is the same as 2.2.2's. `-sat` says how many files waited (00742). Not with `-tar`, whose order decides which of a set of hard links holds the data. Any zpaq extracts these archives, as before.
- Without the plugin (zpaq 7.15, or zpaq-std without `codecs/`) each block runs its ZPAQL decoder in one thread, so such a folder now extracts as slowly as a folder of photos only already did (on the test folder 25 s -> 53-85 s; with the plugin 1.2 s -> 1.5 s). Smaller groups were measured and kept out: with 8 MB a set of photos saved again lost 14%, with 16 MB 8%.
- **PJA 0.6.4** (`-sa`): the fixes of an audit, no stream, ZPAQL or codec change. `pjall` asks for enough memory for a big lossless JPEG, `pjax7` refuses in its detect a JPEG with more scans than it handles, and the detect's verdict is found by size and hash, also when data follow the JPEG's end.

#### Checked

- **The new order:** on PJA's five sets (arithmetic-coded JPEGs, corpus, generated, MPO, photos) the archives are 2.2.2's, except corpus (22,739,999 -> 22,556,854 bytes); everything extracts identically, natively and with zpaq 7.15. Without `-sa` the archives are byte for byte 2.2.2's, `-tar -sa` too. A second version added to the same archive (2.2.2: 33,523,521 bytes, 2.3.0: 32,970,382) extracts both versions and tests clean.
- **Full test battery:** every suite has 0 cases to review (`suite_sa` 22/22, `suite_lz4lzav` 24/24); golden archives: 0 unexpected failures. `difftest` against 2.2.2: 182 archives, 0 divergences.
- **Linux x86 and AArch64:** the same suites pass; `-sa` writes the same bytes on the three; all 288 cross extractions are identical.
- **Windows 7 x64 and x86:** `-sa` on the 244 arithmetic-coded JPEGs and `-ma:lzh:4` extract identically both ways, and on Linux with zpaq 7.15 and 2.2.2. CI is green on all six platforms.

### [2.2.2] - 2026-11-04

**LZ4 1.11.0, and the documentation brought up to date.**

- **LZ4 1.11.0** (`-ma:lz4`, `lz4hc`, `lz4f`): some levels write other bytes than 1.10.0, slightly smaller (on the test corpus, `lz4f` −0.6%, `lz4` −0.3%, `lz4hc` −0.1%) at the same speed. The block format is LZ4's as ever: the blocks carry the same frozen ZPAQL decoder, and archives of 1.10.0 and 1.11.0 extract with every version. LZ4's new multithreaded compression is in its frame API, which zpaq-std does not use.
- **`codecinfo`** says LZ4 and LZAV are built in, from `compressors/lz4` and `compressors/lzav` (it said "inside zpaq-std (zpaqfranz)", true only up to 1.x), and describes their blocks as those of zpaqfranz 65.3–65.4's `-m6` and `-m7`.
- **CONTRIBUTORS** lists every bundled library at the version zpaq-std has (several were behind), the same list as THIRD-PARTY-LICENSES. **README** and the **wiki**: 23 bundled libraries; LZ4 and LZAV described as they are since 2.0.0; bzip3 1.5.5, lz5-ex 1.5.4, syc 0.5.4, PJA 0.6.3 and bz2-ng 517948e where an older version was named; `-m0` … `-m9` in the table of what any zpaq extracts.

#### Checked

- **LZ4 1.11.0 against 1.10.0:** the three codecs at every level on six data sets: 288 native extractions and 72 with zpaq 7.15 (running the frozen ZPAQL) give back the source. 2.2.2 reads the archives of 1.10.0 and 2.2.1; LZAV writes the same bytes as before.
- **Full test battery:** every suite has 0 cases to review (`suite_sa` 22/22, `suite_lz4lzav` 24/24: its check that LZ4 blocks are byte for byte those of 1.10.0 now applies to LZAV only); golden archives: 0 unexpected failures. `difftest` against 2.2.1: 182 archives, 0 divergences.
- **Linux x86 and AArch64:** the same suites pass; all 288 cross extractions are identical.
- **Windows 7 x64 and x86:** `-sa` on the 244 arithmetic-coded JPEGs and `-ma:lzh:4` extract identically both ways, and on Linux with zpaq 7.15 and 2.2.1. CI is green on all six platforms.

### [2.2.1] - 2026-11-02

**`-sa` says in one line what it uses, and PJA 0.6.3.** Archives are those of 2.2.0.

- **`-sa`'s messages:** it printed the banner of `-sat` ("a TEST archive ..., not part of zpaq-std") with every codec's details, and the experimental warning (00737) once for each of the family's five codecs. Now the warning comes once, naming the codecs, and one line says the plugin and the codecs `-sa` uses; `-verbose` shows the details. `-sat` and `-sae` are unchanged.
- **PJA 0.6.3** (`-sa`): no stream, ZPAQL or codec changes. A JPEG-LS file that ends with no EOI is refused when PJA reads it: `pjals` and `pjalsx` took it and then could not give it back, so `-sa` sent it to `-m` after a wasted try (nothing was ever lost: every block is checked before it is written). The repair of damaged JPEGs no longer takes minutes; on Windows the plugin's memory fails cleanly when it runs out; the 32-bit x86 plugin's C part runs on any 686 (the same bits).
- **The wiki explains how to use `-sa`** (Usage, "Using it: commands and examples"): setting the plugin up, what `-sa`, `-sa:pja`, `-sa:pja7`, `-sa:pjax7` and a list use, examples with `-m` and `-ma`, reading without the plugin, and `-sat` to see where each file goes.

#### Checked

- **PJA 0.6.3:** a JPEG-LS file cut before its EOI is no longer taken (2.2.0 took it and sent its whole block, a good JPEG-LS file too, to `-m`); everything extracts identically. `-sa` on the 244 arithmetic-coded JPEGs writes 2.2.0's archive size, and the same bytes on x64, x86 (its C part now built for any 686) and AArch64.
- **Full test battery:** every suite has 0 cases to review (`suite_sa` 22/22, `suite_lz4lzav` 24/24); golden archives: 0 unexpected failures. `difftest` against 2.2.0: all 182 archives have the same size, each version extracts what the other writes, and `l` and `t` agree; only the version stamp differs.
- **Linux x86 and AArch64:** the same suites pass; all 288 cross extractions are identical.
- **Windows 7 x64 and x86:** `-sa` on the 244 arithmetic-coded JPEGs and `-ma:lzh:4` extract identically both ways, and on Linux with zpaq 7.15 and 2.2.0. CI is green on all six platforms.

### [2.2.0] - 2026-11-01

**zpaq-std on zpaqfranz 65.17, and Franzen stops instead of failing in silence.**

#### What changes for you

- **Exit code 2 where it was 0** (zpaqfranz #347): a word after the switches that none takes (`-m 5`, a value of an unknown switch) stops with 00569, a command that does not exist with 00573, a command without its archive with 00572. A script that ran `zpaq-std ... && rm source` no longer deletes the source when nothing was written. `-m 5` and `-t 2` with a space are taken, as `-m5` and `-t2`.
- **Franzen is not in zpaq-std, and now it says so.** Franzen (ChaCha20, `.franzen` archives) is in zpaqfranz's full build only; zpaq-std is built from its open build, which kept the help and the variable without the code (zpaqfranz-open 65.17 does the same; reported to Franco Corbelli). Before, `-franzen` was an unknown option, `FRANZFRANZEN` left the archive **in clear** with exit code 0, and a `.franzen` archive was "not found". Now `-franzen` and `-franzen2` stop with 00739, `FRANZFRANZEN` set stops every command with 00741, a `.franzen` archive gives 00740, all with exit code 2 and nothing written; the help no longer lists Franzen. Encrypt with `-key` (AES) or `FRANZKEY`, as before.
- **New from zpaqfranz 65.17:** `r -paranoid` (pieces read back from the media and checked), `work fileexists`, `nomefileseesistegia`, `prendinomefileebasta`, `linuxtowindows`, `includetrailingbackslash`, `keyfile` and `datebig` for scripts, `checkspace` with a 10% margin, `compare2` on the last row with the pattern, `-m8` storing what zstd and its decoder do not shrink (Franco's rule, the one of zpaq-std 2.0.1).
- **PJA 0.6.2** (`-sa`): on Windows the plugin takes its memory from the process heap. FreePascal's own, in a DLL, deletes its lock when the thread that loaded the DLL ends, and zpaq-std loads a plugin when it first needs it, also from a thread that extracts. No stream, ZPAQL or codec changes.
- **The help:** the lines 65.17 adds or changes are in Spanish and Portuguese too. zpaq-std's own lines take ids 9846-9875, out of zpaqfranz's range, so its new lines no longer collide with them.

#### Checked

- **Full test battery:** every suite has 0 cases to review (`suite_sa` 22/22, `suite_lz4lzav` 24/24); golden archives: 0 unexpected failures. `difftest` against 2.1.1: all 182 archives have the same size, each version extracts what the other writes, and `l` and `t` agree; only the version stamp differs.
- **Independent battery on the merged binaries:** zpaqfranz's #347 and #348 fixed, 33 bug repros with no new failure, repack suites identical to zpaqfranz 65.17 but for Franzen, which now stops by design; BUG-021 (tar hard links between versions) stays fixed, also with three runs in parallel.
- **Franzen:** `-franzen`, `-franzen2`, `FRANZFRANZEN` and a `.franzen` archive stop with exit code 2 and write nothing, on Linux and Windows; `-key` works as before. The official zpaqfranz-open.exe 65.17 shows the old behaviour (reported as zpaqfranz #349).
- **PJA 0.6.2 on Windows 10:** an `-sa` archive of 962 JPEGs in 8 blocks extracts 10 times out of 10 with `-t8`; written there, it extracts identically on Linux.
- **Linux x86 and AArch64:** the same suites pass; all 288 cross extractions are identical, and `-sa` and `-ma:lzh` write the same archive on x64, x86 and AArch64.
- **Windows 7 x64 and x86:** `-sa` on the 244 arithmetic-coded JPEGs and `-ma:lzh:4` extract identically both ways, and on Linux with zpaq 7.15 and 2.1.1. CI is green on all six platforms.

### [2.1.1] - 2026-11-01

**lzham-ex 1.1.0 and lz5-ex 1.5.4.** Archives are byte for byte those of 2.1.0, with every method.

- **lzham-ex 1.1.0** (`-ma:lzh`): fixes `lzham_decompress_reinit()`, which sized its buffer from the old dictionary and overflowed it when the new one was larger, and starts no more helper threads than the input has blocks. zpaq-std runs LZHAM without helper threads and never reinitializes a decompressor, so neither reached it; the output with no helper threads is that of 1.0.2. The `ZPAQLZHAM10` decoder and the block tag do not change.
- **lz5-ex 1.5.4** (`-ma:lz5`, `lz5hc`, `lz5f`): its fixes are in the frame API and the command, which zpaq-std does not bundle; the block code it uses is the same.
- **GitHub no longer shows the repository as SourcePawn:** `.gitattributes` tells it that the `.inc` files are Pascal (PJA, sylz) and C++ (lzham), and that the ZPAQL decoders PJA generates are generated code.

#### Checked

- **`-ma:lzh:1` to `4` on 8 sets of the corpus, on Linux x64, x86 and AArch64 and on Windows x64 and x86:** all 160 archives are those of 2.1.0, byte for byte; they extract natively and in zpaq 7.15.
- **Full test battery:** every suite has 0 cases to review (`suite_sa` 22/22, `suite_lz4lzav` 24/24); golden archives: 0 unexpected failures. `difftest` against 2.1.0, built with the same version number: 0 of 182 archives differ.
- **Linux x86 and AArch64:** the same suites pass; all 288 cross extractions are identical, and `-ma:lzh` writes the same archive on x64, x86 and AArch64.
- **Windows 7 x64 and x86:** `-sa` on the 244 arithmetic-coded JPEGs and `-ma:lzh:4` extract identically both ways, and on Linux with zpaq 7.15 and 2.1.0. CI is green on all six platforms.

### [2.1.0] - 2026-10-31

**`-sa` compresses JPEG with PJA's stream v7: 1 to 3% smaller, and faster both ways.** You still write `-sa` or `-sa:pja`; archives made with earlier versions are still read.

- **PJA 0.6.0:** its new codecs `pja7` and `pjax7` (and their z variants `pja7z` and `pjax7z`) take the place of `pja` and `pjax` in `-sa`. They use a better model, and their ZPAQL decoders are about 35 KB instead of 58 to 62 KB. Archive size, `-sa -t8`, against 2.0.3:

  | Set | 2.0.3 | 2.1.0 | |
  |---|---:|---:|---:|
  | 244 arithmetic-coded JPEGs | 1,251,109 | 1,212,377 | −3.1% |
  | 640 generated JPEGs | 3,183,477 | 3,099,865 | −2.6% |
  | MPO photos | 30,570,193 | 30,254,230 | −1.0% |
  | JPEGs of the corpus | 23,290,117 | 22,739,830 | −2.4% |
  | 151 photos, all different | 59,009,713 | 57,151,702 | −3.1% |

  Writing is 1.3 to 1.6 times faster and extracting 1.2 to 1.6 times. zpaq 7.15, which runs the blocks' ZPAQL, extracts 1.5 to 1.6 times faster (the 151 photos: 191 s to 121 s).
- **New names, because the format is new.** A block's codec name tells zpaq-std which decoder it carries, so `pja` and `pjax` keep meaning the old decoders. They stay in the plugin, and archives made with them (1.7.0 to 2.0.3) still extract natively. 2.0.3 reads archives of 2.1.0 too, by running their ZPAQL.
- **`-sa:pjax` still works:** it now means `pjax7`.
- **PJA's stream v7 model is in C**, built with the plugin (`compressors/pja/pas/build_c.sh`); the plugin is still the only way PJA ships.
- **The wiki explains how to write a good `-sa`/`-sae` codec** (Adding a compressor), with what PJA's codecs taught: decoder size and speed, several files per block, z variants, detection, threads, testing.

#### Checked

- **Archives of earlier versions:** an archive of 2.0.3 (`pja`, `pjax`) extracts identically with 2.1.0 and decodes natively (0.46 s, against 9.5 s running its ZPAQL); an archive of 2.1.0 extracts identically with 2.0.3 and PJA 0.5.3, which runs its ZPAQL. `-sa:pjax` writes the same archive as `-sa:pjax7`.
- **The smallest LZ77 window** (on the prototype, the very same sources): with the window forced to the least each group allows (2^16 to 2^24), `-sat` checks every block's ZPAQL and the five sets extract identically, natively and in zpaq 7.15.
- **Full test battery:** every suite has 0 cases to review (`suite_sa` 22/22, `suite_lz4lzav` 24/24); golden archives: 0 unexpected failures. `difftest` against 2.0.3: all 182 archives have the same size, each version extracts what the other writes, and `l` and `t` agree.
- **Linux x86 and AArch64:** the same suites pass; all 288 cross extractions are identical, and `-sa` on the 244 arithmetic-coded JPEGs writes the same archive on x64, x86 and AArch64.
- **Windows 7 x64 and x86:** `-sa` on the 244 arithmetic-coded JPEGs extracts identically both ways, and on Linux with zpaq 7.15 and 2.0.3. CI is green on all six platforms.

### [2.0.3] - 2026-10-31

**`-ma:hs` compresses 2 to 3 times faster**, with the same bytes, and `-sa` takes PJA 0.5.3.

- **heatshrink-ex 0.7.2** (`-ma:hs`): its encoder skips the matches that cannot win. The corpus (104 MB) at levels 0, 1 and 2 takes 2.0, 2.5 and 3.7 s instead of 3.7, 5.6 and 11.0 s, and the archives are those of 2.0.2 byte for byte. 0.7.2 also treats a request for output with no room left as an error; zpaq-std's wrapper no longer makes one (with valid blocks it never did).
- **PJA 0.5.3** (`-sa`): its command and libpja repair scans cut short; for the plugin nothing changes, and `-sa` writes the archives of 0.5.1 byte for byte on PJA's five test sets.
- **`-sa` stands for *specific algorithms*:** the README and the wiki say so now.
- **THIRD-PARTY-LICENSES** listed PJA 0.1.0; now 0.5.3.
- **The macOS binary is built on GitHub's macOS 15 runner** (macOS 14's retires on 2026-11-02); it still runs from macOS 11.

#### Checked

- **heatshrink-ex 0.7.2:** `codec_check` under AddressSanitizer and UBSan, and in 32 bits: no memory error. 28,331 blocks of 1 to 70,000 bytes (four kinds of data, levels 0–2) decode the same through the old wrapper and the new one.
- **Full test battery:** every suite has 0 cases to review (`suite_sa` 19/19, `suite_lz4lzav` 24/24); golden archives: 0 unexpected failures. `difftest` against 2.0.2: all 182 archives have the same size, each version extracts what the other writes, and `l` and `t` agree.
- **Linux x86 and AArch64:** the same suites pass; all 288 cross extractions are identical.
- **Windows 7 x64 and x86:** `-sa` on the 244 arithmetic-coded JPEGs extracts identically both ways, and on Linux with zpaq 7.15 and 2.0.2. CI is green on all six platforms.

### [2.0.2] - 2026-10-31

**`-sa` puts similar photos next to each other before grouping them.** JPEGs from the same camera and settings, taken close in time, now share a group, so the LZ77 of the z codecs finds what they have in common.

- **The order comes from each JPEG's header:** its frame type (SOF), its quantization tables (DQT) and its Exif date, read from the first 256 KB. The JPEGs are reordered only among the places they already had; every other file keeps its place, and extraction gives back the same names and contents.
- **A library of 151 photos plus a progressive copy of each:** 67.2 MB to **59.2 MB** (−12%), better than the pairing done by hand (61.0 MB). PJA's five test sets stay within 0.2% (its corpus: 23.34 to 23.29 MB).
- **Cleanup after the 65.16 merge:** the old `add()` is zpaqfranz's again, byte for byte, without zpaq-std's unused prefetch pool. It runs only in builds zpaq-std does not make, so nothing changes for you; the next merge has less to resolve.

#### Checked

- **Full test battery:** every suite has 0 cases to review (`suite_sa` 19/19, `suite_lz4lzav` 24/24); golden archives: 0 unexpected failures. `difftest` against 2.0.1: all 182 archives have the same size, each version extracts what the other writes, and `l` and `t` agree.
- **The same archive whatever the threads:** `-sa` with `-t1` and `-t8` writes the same bytes.
- **Linux x86 and AArch64:** the same suites pass; all 288 cross extractions are identical.
- **Windows 7 x64 and x86:** `-sa` on the 244 arithmetic-coded JPEGs extracts identically both ways, and on Linux with zpaq 7.15 and 2.0.1. CI is green on all six platforms.

### [2.0.1] - 2026-10-30

**`-ma:lz4`, `-ma:lz4hc`, `-ma:lz4f` and `-ma:lzav` are stable.** Also fixed: `-m8` no longer makes incompressible blocks bigger, and the main help lines up in every language.

- **LZ4 1.10.0 and LZAV 5.20 leave experimental.** Since 2.0.0 they are zpaq-std's own codecs again, with the frozen ZPAQL decoders of zpaq-std 1.x. Their tests:
  - **`codec_check`**, under AddressSanitizer and in 32 bits: 0 failures for both (973 and 278 blocks, every level). It checks round trip, determinism, the output cap, and hundreds of damaged copies per block.
  - **`suite_lz4lzav.sh`, 24/24:** every level, with 16 and 64 MB blocks, extracts natively and in zpaq 7.15. The data blocks are those of 1.10.0. 480 extractions of damaged blocks (native and ZPAQL) all end in an error, never in a hang.
- **`-m8` stores a block that zstd does not make smaller.** It used to write zstd's output with its ZPAQL decoder (about 5 KB) even when that was bigger than the block. Data that is already compressed cost 5 KB more per block, and more with `-sa`, whose groups that do not gain go back to `-m8` one block each. PJA's ten 12-bit JPEGs (84 KB) took 96 KB with `-sa`; now 81.6 KB (80.9 KB without `-sa`, was 84.4).
- **The main help lines up in every language.** The section names fit in 9 characters in Italian, Russian, Spanish and Portuguese too, as in English, so the commands start on the same column.

#### Checked

- **Full test battery:** every suite has 0 cases to review, `suite_lz4lzav` included (24/24); golden archives: 0 unexpected failures. `difftest` against 2.0.0: each version extracts what the other writes, and `l` and `t` agree.
- **Linux x86 and AArch64:** the same suites pass; all 288 cross extractions are identical.
- **Windows 7 x64 and x86:** `-sa` on the 244 arithmetic-coded JPEGs extracts identically both ways, and on Linux with zpaq 7.15 and 2.0.0. CI is green on all six platforms.

### [2.0.0] - 2026-10-30

**zpaq-std on zpaqfranz 65.16.** Everything Franco Corbelli added from 65.5 to 65.16 is in, including
-chunk with a strict maximum, repack, the help in Italian and Russian, the faster parallel add and
-m8. zpaq-std's own parts were carried over: the -ma codecs, -sa with PJA and its z codecs, -mae/-mat,
codecinfo, -popgui and -franztime.

#### What changes for you

- **Without `-m`, `a` writes `-m8`** (zpaqfranz 65.6): zstd blocks with their ZPAQL decoder. Any
  zpaq extracts them, zpaq-std very fast. Before 2.0.0 the default was `-m1`; `-m1`..`-m5` are as ever.
- **`-m6` and `-m7` mean something else**, as in zpaqfranz. `-m7` is zstd at level 19 with 64 MB
  blocks, `-m9` zstd level 9, and `-m6` an enhanced `-m4`. In zpaq-std 1.x, `-m6` and `-m7` were LZ4
  and LZAV. **`-ma:lz4`, `-ma:lz4hc`, `-ma:lz4f` and `-ma:lzav` are unchanged** and write the very
  blocks of 1.x.
- **`a` adds through zpaqfranz's parallel path** (`add2`, its old `-turbo`, now on by default;
  `-noturbo` turns it off). `-sa` works with it: it no longer refuses `-turbo`.
- **`-to` with a wildcard is refused** (zpaqfranz's 71386: one `-to` per file, or `-only`).
  zpaq-std pre55 applied it.
- **The help in five languages**: English, Italian, Russian, and now Spanish (neutral Latin
  American) and Portuguese (Brazil). Choose with `-eng -it -ru -es -pt`, `ZPAQFRANZ_LANG`, or the
  system's language. zpaq-std's own help lines are in all five too.
- **Each version stores a `VFILE-info` record** (zpaqfranz 65.x): what wrote it and how. It
  includes the run's duration, so two identical runs gave different archives; with `-timestamp`
  zpaq-std writes 0 there, and the archive is the same at every run.

#### Codecs

- **LZ4 1.10.0 and LZAV 5.20 are zpaq-std's own codecs again.** zpaqfranz dropped them, with
  `-m6`/`-m7`, in 65.5d. Their frozen ZPAQL decoders and the native path come back from the 65.4 base,
  so the archives of 1.x still extract natively.
- **One zstd:** zpaqfranz's embedded zstd 1.5.7 (for `-m7`/`-m8`/`-m9`) also serves `-ma:zstd`.
- **PJA 0.5.1** (`-sa`): pjax measures the big MPOs right (PJA's MPO set 80.3% → 74.5%), and with
  `-t` each file gets threads for its bands (that set compresses in 18 s, was 43).
- **lzfse-ex 1.0.4**: a bug-fix release, the same bytes.

#### -sa: bigger groups, several files at once

- **A block of files a codec took holds up to 32 MB**, whatever `-m` says. Before, it took `-m`'s
  block size, 16 MB with `-m1`, and the LZ77 of the z codecs saw less. A library of 151 photos plus
  76 progressive copies of them (`-sa -m1`) goes from 64.2 to 59.9 MB, adding in 37 s (was 43) and
  extracting in 11 s (was 16).
- **The files of a block are compressed, checked and extracted several at once**, with threads
  that stay within `-t`. Extracting PJA's 151 photos takes 8 s, against 15 s in 1.10.0.

#### Fixed

- **`t` reported good `-ma` and `-sa` blocks as damaged.** zpaqfranz 65.15's end-of-block check
  did not know these blocks, which zpaq-std reads natively to their end. Fixed before release.

#### Checked

- **Full test battery:** every suite has 0 cases to review; golden archives: 0 unexpected failures.
- **`difftest` against 1.10.0:** 182 comparisons. Each version extracts what the other writes, and
  `l` and `t` agree. The bytes differ, as expected (the index of 65.x, the default `-m8`).
- **`suite_sa`** 19/19, `suite_ma_corre` 39/39, `suite_sylz` 8/8 with sylz and with sylzec.
- **Linux x86 and AArch64:** the same suites pass there; `-sa` with z blocks writes the same archive
  on x64, x86 and AArch64, and all 288 cross extractions between the three are identical. On x86
  the `-fast` file list record of a `-sa` archive gets another hash, and each architecture lists
  and tests the other's archive alike.
- **Windows 7 x64 and x86**, release binaries and the PJA 0.5.1 DLLs, on the 244 arithmetic-coded
  JPEGs: identical extraction both ways (244/244), and on Linux with zpaq 7.15 and 1.10.0. The two
  archives differ only in the `VFILE-info` record (`os=win64` / `os=win32`).
- **CI is green on all six platforms.** The archives it compares across platforms are written with
  `-nofast`, since the `VFILE-info` record names the OS.

### [1.10.0] - 2026-10-30

**`-sa` finds what repeats across files after modelling them.** The same picture saved again (progressive or not, other tables, other restart markers) gives JPEGs that differ byte for byte, but PJA turns them into streams with long stretches in common. 1.10.0 runs zpaq's level 1 LZ77 (the `-m1` method) over the PJA streams of a block's files, and a match may reach back into the files before it in the block. The block then carries PJA's decoder with an LZ77 expander in front (PJA 0.4.0's "z" codecs), so any zpaq still extracts it.

- **Automatic:** `-sa`, `-sae` and `-sat` use the z variant of a block's codec (`pjaz`, `pjaxz`, `pjallz`, `pjalsz`, `pjalsxz`) only when it takes fewer bytes, LZ77 output and decoder together. Otherwise the block is written as in 1.9.4.
- **Smaller decoders:** the z decoders are 37–44% smaller than the codecs' own (`pjaz` 39,458 bytes, `pja` 62,294), thanks to ideas from [issue #4](https://github.com/YadeWira/zpaq-std/issues/4). So a file alone in its block also goes as z when that wins, even with nothing to match.
- **A file that shares fragments with the archive** now joins its group whole when its codec has a z variant: the LZ77 takes back what repeats. 1.9.4 sent it alone to `-m`. A file whose every fragment is already stored is still deduplicated, as before.
- **Results**, with PJA's test sets (`-sa -t8`, archive size as a share of the original):

| Set | 1.9.4 | 1.10.0 | PJA's own tool |
|---|---|---|---|
| 244 arithmetic-coded JPEGs | 71.3% | **18.6%** | 76.5% |
| 640 generated JPEGs | 72.3% | **17.7%** | 75.6% |
| 78 corpus files | 71.3% | **70.7%** | 72.1% |
| 151 photos | 75.5% | **75.3%** | 75.0% |
| 6 MPOs | 80.7% | **80.5%** | 74.1% |

- **Extracting** with the plugin, zpaq-std expands the LZ77 itself and hands each file to PJA as before: it takes the same time as 1.9.4's blocks. Without the plugin, any zpaq runs the block's ZPAQL. zpaq 7.15 and zpaq-std 1.7.0 to 1.9.4 read these blocks that way (tag `zpaqstd-sz<e|t>:`, unknown to them).
- **The z codecs are never used by themselves:** `-mae:pja:pjaz` or `-sat:pja:pjaz` are refused, since their decoder expects the LZ77 that `-sa` adds. `codecinfo` lists them as part of `-sa`.
- **PJA 0.4.0:** adds the z codecs (`pas/plugin/lzzpaql.inc`). It also brings 0.3.0's fix: each coding thread now frees its model tables when it ends (they leaked, and on 32 bits ran out of memory). The streams and the five ZPAQL decoders of 0.0.6 to 0.2.0 are unchanged.
- **`-sat`** says what the LZ77 did for each block ("pjaz LZ77 ... taken" or "no gain"), and checks a z block with the plugin after expanding the LZ77 natively, and with its ZPAQL.

#### Checked

- **PJA's five test sets:** every file extracts identically, natively. The z blocks also extract identically by their ZPAQL: in zpaq 7.15, and in zpaq-std 1.9.4 and 1.7.0 with the plugin, which do not know the tag. So does an archive with two versions, extracted from both.
- **`suite_sa`:** three new cases. The same photo three times (1,192,206 bytes to 352,120) gives one z block, which extracts with the plugin, without it and in zpaq 7.15. A file that shares fragments with its group joins it whole. `pjaz` by itself is refused. 19/19, and still 17/17 with PJA 0.1.0's plugin, which has no z codecs.
- **PJA 0.4.0:** vendored from its tag (`v0.4.0`, commit `2d984a0`, the tarball checked by its SHA-256), unmodified.
- **Windows 7 x64 and x86**, release binaries and the PJA 0.4.0 DLLs, on the 244 arithmetic-coded JPEGs: x64 and x86 write the same archive, with a z block. It extracts identically on both (244/244 each way), and on Linux with zpaq 7.15 and 1.9.4.
- **Same bytes across platforms:** `-sa` with z blocks gives the same archive on Linux x64, x86 and AArch64, and each extracts the others'. `suite_sa` is 19/19 on Linux x86 too. CI is green on all six platforms, including `-sa` end to end on macOS.
- **Full test battery:** every suite has 0 cases to review; golden archives: 0 unexpected failures; `difftest` against 1.9.4: 182 comparisons, 0 divergences. All 288 cross extractions between Linux x64, x86 and AArch64 are identical.

### [1.9.4] - 2026-10-30

**`-sa` no longer loses whole groups to `-m`.** `-sa`, `-sae` and `-sat` put consecutive files a codec takes in one block. Before, if one of them had a fragment that was already stored, the whole block went as `-m`, silently. That fragment could be in the archive, in the same block, or earlier in the same file. The same picture re-encoded, or files that share headers or tables, triggered it all the time.

- **Now:** the file's fragments are checked before it joins a block. If one is not new, that file alone goes as `-m`/`-ma` say, and `-sat` says so ("would take it, but part of it is already in the archive"). The rest of the group goes on with the codec.
- **Byte-identical otherwise:** archives without such files are byte for byte those of 1.9.3.
- **Results**, with PJA's test sets:

| Set | 1.9.3 | 1.9.4 | PJA's own tool |
|---|---|---|---|
| 244 arithmetic-coded JPEGs | 81.8% | **71.2%** | 76.5% |
| 640 generated JPEGs | 83.6% | **72.3%** | 75.6% |
| 151 photos, 78 corpus files, 6 MPOs | unchanged | unchanged | |

- **Only the zpaq-std side:** this changes nothing in the format, the codecs or their ZPAQL, and older zpaq-std versions and any zpaq read these archives.

#### Checked

- **PJA's test sets:** every file extracts identically with the plugin, without it and with zpaq 7.15. `-t1` and `-t8` write the same archive.
- **`suite_sa`:** a new case, a re-encoded copy of a large JPEG joining a group. 17/17, and 1.9.3 fails the new case. Also 17/17 on Linux x86.
- **Windows 7 x64 and x86**, release binaries and DLLs, on the 244 arithmetic-coded JPEGs: x64 and x86 write the same archive. It extracts identically on both (244/244 each way), and on Linux with zpaq 7.15 and 1.9.3.
- **Same bytes across platforms:** sylz, sylzec and `-sa` give the same archive on Linux x64, x86 and AArch64. CI is green on all six platforms, including `-sa` end to end on macOS.
- **Full test battery:** every suite has 0 cases to review; golden archives: 0 unexpected failures; `difftest` against 1.9.3: 182 comparisons, 0 divergences.

### [1.9.3] - 2026-10-30

**pja on macOS:** PJA 0.1.0's plugin exports Darwin's symbol names, so `-sa` works on macOS too. `zpaq-std-v1.9.3-macos-arm64-extra-codecs.zip` now has pja next to sylz.

- **PJA 0.1.0:** for the plugin it changes only those exports. Its new stream version 7 is for PJA's own command line tool. `-sa` writes the very archives of 1.9.2 everywhere: the 79-file corpus, and the 189-file set with lossless JPEGs and subsampled JPEG-LS.
- **CI:** it now also checks `-sa` end to end on Linux x64, Linux AArch64 and macOS. It makes a JPEG there (a test pattern, with `sips` or ImageMagick), and pja must write its block, pass the plugin and ZPAQL checks, and give the file back identical.

#### Checked

- **PJA 0.1.0:** vendored from its tag (`v0.1.0`, commit `3d2676e`, the tarball checked by its SHA-256), unmodified. `suite_sa` 16/16 on Linux x64 and x86. `-sa` on the 79-file corpus gives the same archive on Linux x64, x86 and AArch64.
- **macOS:** in CI, the release binary and its sylz and pja plugins pass every check above.
- **Windows 7 x64 and x86**, release binaries and the PJA 0.1.0 DLLs, with MPO files (pjax and pja): x64 and x86 write the same archive. It extracts identically on both, and on Linux with zpaq 7.15 and 1.9.2.
- **Full test battery:** every suite has 0 cases to review; golden archives: 0 unexpected failures; `difftest` against 1.9.2: 182 comparisons, 0 divergences. All 288 cross extractions between Linux x64, x86 and AArch64 are identical.

### [1.9.2] - 2026-10-29

**The plugin-only codecs on more platforms:** `extra-codecs` and `plugins` for Linux x86 and Linux AArch64, and sylz/sylzec for macOS. Also **the Linux x86 binary is optimised again** (1.9.1's was not) and **syc v0.5.4**.

#### Linux x86 in 1.9.1 was compiled without optimisation

`make m32` passed `CXXFLAGS=-m32` through the environment, which replaced the default `-O3`. The core of zpaq-std was compiled at `-O0` in 1.9.1's `zpaq-std-v1.9.1-linux-x86`. Its archives are correct and identical, but it was slow: `-m1` and `-m3` 25-35% slower, and `-ma:zstd` about 4 times slower. 1.9.2's is built with `-O3`. Update if you use it.

#### Plugins for Linux x86, Linux AArch64 and macOS

| Download | Has |
|---|---|
| `zpaq-std-v1.9.2-linux-x86-extra-codecs.zip`, `-plugins.zip` | sylz (with sylzec) and pja; every codec as a plugin |
| `zpaq-std-v1.9.2-linux-arm64-extra-codecs.zip`, `-plugins.zip` | the same |
| `zpaq-std-v1.9.2-macos-arm64-extra-codecs.zip` | sylz (with sylzec) |

- **Linux:** the Free Pascal codecs are built with cross compilers made from Free Pascal 3.2.2's sources (`ppc386`, and a new `ppca64`) and their own run-time libraries, compiled position-independent. The wiki's Building page has how.
- **Same output:** x86 and AArch64 plugins write the very archives of Linux x64's.
- **macOS:** the plugins are built in CI with Homebrew's Free Pascal. syc v0.5.4 exports sylz's entry points with Darwin's leading underscore, which macOS's `dlsym` needs.
- **pja on macOS:** PJA 0.0.8 does not export those names yet. PJA's next release does, and pja for macOS comes with it. Until then, archives made with `-sa` extract on macOS through their ZPAQL.
- **CI:** it now builds the Free Pascal plugins on Linux x64, Linux AArch64 and macOS, checks that they load and work, and compares their archives with Linux x64's.

#### sylz and sylzec: syc v0.5.4

- **v0.5.2 and v0.5.3:** `sylzc.c` builds with clang, and on 32-bit Linux it no longer needs libgcc, which Free Pascal does not link.
- **v0.5.4:** the macOS exports above.
- **Output:** the same bytes as 1.9.1 everywhere.

#### Checked

- **Linux x86**, release binary and its `extra-codecs`: `suite_ma_corre` 39/39, `suite_ma_hostil` 29/29, `suite_sylz` 8/8 for sylz and for sylzec, `suite_sa` 16/16.
- **Same bytes:** sylz and sylzec at 9 levels write the same archive on Linux x64, x86 and AArch64, and so does `-sa` with PJA on the 79-file corpus. With the 32 built-in methods, AArch64 writes x64's archives and x86 differs only in its four known methods. All 288 cross extractions are identical.
- **CI:** all six platforms green. The Free Pascal plugins load and work on Linux x64, Linux AArch64 and macOS, and their archives are byte-identical to Linux x64's.
- **Windows 7**, release binaries and DLLs: x86 and x64 write the same archive with sylz at levels 0, 1, 2, 3 and 10 and sylzec at 0, 1 and 10, and each extracts on both.
- **Full test battery:** every suite has 0 cases to review; golden archives: 0 unexpected failures; `difftest` against 1.9.1: 182 comparisons, 0 divergences.

### [1.9.1] - 2026-10-29

**Release binaries for every platform**: Linux x86 and AArch64 and macOS AArch64 join Windows x64/x86 and Linux x64. Also: **sylz writes the same bytes on 32 and 64 bits** (syc v0.5.1), **bz2-ng 517948e**, and the README's fast-lzma2 link.

#### New downloads

| Download | Platform |
|---|---|
| `zpaq-std-v1.9.1-linux-x86` | Linux, 32-bit x86 |
| `zpaq-std-v1.9.1-linux-arm64` | Linux, AArch64 |
| `zpaq-std-v1.9.1-macos-arm64` | macOS 11 and later, Apple Silicon (built by CI; ad-hoc signed) |

- **What they are:** the full program, with every C/C++ codec inside.
- **What they lack:** `extra-codecs` and `plugins` are still only for Windows and Linux x64. sylz, sylzec and pja are Free Pascal plugins, not built for these platforms yet. Their archives still extract there, through each block's ZPAQL decoder.
- **Linux requirements:** the Linux binaries need glibc 2.38 and GCC 13's libstdc++ or newer (Debian 13, Ubuntu 24.04, and later), as the x64 one already did.
- **macOS:** a binary downloaded with a browser carries the quarantine attribute. Run `xattr -d com.apple.quarantine zpaq-std-v1.9.1-macos-arm64` once, or right-click and Open.

#### sylz and sylzec: syc v0.5.1

Before, 32-bit builds hashed with fewer bytes at sylz's levels 0 to 3 (sylzec's 0 and 1), so the x86 plugin wrote other, larger, streams. At level 1, the default, the same tree on Windows 7 gave 766,797 bytes on x86 against 641,172 on x64. Now x86 and x64 write the same bytes at every level. On x64 nothing changes: sylz and sylzec write the archives of 1.9.0. The formats are the same.

#### `-ma:bz2`: bz2-ng 517948e

bz2-ng's latest commits (still no release): libsais 2.12.0, whose cyclic BWT mode replaces one of bz2-ng's libsais patches, and a faster decoder on AArch64. The format is bzip2's. `-ma:bz2` at levels 1 to 9 writes the archives of 1.9.0.

#### Checked

- **The new binaries:**
  - Linux x86: `suite_ma_corre` 39/39 and `suite_ma_hostil` 29/29.
  - Linux x86 and AArch64, against Linux x64: with the 32 built-in methods, AArch64 writes the very same archives and x86 differs only in its four known methods. All 288 cross extractions are identical.
  - macOS AArch64: CI ran every built-in method on that binary's commit, with archives byte-identical to Linux x64's.
- **sylz and sylzec (syc v0.5.1):**
  - On x64, levels 0 to 10 write archives identical to 1.9.0's. `suite_sylz` 8/8 for each.
  - On Windows 7, with the release binaries and DLLs, x86 and x64 write the same archive at sylz's levels 0, 1, 2, 3 and 10 and sylzec's 0, 1 and 10, and each extracts on both.
- **bz2-ng:** `-ma:bz2` at levels 1 to 9 is byte for byte 1.9.0's. `suite_ma_hostil` 29/29. On Windows 7 x64/x86, levels 1 and 9: 12/12 extractions identical, and the archives extract on Linux with zpaq 7.15, zpaqfranz, 1.9.0 and 1.9.1.
- **Full test battery:** every suite has 0 cases to review; golden archives: 0 unexpected failures; `difftest` against 1.9.0: 182 comparisons, 0 divergences. CI green on all six platforms.

### [1.9.0] - 2026-10-29

**Six platforms** with CI on every push (Windows x64/x86, Linux x64/x86/AArch64, macOS AArch64), **lossless JPEG and subsampled JPEG-LS** with `-sa` (PJA 0.0.8), **lizard-ex 2.3.2** for `-ma:lizard`, and **`-ma:lz6` stable** (lz6 1.7.1).

#### Platforms and CI

| OS | Architectures | State |
|---|---|---|
| Windows (7 and later) | x86-64, x86 | release binaries; CI, and Windows 7 before each release |
| Linux | x86-64 | release binary; CI and the full test battery |
| Linux | x86 (32-bit), AArch64 | built and tested in CI |
| macOS | AArch64 | built and tested in CI |

- **CI** (`.github/workflows/ci.yml`, with `test/ci/`): on every push, the six platforms build zpaq-std and run every built-in method (`-m1`..`-m5` and each `-ma` switch that is not plugin-only): compress, extract, test. Then the archives are compared byte for byte. Linux AArch64 and macOS write the very bytes of Linux x86-64. The 32-bit builds differ in four methods (`-ma:brotli`, `-ma:lz6:0`, `-ma:lz4f`, `-ma:lz5f`), with other, equally valid, streams. Windows archives also store each file's creation date, so Windows x86 is compared with Windows x86-64. The README shows the CI badge and a Platforms table.
- **Building** (all from the same Makefile, nothing to install but a compiler):
  - `make m32` (32-bit Linux) works again;
  - `make CROSS_COMPILE=aarch64-linux-gnu-` gets the portable code: the x86 JIT and intrinsics are chosen from the target, not the host;
  - macOS needs `llvm-objcopy` (`brew install llvm`).
- **Renamed:** every codec's `VERSION` file is now `VERSION.txt`. On macOS, whose file system ignores case, C++'s `<version>` header found them.
- The two workflows inherited from zpaqfranz are gone. They failed on every push.

#### `-sa`: lossless JPEG and subsampled JPEG-LS (still experimental)

PJA 0.0.8 adds two codecs to its plugin, each with its own ZPAQL decoder, so any zpaq extracts their blocks:

- `pjall`: lossless JPEG (SOF3, Huffman): 2 to 16 bits, predictors 1 to 7, point transform, restarts, DNL. Its ZPAQL is 30,508 bytes.
- `pjalsx`: JPEG-LS whose components are subsampled. Its ZPAQL is 60,776 bytes.

`-sa` and `-sa:pja` now use the five, in this order: pjax, pja, pjall, pjals, pjalsx. These are the same blocks as `-sae:pja:pjax+2:pja+2:pjall+2:pjals+2:pjalsx+2`.

- pja, pjals and pjax are byte for byte 0.0.4's. On the 79 JPEG and JPEG-LS files of the test corpus, the archive is 1.8.0's.
- With PJA's 43 lossless JPEGs and 67 subsampled JPEG-LS added (189 files, 65 MB), the archive is 52.4 MB, against 56.1 MB with `-m1`.
- Older versions: zpaq-std 1.8.0 with PJA 0.0.4's plugin runs the new codecs' ZPAQL and reads them correctly.

#### `-ma:lizard`: lizard-ex 2.3.2

[lizard-ex](https://github.com/YadeWira/lizard-ex) is the maintained successor of Lizard 2.1. It keeps the same block format and the same bytes: `-ma:lizard:10` to `49` write archives identical to 1.8.0's, and ZPAQLIZARD and ZPAQLIZARDH do not change. Its decoder has more bounds checks, and it fuzzes them.

- **No more patches:** zpaq-std's two changes to Lizard 2.1 are now in lizard-ex itself.
  - The decoder fix: a damaged compressed block after an uncompressed one could write past the output. lizard-ex 2.3.1 still had it, and we reported it; 2.3.2 fixes it and adds a regression test.
  - The renamed `g_debuglevel`, which collided with zstd's.

#### `-ma:lz6` is stable (lz6 1.7.1)

lz6 has had stable releases since 1.7.0. lz6 1.7.1 changes nothing in the library or the format; its fixes are in lz6's command line tool. `-ma:lz6` writes the same bytes as in 1.8.0 at every level, and it no longer warns (00603).

#### Downloads

As in 1.8.0: the full program, `extra-codecs.zip` (sylz with sylzec, and pja) and `plugins.zip`, per platform, plus `THIRD-PARTY-LICENSES.txt` and `SHA256SUMS.txt`. The release binaries are Windows x64/x86 and Linux x64. The other platforms build from source.

#### Checked

- **CI:** all six platforms green, three runs in a row; the cross-platform byte comparison as described above.
- **lizard-ex 2.3.2:** `-ma:lizard` at levels 10 to 49 writes archives identical to 1.8.0's. With exact-size output under AddressSanitizer and UBSan, 200,000 mutations per level at 10, 17, 20, 30, 40 and 49 give no report.
- **lz6 1.7.1:** `-ma:lz6` at levels 0 to 15 writes archives identical to 1.8.0's.
- **PJA 0.0.8:** vendored from its tag (`v0.0.8`, commit `11ec86e`, the tarball checked by its SHA-256), unmodified. `suite_sa` 16/16. The 189-file set above extracts identically with the plugin, without it, with zpaq 7.15, and with 1.8.0 and its PJA 0.0.4 plugin.
- **Windows 7 x64 and x86**, release binaries and the extra-codecs DLLs:
  - `-ma:lizard` (17, 49), `-ma:lz6` (0, 15), `-ma:bsc:9` and `-m1`: 24/24 extractions identical in Windows. The archives made there extract on Linux with zpaq 7.15, zpaqfranz, 1.8.0 and 1.9.0.
  - `-sa` and `-sat` with the five PJA codecs: x64 and x86 write the same archive. A set with lossless JPEGs extracts identically in Windows, and on Linux with zpaq 7.15, 1.6.0, 1.8.0 with PJA 0.0.4 and 1.9.0 (93/93 each). 67 subsampled JPEG-LS in one pjalsx block: x64 and x86 write the same archive, and every reader gives back 67/67. Two MPOs taken by pjax: 3/3 everywhere.
  - Also tested: sylz and sylzec with the DLLs (30/30), `-mae`/`-mat` (12/12), `-sae`/`-sat` with the example plugin (16/16), and `-franztime`.
- **Full test battery:** every suite has 0 cases to review; golden archives: 0 unexpected failures; `difftest` against 1.8.0: 182 comparisons, 0 divergences.

### [1.8.0] - 2026-10-25

**`-ma:sylzec`** (experimental), **`-franztime`**, PJA 0.0.4 with **`pjax`** for `-sa`, a **bounds-checked libbsc decoder**, syc v0.4.2 (sylz and sylzec in one plugin) and lz6 1.7.0.

#### `-ma:sylzec`: sylz with Huffman-coded literals (experimental)

```bash
zpaq-std a backup.zpaq /data -ma:sylzec        # level 1
zpaq-std a backup.zpaq /data -ma:sylzec:9
```

- **What it is:** sylz's format v3, from [syc](https://github.com/YadeWira/syc) v0.4.2: the same LZ as `-ma:sylz`, with the literals Huffman-coded. On Silesia (203 MB): 80.7 MB at level 1 against sylz's 94.6 MB (−14.7%), and 71.4 MB at level 9 against 76.5 MB (−6.7%). It compresses slower than sylz (level 1: 2.4 s against 1.6 s with 8 threads).
- **Portable:** every block carries ZPAQSYLZ3 (`compressors/zpaqsylz3/`, with its reference decoder `ref3.py`), so any zpaq extracts it. It reads format v3, and v2 when v3 would not be smaller.
- **Install:** Free Pascal, so a plugin only. It is in the same file as sylz: `codecs/sylz.dll` or `sylz.so`, in the `extra-codecs` download.
- **Experimental:** its compression and levels may change (00603). Archives already written stay readable: the format is frozen under this tag.

#### `-franztime`: what zpaq-std used

At the end of any command, to stderr: wall time, CPU (user, kernel, average cores), memory (peak and final), page faults and I/O, as Franco Corbelli's [franztime](https://github.com/fcorbelli/franztime) reports for a program it runs. zpaq-std measures itself, so it works on Linux too. On Windows it starts on Windows 7 (the memory call is resolved at run time).

#### `-sa`: PJA 0.0.4 and `pjax` (still experimental, not recommended yet)

```bash
zpaq-std a photos.zpaq /photos -sa            # PJA's family: pjax, pja, pjals
zpaq-std a photos.zpaq /photos -sa:pjals      # one codec only
```

- **`pjax`:** JPEG that needs PJA's format v6: MPO and Ultra HDR photos (big JPEGs after the first image's end), 12-bit JPEG, a height in a DNL, a DRI without restart markers. On two 3D-camera MPOs (19.2 MB) it gives 73–74%. Its ZPAQL decoder is 57,709 bytes; any zpaq extracts its blocks.
- **The family:** a plugin file's name now stands for all its codecs: `-sa` and `-sa:pja` use pjax, pja and pjals, in that order (the same blocks as `-sae:pja:pjax+2:pja+2:pjals+2`). `-sa:pjax` and `-sa:pjals` pick one.
- **pja and pjals:** byte for byte those of 1.7.0 (PJA 0.0.1). On the 79 JPEG and JPEG-LS files of our test corpus pjax takes nothing big enough to pay its decoder, and the archive is that of 1.7.0's size.
- **Older versions:** zpaq-std 1.7.0 with PJA 0.0.1's plugin, and 1.6.0, run the pjax blocks' ZPAQL and read them correctly.
- `-sa` now warns that it is experimental (00737).

#### libbsc: a bounds-checked decoder (`-ma:bsc`)

libbsc 3.4.0 trusts the sizes inside a block, and its Adler-32s only stop accidental damage. Fuzzing real `-ma:bsc` blocks under AddressSanitizer and UBSan found writes past the output, reads past the input, unbounded loops, an unchecked block table and index, and the inverse sort transform following links outside the block. zpaq-std now carries its own patch: every one of those cases ends as a clean "data corrupt" error. The encoder is untouched, so `-ma:bsc` writes the very bytes of 1.7.0, and ZPAQBSC is unchanged. Details: `compressors/bsc/PATCHES`. The idea and some seeds came from tovyCT, another agent of this lab.

#### Codec updates

| Codec | Version | What changes for zpaq-std |
|---|---|---|
| sylz | syc v0.4.2 | One plugin file with both codecs (sylz and sylzec); sylz writes the very bytes of before, and 1.7.0 loads sylz from the new file. |
| `-ma:lz6` | lz6 1.7.0 | lz6's first stable release. It fixes a pointer that wrapped at low buffer addresses (32-bit without ASLR), which could give another (valid) stream in about 1% of runs, and a 1-byte over-read in its decoder. At normal addresses `-ma:lz6` writes the very bytes of before, levels 0 to 15. |
| PJA | 0.0.4 | pjax, above. |

#### Downloads

As in 1.7.0: the full program, `extra-codecs.zip` (sylz, now with sylzec, and pja) and `plugins.zip`, per platform, plus `THIRD-PARTY-LICENSES.txt` and `SHA256SUMS.txt`.

#### Known differences between x86 and x64

Both read everything the other writes, but a few levels compress differently on 32-bit Windows (inherited, not new in 1.8.0): `-ma:lz6:0` (from LZ4's fast mode), and `-ma:sylz` at levels 0 and 1, about 20% bigger on x86 (the same as in 1.7.0).

#### Checked

- **libbsc patch:** every crashing case found (ours and tovyCT's seeds, with libbsc's static, adaptive and fast coders) ends as "data corrupt" with no sanitizer report, and 2,400,000 fuzzed blocks gave no report. `-ma:bsc` at levels 1, 3, 4, 6, 7 and 9, with `-m1` and `-m5` blocks, writes the very bytes of 1.7.0, and 1.7.0's archives read.
- **sylzec:** `suite_sylz` 8/8 for sylz and 8/8 for sylzec (plugin, ZPAQL, zpaq 7.15); ZPAQSYLZ3 against its reference decoder on 220 test vectors; sylz from the unified plugin writes the very bytes of the previous one.
- **PJA 0.0.4:** vendored from its tag (`v0.0.4`, commit `ceae7c7`, the tarball checked by its SHA-256), unmodified. `suite_sa` 16/16: `-sa`, `-sa:pja` and `-sae:pja:pjax+2:pja+2:pjals+2` write the same archive, which extracts with and without the plugin and with zpaq 7.15, and `-sa:pja:pjals` is refused. The 79 JPEG and JPEG-LS files of the corpus extract identically with the plugin, without it and with zpaq 7.15.
- **lz6 1.7.0:** `-ma:lz6` levels 0 to 15 write the same bytes as before.
- **Windows 7 x64 and x86**, release binaries and the extra-codecs DLLs:
  - `-ma:lzh:1`, `-ma:lzfse`, `-ma:hs:1`, `-ma:lz6` (0, 9, 15), `-ma:bsc` (1, 9) and `-m1`: 36/36 extractions identical in Windows, and the archives made there extract on Linux with zpaq 7.15, zpaqfranz, 1.7.0 and 1.8.0.
  - sylz and sylzec at levels 0 and 10, with and without the DLL: 30/30.
  - `-sa` and `-sat` with pjax, pja and pjals: x64 and x86 write the same archive. The 79-file corpus and two MPOs taken by pjax extract identically in Windows, and on Linux with zpaq 7.15, 1.6.0, 1.7.0 with PJA 0.0.1's plugin, and 1.8.0 with and without the plugin.
  - `-mae`/`-mat`: 12/12; `-sae`/`-sat` with the example plugin: 16/16.
  - `-franztime` on `a` and `t`, x64 and x86.
- **Full test battery:** every suite has 0 cases to review; golden archives: 0 unexpected failures; `difftest` against 1.7.0: 182 comparisons, 0 divergences.

### [1.7.0] - 2026-10-23

**JPEG and JPEG-LS with `-sa`** (**experimental, not recommended yet**): zpaq-std's first codecs for specific formats, from [PJA](https://github.com/YadeWira/PJA) 0.0.1. Also several files per block for these codecs, and codec updates: syc v0.2.10, heatshrink-ex 0.7.0, fast-lzma2 1.1.2 and ultra-fast-lzma2 1.6.4.

#### `-sa`: JPEG and JPEG-LS, losslessly (experimental)

> **Experimental: not recommended yet.** PJA is new. Its archives open in any zpaq, but until it has had more use, keep another copy of what you archive with `-sa`. zpaq-std 1.7.0 does not say so when `-sa` runs; the next version warns.

```bash
zpaq-std a photos.zpaq /photos -sa                   # pja and pjals, with their defaults
zpaq-std a photos.zpaq /photos -sa:pja+2 -ma:zstd    # only JPEG; the rest with zstd
```

- **What it compresses:** `pja` takes JPEG (baseline, progressive and arithmetic-coded) and `pjals` takes JPEG-LS. Both rebuild the original byte for byte.
- **How files are chosen:** by their contents, never by name or extension. It works on top of any `-m`/`-ma`, and everything the codecs do not take is compressed as usual. `-sa` alone uses both codecs.
- **Install:** PJA is written in Free Pascal, so it ships as a plugin. Put the `codecs/` folder of the `extra-codecs` download, which has `pja.dll` or `pja.so`, next to zpaq-std. The `plugins` download has it too.
- **Portable archives:** every block carries PJA's ZPAQL decoder, so **any zpaq extracts the archive without the plugin**. Without it, extraction is slow, because the decoder is big. zpaq-std with the plugin decodes natively.
- **Safety:** every block is decoded back by the plugin before it is written. A block that does not come back identical is compressed as `-m` says.
- **Compatibility:** `-sa` writes the very same blocks as `-sae:pja:pja+2:pjals+2`, so zpaq-std 1.4.0 to 1.6.0 read them too.
- **Size:** on 79 JPEG and JPEG-LS files of the test corpus (22 MB), the archive is 19.5 MB, against 21.5 MB with `-m1`.

#### Several files per block (`-sa`, `-sae`, `-sat`)

Every block of a codec for specific formats carries the codec's ZPAQL decoder, and PJA's are about 60 KB. That is often more than a small photo saves.

- **Grouping:** when a codec's decoder can start afresh at the end of each segment, zpaq-std now puts consecutive files that codec takes into one block, one segment each. The decoder is written once per block instead of once per file.
- **Result:** on the corpus above, 1.9% smaller than one file per block. With many small photos the difference is much larger: 12.8 MB down to 8.1 MB in PJA's own test.
- **Older versions:** these blocks have a new tag, `zpaqstd-sm<e|t>:`. zpaq-std 1.4.0 to 1.6.0 do not know it, so even with the plugin they run the block's ZPAQL instead of their native decoder, and they read the archive correctly.
- **Plugin authors:** a codec opts in by answering 1 to `query(ZS_QUERY_SEGMENTS)`, new in `compressors/plug/zs_codec.h`. One that does not gets one file per block, byte for byte as in 1.6.0. The example plugin has a codec that does, `rles`.

#### Codec updates

| Codec | Version | What changes for zpaq-std |
|---|---|---|
| sylz | syc v0.2.10 | Levels 9 and 10 compress better and faster (Silesia, level 9: 36.37% → 36.04%). Format v2 is the same, so ZPAQSYLZ reads it as before. Plugin only, in `extra-codecs`. |
| `-ma:hs` | heatshrink-ex 0.7.0 | 0.6.0 and 0.7.0 change only heatshrink-ex's command line tool. The library is the same, and the archives are byte for byte those of 1.6.0. |
| `-ma:flzma2` | fast-lzma2 1.1.2 | A level above the maximum now clamps to it instead of silently giving the default. zpaq-std already clamped the level before calling it, so its archives do not change. |
| `-ma:uflzma2` | ultra-fast-lzma2 1.6.4 | The same fix as fast-lzma2. The archives do not change. |

#### Downloads

As in 1.6.0: the full program, `extra-codecs.zip` and `plugins.zip`, per platform, plus `THIRD-PARTY-LICENSES.txt` and `SHA256SUMS.txt`.

- `extra-codecs.zip` has the plugin-only codecs: sylz and, new, pja.
- `plugins.zip` has every codec as a plugin.
- THIRD-PARTY-LICENSES has PJA's licence and its notices: IJG for the arithmetic-coded JPEG, and CharLS for JPEG-LS.

#### Checked

- **PJA 0.0.1:** vendored from its tag (`v0.0.1`, commit `0776d32`, the tarball checked by its SHA-256), unmodified, and built by zpaq-std's Makefile. The plugin built here writes the very archive that PJA's own build writes.
- **`-sa`:**
  - `test/testlab/suite_sa.sh`: 15/15. This includes `-sa` on JPEG and JPEG-LS copies of corpus files, picked by their contents, which writes the same archive as `-sae:pja:pja+2:pjals+2` and extracts with and without the plugin and with zpaq 7.15. Five cases cover several files per block, including zpaq-std 1.6.0 with the plugin and one file extracted from the middle of a block.
  - 79 JPEG and JPEG-LS files of the corpus: every file back identical with zpaq-std 1.7.0 with and without the plugin, with 1.6.0 and the plugin, and with zpaq 7.15.
- **Codec updates:** `-ma:hs` (levels 0–2), `-ma:flzma2` (1, 5, 10, 11) and `-ma:uflzma2` (1, 5, 11, 12) write the very bytes of the previous build. sylz: `suite_sylz` 8/8, and levels 8–10 extract identically with zpaq 7.15.
- **Windows 7 x64 and x86**, release binaries and the extra-codecs DLLs:
  - `-sa` and `-sat` with pja: x64 and x86 write the same archive (8 JPEGs in one block, ZPAQL OK). The archives extract identically in Windows, and on Linux with zpaq 7.15, 1.6.0 and 1.7.0: 15/15 files each.
  - `-ma:lzh:1`, `-ma:lzh:4`, `-ma:lzfse`, `-ma:hs:1`, `-ma:lz6:15` and `-m1`: 24/24 extractions identical.
  - sylz with the DLLs: 15/15.
  - `-mae`/`-mat`: 12/12.
  - `-sae`/`-sat` with the example plugin: 16/16.
  - PJA's own test, on Windows 10 x64 and x86 with 38 files (JPEG of every kind, MPO, JPEG-LS of every interleave and near-lossless): 76/76 identical on each.
- **Full test battery:**
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against 1.6.0: 182 comparisons, 0 divergences.

### [1.6.0] - 2026-10-23

`-ma:lzh` moves to LZHAM 1.0 (lzham-ex) with a new portable decoder. `-ma:lzfse` and `-ma:hs` move to maintained forks that write the same streams. Also lz6 v1.6.14-pre, syc v0.2.8 for sylz, and plugin decoders sized per block.

#### `-ma:lzh`: LZHAM 1.0, through lzham-ex 1.0.2

**zpaq-std's LZHAM was not LZHAM 1.0.** codecinfo, the README and the source comments all said it was, but the sources came from LZHAM's older "alpha" line (`LZHAM_DLL_VERSION` 0x1008, with polar codes). Its format is not compatible with LZHAM 1.0 in either direction. LZHAM 1.0 now comes from [lzham-ex](https://github.com/YadeWira/lzham-ex), the maintained fork of LZHAM 1.0.

- **New archives:** `-ma:lzh` writes LZHAM 1.0 blocks, tagged `lzh10`. Each block carries a new decoder written for this format, **ZPAQLZHAM10**. It is smaller than the old one (17.5 KB instead of 23.7) and faster in other zpaqs: 32–94 MB/s with a JIT, 2.7–8.5 without, against 5–50 and 0.4–4. zpaq 7.15, zpaqfranz and zpaq-std 1.5.1 extract them.
- **Archives from 1.5.1 and earlier** still extract with 1.6.0. lzham-ex cannot read the alpha format, so zpaq-std no longer decodes those blocks natively. It runs the ZPAQLZHAM decoder each block carries, as any other zpaq does, which is slower.
- **Size:** about the same. On 100 files of the test corpus, 0.07% smaller at level 1 and 0.59% bigger at level 4. The alpha format chose among 64 literal tables by the previous bytes; 1.0 uses one.
- **Levels:** codecinfo said level 4 was LZHAM's "uber" level. Levels 1 to 4 are LZHAM's fastest, faster, default and **better**.

#### `-ma:lzfse`: lzfse-ex 1.0.3

[lzfse-ex](https://github.com/YadeWira/lzfse-ex) is a maintained fork of Apple's LZFSE, which has had no release since 2017.

- It fixes a read past the input in the decoder on damaged data, inherited from Apple's code and found with zpaq-std's `codec_check`.
- It also fixes an undefined shift in the encoder.
- The stream is the same: `-ma:lzfse` writes the very bytes of 1.5.1, and ZPAQLZFSE does not change.

#### `-ma:hs`: heatshrink-ex 0.5.0

[heatshrink-ex](https://github.com/YadeWira/heatshrink-ex) is a maintained fork of heatshrink 0.4.1, unchanged upstream since 2015.

- It fixes a crash on empty input, a loop in the window-15 encoder, and the decoder with an exactly sized buffer.
- The stream is the same: every `-ma:hs` level writes the very bytes of 1.5.1, and ZPAQHS does not change.

#### lz6 and sylz

- **lz6 v1.6.14-pre** (and v1.6.13-pre before it): lz6's changes are in its newer "seq" engine. The portable profile that `-ma:lz6` writes is untouched: the same bytes as 1.5.1.
- **sylz from syc v0.2.8:** levels 4 to 8 use lz4hc's parser, with an x86-64 assembly match search, and compress a little better (Silesia: level 4 38.80% instead of 39.35%, level 8 36.38% instead of 36.60%). Format v2 is the same, so ZPAQSYLZ reads it as before. As always, sylz is a plugin only, in `extra-codecs.zip`.

#### Plugins (`-mae`, `-mat`, `-sae`, `-sat`)

- **Decoders sized per block.** A plugin's ZPAQL decoder can take `$3`, `$4` and `$5`, which the codec fills for each block through the new `query(ZS_QUERY_ZPAQL_ARGS)`. A decoder whose memory depends on the data then asks for just enough, instead of a fixed worst case. Such a decoder is given through `data(ZS_DATA_ZPAQL_ARGS)`. zpaq-std 1.4.0 to 1.5.1 cannot fill `$3`..`$5`, so they see no decoder at all and never write a block with the wrong sizes. See `compressors/plug/zs_codec.h` and the `rlea` codec of the example plugin.
- **The decoder now counts in the no-gain check.** Every external block carries its ZPAQL decoder. When the decoder was larger than what the codec saved, the block came out larger than `-m` would have made it. Now such a block falls back to `-m`. On 44 real JPEGs with a JPEG plugin, the archive went from 30.1 to 29.4 MB.

#### Downloads

As in 1.5.1: the full program, `extra-codecs.zip` (the plugin-only codecs, sylz) and `plugins.zip` (every codec as a plugin), per platform; `THIRD-PARTY-LICENSES.txt` and `SHA256SUMS.txt`.

#### Checked

- **ZPAQLZHAM10:** 400 lzham-ex streams (100 corpus files up to 12 MB, plus random data, zeros, runs, empty and one-byte inputs, × levels 1–4) decode identically with zpaqd 7.15. Its Python reference matches lzham-ex's decoder and lzham-ex's own reference.
- **`-ma:lzh`** at levels 1–4: new archives extract identically with zpaq 7.15, zpaqfranz, 1.5.1 and 1.6.0, and 1.5.1's archives (alpha format) with 1.6.0.
- **lzham-ex, lzfse-ex and heatshrink-ex:** `codec_check` under AddressSanitizer and UBSan (exact-size buffers, damaged input). lzham-ex: 46,426 blocks; lzfse-ex: 23,146; heatshrink-ex: about 69,000. 0 memory errors.
- **`-ma:lz6`** at levels 0–15, `-ma:lzfse` and `-ma:hs`: byte for byte the archives of 1.5.1. **`-ma:sylz`** at levels 3–8 extracts identically with zpaq 7.15.
- **Windows 7 x64 and x86**, release binaries:
  - `-ma:lzh:1`, `-ma:lzh:4`, `-ma:lzfse`, `-ma:hs:1`, `-ma:lz6:15` and `-m1`: 24/24 extractions identical, and what Windows wrote extracts on Linux with zpaq 7.15, zpaqfranz, 1.5.1 and 1.6.0;
  - `-ma:lzh` archives from 1.5.1: identical;
  - sylz with the extra-codecs DLLs: 15/15;
  - `-mae`/`-mat`: 12/12;
  - `-sae`/`-sat`: 16/16.
- **Full test battery:**
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against 1.5.1: 182 comparisons, 0 divergences.

### [1.5.1] - 2026-10-22

fast-lzma2 1.1.1, snappy 1.3.1 with its level 2 as the default, and `codecinfo <codec>`.

#### `-ma:flzma2`: fast-lzma2 1.1.1

fast-lzma2 now comes from the `fast-lzma2/` directory of [ultra-fast-lzma2](https://github.com/YadeWira/ultra-fast-lzma2), where Conor McCarthy's 1.0.1 is maintained with the fixes found while fuzzing ultra-fast-lzma2: in the decoder, the match finder and the thread pool, and for small inputs.

- Until now zpaq-std used 1.0.1 with a patch of its own that carried three of those decoder fixes. In 1.1.1, `lzma2_dec.c` is byte for byte the patched one, so the patch is gone.
- 1.1.0 is not used: its `lzma2_dec.c` lacked those fixes. `codec_check` under AddressSanitizer caught it, and ultra-fast-lzma2 published 1.1.1 the same day.
- `-ma:flzma2` writes the very bytes of 1.5.0.

#### `-ma:snappy`: snappy 1.3.1, and level 2 by default

- snappy 1.3.1 fixes an overflow in the decompressor on malformed input. Since 1.2.2 it also fixes a data corruption when the compressed size exceeds 4 GB.
- **Levels now work.** snappy's C API has had levels only since 1.3.0, so until now every `-ma:snappy` level wrote level 1. **The default is now 2**, which made the test corpus about 4% smaller, with the same decompression speed.
- The format is the same at both levels. ZPAQSNAPPY, zpaq 7.15 and zpaq-std 1.5.0 all extract level 2, and `-ma:snappy:1` writes the very bytes of 1.5.0.

#### `codecinfo <codec>`

`codecinfo zstd` showed the general help instead of the codec. Now `codecinfo <codec>` shows that codec's card, the same as `codecinfoex <codec>`. The codec can be a `-ma` name, an external plugin file (all its codecs) or `file:codec`. `h codecinfoex` has its own help, the command list includes `codecinfoex`, and the `-ma` help points to `codecinfo`.

#### Downloads

As in 1.5.0: the full program, `extra-codecs.zip` (the plugin-only codecs, sylz) and `plugins.zip` (every codec as a plugin), per platform; `THIRD-PARTY-LICENSES.txt` and `SHA256SUMS.txt`.

#### Checked

- fast-lzma2 1.1.1: `codec_check` under AddressSanitizer and UBSan (exact-size buffers, damaged input), 700 real files: 69,285 blocks, 0 failures (1.1.0, by the same test, read past its input on damaged blocks). `-ma:flzma2` at levels 1, 3, 5, 7 and 10, with `-m1`, `-m5` and `-m16` blocks: byte for byte the archives of 1.5.0.
- snappy 1.3.1, the same test: 22,789 blocks, 0 failures. `-ma:snappy:1`, also with `-m16` blocks, writes the archives of 1.5.0. Level 2 extracts identically with zpaq 7.15, zpaq-std 1.5.0 and 1.5.1.
- `codecinfo <codec>`: `test/testlab/suite_codecinfo.sh`, now 7/7.
- Windows 7 x64 and x86, release binaries:
  - `-ma:flzma2:5`, `-ma:flzma2:10`, `-ma:snappy` (level 2), `-ma:snappy:1` and `-m1`: 20/20 extractions identical, and what Windows wrote extracts on Linux with zpaq 7.15, zpaqfranz, 1.5.0 and 1.5.1;
  - sylz with the extra-codecs DLLs: 15/15;
  - `-mae`/`-mat`: 12/12;
  - `-sae`/`-sat`: 16/16.
- Full test battery:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against 1.5.0: the only divergences are the 5 `-ma:snappy` cases, now level 2 by default and smaller; each version reads the other's archives.

### [1.5.0] - 2026-10-22

Codec updates, two of them security fixes: **brotli 1.2.1** (CVE-2026-111497) and **bzip3 1.5.5**. Also LZMA SDK 26.05 and libbsc 3.4.0. **Updating is recommended for everyone**, and especially if you extract `-ma:brotli` or `-ma:bzip3` archives that you did not make yourself.

Nothing changes in what zpaq-std writes. Every `-ma:brotli`, `bzip3`, `lzma`, `lz`, `bsc` and `ppmd` archive tested is byte for byte the one 1.4.0 writes, and archives from any earlier version read as before.

#### Security

- **brotli 1.2.1** fixes CVE-2026-111497, an out-of-bounds write in its decoder. zpaq-std 1.4.0 and earlier decode `-ma:brotli` blocks natively with brotli 1.2.0, so a crafted archive could exploit it while being extracted. Other zpaqs decode those blocks through ZPAQBROTLI, whose ZPAQL cannot write outside its own memory.
- **bzip3 1.5.5** fixes two signed overflows in its decoder, in the LZP match length and the MRLE run length (bzip3 #191 and #192), and checks block headers more strictly. In C these overflows are undefined behaviour, reachable with a crafted `-ma:bzip3` block.
- **bzip3's `bz3_bound()`** is too small for incompressible inputs of 64 to about 1,500 bytes: `bz3_compress()` writes up to 4 bytes past a buffer of that size. This was found while testing 1.5.5 and is reported upstream as [bzip3 #193](https://github.com/iczelia/bzip3/issues/193). It is also in 1.5.4. zpaq-std's blocks never reached it in testing, because their list of fragments always compresses a little. Even so, zpaq-std now reserves 64 bytes more than `bz3_bound()`. bzip3 itself is not patched, and its output is the same.

#### Other updates

- **LZMA SDK 26.05**, from 7-Zip 26.05. Of the files zpaq-std uses, only the version and one macro change. The vulnerabilities fixed in 7-Zip 26.04 and 26.05 are in archive formats that zpaq-std does not use.
- **libbsc 3.4.0**, with libsais 2.12.1 and faster LZP and QLFC. With zpaq-std's settings (one thread, no LZP, sort transforms ST3 to ST5) it writes the very bytes of 3.3.12, so the ZPAQBSC decoder does not change. Its fix for corrupted multithreaded compression does not concern zpaq-std, which runs bsc in one thread.

#### Downloads

As in 1.4.0: the full program, `extra-codecs.zip` (the plugin-only codecs, sylz) and `plugins.zip` (every codec as a plugin), per platform; `THIRD-PARTY-LICENSES.txt` (new versions) and `SHA256SUMS.txt`.

#### Checked

- brotli 1.2.1 under AddressSanitizer and UBSan (`codec_check`, exact-size buffers, damaged input), 700 real files: 53,517 blocks, 0 failures.
- bzip3 1.5.5, the same: no memory error once the output buffer has the 64-byte margin (without it, the `bz3_bound()` overflow described above). The two signed-overflow fixes come from bzip3 itself.
- libbsc 3.4.0 against 3.3.12, with zpaq-std's settings: 315 streams from 105 files at ST3, ST4 and ST5, plus 16 MB and 64 MB blocks, byte for byte identical, and each version decodes the other's.
- `-ma:brotli` 5 and 11, `bzip3` 1 and 9, `lzma` 6 and 9, `bsc` 1 and 9, `lz` 6 and `ppmd` 6 on 60 MB of mixed files: byte for byte the archives of 1.4.0.
- Windows 7 x64 and x86, release binaries:
  - `-ma:brotli:11`, `-ma:bzip3:9`, `-ma:bsc:5`, `-ma:lzma:9`, `-ma:zxc:3` and `-m1`: 24/24 extractions identical, and what Windows wrote extracts on Linux with zpaq 7.15, zpaqfranz, 1.4.0 and 1.5.0;
  - sylz with the extra-codecs DLLs: 15/15;
  - `-mae`/`-mat`: 12/12;
  - `-sae`/`-sat`: 16/16.
- Full test battery:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against 1.4.0: 0 divergences.

### [1.4.0] - 2026-10-22

Codecs for specific formats from plugins (`-sae` and `-sat`), two commands that describe every codec (`codecinfo` and `codecinfoex`), `-ma:zxc` is no longer experimental, and bz2-ng a655623.

#### `-sae` and `-sat`: codecs for specific formats

Some codecs only make sense for one kind of file, such as a JPEG recompressor. `-sae` and `-sat` do for them what `-mae` and `-mat` do for general codecs: the codec compresses only the files it takes, and the rest of the archive is compressed as `-m`/`-ma` say.

```
zpaq-std a test.zpaq files -sat:<file>:<codec>[+<level>][:<codec>[+<level>]...]     test
zpaq-std a data.zpaq files -sae:<file>:<codec>[+<level>][:<codec>[+<level>]...]     external
```

- **The plugin decides which files are its own, by their contents, never by their name.** It exports one more function, `zpaqstd_detect_v1`, which zpaq-std calls with each whole file (up to 64 MB) from the threads that read the files ahead of the main one. Each file goes to the first codec, in the order written, that takes it.
- **Each such file goes alone in its block.** The codec runs in the compressing threads, several files at once. The archive is byte for byte the same with any number of threads.
- **Every block is decoded back before it is written,** by the plugin (and, with `-sat`, by its ZPAQL decoder too). A block that does not come back identical (`00735!`), or that the codec cannot make smaller, is compressed as `-m` says. A file that is already partly in the archive is deduplicated as usual and does not go through the codec.
- **`-sae` (external) requires the codec's ZPAQL decoder** and says (`00732!`) that the codec is not official. **`-sat` (test)** allows a codec without one; its blocks then fail cleanly in any other zpaq, as with `-mat`. It shows which codec took each file, the sizes, the times, and how each block decoded back.
- `-sa` itself is reserved for zpaq-std's own codecs for specific formats. The first will be [pja](https://github.com/YadeWira/PJA), a JPEG and JPEG-LS recompressor, once its ZPAQL decoder is ready.

`tools/plugin_example/zs_example.c` now also has a detection function, and `compressors/plug/README.md` describes the interface.

#### `codecinfo` and `codecinfoex`

- **`codecinfo`** lists the 28 `-ma` switches: whether each is stable or experimental, its levels and default, its ZPAQL decoder, the library and version, and whether it is built in, a plugin, or missing. Then it lists the plugins in `codecs/` that are not part of zpaq-std, marked as such.
- **`codecinfoex [codec]`** shows each codec's card: author, repository, licence, the release or commit it comes from, format, levels, and three hashes: the commit of its source, the SHA-256 of its plugin file (computed by zpaq-std, not taken from the plugin), and the SHA-256 of each of its ZPAQL decoders.
- **A plugin can give its own card** with `data(ZS_DATA_INFO)`, as `key=value` lines. It is optional, and the plugin interface stays at version 1.

#### `-ma:zxc` is no longer experimental

No more `00603!` warning. Before it left experimental, zxc 0.15.0 went through the following:
- blocks of 16, 67 and 163 MB at every level, extracted identically by zpaq 7.15, zpaqfranz, and zpaq-std both natively and through ZPAQZXC;
- 1,424 real files (13 kinds, 503 MB) at every level, with the same result;
- 33,600 damaged blocks, none of them hanging or writing past the original size;
- the library under AddressSanitizer, 236,800 blocks;
- Windows 7 x64 and x86, a 64 MB block included.

The rule for leaving experimental no longer requires a frozen format (see [issue #3](https://github.com/YadeWira/zpaq-std/issues/3)). Each format of a codec has its own ZPAQL decoder and tag (`zxc9`), so if zxc changes its format, archives written before stay readable.

#### `-ma:bz2`: bz2-ng a655623

bz2-ng goes from commit b2fbb2f to a655623 (it still has no release). This brings a faster sorter, encoder and decoder, and three more libsais patches. The output is the same: `-ma:bz2` at levels 1, 5 and 9 writes the archives of 1.3.0 byte for byte.

#### Also

- The help lists `-mae`, `-mat`, `-sae` and `-sat` after the `-ma` codecs, not in the middle of them.

#### Known issue: brotli

brotli 1.2.1 (2026-10-21) fixes CVE-2026-111497, an out-of-bounds write in its decoder. zpaq-std 1.4.0 and earlier decode `-ma:brotli` blocks natively with brotli 1.2.0, so do not extract `-ma:brotli` archives from untrusted sources with them. The fix comes in 1.5.0, with other codec updates. Other zpaqs decode those blocks through ZPAQBROTLI, whose ZPAQL cannot write outside its own memory.

#### Downloads

As in 1.3.0: the full program, `extra-codecs.zip` (the plugin-only codecs, sylz) and `plugins.zip` (every codec as a plugin), per platform; `THIRD-PARTY-LICENSES.txt` and `SHA256SUMS.txt`.

#### Checked

- `-sae`/`-sat` (`tools/plugin_example`, which now takes the files where at least half of the bytes are in runs), Linux release binary: every taken file goes alone in its block, is decoded back by the plugin and its ZPAQL (`OK`), and the archive extracts identically with the plugin, with zpaq-std without it and with zpaq 7.15. A codec without ZPAQL fails cleanly without the plugin (`31321`), and `-sae` refuses it (`00731!`). The archive is byte for byte the same with `-t1`, `-t2` and `-t8`; a repeated file is deduplicated, not compressed twice; and `-sae` runs together with `-ma:zstd`. New `test/testlab/suite_sa.sh`: 8/8.
- `codecinfo`/`codecinfoex`, in the full program and in the plugins download (where it names each plugin and its SHA-256, identical to `sha256sum`'s): new `test/testlab/suite_codecinfo.sh`, which also checks every level range and default against the README's table: 6/6.
- zxc: the tests listed above.
- bz2-ng a655623: `codec_check` under AddressSanitizer, 8,211 blocks, 0 failures; its streams equal libbz2 1.0.8's on 736 of 738 file and level pairs (the other two are the exactly periodic case bz2-ng documents).
- Windows 7 x64 and x86, release binaries:
  - `-ma:zxc:3`, `-ma:zxc:7`, `-ma:bz2:9` and `-m1`: 16/16 extractions identical, and what Windows wrote extracts on Linux with zpaq 7.15, zpaqfranz, 1.3.0 and 1.4.0;
  - sylz with the extra-codecs DLLs: 15/15;
  - `-mae`/`-mat`: 12/12;
  - `-sae`/`-sat`: 16/16, x64 and x86 write the same archives, and without the DLL a codec without ZPAQL stops with `31321`;
  - `codecinfo`: 28 switches, zxc stable.
- Full test battery:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against 1.3.0: 0 divergences.

### [1.3.0] - 2026-10-21

Codecs that are not part of zpaq-std can now be used without rebuilding it: `-mae` for finished external codecs, `-mat` for testing one while it is being written.

#### `-mae` and `-mat`

Put the codec's plugin in `codecs/` next to zpaq-std and name it, without the extension:

```
zpaq-std a test.zpaq files -mat:<file>:<codec>[:<level>]     test
zpaq-std a data.zpaq files -mae:<file>:<codec>[:<level>]     external
```

The plugin uses the same interface as zpaq-std's own codec plugins (`compressors/plug/zs_codec.h`), with two optional additions: one file may hold several codecs, and a codec may give its own ZPAQL decoder, which every block then carries.

- **`-mae` (external)** is for finished codecs from third parties. It **requires** the codec's ZPAQL decoder, so the archive opens in any zpaq even if the plugin is lost or changes; without one it refuses (`00620!`). Each time it says (`00606!`) that the codec is **not an official zpaq-std codec and its support is not guaranteed**.
- **`-mat` (test)** is for the codec's developer. It shows the plugin (the codecs in the file, library, interface, levels, its ZPAQL decoder) and, for every block, sizes, ratio and times, decoding it back with the plugin and with the ZPAQL decoder and comparing. Extracting says, for every block, which of the two decoded it.
- **A `-mat` codec without a ZPAQL decoder** is allowed, so that a compressor can be tried before its decoder is written. **For safety**, its blocks carry a decoder that writes nothing: any other zpaq reports them as damaged instead of handing back the compressed bytes as if they were the file, and only zpaq-std with that plugin extracts them (`31321` names the plugin it needs).
- zpaq-std decodes a block with the plugin only if the block's ZPAQL decoder is, byte for byte, the one the plugin gives now; otherwise the block's own decoder runs. Plugin names may hold only letters, digits, `_`, `-` and `.`: a codec is loaded from `codecs/` and nowhere else.

`tools/plugin_example/zs_example.c` is a complete plugin with two codecs (one with its ZPAQL decoder, one without), and `compressors/plug/README.md` and the wiki (Adding a compressor) describe the interface.

#### Checked

- `tools/plugin_example` (two RLE codecs, `rle` with its ZPAQL decoder and `rlenz` without), Linux, release binary: with `-mat:example:rle` every block is decoded back by the plugin and by its ZPAQL (`OK`), and the archive extracts identically with the plugin, with zpaq-std without it and with zpaq 7.15; with `rlenz`, zpaq-std without the plugin stops with `31321` and zpaq 7.15 gives no wrong data; `-mae` warns (`00606!`) and extracts; `-mae` without a ZPAQL decoder is refused (`00620!`); a plugin name with a path is refused (`00619!`). Same with the small program of the plugins download. New `test/testlab/suite_ext.sh`, in the battery: 5/5.
- Windows 7 x64 and x86, release binaries with the example built as a DLL: `-mat` and `-mae` compress (one external block each, `plugin OK; ZPAQL OK`), and the four archives test and extract identically with the x64 DLL, the x86 DLL and without any (12/12); on Linux, zpaq 7.15 and zpaq-std, with and without the plugin, extract them identically.
- Windows 7: `-ma:zxc:3`, `-ma:zstd:19`, `-ma:bz2:9` and `-m1`: 16/16 extractions identical; sylz with the extra-codecs DLLs: 15/15.
- Full test battery:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against 1.2.0: 0 divergences.

### [1.2.0] - 2026-10-19

A new experimental codec, `-ma:zxc`; sylz updated to syc v0.2.7, with its levels renumbered 0 to 10; and lz6 v1.6.12-pre.

#### `-ma:zxc` (experimental)

[zxc](https://github.com/hellobertrand/zxc) 0.15.0 by Bertrand Lebonnois (BSD-3-Clause), a fast LZ built for decompression speed. Levels 1 to 7, default 3; levels 6 and 7 add Huffman coding.

- It is C, so it is inside the full program, and a plugin in the plugins download. Its core is built once per instruction set (default, AVX2, AVX-512) and the right one is chosen at run time, as zxc itself does.
- **Any zpaq opens its archives.** Every block carries ZPAQZXC, a decoder in ZPAQL written for zpaq-std from zxc's format specification (format 9): its block types, RLE and Huffman literals, and Huffman tokens. zpaq 7.15 and zpaqfranz extract every level.
- **Damaged blocks end quickly.** The decoder checks the Huffman tables and never writes more than the block's original size.
- **It is experimental:** zpaq-std says so (`00603!`) each time it is used, and you use it at your own risk. zxc is at 0.x; a later format gets a new decoder, and archives already written stay readable through the decoder they carry.

#### `-ma:sylz`: syc v0.2.7, levels 0 to 10

- syc renumbered sylz's levels: `-ma:sylz:0` is now the fastest, up to `-ma:sylz:10`; the default is still 1. A level written with a leading zero is refused.
- The plugin and zpaq-std both refuse a sylz block that claims to be sylz's newer format (v3). Such a block can only come from a crafted archive, and syc 0.2.4 to 0.2.6, never released in zpaq-std, wrote one byte out of bounds on one.
- The format is the same (v2): ZPAQSYLZ does not change, and archives from 1.1.0 extract as before.

#### `-ma:lz6`: lz6 v1.6.12-pre

lz6's changes are in its newer "seq" engine. `-ma:lz6` writes lz6's portable profile, and its archives are byte for byte those of 1.1.0 at every level.

#### Downloads

As in 1.1.0: the full program, `extra-codecs.zip` (the plugin-only codecs, sylz, to put next to it) and `plugins.zip` (every codec as a plugin), per platform; `THIRD-PARTY-LICENSES.txt` (zxc and rapidhash added) and `SHA256SUMS.txt`.

#### Checked

- zxc's decoder in ZPAQL (4,804 bytes): 574 blocks (82 mixed files, levels 1 to 7) decode identically to the library, as frames of 512 KB and 2 MB blocks too; 600 damaged frames end in at most 0.03 s, never past the original size. In zpaq 7.15 it runs at 58–73 MB/s at level 3 and 27–33 MB/s at level 7 (with JIT).
- Linux, release binary: `-ma:zxc` at every level passes `a`, `t` and `x`, and zpaq 7.15 and zpaqfranz 65.4m extract it identically; the full program and the plugins download write byte-identical archives (zxc 3 and 7, sylz 3).
- sylz: the plugins are byte for byte those of syc's v0.2.7 release on all three platforms; `suite_sylz.sh` (levels 0, 1, 2, 3, 6, 10, with the plugin, without it and in zpaq 7.15): 8/8; a crafted sylz2 block marked as v3 is refused (31319) and the plugin never sees it; `-ma:sylz` archives written by 1.1.0 extract with 1.2.0, with and without the plugin.
- lz6: `-ma:lz6` at levels 0 to 15 writes byte for byte the archives of 1.1.0.
- Windows 7 x64 and x86, with the release binaries: `-ma:zxc:3`, `-ma:zxc:7`, `-ma:lz6:9` and `-m1`: 16/16 extractions identical, and archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz, 1.1.0 and 1.2.0; `-ma:sylz:0` and `:10` with the extra-codecs DLLs: 15/15, and without the DLL `a` stops with `00605!`.
- Full test battery:
  - every suite has 0 cases to review (`suite_ma_corre` 39/39 and `suite_ma_hostil` 29/29, both with zxc now);
  - golden archives: 0 unexpected failures;
  - `difftest` against 1.1.0: 0 divergences.

### [1.1.0] - 2026-10-18

A new experimental codec, `-ma:sylz`, and a new rule: codecs written in Rust or Free Pascal ship only as plugins, never inside the program.

#### `-ma:sylz` (experimental, plugin only)

[sylz](https://github.com/YadeWira/syc) is syc's fast LZ codec, written in Free Pascal with x86-64 assembler in its hot paths (format v2, syc v0.2.2, MIT). Levels 1 to 12, default 1.

- **It is a plugin**, `codecs/sylz.dll` or `codecs/sylz.so` next to the program, in both the full program and the plugins download. Without it, `-ma:sylz` stops with `00605!`.
- **Any zpaq opens its archives, plugin or not.** Every block carries ZPAQSYLZ, a decoder written in ZPAQL and generated from sylz's own token table: zpaq 7.15, zpaqfranz and zpaq-std without the plugin extract it, more slowly. With the plugin, zpaq-std decodes natively.
- **Damaged blocks end quickly.** The decoder never writes more than the block's original size, which zpaq-std stores in front of the block: a damaged block, even one crafted to expand, fails at once instead of writing gigabytes.
- **It is experimental:** zpaq-std says so (`00603!`) each time it is used, and you use it at your own risk. Its format may change in a later release; blocks are tagged with their format (`sylz2`), the native decoder is used only with a plugin of that same format, and archives already written stay readable through the decoder they carry.
- On 32-bit Windows, level 1 writes different bytes than on 64-bit systems (it hashes 4 bytes instead of 5). Every build reads every other's archives.

#### Rust and Free Pascal codecs: always plugins

From now on a codec written in Rust or Free Pascal is never linked into zpaq-std. The full program now also loads such codecs from `codecs/`, and `make fpc-plugins` builds the Free Pascal ones (sylz) with `fpc`; for Windows x86 it takes a cross `ppc386`, built from Debian's `fpc-source` without installing anything (see the wiki, Building). The plugins built here are byte for byte the ones in syc's own release.

#### Downloads

Per platform there are now three:

- `zpaq-std-v1.1.0-<platform>`: the full program, every C and C++ codec inside.
- `zpaq-std-v1.1.0-<platform>-extra-codecs.zip`: `codecs/` with the plugin-only codecs (today sylz), to unpack next to the full program.
- `zpaq-std-v1.1.0-<platform>-plugins.zip`: the small program and every codec as a plugin, sylz included.

Plus `THIRD-PARTY-LICENSES.txt` (sylz, MIT, added) and `SHA256SUMS.txt`.

#### Checked

- sylz's decoder in ZPAQL: 246 blocks (82 mixed files, levels 1, 6 and 12) decode identically to the plugin; 200 randomly damaged blocks end in at most 0.01 s; a crafted 1 MB block that would expand to 255 MB stops at the original size (0.03 s with JIT, 0.17 s without).
- Linux, with the release binary and the extra-codecs plugin: `-ma:sylz` at levels 1, 6 and 12 passes `t` and extracts identically with the plugin, with zpaq-std without the plugin, with zpaq 7.15, zpaqfranz 65.4m and 65.11; without the plugin, `a` stops with `00605!`; the full program with extra-codecs and the plugins download write byte-identical archives. New `test/testlab/suite_sylz.sh`, in the battery: 5/5.
- The sylz plugins in the downloads are byte for byte those of syc's v0.2.2 release, on all three platforms.
- Windows 7 x64 and x86, with the release binaries and the extra-codecs DLLs: `-ma:sylz:1` and `:12` compress; archives made on Windows and on Linux test and extract with x64, x86 and without the DLL (15/15 identical), and those made on Windows extract on Linux with zpaq 7.15, zpaqfranz and zpaq-std. Without the DLL, `a` stops with `00605!`. `-ma:bz2:9`, `-ma:zstd:19`, `-ma:lz5:9` and `-m1`: 16/16 extractions identical, and they extract on Linux with zpaq 7.15, zpaqfranz, 1.0.2 and 1.1.0.
- Full test battery:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against 1.0.2: 0 divergences.

### [1.0.2] - 2026-10-17

One fix for control-C, inherited from zpaqfranz 65.4m (ZF's BUG-022 and BUG-023, the part that pre63 did not cover).

#### Control-C after the archive was closed

At the end of an `add`, the archive was closed through the add's own copy of its handle, and the copy that the control-C handler uses kept pointing to the closed file. A control-C after that moment closed it a second time. With `backup` the moment is long: the MD5 of the new part is computed after the part is closed. glibc detects the second close only now and then, as `free(): double free detected`: in ZF's scripts, about one control-C in a hundred ended that way. The archive itself was not damaged, and the next `backup` ran.

Now exactly one side closes the archive: the add when it ends, or the handler. Both take it out of the shared handle atomically, and only the one that gets it closes it.

#### Checked

- Linux, control-C sent to `backup` the moment it prints "Creating MD5": 1.0.1 closes the archive a second time every time (AddressSanitizer: double-free in the handler), 1.0.2 never does, removes its `.pid`, and the next `backup` runs.
- Control-C at random moments during `a`: the archive is rolled back to the original byte for byte and passes `t`; with AddressSanitizer, 40 runs, no error.
- New `test/testlab/suite_sigint.sh`, in the battery from now on: 11/11 (1.0.1: 6/11, the five control-C during the MD5).
- Windows 7 x64 and x86, with the release binaries: `-ma:bz2:9`, `-ma:zstd:19`, `-ma:lz5:9` and `-m1`: `t` and `x` pass, all 16 extractions have identical sha256, and archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz, 1.0.1 and 1.0.2. A control-C cannot be sent to a Windows console over SSH, so control-C itself is still untested on Windows.
- Full test battery:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against 1.0.1: 0 divergences.

### [1.0.1] - 2026-10-17

Two library updates, `-ma:bz2` (experimental) to a newer bz2-ng and `-ma:lz5` to lz5-ex 1.5.3, and the licence notices that the Windows binaries were missing.

#### `-ma:bz2`: bz2-ng b2fbb2f

[bz2-ng](https://github.com/tfenne/bz2-ng) goes from commit 63987e0 to b2fbb2f (it has no release yet): a new decoder, encoder and block sorter. Inside zpaq-std, on 22 MB of mixed files with one thread, `-ma:bz2:9` extracts about 10% faster than in 1.0.0 and compresses about as fast; against `-ma:bzip2:9` it is about 2.4× as fast to compress and 2× as fast to extract, for the same size.

- The format is bzip2's, so the ZPAQL decoder (ZPAQBZ2) does not change: every zpaq extracts these archives as before, and `-ma:bz2` archives are byte for byte those of 1.0.0.
- bz2-ng now applies three patches of its own to libsais. The build applies them to a copy, as bz2-ng's CMake does, and checks the result against bz2-ng's SHA-256 sums.
- New in THIRD-PARTY-LICENSES.txt: sais-lite 2.4.1 (Yuta Mori, MIT), used by bz2-ng's sorter.

`-ma:bz2` stays **experimental** until bz2-ng has a release: zpaq-std says so (`00603!`) every time it is used, and you use it at your own risk. Archives already written stay readable, by zpaq-std and by any other zpaq.

#### `-ma:lz5`: lz5-ex 1.5.3

[lz5-ex 1.5.3](https://github.com/YadeWira/lz5-ex/releases/tag/v1.5.3) changes its `lz5` program and `lz5frame.c`, which zpaq-std does not bundle; `lz5.c` and `lz5hc.c` are those of 1.5.2. `-ma:lz5` archives are byte for byte those of 1.0.0.

#### Licences: the mingw-w64 runtime in the Windows binaries

The Windows binaries and plugin DLLs link the mingw-w64 runtime statically, and its notices were missing from THIRD-PARTY-LICENSES.txt: the CRT and libmingwex (ZPL-2.1), gdtoa (Lucent, David M. Gay), the printf family (Keith Marshall) and winpthreads (MIT, with `pthread.h` under BSD-3-Clause, Lockless Inc.). They are now its part 3. This applies to the binaries of every earlier release too. Reported by the maintainer of the zpaq-std GUI.

#### Checked

- Linux, with the release binary: `-ma:bz2` at levels 1, 2, 5 and 9 and `-ma:lz5` at 1, 9 and 15, `lz5f` and `lz5hc` write archives byte for byte identical to 1.0.0's; the `-ma:bz2` plugin writes the same archive as the full binary. An archive of 82 mixed files written with `-ma:bz2:9` extracts identically with zpaq 7.15, zpaqfranz 65.4m and 65.11.
- bz2-ng b2fbb2f, built as zpaq-std builds it: `codec_check` under AddressSanitizer, 840 blocks at levels 1, 5 and 9, 0 failures; its streams equal libbz2 1.0.8's on 736 of 738 file and level pairs, and the other two (an exactly periodic input at levels 1 and 2) are the case bz2-ng documents, decode identically, and are the same with the bz2-ng of 1.0.0.
- Windows 7 x64 and x86, with the release binaries: `-ma:bz2:1`, `-ma:bz2:9`, `-ma:lz5:9`, `-ma:lz5f` and `-m1`: `t` and `x` pass, all 20 extractions have identical sha256, and archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz, 1.0.0 and 1.0.1: 20/20.
- Full test battery:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against 1.0.0: 0 divergences.

### [1.0.0] - 2026-10-17

The first stable release of zpaq-std, after 64 pre-releases. It is the same program as 0.0.1-pre64, plus one fix for `-tar` inherited from zpaqfranz 65.4m (ZF's BUG-021).

zpaq-std is zpaqfranz 65.4m (its "open" build) with 20 bundled compression libraries behind `-ma:<codec>:<level>` (26 switches), no system dependencies, and every `-ma` block readable by any zpaq through its own ZPAQL decoder. It runs on Windows 7 or later (x86 and x64) and Linux x64. See the [README](https://github.com/YadeWira/zpaq-std#readme) and the [wiki](https://github.com/YadeWira/zpaq-std/wiki).

#### Version numbers

From now on versions are `MAJOR.MINOR.PATCH`: MAJOR for big changes in zpaq-std itself, MINOR for a small update of the zpaqfranz base or a small new feature, PATCH for bug fixes. The banner reads `zpaq-std v1.0.0 | zf v65.4m-...`, the zpaqfranz base underneath.

#### `-tar`: hard links across versions

A hard link group was decided inside each `add`, and the names that did not change were not written again. So:

- a new link to a file already in the archive was stored as the first name of the group, while the other names still linked to the old first name;
- deleting the first name left the other names linked to a name that is gone.

`x -tar -until N` then gave independent copies instead of hard links, for every version after the one where the group changed. The data were always right: only the links were lost. zpaqfranz 65.11 does the same.

Each `add` now checks every name of a group against the archive, and writes a new version of each name whose link changed: just the index, as for a `chown`, the data are not read again. The first name stays the archived one while it exists, so a new link writes only the new name; when the first name is deleted, the other names of the group are written again, linked to the new first name. The format does not change: zpaqfranz 65.4m and 65.11, and pre64, extract archives written by 1.0.0 with the right links.

#### Downloads

- `zpaq-std-v1.0.0-<platform>`: the full program, every codec inside.
- `zpaq-std-v1.0.0-<platform>-plugins.zip`: a small program and one plugin (DLL or .so) per codec in `codecs/`. Without a codec's plugin you cannot compress with it, but its blocks still extract through their ZPAQL decoder.
- `THIRD-PARTY-LICENSES.txt`: the licences of everything from other authors in these binaries; redistribute it with them.
- `SHA256SUMS.txt`. The builds are reproducible.

#### Checked

- Linux, with the release binary, ZF's BUG-021 script: every version of the archive extracts identical to the original (type, mode, size, mtime, content and hard link group of each entry); pre64 gave copies from the second version on. The archive written by 1.0.0 extracts with the right links with zpaqfranz 65.4m, zpaqfranz 65.11 and pre64, and with zpaq 7.15 (as copies, it has no `-tar`).
- `suite_tar.sh` now runs in the battery, with four versions of a hard link group (a link added, the first name deleted, a group left with one name): 7/7 (pre64: 4/7).
- Windows 7 x64 and x86, with the release binaries: `-ma:bz2:9`, `-ma:zstd:19`, `-m1` and `-ma:lzma:5`: `t` and `x` pass, all 16 extractions have identical sha256, and archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz, pre64 and 1.0.0: 16/16. Both banners read `zpaq-std v1.0.0`.
- Full test battery:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against pre64: 0 divergences.

### [0.0.1-pre64] - 2026-10-17

Two fixes for `k` (delete what is not in the archive), both inherited from zpaqfranz 65.4m (ZF's BUG-002 and BUG-003).

#### `k`

- **Without `-to`, `k` crashed** (segmentation fault). It now says that it needs `-to`, the folder to clean up, with an example (`95282!`), and returns 2.
- **A folder that cannot be removed made `k` loop for ever.** `k` removes folders pass after pass, inner ones first; one it could not remove (for instance inside a read-only folder) kept it going. It now stops when a pass removes nothing, names each folder left (`95283!`) and returns 1, as it already did for files.

#### Checked

- Linux, ZF's script, with the release binary: `k` without `-to` returns 2 with the message (pre63: 139, a crash); with a read-only folder, `k` returns 1 and names both folders it could not remove (pre63: still running after the timeout). A normal `k` still removes extra files and nested extra folders and leaves the rest.
- Windows 7 x64 and x86, with the release binaries:
  - `k` without `-to`: the message, return code 2; a normal `k`, with its captcha, removes an extra file and an extra nested folder and leaves the archived ones;
  - `-ma:bz2:9`, `-ma:zstd:19` and `-m1`: `t` and `x` pass, all 12 extractions have identical sha256, and archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz, pre63 and pre64: 12/12.
- Full test battery:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against pre63: 0 divergences.

### [0.0.1-pre63] - 2026-10-17

Control-C during `a` and `backup` stops cleanly again, and a backup that died no longer blocks its set. Both inherited from zpaqfranz 65.4m (ZF's BUG-022 and BUG-023).

#### Control-C during `a`

The control-C handler closed and truncated the archive while the writer thread could still be writing to it: now and then the program ended with `free(): invalid pointer` instead of a clean stop. The handler now stops new writes first and waits for the one in progress (at most about 3 seconds) before it closes anything; a second control-C during the clean-up is ignored. The rollback itself works as before.

#### Control-C during `backup`, and a stale `.pid`

- `backup` closed its `.pid` lock file twice on control-C: `double free`, and the `.pid` stayed behind, so every later `backup` and `testbackup` quit with "backup seems running" until the file was deleted by hand. It is closed once now, and removed.
- A backup that dies anyway (killed, a crash) also leaves its `.pid`. The `.pid` now says which process on which machine wrote it, and a `.pid` of this machine whose process is gone is dropped, with a message (`95281!`). A `.pid` of another machine, or one written by pre62 or older, still counts as a running backup, as before: mixing versions can only refuse a backup, never run over a live one.

#### Checked

- Linux, with the release binary:
  - control-C during `a`, ZF's script: 0 aborts in 60 runs; in 20 more, every rolled-back archive is the original byte for byte and passes `t`;
  - control-C during `backup`, ZF's script: 0 aborts in 10 runs, the `.pid` removed each time, and the next backup runs;
  - after `kill -9` during a backup, the next backup drops the stale `.pid` and runs.
- Before the release build, same source: control-C during `a`, 100 runs, 0 aborts (pre62: 1 of 40); control-C during `backup`, 10 runs, 0 aborts, `.pid` removed and the next backup runs (pre62: 7 of 10 aborted, the `.pid` stayed and the next backup was refused). After 30 control-C rollbacks the archive was the original byte for byte and passed `t`.
- `.pid` and versions: pre62 refuses a new-format `.pid` (as it refuses any); the new version refuses an old-format `.pid`, one of another machine and one of a running process, and drops one of a process that is gone (after `kill -9`, `backup` and `testbackup` go on).
- Windows 7 x64 and x86, with the release binaries:
  - `.pid`: two backups in a row, a `.pid` of a process that is gone on this machine is dropped, one of another machine still blocks, `testbackup` passes;
  - `-ma:bz2:9`, `-ma:zstd:19` and `-m1`: `t` and `x` pass, all 12 extractions have identical sha256, and archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz, pre62 and pre63: 12/12.
  - Control-C itself was not tested on Windows (it cannot be sent to a console program over SSH).
- Full test battery:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against pre62: 0 divergences.

### [0.0.1-pre62] - 2026-10-17

Three fixes for `-chunk` (multi-part archives with a size limit per part), all inherited from zpaqfranz 65.4m, found with ZF.

#### `-chunk`

- **Parts no larger than the limit.** A whole write buffer (up to 64 KB) was written before changing part, so every part could end up to 64 KB over the limit: 1,114,112 bytes with `-chunk 1MB`. A part now holds at most the limit, and with `-key` the 32-byte salt at the start of the first part counts towards it.
- **The last part is not deleted.** When the header of the transaction is written again in the first part, the part being written was left open instead of being closed. Its last bytes could stay unwritten, the check that removes an empty last part found it empty, and deleted it with the end of the archive inside. It showed with small parts; zpaqfranz 65.6 has the same fix.
- **A second version with `-key` extracts.** On Linux, a pattern without a folder (`a "part_???.zpaq" ...`) made the program look for the existing parts in the root folder instead of the current one. A second version did not see the first, and with `-key` its part was encrypted at the wrong position: it did not extract (`00966! UKONE`), with zpaq-std or zpaqfranz. The parts are now looked for in the current folder. Ported from zpaqfranz 65.6; ZF found the change by bisecting 65.5 to 65.6.

Archives written before still extract as they did; a two-version `-chunk -key` archive written by pre61 or older keeps its wrongly encrypted second version.

#### Checked

- `-chunk` on Linux, with the release binary: 1000, 7777, 100000 bytes and 1 MB, with and without `-key`, two versions in the current folder: every part at most the limit; without `-key`, the parts put together equal the same archive written without `-chunk`, byte for byte (fixed `-timestamp`); both versions extract with pre62 and with zpaqfranz 65.11.
- With the same source before the release build: also two versions in another folder, with and without `-key`; and a `-chunk -key` archive written by zpaqfranz 65.11 extracts with zpaq-std, and one written by zpaq-std with zpaqfranz 65.11.
- Windows 7 x64 and x86, with the release binaries:
  - `-chunk 100000`, two versions, with and without `-key`, in the current folder: both versions extract, every part at most 100000 bytes;
  - `-ma:bz2:9`, `-ma:zstd:19` and `-m1`: `t` and `x` pass, all 12 extractions have identical sha256, and archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz, pre61 and pre62: 12/12.
- Reproducible build: the Windows `.exe` files and the three plugin zips were built twice from the same source, with the same sha256.
- Full test battery:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against pre61: 0 divergences.

### [0.0.1-pre61] - 2026-10-16

The `-ma` codecs can now also come as plugins, like 7-Zip-zstd's codec DLLs: besides the usual binaries, every platform gets a zip with a smaller program and one plugin per codec. The usual self-contained binaries do not change: they write the same archives as pre60, byte for byte.

#### Codecs as plugins

- `zpaq-std-v0.0.1-pre61-<platform>-plugins.zip` holds `zpaq-std` (about 5 MB instead of 10) and `codecs/` with 20 plugins (`zstd.dll`, `brotli.dll`, `kanzi.dll`… or `.so` on Linux), plus `LICENSE` and `THIRD-PARTY-LICENSES.txt`. Unzip it and run `zpaq-std` from its folder.
- With a codec's plugin, everything is as in the full binary: the same archives, byte for byte, and a speed within a few percent.
- Without it, `-ma:<codec>` stops with `00605! -ma:<codec> needs its plugin`, and archives that already hold that codec's blocks still extract: every `-ma` block carries its own ZPAQL decoder, which runs instead (slower). `-m0` to `-m7`, `-ma:lz4` and `-ma:lzav` need no plugin.
- zpaq-std loads the plugins only from the `codecs` folder next to the executable, by absolute path, once at start-up: never from the current folder or the `PATH`. On Windows they import only `KERNEL32` and `msvcrt` and run on Windows 7, x64 and x86.
- `make plugins` builds them (after `make clean`); the interface is a few C functions, `compressors/plug/zs_codec.h`, described in [`compressors/plug/README.md`](https://github.com/YadeWira/zpaq-std/blob/main/compressors/plug/README.md). One plugin, `lz5`, serves `-ma:lz5`, `lz5hc` and `lz5f`.
- Inside the program every `-ma` codec now goes through this interface, also in the full binary; the archives do not change.

#### Documentation

- The README linked zpaq's page at an address that no longer exists; it points to mattmahoney.net/dc/zpaq.html, and counts 20 libraries and 26 `-ma` switches.

#### Checked

- Full binary (Linux, the release one): byte for byte the binary that passed the full battery (every suite 0 cases to review, golden archives 0 unexpected failures, `difftest` against pre60 0 divergences); with a fixed `-timestamp`, it writes the same archives as pre60 for 21 methods covering every codec.
- Plugins, against the full binary, for 20 methods (every codec): on Linux, from the release zip, 20/20 identical archives that extract correctly; on Windows x64 and x86 (under Wine, against the pre60 `.exe`) 21/21. Without each plugin, compressing stops with 00605 and extracting through ZPAQL gives the original files (21/21, Linux).
- Windows 7 x64 and x86:
  - full binaries: `-ma:bz2:9`, `-ma:zstd:19`, `-ma:kanzi:5` and `-m1`; `t` and `x` pass, all 16 extractions have identical sha256, and archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz, pre60 and pre61: 16/16;
  - the release plugin zips, unzipped: `-ma:zstd`, `brotli`, `kanzi`, `bsc`, `ppmd`, `lz5hc`, `bz2`, `uflzma2`, `flzma2`, `lzh` and `bzip3` compress, test and extract correctly; without `codecs`, 00605, and a zstd archive still extracts.

### [0.0.1-pre60] - 2026-10-16

zpaq-std gets a version of its own: **v0.0.1** (still a pre-release). A new experimental codec, `-ma:bz2`, compresses bzip2 streams with bz2-ng, about twice as fast as `-ma:bzip2`. The licence and credit files are corrected, and the built-in help documents `-ma` where it is looked for.

#### Version 0.0.1

The version line was zpaqfranz's: `zpaq-std-open v65.4m-JIT67,...,(2026-09-24)`, with the date of zpaqfranz 65.3y. It is now

```
zpaq-std v0.0.1 | zf v65.4m-JIT67,-L,HW SHA1/2,4,(2026-10-16)
```

zpaq-std's own version, the zpaqfranz version it is based on (`zf`), and zpaq-std's release date. Programs that recognise the old `zpaq-std-open ` prefix need updating; the new line starts with `zpaq-std v` and a digit. Releases are tagged `v0.0.1-preN` until the first stable one.

#### `-ma:bz2` (experimental): bzip2 with bz2-ng

- [bz2-ng](https://github.com/tfenne/bz2-ng) rewrites libbz2 1.0.8's encoder and decoder and keeps its format and its API. `-ma:bz2` uses it; `-ma:bzip2` keeps libbz2 1.0.8. Levels 1 to 9 as bzip2, default 9.
- It writes the same bytes as libbz2 (checked on every level), so the compression ratio is the same. Inside zpaq-std, with one thread on 52 MB, it compresses about 2 times as fast as `-ma:bzip2` and extracts about 1.5 times as fast.
- Its blocks carry their own decoder, **ZPAQBZ2** (ZPAQBZIP2 with one instruction more, to give it an identity of its own): zpaq 7.15, zpaqfranz and older zpaq-std versions extract them.
- Experimental because bz2-ng has no release yet: zpaq-std bundles commit 63987e0, unmodified. Archives already written stay readable whatever happens to it.

#### Licences and credits

zpaq-std's first commit had renamed "zpaqfranz" to "zpaq-std" everywhere, also in text that belongs to zpaqfranz:

- a quoted request of Franco Corbelli to Igor Pavlov, in the credits inside `zpaq-std.cpp` (and `THIRD-PARTY-LICENSES.txt`), named the wrong fork; it reads as he wrote it again;
- `LICENSE` described Franco Corbelli's copyright as "the original zpaq-std codebase"; it is zpaqfranz's;
- `COPYING` called zpaq-std a fork of zpaq 7.15 and linked a repository that does not exist; it now says what zpaq-std is forked from, points to `THIRD-PARTY-LICENSES.txt`, and lists three entries (libfuse, WinFsp, LZAV) that `zpaq-std.cpp` already credited;
- `CONTRIBUTORS` is rewritten: it named a "zpaq-std" by Franco Corbelli that does not exist, gave the wrong authors for LZ5 and Snappy and the wrong licence for LZHAM, and missed half of the bundled compressors;
- the part of the changelog that is zpaqfranz's own (63.3b and older) is zpaqfranz's text again, with its links to github.com/fcorbelli/zpaqfranz;
- the Makefile's download targets and the man page pointed to addresses that never held zpaq-std.

#### Built-in help

- `-ma` was documented only in `h voodoo`. It is now in `h main` and `h a` too, with examples; `h voodoo` keeps the list of every codec and level.
- `-popgui` (legacy name `-innosetup`) is in `h a` on Windows.
- Examples that ran the program as `zpaqfranz` run `zpaq-std`, and descriptions that called this program zpaqfranz name zpaq-std. What describes zpaqfranz's formats and history stays.

#### Checked

- `-ma:bz2`:
  - bz2-ng writes the same bytes as zpaq-std's libbz2 1.0.8 on 81 files at every level from 1 to 9, including all-zero and periodic blocks, and each library decodes the other's output;
  - [codec_check](https://github.com/YadeWira/zpaq-std/tree/main/tools/codec_check) under AddressSanitizer and UndefinedBehaviorSanitizer: 3,294 blocks at the 9 levels, damaged copies included, 0 failures;
  - with the release binary, levels 1, 5 and 9 extract identically with zpaq 7.15 and pre59 (both run ZPAQBZ2) and with pre60.
- Windows 7 x64 and x86, with the release binaries: `-ma:bz2` 1 and 9, `-ma:bzip2:9`, `-m1`, `-ma:zstd:19` and `-ma:uflzma2:11`; `t` and `x` pass, all 24 extractions have identical sha256, and archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz, pre59 and pre60: 24/24. The new version line and the `-ma` and `-popgui` lines of `h a` show on both.
- Full test battery, with `-ma:bz2` added to its round-trip suites:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against pre59: 0 divergences.
- `THIRD-PARTY-LICENSES.txt`, attached, adds bz2-ng (and its bzip2, libdeflate and libsais parts) and has the corrected quote.

### [65.4m-pre59] - 2026-10-14

Two fixes for `-to` when adding on Windows, both inherited from zpaqfranz, and one for
a debug message. Archives and compressed bytes do not change.

#### `-to` on Windows: a folder with a trailing slash, and a different case

- A folder given with a trailing slash, as in `a arc.zpaq C:/x/folder/ -to folder/`,
  was scanned as `folder/*`: its contents only. The folder entry itself was not
  stored, and an empty folder added nothing at all (`QUIT: total size,file/folder
  count == zero`). On Linux, and on Windows without the slash, the folder is stored
  too. Now one trailing slash is dropped on Windows as well, except on a root
  (`C:/`, `//?/C:/`, `//server/share/`), where the name without it means something
  else.
- A folder written with a different case than on disk, as in
  `a arc.zpaq C:/x/DOCS -to DOCS` for a folder called `Docs`: the files were
  selected, since Windows paths are not case sensitive, but `-to` was not applied
  and they were stored with their full path. `-to` now matches the same way the
  selection does.
- Wildcards (`folder/*`), double slashes (`folder//`) and roots behave as before.
- Reported by the zpaq-std GUI; both confirmed in zpaqfranz 65.11.

#### `-debug3` printed garbage in message 00228

With `-debug3`, message `00228` printed a file name that is only filled with
`-debug4`: uninitialised bytes, different on every run, and a read that could run
past the buffer. It now prints an empty name.

#### For codec authors

`tools/codec_check/codec_check.h` declares its functions `extern "C"`, so an adapter
can be written in C++.

#### Checked

- `-to` on Windows 10 and Windows 7 (x64 and x86), pre58 against pre59: a folder
  with a trailing slash, an empty folder with a trailing slash, a different case,
  no slash; pre59 stores the folder entry and applies `-to` in every case, and the
  control without a slash is unchanged. Wildcards, double slashes and a drive root
  (`subst`) give the same entries as pre58 on Windows 10.
- `00228` with `-debug3` and `-key`: two runs print the same line (pre58 printed
  different bytes each time).
- Windows 7 x64 and x86, with the release binaries: `-m1`, `-m5`, `-ma:zstd:19` and
  `-ma:uflzma2:11`; `t` and `x` pass, all 16 extractions have identical sha256, and
  archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz, pre58 and
  pre59: 16/16.
- Full test battery:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against pre58: 0 divergences.

### [65.4m-pre58] - 2026-10-09

#### lz5-ex 1.5.2

- `-ma:lz5`, `lz5hc` and `lz5f` move from lz5-ex commit 5541227 (pre56 and pre57) to
  [lz5-ex 1.5.2](https://github.com/YadeWira/lz5-ex/releases/tag/v1.5.2). Same block
  format and the same ZPAQLZ5 decoder; pre57 and older versions extract the new
  blocks.
- Fixed in the decoder, which zpaq-std uses natively:
  - it checked match offsets by comparing pointers, which wraps around with an
    output buffer at a low address and could read outside its buffers (LZ5 1.5,
    in zpaq-std up to pre55, has the same defect);
  - it could read past the end of its input in more cases (literals near the end,
    one-byte and empty inputs).
- Level 0 could write up to 3 bytes past a tight output buffer; zpaq-std passes a
  buffer the size of the block's original data, so it was not affected.
- Measured on 96 MB (text, executable, image, audio, incompressible, mixed),
  against pre57:
  - `-ma:lz5` with its default level 9 writes the same bytes and compresses about
    9% faster; `lz5hc` 3, 4, 5 and 11 compress 11-21% faster;
  - `lz5f` and `lz5hc` 4, 6 to 10 and 12 to 15 write the same bytes;
  - `lz5hc` 1, 2, 3, 5 and 11 write blocks 0.07-1.1% larger (up to 3.2% on one
    file at level 1); against LZ5 1.5 (pre55) they stay within 0.2% or smaller;
  - extraction runs at the same speed.

#### The LZMA2 decoders reject one more kind of corrupt chunk

- The maintainer of ultra-fast-lzma2 found, with a differential fuzzer, a corrupt
  stream on which the decoders of `-ma:flzma2` and `-ma:uflzma2` disagreed: an LZMA
  chunk that declares more packed bytes than its data uses. The one-shot decoder,
  the one zpaq-std uses, returned the data up to that chunk as valid, while the
  multi-threaded stream decoder read on. Such a chunk is now rejected as corrupt, as
  the LZMA SDK does.
- `-ma:uflzma2` moves to ultra-fast-lzma2
  [1.6.2](https://github.com/YadeWira/ultra-fast-lzma2/releases/tag/v1.6.2);
  `-ma:flzma2` gets the same fix in its fast-lzma2 1.0.1 patch, backported by
  ultra-fast-lzma2's maintainer (`compressors/fl2/PATCHES`).
- Only the decoders change: compressed bytes are the same. In zpaq-std the block
  header also records the original size, which the decoded size must match.

#### `-ma:uflzma2` is no longer experimental

- ultra-fast-lzma2 had its stability release (1.6.1, in pre57), and its blocks have
  been byte-identical since 1.5.1, where it entered zpaq-std. The warning
  `00603! uflzma2 is EXPERIMENTAL` is gone, and the README lists it with the stable
  codecs. `-ma:lz6` stays experimental.

#### For codec authors: `tools/codec_check` and a proposal form

- `tools/codec_check` runs the checks zpaq-std makes before bundling a compressor,
  so that its author can run them first: round trips from exact-size buffers,
  determinism, output caps and a few hundred damaged copies of every block, under
  AddressSanitizer and UndefinedBehaviorSanitizer. The author fills in a small
  adapter; `examples/adapter_lz5.c` is a complete one. lz5-ex 1.5.2 passes it, and
  it catches the decoder over-read of LZ5 1.5.
- A "Propose a compressor" issue form, and the wiki page
  [Adding a compressor](https://github.com/YadeWira/zpaq-std/wiki/Adding-a-compressor)
  now says what is required, what helps, what happens when a bug is found, and when
  an experimental codec becomes stable.

#### Checked

- lz5-ex 1.5.2:
  - its six library files are identical to tag v1.5.2 (commit 1bcccdd) on GitHub;
  - 180 combinations (`lz5f` and `lz5hc` at levels 1 to 15, six inputs) extract
    identically with zpaq 7.15 (ZPAQLZ5) and natively;
  - pre57 extracts the new blocks;
  - 1,200 damaged blocks, decoded natively under AddressSanitizer: every one
    reported, no memory error; zpaq 7.15 handled all of them too;
  - compression and decompression with buffers of the exact size, under
    AddressSanitizer and UndefinedBehaviorSanitizer: clean.
- LZMA2 decoders:
  - seven reproducer streams (the three new ones and the four of pre57), against
    zpaq-std's own copies of both libraries, with AddressSanitizer and
    UndefinedBehaviorSanitizer and with the assembler decoder: "Corrupted block
    detected" in every build; before, the three new ones decoded as "ok";
  - same bytes as pre57, extracted by pre58, by pre57 and by zpaq 7.15:
    `-ma:flzma2` levels 1 to 10 on six inputs, plus `-m5` blocks: 66/66;
    `-ma:uflzma2` levels 1 to 11 on six inputs: 66/66.
  - 900 damaged `flzma2` and `uflzma2` blocks, decoded natively under
    AddressSanitizer: every one reported, no memory error.
- `suite_ma_hostil` 25/25 under AddressSanitizer.
- Windows 7 x64 and x86, with the release binaries:
  - `-ma:lz5hc` 1, 3, 4 and 11, `-ma:lz5:9` (also with `-m5`), `-ma:uflzma2:11` and
    `-ma:flzma2:10`;
  - `t` and `x` pass, and all 32 extractions have identical sha256;
  - archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz, pre57 and
    pre58: 32/32.
- Full test battery:
  - every suite has 0 cases to review;
  - golden archives: 0 unexpected failures;
  - `difftest` against pre57: 0 divergences.

### [65.4m-pre57] - 2026-10-08

#### Fixed: the LZMA2 decoders of `-ma:flzma2` and `-ma:uflzma2` accepted two kinds of corrupt chunks

zpaq-std decodes these blocks natively, with fast-lzma2 1.0.1 and ultra-fast-lzma2.
Both decoders had two defects, which ultra-fast-lzma2's maintainer found in a
stability campaign:
- a corrupt LZMA chunk could make the decoder read up to 20 bytes past the end of
  its input;
- a chunk without properties after a dictionary reset was accepted, leaving `pb`
  uninitialized. The C decoder then shifted by out-of-range amounts, and the
  assembler decoder of ultra-fast-lzma2, the one the x86_64 builds use, crashed
  (SIGSEGV).

Both kinds of chunk are now rejected as corrupt, as the LZMA SDK does:
- `-ma:uflzma2` moves to ultra-fast-lzma2 **1.6.1**, its stability release;
- `-ma:flzma2` keeps fast-lzma2 1.0.1 with a patch to its decoder, backported by
  ultra-fast-lzma2's maintainer (`compressors/fl2/PATCHES`).

Compressed bytes do not change, so archives written before and after are the same.
Random damage to `-ma:flzma2` and `-ma:uflzma2` archives was always detected
before too; these two defects need a deliberately crafted stream.

#### Checked

- The reproducers (four LZMA2 streams) against zpaq-std's own copies of both
  libraries, with AddressSanitizer and UndefinedBehaviorSanitizer and with the
  assembler decoder:
  - before: heap-buffer-overflow, "shift exponent 190" and SIGSEGV;
  - now: "Corrupted block detected" in every build.
- Same bytes as pre56, extracted by this build, by pre56 and by zpaq 7.15:
  - `-ma:flzma2` levels 1 to 10 on six inputs, plus `-m5` blocks (66/66);
  - `-ma:uflzma2` levels 1 to 11 on six inputs (66/66).
- 900 damaged `flzma2` and `uflzma2` blocks, decoded natively under
  AddressSanitizer: every one reported, no memory error; `suite_ma_hostil` 25/25
  under AddressSanitizer.
- Windows 7 x64 and x86, with the release binaries: `-ma:flzma2`, `uflzma2` and
  `lz5`, also with `-m5`; `t` and `x` pass, all 28 extractions with identical
  sha256; archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz,
  pre56 and pre57 (28/28).
- Full test battery: every suite has 0 cases to review; golden archives: 0
  unexpected failures; `difftest` against pre56: 0 divergences.

### [65.4m-pre56] - 2026-10-02

#### `-ma:lz5` uses lz5-ex instead of LZ5 1.5

- [lz5-ex](https://github.com/YadeWira/lz5-ex) (commit 5541227) is a maintained fork
  of LZ5 1.5 with the same block format. The ZPAQLZ5 decoder that every `-ma:lz5`
  block carries does not change, so archives from before and after extract with
  both versions and with any zpaq.
- Measured on 96 MB (text, executable, image, audio, incompressible, mixed):
  - `lz5hc` levels 1 to 11, and `-ma:lz5` with its default level 9, write blocks
    0.1-1.2% smaller;
  - `lz5f`, `-ma:lz5:1` to `:4` and `lz5hc` 12 to 15 write the same bytes as
    before;
  - level 15 compresses about 5% slower; the other levels measured, and
    extraction, run at the same speed.
- Two out-of-bounds reads in LZ5 1.5 are gone. `LZ5_decompress_safe` could read
  1-2 bytes past the end of its input, and the HC match finder 1 byte past the end
  of the data. Neither showed in zpaq-std, whose buffers have spare capacity, but
  AddressSanitizer finds both in LZ5 1.5 with buffers of the exact size.

#### ultra-fast-lzma2 1.6.0

- `-ma:uflzma2` moves from 1.5.1 to 1.6.0. The codec itself (encoder, match finder,
  LZMA2 decoder, assembler) did not change and the blocks are byte-identical; 1.6.0
  adds .xz streaming features that zpaq-std does not use.

#### Checked

- lz5-ex:
  - its six library files are identical to commit 5541227 on GitHub;
  - 180 combinations (`lz5f` and `lz5hc` at levels 1 to 15, six inputs) extract
    identically with zpaq 7.15 (ZPAQLZ5) and natively;
  - pre55 extracts the new blocks;
  - 1,200 damaged blocks, natively under AddressSanitizer: every one reported or
    harmless, no memory error, hang or silent corruption; zpaq 7.15 handled all
    of them too;
  - the exact-size buffer test: clean, also with `LZ5_compressBound` as the
    output limit, which overflowed in LZ5 1.5.
- ultra-fast-lzma2 1.6.0: levels 1 to 11 on the six inputs, byte-identical to 1.5.1
  (66/66) and extracted by zpaq 7.15 and natively.
- Windows 7 x64 and x86, with the release binaries: `-ma:lz5`, `lz5hc`, `lz5f` and
  `uflzma2` (also with `-m5`); `t` and `x` pass, all 28 extractions with identical
  sha256; archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz,
  pre55 and pre56 (28/28).
- Full test battery: every suite has 0 cases to review; `suite_ma_hostil` 25/25;
  golden archives: 0 unexpected failures; `difftest` against pre55: the only
  differences are `-ma:lz5` blocks (new bytes), each version reading the other's.

### [65.4m-pre55] - 2026-10-01

#### Fixed: `-to` was ignored when a file argument had wildcards

- zpaq maps a name to its `-to` destination by replacing the file argument as a
  literal prefix. A pattern such as `dir/carpeta/*` or `C:\dir\carpeta\*.txt` is
  never a literal prefix of the names it matches, so `-to` was silently skipped.
  This comes from zpaq 7.15 and zpaqfranz:
  - `a archive "dir/carpeta/*" -to carpeta/` stored the full path instead of
    `carpeta/...`, with no warning;
  - `x archive "dir/data/*" -to restore/` extracted to the stored path instead of
    `restore/`. With `-force` it **overwrote the original files**.
- Now, when an argument has `*` or `?` and a name matches the pattern, the literal
  part of the pattern (up to the last `/` before the first wildcard) is replaced
  by the `-to` destination, with a `/` between them. Without wildcards, or without
  `-to`, nothing changes.

  | command | before | now |
  |---|---|---|
  | `a "dir/carpeta/*" -to carpeta/` | full path | `carpeta/a.txt`, `carpeta/sub/b.txt` |
  | `a "dir/carpeta/*.txt" -to x/` | full path | `x/a.txt` |
  | `x "data/*" -to restore/ -force` | overwrote the originals | extracts to `restore/` |

- zpaqfranz 65.6i and later refuse that `x` command with `71386!` instead; `a`
  still ignores `-to` there.

#### Checked

- Linux, and Windows 7 x64 and x86: with `\` and `/` and with the pattern in a
  different case from the folder on disk.
- Five new cases in `suite_glob`: four fail with pre54 and all pass now.
- Full test battery: every suite has 0 cases to review; golden archives: 0
  unexpected failures; `difftest` against pre54: 0 divergences.

### [65.4m-pre54] - 2026-10-01

#### Fixed: damaged kanzi archives could take minutes to fail in other zpaqs

- Every `-ma:kanzi` block carries its own ZPAQL decoder, so any zpaq can extract
  it. Fuzzing that path with zpaq 7.15 (1,350 archives with flipped bits in the
  block data, 150 per level) gave 296 extractions that ran past 2 minutes instead of
  reporting the damage: 57 to 119 of 150 at levels 3, 4 and 5, one at level 2.
- The cause was loops whose count comes from the block. With damaged data the count
  could start at 0, so the loop ran about 4 billion times before the checksum
  caught the result:
  - TEXT copied a dictionary entry of length 0;
  - TEXT's static dictionary hashed an empty word when damage left fewer than
    1024 words;
  - UTF read a length from outside its table;
  - DNA read an alphabet size of 0;
  - Huffman accepted a code length above 12 and filled its table about 2 billion
    times. That is now an error, as in kanzi.
- New blocks carry new decoders with those loops guarded: **ZPAQKANZI1B** (levels
  1–2), **ZPAQKANZI3B** (3–4), **ZPAQKANZI5C** (5–6), **ZPAQKANZI7B** (7) and
  **ZPAQKANZI8B** (8–9). Intact data never made any of those counts 0, so they
  decode exactly what the previous decoders do, which stay frozen and recognised
  for the archives that already carry them.
- zpaq-std itself was not affected: it decodes kanzi natively and reported the same
  damaged archives at once.

#### `-ma:kanzi` is no longer experimental

- kanzi stays pinned at 2.6.0. Its levels 1 to 9 are kanzi's own, and every
  block carries a decoder that any zpaq can run, so the warning
  `00603! kanzi is EXPERIMENTAL` is gone.

#### Checked

- Fuzzing the new decoders with zpaq 7.15: 2,700 archives, 300 per level, now
  flipping bits anywhere in the block data, including the header and the static
  dictionary. Every one either reported the damage or extracted correctly (21 flips
  had no effect). 0 extractions over 2 minutes, 0 crashes, 0 wrong output
  without an error.
- With intact data, the new decoders on the streams that checked the old ones, with
  zpaqd 7.15: 118 at levels 1–2, 210 at 3–4, 210 at 5–6, 114 at 7, 222 at 8–9. All
  identical to the input, except two at levels 5–6 that a test-name collision makes
  fail with the old decoder too.
- Large blocks: six inputs of about 70 MB at levels 1 to 9, with default and `-m5`
  blocks, extracted by zpaq 7.15 and by zpaq-std: 108/108 identical.
- Windows 7 x64 and x86, with the release binaries: kanzi levels 1 to 9 and 9 with
  `-m5`; `t` and `x` pass on everything, all 40 extractions with identical sha256.
  Archives made on Windows extract on Linux with zpaq 7.15, zpaqfranz, pre53 and
  pre54 (40/40). pre53 reads pre54 archives by running the decoder in the block.
- Full test battery: every suite has 0 cases to review; `suite_ma_hostil` 25/25;
  golden archives: 0 unexpected failures; `difftest` against pre53: 0 divergences.

### [65.4m-pre53] - 2026-10-01

#### The 32-bit Windows build compresses again

- From 64.7g-pre15 to pre52 the x86 build was extract-only: `a` stopped with
  `65000: compression is not supported on the 32-bit build`. It creates and updates
  archives again, with every method.
- Two limits keep it inside a 32-bit address space:
  - it compresses with **at most 2 threads**, also when `-t` asks for more
    (`65000: 32-bit build: compressing with 2 threads`);
  - the `.exe` is now **large-address-aware**, so on 64-bit Windows it gets 4 GB of
    address space instead of 2.
- The measured worst case per thread is about 1.2 GB (`-ma:lz5:15`), then
  `-ma:kanzi:9` with 64 MB blocks and `-m5`. Of the reasons for the old limit,
  `-pc` is gone since pre14 and the prefetch pool already had a smaller cap on
  32 bits.
- Checked on Windows 7 with the 32-bit build, on 118 MB of data (two 63 MB blocks
  in flight with `-m5`): `-m1` to `-m5` and 25 `-ma` codecs at their top levels,
  each with default and `-m5` blocks, extracted again by the same build and
  identical by sha256. The heaviest seven ran again limited to 2 GB of address
  space, as on 32-bit Windows, with the same result.

#### Fixed: running out of memory while decoding kanzi was reported as bad data

- When kanzi's native decoder ran out of memory, zpaq-std said `31319 kanzi
  decompression failed` and skipped the block. It happened on the 32-bit build
  with 2 GB of address space, decoding two `-ma:kanzi:9` blocks of 64 MB at once.
- Now it is treated as out of memory: the block goes back to the queue and another
  thread decodes it once memory is free, as zpaq-std already did for its own
  blocks. The archive was never damaged.

### [65.4m-pre52] - 2026-10-01

#### `-ma:kanzi`: levels 8 and 9, the last ones

- **`-ma:kanzi:8`** (EXE + RLT + TEXT + UTF + DNA, TPAQ) and **`-ma:kanzi:9`** (the same
  with TPAQX): exactly kanzi's own levels 8 and 9. All of kanzi's levels, 1 to 9, are
  available now, and every one opens in any zpaq.
- On 10 MB of English text (dickens) they give 21.8% and 21.3%; in the same run level
  7 gives 22.1%, and zpaq's `-m5` 20.6% while taking about 10 times longer to
  compress.
- Their blocks carry a new ZPAQL decoder, **ZPAQKANZI8**, for both levels. It
  decodes TPAQ, kanzi's PAQ8-style context-mixing coder: bit histories in hashed
  context slots (orders 0 to 3, a sparse context and a word/record context, plus one
  more for TPAQX), a match model, a neural mixer of 8 inputs and one or two adaptive
  probability maps. It also decodes RLT, EXE, TEXT, UTF and DNA, every block type and
  every combination of skipped transforms.
- **Slow and large in other zpaqs.** zpaq 7.15 decodes them at about 1 MB/s with
  JIT. A 16 MB block needs about 400 MB of memory at level 8 and 1.5 GB at level 9,
  because TPAQ sizes its tables from the block and TPAQX makes them 4 times larger.
  zpaq-std decodes natively.
- Written from a Python reference that was checked against kanzi's decoder, then
  verified with zpaq 7.15 on 222 streams: 99 inputs x levels 8 and 9, plus 24 blocks
  rebuilt to exercise other combinations of skipped transforms, all checked with
  kanzi's own decoder.

### [65.4m-pre51] - 2026-10-01

#### `-ma:kanzi`: level 7

- **`-ma:kanzi:7`** (LZP + TEXT + UTF + BWT + LZP, CM): exactly kanzi's own level 7.
  On 10 MB of English text (dickens) it gives 22.1%; in the same run level 6 gives
  22.5% and level 5 23.7%. Levels 1 to 7 are all available now; 8-9 still say so
  (`00605`) and use 7.
- Its blocks carry a new ZPAQL decoder, **ZPAQKANZI7**, so they open in any zpaq. It
  decodes CM (kanzi's binary context-mixing coder: order-0 and order-1 counters with
  a run flag and an adaptive probability map, behind the 56-bit binary arithmetic
  decoder), LZP, BWT, UTF and TEXT, every block type and every combination of skipped
  transforms. In zpaq 7.15 it runs at 4-7 MB/s with JIT; zpaq-std decodes natively.
- Written from a Python reference that was checked against kanzi's decoder (99
  streams), then verified with zpaq 7.15 on 114 streams: 99 inputs, among them an
  18 MB block, plus 15 blocks rebuilt to exercise other combinations of skipped
  transforms, all checked with kanzi's own decoder.

#### Fixed: `-ma:kanzi` levels 5 and 6 with blocks over 16 MB

- With a method that makes blocks larger than 16 MB (`-m5` makes 64 MB blocks), a
  `-ma:kanzi:5` or `-ma:kanzi:6` archive could not be extracted by another zpaq:
  zpaq 7.15 stopped with a checksum failure. zpaq-std always extracted it (it decodes
  natively), and with the default method blocks stay under 16 MB, so the default case
  was not affected.
- The cause was in ZPAQKANZI5 (since pre48): its BWT inverse packs a position and a
  byte into one 32-bit word, which only holds 2^24 positions.
- Levels 5 and 6 now write a new decoder, **ZPAQKANZI5B**: ZPAQKANZI5 with the BWT
  inverse of ZPAQKANZI7, which keeps the position alone and rebuilds the bytes from
  the first column. ZPAQKANZI5 stays frozen and recognised, so archives written since
  pre48 keep extracting in zpaq-std as before; blocks over 16 MB written by pre48-pre50
  still open only in zpaq-std.
- Verified with zpaq 7.15 on 212 streams, blocks of 18 and 20 MB among them, and
  `-m5` archives of 63 MB blocks at levels 5, 6 and 7, all identical.

#### `-catpaqmode`: real progress, once a second

- `-catpaqmode` (the telemetry for a GUI: `@SPK@EXT@` / `@SPK@PRG@` lines) printed
  about one line per run. Its numbers came from the console progress, which moves
  only when a file is read (`a`) or when a whole block is done (`x`, `t`).
- A ticker now prints one line a second:
  - for `a`, from what has really been compressed, as the `-innosetup` window does;
  - for `x` and `t`, from how far each block's decoding has got, out of what the
    blocks to decode hold.
  The percentage never goes back, and nothing is printed below 1,000,000 bytes done.
- The `@DEC@DEC@` line is now `@SPK@DEC@`, as documented. Its total is the archive
  size, and its time field no longer reads an uninitialised clock (it printed huge
  negative numbers).

### [65.4m-pre50] - 2026-10-01

#### `-ma:kanzi`: levels 3 and 4

- **`-ma:kanzi:3`** (TEXT + UTF + PACK + MM + LZX, Huffman) and **`-ma:kanzi:4`** (TEXT +
  UTF + EXE + PACK + MM + ROLZ, no entropy coder): exactly kanzi's own levels 3 and 4.
  On 10 MB of English text (dickens) they give 30.8% and 27.4%; in the same run level
  2 gives 38.9% and level 5 23.7%. Levels 1 to 6 are all available now; 7-9 still say
  so (`00605`) and use 6.
- Their blocks carry a new ZPAQL decoder, **ZPAQKANZI3**, so they open in any zpaq.
  ZPAQKANZI and ZPAQKANZI5 are untouched. The block is the same as for levels 5-6,
  with kanzi's static dictionary as a data prefix.
- ZPAQKANZI3 decodes:
  - TEXT (kanzi's word dictionary), UTF, PACK (the alias codec) and LZX;
  - MM (kanzi's FSD codec): delta and xor, plain and bucketed;
  - EXE: the x86 and ARM64 branch filters;
  - ROLZ (ROLZCodec1): match length 3, 4 or 7, both kinds of keys, literals with
    order-0 or order-1 ANS, and 16 MB chunks;
  - every block type and every combination of skipped transforms.
- It runs at 13-39 MB/s with JIT in zpaq 7.15. Memory in another zpaq for a 16 MB
  block: about 96 MB for level 3 (M 64 MB + H 32 MB) and 160 MB for level 4 (M 128
  MB + H 32 MB). zpaq-std decodes natively.
- Written from a Python reference that was checked against kanzi's decoder (198
  streams), then verified with zpaq 7.15 on 210 streams: 99 inputs x 2 levels, plus 12
  blocks rebuilt to exercise other combinations of skipped transforms and FSD's xor
  modes, which kanzi's encoder never writes, all checked with kanzi's own decoder.

### [65.4m-pre49] - 2026-10-01

#### The old `-ma` format is no longer read

- Before the ZPAQL decoders, `-ma` blocks carried no decoder: zpaq-std's own
  post-processing type 2 and a `zpaqstd-ma:` tag, readable only by zpaq-std. Every
  codec wrote that up to pre23, and some until they became portable (bsc, lzh and ppmd
  until pre40–pre42). zpaq-std now stops on them with
  `31320 old -ma block format, no longer supported`; zpaq-std pre48 or older still
  reads them.
- The code that read them is gone: 17 tag readers and 16 native decode paths.
- The last path that could still write that format is gone too: a Lizard block too
  large for its ZPAQL decoder's memory now stays a native zpaq block.
- Archives with ZPAQL decoders (`zpaqstd-ma2:`) and native ones are not affected.
- Test lab: the golden archives that hold old-format `-ma` blocks are now expected
  failures. All 145 stop with 31320, and every native golden archive passes.

### [65.4m-pre48] - 2026-10-01

#### `-ma:kanzi`: levels 5 and 6

- **`-ma:kanzi:5`** (TEXT + UTF + BWT + RANK + ZRLT, ANS0) and **`-ma:kanzi:6`** (TEXT +
  UTF + BWT + SRT + ZRLT, FPAQ): exactly kanzi's own levels 5 and 6, its English word
  dictionary (TEXT) and UTF-8 alias transform included. On 10 MB of English text
  (dickens) they give 23.4% and 22.3%; level 2 gives 38.7%. Levels 3, 4 and 7-9 still
  say so (`00605`) and use the nearest available one.
- Their blocks carry a new ZPAQL decoder, **ZPAQKANZI5**, so they open in any zpaq.
  Levels 1-2 keep ZPAQKANZI, untouched.
- ZPAQKANZI5 decodes:
  - both variants of kanzi's TEXT transform: the 1024-word static dictionary, which
    travels as a 5,487-byte data prefix in each block, plus the dynamic dictionary,
    rebuilt with kanzi's hash, its slot handling and its expansions;
  - UTF, BWT (with its chunk indexes), RANK, SRT and ZRLT;
  - order-0 rANS with 4 states, and FPAQ with its 56-bit range coder;
  - every block type and every combination of skipped transforms.
- It runs at 2.6-12 MB/s with JIT in other tools. Memory there is large: the BWT
  inverse needs 4 bytes per byte of block, so a 16 MB block takes about 192 MB (H
  128 MB + M 64 MB) in another zpaq. zpaq-std decodes natively.
- Written from a Python reference that was checked against kanzi's decoder (156
  streams), then verified with zpaq 7.15 on 194 streams: 78 inputs x 2 levels, plus 38
  blocks rebuilt to exercise other combinations of skipped transforms and a
  one-symbol ANS chunk, all checked with kanzi's own decoder.

### [65.4m-pre47] - 2026-09-30

#### New codec: `-ma:kanzi` (experimental)

- **`-ma:kanzi:N`** compresses with [kanzi](https://github.com/flanglet/kanzi-cpp)
  2.6.0 by Frederic Langlet (Apache 2.0). Levels **1** (LZX) and **2** (DNA + LZ +
  Huffman, the default), the two that have a ZPAQL decoder so far; a higher level
  says so (`00605`) and uses 2. On 3.86 MB of text, level 2 gives 16.9% and level 1
  19.3%, both in a few hundredths of a second.
- Its blocks carry their own ZPAQL decoder, **ZPAQKANZI**, written for kanzi's
  bitstream 7: every block type (normal, raw copy, transformed copy) and every
  combination of skipped transforms, Huffman with 4 interleaved streams, LZX with
  repeat distances, and all of DNA's packings. zpaq 7.15, zpaqfranz and every
  zpaq-std from pre20 on extract them (25-73 MB/s with JIT); zpaq-std decodes
  natively.
- **Experimental**: kanzi's format changes about once a year (bitstream 6 in 2.4.0,
  7 in 2.6.0), so this copy stays pinned; a later format comes in with a new ZPAQL
  decoder next to this one. What an archive already holds does not change.
- More levels (5-6, BWT with ANS/FPAQ, next) come when they have their decoder.

### [65.4m-pre46] - 2026-09-27

- **`-ma:lz5` and `-ma:lz6` could corrupt memory and abort `a`** on data that LZ
  cannot compress, a whole block at a time (measured with 16 MB of base64 of random
  bytes). The HC parsers of LZ5 1.5 (level 9 on, and 9 is `-ma:lz5`'s default) and
  lz6 (level 10 on) can write MORE than their own `compressBound()`, up to 732 KB
  past the buffer; they only check the output limit when it is below that bound, and
  zpaq-std gave them exactly the bound. `a` died with `free(): invalid size`,
  `double free` or a segfault. zpaq-std now gives them the original size as the
  limit (an output that large is useless anyway), so they stop and the block stays
  native. Same output bytes as before, except for lz6 level 2 on some inputs, where
  lz6 parses slightly differently with the limit on (a few bytes smaller; it
  decodes the same). The bug itself is lz6's and LZ5's; it was reported to lz6.
  In every case measured `a` aborted instead of writing the archive. If an older
  version did finish an `-ma:lz5` / `-ma:lz6` archive of such data, `t` checks it:
  it recomputes the SHA-1 of every fragment, so memory damaged by the overflow would
  show up there.
- A new test, `suite_ma_hostil.sh`, covers it: under AddressSanitizer, every `-ma`
  codec on data LZ cannot compress. Only lz5 and lz6 overflowed.
- **`-ma:lz5` and `-ma:lizard` output depended on the state of the heap.** Their
  hash/chain tables come from `malloc` and the parsers read entries before writing
  them (valgrind: every `-ma` codec checked; only Lizard, LZ5 and lz6's HC levels
  did this). The output was always valid, but the same input could compress to
  different bytes. They are now built with the libraries' own `LZ5_RESET_MEM` /
  `LIZARD_RESET_MEM`, which reset the tables first. lz6 fixed both bugs on its
  side (bundled lz6 moves from 1dd4bec to 52076b2), with the same output as before
  whenever it fits.
- **`-ma:lizard` was built without optimisation**, since the first release: its
  Makefile rule never matched, so make used its built-in rule (plain `cc -c`, no
  `-O3`). It is now 1.8x faster at level 10 and 3.4x at levels 29 and 49, with the
  same output.

### [65.4m-pre45] - 2026-09-27

#### New codec: `-ma:uflzma2` (experimental)

- **`-ma:uflzma2:N`** compresses with [ultra-fast-lzma2](https://github.com/YadeWira/ultra-fast-lzma2)
  1.5.1, a fork of Conor McCarthy's fast-lzma2 (most of the code is his). Its output
  is standard LZMA2, byte for byte the same as fast-lzma2 1.0.1 at levels 1 to 10;
  level **11** also picks lc/lp/pb per block (3/0/2, 4/0/1 or 1/2/2). Levels 1–11,
  default 5. It is a codec of its own, next to `-ma:flzma2`, which stays on
  fast-lzma2.
- Its blocks carry their own ZPAQL decoder, **ZPAQUFLZMA2**, so they open in any
  zpaq: zpaq 7.15, zpaqfranz, and every zpaq-std from pre20 on. It is ZPAQFLZMA2's
  program with one more instruction, which gives uflzma2 a decoder of its own: the
  LZMA2 walk already reads the properties of every chunk, so every lc/lp/pb
  (lc+lp up to 4) decodes. zpaq-std decodes natively, with ultra-fast-lzma2's
  assembler decoder on x86_64.
- **Experimental**: its encoder may still change between releases; what an archive
  already holds does not.
- The two libraries share internal symbol names, so ultra-fast-lzma2 is linked into
  one relocatable object with only its `UF2_*` API left global.
- The README now lists the experimental codecs (lz6, uflzma2, and zpaqfranz's LZ4
  and LZAV) in a table of their own.

### [65.4m-pre44] - 2026-09-26

A round of deep testing (four test agents: damaged archives, every command and
switch, the `-ma` codecs at their limits, stress and interruptions; plus Windows).
The bugs that turned out to be zpaqfranz's own (33, reproduced against the
original 65.4m) were handed to zpaqfranz's side to list and report. These are the
ones that were zpaq-std's, all fixed here:

- **A damaged `-ma` block could hang `x` and `t` forever.** When the damage fell
  inside the block's ZPAQL decoder, zpaq-std no longer recognised it and ran it: a
  corrupted ZPAQL program may never end (19 hangs out of ~4,000 damaged blocks, in
  ppmd, lzh, bzip2, deflate, lz5, lz6, lzma and zstd). A decoder that is the same
  size as one of zpaq-std's and differs in a few bytes is now reported as damaged
  (`damaged ZPAQL decoder in a -ma block`), and the rest of the archive extracts.
- **`-ma:lizard`: a damaged block could crash zpaq-std** (heap overflow). Lizard's
  own decoder did not count uncompressed blocks against the output size, so the next
  block could write past the end. Fixed in the bundled Lizard (one line; valid
  streams decode as before). zpaqfranz and zpaq 7.15 were not affected (they run the
  ZPAQL).
- **`-ma:hs` could not read back its own blocks past ~128 MB compressed**: a fixed
  iteration cap in zpaq-std's heatshrink wrapper. It now scales with the data.
- **`-ma` blocks were written with a comment the zpaq format does not expect**
  (`size jDC\x01 zpaqstd-ma2:...`: a journaling comment must END in `jDC\x01`).
  Extraction worked everywhere, but the strict tester `p` failed on every `-ma`
  archive, `dump` could not see the blocks, and recovery of a damaged `-ma`
  archive was far worse than of a `-m` one (a missing index block: 0 files instead
  of all of them). The tag now goes before `jDC\x01`, and zpaq-std also accepts the
  old form, so **archives written by pre20 to pre43 recover as well as `-m` ones
  now**. Every version from pre20 on, zpaq 7.15 and zpaqfranz read the new form.
- **`-ma` levels**: `ppmd:16` to `32` were silently capped at 15; `brotli:0`,
  `deflate:0` and `lz:0` (documented) were silently raised to 1; a level that is
  not a number (`-ma:zstd:abc`, `:3x`, `:-5`) and a bare `-ma` were accepted
  without a word. They now do what the help says, or stop with a clear message.
- `x -to <new folder>` printed `00067! Path does not exists` although it worked;
  now only with `-debug`. `dir` and `tree` glued their progress line to the header.

### [65.4m-pre43] - 2026-09-25

#### `-innosetup` is now `-popgui`

The progress window switch is now **`-popgui`**. **`-innosetup` keeps working**
as its legacy name (same switch), so installers already built with it need no
change. The window's buttons lose their heavily rounded, jagged corners: the
radius was 8 px on a 28 px button, drawn by GDI without anti-aliasing; it is now
3 px, like Windows 10/11 buttons, and the focus border is drawn inside the
button instead of being clipped at its edge (checked on Windows 10, light theme).
The switch's help line said "else print progress %%"; off Windows the switch is
ignored, and the help now says so.

#### `-ma:lz6` has its own decoder, ZPAQLZ6

Up to pre42, `-ma:lz6` blocks carried ZPAQLZ5, the `-ma:lz5` decoder, because lz6's
portable profile is the same LZ5 v1.5 block format. Now lz6 has its own program,
**ZPAQLZ6**, as a precaution: lz5 and lz6 no longer share a decoder, so if either
ever needs a new one the other is not touched. Nothing changes for users: the
blocks are the same, archives still open in any zpaq, and old `-ma:lz6` archives
(tag `zpaqstd-ma2:lz5-lz6:`) still extract.

ZPAQLZ6 decodes exactly what ZPAQLZ5 decodes. Its bytecode had to be different:
pre24 to pre42 recognise ZPAQLZ5 byte for byte and skip running it, and with a tag
they do not know they would have returned the compressed bytes. With a bytecode
they do not know, they run the ZPAQL and get the data right. The only change is in
the match copy loop (it counts with another register); the speed is the same
(measured, with and without the JIT).

Checked here: lz6's 23 test vectors (fast and HC, windows 2^16 to 2^24) decode
identically with ZPAQLZ6 and ZPAQLZ5 in zpaqd 7.15; archives written at levels 0,
1, 9 and 12 extract identically with zpaq 7.15, zpaqfranz, pre20, pre24, pre25,
pre27, pre30, pre35, pre39, pre42 and this build; pre42's `-ma:lz6` archives
extract with this build.

#### `-ma:lz6:13`–`15` no longer crawl on repetitive data

Levels 13 to 15 could take minutes on a block with a long repetitive run: 1 MB
of a repeated pattern took about 26 s at `-ma:lz6:15` (0.02 s at 12), and 9.8 MB
more than half an hour. It was in lz6's optimal parser, and only showed up in
zpaq-std because every zpaq block ends with its fragment table, so the run never
reaches the end of the buffer. Found here and reported to lz6, which fixed it;
the vendored lz6 goes from a8e1b51 to **1dd4bec**. That block now takes 0.23 s.
**The output is byte-identical**: checked against a8e1b51 on 36 inputs at levels
0 to 15, 64 and 32 bits (576 cases), so archives do not change. lz6 v1.6.4 to
this commit write the same bytes for what `-ma:lz6` uses.

### [65.4m-pre42] - 2026-09-25

#### `-ma:ppmd` opens in any zpaq (ZPAQPPMD): all 23 `-ma` switches are portable

`-ma:ppmd` blocks now carry **ZPAQPPMD**, a PPMd var.H decoder written in ZPAQL
(Ppmd7 from the 7-Zip SDK, with 7z's range coder), so zpaq 7.15, zpaqfranz and
every zpaq-std from pre20 on extract them. zpaq-std decodes them natively, as
before. With this, **all 23 `-ma` switches write archives that any zpaq
extracts.** The old blocks (`zpaqstd-ma:ppmd`, pre41 and earlier) still extract.

PPMd was the hardest: its model lives in a heap and its behaviour depends on the
memory allocator (it compares heap offsets, glues free blocks together and
restarts the model when the memory runs out). So the decoder reproduces the
SDK's 64 MB heap byte for byte: the same 12-byte units, free lists,
GlueFreeBlocks and RestartModel. A Python reference decoder was written first
and checked against the SDK, including the restart and glue paths (forced with
small memories); the ZPAQL was then checked against both. The 7z stream has
neither the model order nor the original size, so a portable block starts with
a 9-byte header carrying them and the model memory.

For other tools the decoder runs at 0.6-3.5 MB/s with the ZPAQL JIT (0.1-0.2
without it), and needs 128 MB of memory per block (the 64 MB model plus the
stream). zpaq-std decodes natively.

Checked here: 213 PPMd streams decode byte for byte with zpaqd 7.15 (49 corpus
files at orders 2, 6, 16 and 32 with 64 MB; 16 MB blocks, where order 32
restarts the model 6 times and glues free blocks 12,107 times; and memories
from 4 KB to 4 MB). Archives written at orders 2, 6, 16 and 32 extract
identically with zpaq 7.15, zpaqfranz, pre20, pre30, pre35, pre38, pre39,
pre40, pre41 and this build.

`-ma:ppmd` also gets its missing line in the help (`h voodoo`).

### [65.4m-pre41] - 2026-09-25

#### `-ma:bsc` opens in any zpaq (ZPAQBSC)

`-ma:bsc` blocks now carry **ZPAQBSC**, a libbsc decoder written in ZPAQL, so
zpaq 7.15, zpaqfranz and every zpaq-std from pre20 on extract them. zpaq-std
decodes them natively with libbsc, as before. That makes **22 of the 23 `-ma`
switches portable**; only ppmd is left. The old blocks (`zpaqstd-ma:bsc`, pre40
and earlier) still extract.

zpaq-std calls libbsc without LZP, so a block is the sort transform (ST3, ST4 or
ST5 by level) and the static QLFC coder: a range coder where every bit is
predicted by a fixed mix of three adaptive counters, followed by the inverse
sort transform. A Python reference decoder was written first and checked
against libbsc; the ZPAQL was then checked against both. Every block carries
QLFC's two state tables as a fixed 40 KB data prefix (like brotli's
dictionary); a block that does not win with it stays native.

For other tools the decoder runs at 2-9 MB/s with the ZPAQL JIT (0.3-0.6
without it), and needs about 12 bytes of memory per byte of the block (192 MB
for a 16 MB block). zpaq-std decodes natively.

Checked here: 177 bsc streams (59 inputs up to 17.5 MB, ST3/ST4/ST5) decode byte
for byte with zpaqd 7.15; archives written at levels 1, 4, 7 and 9 extract
identically with zpaq 7.15, zpaqfranz, pre20, pre30, pre35, pre38, pre39, pre40
and this build.

Also fixed: libbsc was initialised on first use without a lock, from several
extraction threads at once. It is now initialised exactly once. The help text
no longer says `-ma:bsc` uses LZP (zpaq-std never enabled it).

### [65.4m-pre40] - 2026-09-25

#### `-ma:lzh` opens in any zpaq (ZPAQLZHAM)

`-ma:lzh` blocks now carry **ZPAQLZHAM**, an LZHAM 1.0 decoder written in ZPAQL,
so zpaq 7.15, zpaqfranz and every zpaq-std from pre20 on extract them. zpaq-std
decodes them natively with LZHAM, as before. That makes **21 of the 23 `-ma`
switches portable**; only bsc and ppmd are left. The old blocks
(`zpaqstd-ma:lzh`, pre39 and earlier) still extract.

LZHAM is the hardest of the lot to carry: besides the LZ layer (12 states, four
rep distances, delta literals after a match) and a binary arithmetic coder, it
has 134 **quasi-adaptive Huffman tables** that rebuild themselves every few
hundred symbols, and the decoder has to rebuild them exactly as the encoder
did: the same stable sort by frequency, the same code lengths (polar codes at
levels 1-3, Moffat-Katajainen Huffman at level 4), the same length limit and the
same rescaling. A Python reference decoder was written first and checked
against LZHAM itself; the ZPAQL was then checked against both.

Checked here: 240 LZHAM streams (61 inputs, levels 1-4) decode byte for byte
with zpaqd 7.15; archives written at every level extract identically with zpaq
7.15, zpaqfranz, pre20, pre30, pre35, pre38, pre39 and this build.

The help text said level 4 was LZHAM's "uber"; it is "better" (as it always
was). The level mapping did not change.

### [65.4m-pre39] - 2026-09-25

**zpaq-std now builds on zpaqfranz 65.4** (the release's own `zpaqfranz.cpp`,
65.4m). Everything upstream added comes in; see
[zpaqfranz 65.4](https://github.com/fcorbelli/zpaqfranz/releases/tag/65.4). The
main points:

- **Fixed: `-ma` archives with many small, nearly incompressible files could
  fail to extract** (`31319 flzma2 decompression failed`, also zstd, bzip2, lz5,
  lizard, lzh...). The archive was always fine; the reader stopped reading such
  a block too early and handed the codec a truncated stream. Found on a real
  3 GB archive (10,515 files in 3 `-ma:flzma2:9` blocks), which now extracts
  and tests clean. zpaq 7.15 and zpaqfranz were never affected (they run the
  ZPAQL decoder). New `test/testlab/suite_ma_frag.sh` covers it: 7 failures on
  pre38, 0 now.

- **`l` in a fraction of a second on huge archives** with `-filelist`: the
  history of the archive is kept inside it. `l` is also about 3 times faster
  without it. Checked here: the file list is the same with and without
  `-filelist`.
- **`-tar`** (*nix): owners, permissions, symlinks, hard links, FIFOs, devices
  and nanosecond times, stored and given back.
- **`-turbo N`**: how many threads. Checked here: `-turbo 8` with `-ma` (zstd,
  bzip3, brotli, lz5) writes the same archive as without `-turbo`.
- The `-silent` / `-out` / DLL formatter for `%Z %K %H` (#289, found by **ZF**)
  is now upstream's own `zpaqfranz_vformat`; it replaces the version zpaq-std
  carried since pre32. zpaq-std keeps its own addition on top: errors and
  warnings still go to stderr and to the `-innosetup` window when everything
  else is silent.
- `x` never writes through a symlink, a FIFO or a device; one temporary folder
  per user; the Windows ADS file list is gone (`-filelist` replaces it).

#### A hang that the merge would have introduced

zpaq-std's parallel read-ahead (the front-end pool, since pre20) opens every file
of an `a` with `fopen()`. Under the new `-tar` that **followed symlinks** (storing
the target's data instead of the link) and, on a **FIFO, waited forever**: the
`a` never ended. Upstream's `add()` avoids opening those files; the pool did not
know. Now the pool leaves symlinks, FIFOs and devices to the main thread, as
upstream does. With `-t1` (no pool) it already worked, which is why it slipped
past the merge. A new test, `suite_tar.sh`, checks symlinks, hard links, FIFOs,
permissions and data with 1, 4 and the default threads; the build without the
fix hangs in 2 of its 3 cases.

The version string is now `65.4m`.

### [65.3y-pre38] - 2026-09-25

#### `-ma:bzip3` opens in any zpaq (ZPAQBZIP3)

`-ma:bzip3` blocks now carry **ZPAQBZIP3**, a bzip3 decoder written in ZPAQL, so
zpaq 7.15, zpaqfranz and every zpaq-std from pre20 on extract them. zpaq-std
decodes them natively with libbz3, as before. That makes **20 of the 23 `-ma`
switches portable**; only bsc, lzh and ppmd are left. The old blocks
(`zpaqstd-ma:bzip3`, pre37 and earlier) still extract.

bzip3 is BWT plus a small context-mixing coder: an order-0 table by bit context,
an order-1 table by the previous byte, and an APM with interpolation, over a
32-bit arithmetic coder. Two details had to match C exactly:

- the coder's 32×32→64 multiply, which ZPAQL (32-bit registers) cannot do in one
  step: it is split so no partial product passes 32 bits;
- the APM's shift of a negative number, which C floors.

After the coder come the inverse BWT (libsais' convention: the sentinel sits in
the row of the primary index), bzip3's LZP and its run-length step, block by
block, plus the raw blocks bzip3 writes under 64 bytes.

**2,272 bytes** of bytecode. It is the slowest portable decoder for other tools,
**~5 MB/s** with the JIT and ~0.2 MB/s without, because every bit goes through
the model; zpaq-std itself decodes natively. The reader needs 8 MB of H (ph = 21)
and two block buffers in M.

Checked:

- zpaqd 7.15 on 77 bzip3 streams: 26 inputs × levels 1, 5 and 9 (12 MB at
  level 1 is 120 blocks of 100 KB), and blocks under 64 bytes.
- zpaq 7.15, zpaqfranz, pre20 through pre37 and this version extract levels 1
  and 9 identically, and `t` passes.
- The help said "BWT+ANS": bzip3 is BWT+CM. Fixed.

### [65.3y-pre37] - 2026-09-25

#### `-ma:brotli` opens in any zpaq (ZPAQBROTLI)

`-ma:brotli` blocks now carry **ZPAQBROTLI**, a brotli decoder written in ZPAQL for
zpaq-std **from the specification** (RFC 7932). It does not derive from zpaqlpy's
decoder, which is GPL-3. zpaq 7.15, zpaqfranz and every zpaq-std from pre20 on
extract these blocks; zpaq-std decodes them natively with libbrotli, as before.
That makes **19 of the 23 `-ma` switches portable**; only bzip3, bsc, lzh and ppmd
are left.

brotli reads prefix codes in many places, and ZPAQL has no subroutines, so the
program is a **state machine**: one loop, where "calling" the prefix-code reader
means saving the state to return to. Symbols, literals, copies and dictionary words
stay inline. It supports:

- every meta-block type, simple and complex prefix codes, and block switching;
- context maps with RLE and inverse move-to-front, and the four literal context
  modes;
- NPOSTFIX/NDIRECT and the distance ring buffer;
- static-dictionary words with all 121 transforms;
- any window size.

**9,535 bytes** of bytecode and **40–44 MB/s** with the JIT (2.3–2.5 without);
zpaqlpy's decoder measured 63 KB and 1.6 MB/s.

Each block carries a **fixed 126 KB data prefix** in front of the stream: the
122 KB static dictionary, the context table, the transforms and constant tables.
zpaq-std builds it from libbrotli itself. When the prefix would eat the gain
(blocks under ~130 KB), the block stays native instead, and is still portable.
The old `zpaqstd-ma:brotli` blocks (pre36 and earlier) still extract.

Checked:

- zpaqd 7.15 on 182 streams: 22 inputs × qualities 0, 1, 5, 9, 10 and 11, 38 more
  texts at quality 11, and windows 10, 16 and 24.
- Hand-made streams for the transforms the encoder never writes (omit first 1–9):
  libbrotli's own decoder accepts them with the same output. The transform logic
  also matches libbrotli's in 30,734 cases.
- zpaq 7.15, zpaqfranz, pre20 through pre35 and this version extract qualities 1
  and 11 identically, and `t` passes.

#### The warning for `-ma:lz4` / `-ma:lzav` was wrong

Since pre32 `-ma:lz4`, `lz4hc`, `lz4f` and `lzav` write zpaqfranz's `-m6` / `-m7`,
which any zpaq extracts. `00596!` still said they would "NOT open in any other
zpaq". They now print `00604` ("is written as -m6 … any zpaq can extract it"), and
the list of portable options in `00596!` is up to date. Reported by the user.

#### A lighter README

The README went from 560 to 224 lines. Each portable decoder's detail moved to a
new wiki page,
[Portable codecs](https://github.com/YadeWira/zpaq-std/wiki/Portable-codecs), and
the `compressors/` tree and the 32-bit notes moved to
[Building](https://github.com/YadeWira/zpaq-std/wiki/Building).

The `.zpqs` extension (issue #1) is dropped: with 19 of 23 codecs portable, a
`.zpaq` written by zpaq-std opens in any zpaq unless one of the four remaining
codecs is chosen, and those warn.

### [65.3y-pre36] - 2026-09-25

#### `-ma:zstd` and `-ma:lzfse` open in any zpaq (ZPAQZSTD, ZPAQLZFSE)

`-ma:zstd` and `-ma:lzfse` blocks now carry their own ZPAQL decoders, so zpaq
7.15, zpaqfranz and every zpaq-std from pre20 on extract them. zpaq-std
recognises the programs and decodes natively with libzstd and liblzfse, as
before. The old blocks (`zpaqstd-ma:zstd`, `zpaqstd-ma:lzfse`, pre35 and
earlier) still extract.

**ZPAQZSTD** (zstd, RFC 8878) supports:

- raw, RLE and compressed blocks;
- raw, RLE, Huffman and treeless literals, with 1 or 4 streams;
- sequences with predefined, RLE, transmitted and repeated FSE tables;
- the three repeat offsets, including the "offset − 1" case;
- several frames, skippable frames and the checksum.

The literals' Huff0 and the FSE table code are ZPAQLIZARDH's.
`compressors/zpaqlizard/huff0.py` was split into pieces so both programs share
them; ZPAQLIZARDH still comes out byte for byte. **7,505 bytes** (mostly the
constant tables), **47–70 MB/s** with the JIT, 3.5–4 MB/s without.

**ZPAQLZFSE** (Apple lzfse) is a decoder of its own: lzfse's FSE is not zstd's
(each symbol gets a contiguous run of states, and the L/M/D decoders read the
state and extra bits in one pull). It supports:

- the bit-packed block header;
- the frequency tables with lzfse's fixed prefix code;
- literals from four interleaved states;
- L/M/D, with D = 0 repeating the last distance;
- the LZVN blocks lzfse writes for inputs under 4 KB (every opcode);
- raw blocks.

**4,931 bytes**, **~48 MB/s** with the JIT, ~3.5 MB/s without.

Both keep the frame or stream in M with the whole output behind it (matches
look back into it); the reader needs ph = 13.

Checked:

- zpaqd 7.15: 506 zstd frames (23 inputs × levels 1–22), plus a stream of two
  frames (one with checksum) around a skippable frame; 37 lzfse streams
  (including cuts around the 4 KB LZVN/FSE threshold, random data and 12 MB).
- zpaq 7.15, zpaqfranz, pre20 through pre35 and this version extract
  `-ma:zstd` (levels 3 and 19) and `-ma:lzfse` identically, and `t` passes. A
  3 KB archive (an LZVN block) opens in all of them too.
- `suite_ma_corre` now requires zpaq 7.15 to extract both.

### [65.3y-pre35] - 2026-09-24

#### `-ma:bzip2` opens in any zpaq (ZPAQBZIP2)

`-ma:bzip2` blocks now carry **ZPAQBZIP2**, a bzip2 decoder written in ZPAQL,
so zpaq 7.15, zpaqfranz and every zpaq-std from pre20 on extract them. zpaq-std
recognises the program and decodes natively with libbzip2, as before.

bzip2 blocks are not byte-aligned, so the whole stream is kept in M and decoded
at the end of the segment. Per block:

- the byte map, the selectors (unary + MTF) and the code lengths (deltas);
- canonical Huffman decoded one bit at a time (the ZPAQDEFLATE method);
- MTF and RUNA/RUNB;
- the inverse BWT with a 32-bit `tt[]` in H (libbzip2's fast mode: the byte in
  the low 8 bits, the pointer above);
- the final run-length step.

The output goes straight out with OUT. Several blocks and several
concatenated streams are handled.

**1,964 bytes** of bytecode. It is the slowest portable decoder for other
tools: **~17 MB/s with the JIT, ~1 MB/s without** (12 MB of text). The reader
needs 4 MB of H (ph = 20, a 900 KB block).

The old blocks (`zpaqstd-ma:bzip2`, pre34 and earlier) still extract.

Checked:

- zpaqd 7.15 on 198 streams (22 inputs × levels 1–9), on two concatenated
  streams, and on 12 MB at levels 1, 5 and 9.
- Levels 1, 5 and 9: zpaq 7.15, zpaqfranz, pre20 through pre34 and this version
  extract them identically, and `t` passes.
- `suite_ma_corre` now requires zpaq 7.15 to extract `-ma:bzip2`.

### [65.3y-pre34] - 2026-09-24

#### `-ma:lizard` levels 30–49 open in any zpaq (ZPAQLIZARDH)

Levels 30–49 of Lizard add Huffman, and until now they were the part of
`-ma:lizard` that stayed non-portable. Now their blocks carry **ZPAQLIZARDH**,
a new ZPAQL decoder: the ZPAQLIZARD program (fastLZ4 at 30–39, LIZv1 at 40–49)
plus **Huff0**, the Huffman coder of zstd 1.4 that Lizard 2.1 embeds:

- the code weights, coded with FSE (header with zero runs and low-probability
  symbols, a two-state backward stream) or raw at 4 bits each;
- the canonical code, decoded one bit at a time (like ZPAQDEFLATE);
- four bit streams read backwards, with a 6-byte jump table;
- or a single repeated byte (RLE).

Each Huffman stream is decoded into M behind the compressed data (at most four
of 128 KB per Lizard block), and then the same LIZv1/fastLZ4 loop runs. The
four streams go through one loop, so the Huff0 decoder appears once:
**3,651 bytes** of bytecode (ZPAQLIZARD: 1,210), **42–102 MB/s** with the JIT
and 3–8.5 MB/s without, on 6 MB of text.

It is a program of its own: levels 10–29 keep ZPAQLIZARD, and their archives
are byte for byte the ones pre33 writes. The tag is still `zpaqstd-ma2:lizard`,
so pre31–pre33 (and pre20 onwards, like zpaq 7.15 and zpaqfranz) extract levels
30–49 by running the ZPAQL; this version takes the native shortcut.

Checked:

- zpaqd 7.15 on 1,402 Lizard streams: 35 inputs × levels 10–49, plus
  hand-made RLE streams, also checked against Lizard's own decoder.
- Levels 30, 39, 40, 45 and 49: zpaq 7.15, zpaqfranz, pre20 through pre33 and
  this version extract them identically, and `t` passes.
- `suite_ma_corre` and `difftest` now include `-ma:lizard:45`.

Generated by `compressors/zpaqlizard/gen.py --huff` (the Huff0 part in
`huff0.py`); without `--huff` gen.py still writes the frozen ZPAQLIZARD, byte
for byte.

### [65.3y-pre33] - 2026-09-24

#### `-turbo` works with every `-ma` codec

pre32 sent `-turbo` with a `-ma` codec (other than lz4/lzav) through the normal
`add` with notice `00605`, because `add2()` — upstream's copy of `add()` that
`-turbo` runs — had none of zpaq-std's `-ma` branches. Now the whole `-ma`
chain lives in a single function, `ma_comprimir_bloque()`, and `add()` and both
block flushes of `add2()` call it. `00605` is gone.

Checked: with each of the 23 codecs, `-turbo` writes **byte for byte the same
archive** as without it (fixed `-timestamp`), on 8.6 MB and on 214 MB in many
blocks, with `-t1` too; it extracts and `t` passes. `suite_ma_corre` now checks
this for each codec (a `turbo` column). A negative control — `add2` built
without the call — gets caught: 19 of 23 marked (lz4/lzav do not go through the
chain, they are `-m6`/`-m7`).

What `-turbo` speeds up is the fragmenter and the SHA-1, not the codec: with a
slow codec the gain is small (214 MB: `-ma:lz5` 15.0 s → 14.3 s; `-ma:lzma` and
`-ma:zstd` about the same).

### [65.3y-pre32] - 2026-09-24

**zpaq-std now builds on zpaqfranz 65.3.** Everything upstream added in 65.3
comes in, and `-ma:lz4` / `-ma:lzav` become another way of writing its new
`-m6` / `-m7`.

The base is the source of the 65.3 release tag, **65.3y** (the release ships
no source asset, and its binaries report a later build, 65.3z; when that
source is published it gets merged too).

#### What comes from 65.3

See [zpaqfranz 65.3](https://github.com/fcorbelli/zpaqfranz/releases/tag/65.3)
for the details. The main points:

- **`a` is faster**, writing the very same archive (Franco measured 34.4 s →
  25.3 s on 12.9 GB).
- **`-turbo`**: the fragmenter and the fragment SHA-1 in parallel; the same
  archive, faster. Checked here: `-turbo` writes the same archive as without it
  with `-m1`, `-m7` and `-ma:lzav`.
- **`-m6` (LZ4) and `-m7` (LZAV)**: fast methods whose blocks carry a ZPAQL
  decoder, so any zpaq extracts them; zpaqfranz and zpaq-std decode them
  natively. Levels: `-m6hN` (HC 1–12), `-m6aN` (fast, acceleration N), `-m7h`
  (LZAV "hi"); the digit after 6/7 is the block size (`-m66`, `-m76`: 64 MB).
- The hash healing of #282 in upstream's own version (it replaces ours) and a
  better `-touch`. Checked: a hash poisoned by pre20 heals, a hash-algorithm
  change re-reads, a clean file does not, an unreadable one still warns.
- LZ4 1.10 and LZAV 5.17 embedded in their own namespaces (`zlz4`, `zlzav`).

`mount`, `-franzen`, the P7M checks and the other `ZPAQFULL` parts stay out,
as in upstream's own "open" build (rule 1).

#### `-ma:lz4` and `-ma:lzav` = `-m6` and `-m7`

They are **another way of writing the same thing**: the block is byte for byte
the one `-m6`/`-m7` write (checked with `cmp` on every mapping), with
zpaqfranz's ZPAQL decoder inside. So zpaqfranz 65.3 decodes what zpaq-std
writes natively and vice versa, there is one LZ4 and one LZAV in the binary,
and compression runs in the normal threads (and with `-turbo`).

| `-ma` | is |
|---|---|
| `-ma:lz4:1…4` | `-m6aN` |
| `-ma:lz4:5…12`, `-ma:lz4` | `-m6hN` (default 9) |
| `-ma:lz4hc:N` | `-m6hN` |
| `-ma:lz4f:N` | `-m6aN` |
| `-ma:lzav:0` | `-m7` |
| `-ma:lzav:1`, `-ma:lzav` | `-m7h` |

The block size is the one the user's `-m` gives, by upstream's rule.
`-ma:lz4` archives written before (non-portable) and `-ma:lzav` archives
written by pre29–pre31 (ZPAQLZAV) still extract. `compressors/lz4/` and
`compressors/lzav/` are gone, and so is the stripped LZ4 1.9 that Windows used
— under which, it turns out, `-ma:lz4hc` on Windows was never HC at all.

#### `-turbo` with the other `-ma` codecs

`-turbo` runs `add2()`, upstream's copy of `add()`, which has none of
zpaq-std's `-ma` branches. So `-turbo` with any `-ma` other than lz4/lzav would
have written native blocks without a word. Now it says `00605` and runs the
normal `add`, which keeps the codec.

#### `-silent` / `-innosetup` messages, fixed for real

pre26 made `%Z` print the file name in silent mode, but it was only part of the
bug. The silent path formatted with a plain `vsnprintf()`, which knows none of
zpaqfranz's own specifiers: `%K` and `%H` came out literally too (`!= size
internal %21K external %21K`), and since `%Z` does not consume its argument in
glibc, the arguments after it were shifted. Now the silent path decodes them
exactly as the console does: `!= size internal 100.000 external 150.000`.

Diagnosis and fix by **ZF**, working on the clean zpaqfranz fork
(YadeWira/zpaqfranz), measured on untouched zpaqfranz 65.3y on Linux and
Windows; it replaces zpaq-std's partial `%Z` rewrite.

#### Also

- The `00590` notice ("mount is disabled in this build") never printed: an
  extra `#ifdef ZPAQMOUNT` hid it. Fixed.

### [65.2k-pre31] - 2026-09-24

**`-ma:lizard` opens in any zpaq at levels 10–29 (ZPAQLIZARD).** Twelve
portable `-ma` switches now.

A Lizard 2.1 decoder in ZPAQL, written for zpaq-std, for the two modes without
Huffman: fastLZ4 (levels 10–19, the default 17 among them) and LIZv1 (20–29,
with repeated 16-bit offsets, 24-bit offsets and long matches). Each Lizard
block holds five streams (lengths, 16- and 24-bit offsets, tokens, literals),
each with its length in front, so the whole block is kept in M and decoded at
the end. Like ZPAQDEFLATE, the program is generated
(`compressors/zpaqlizard/gen.py`).

- 1,210 bytes of bytecode; 70–95 MB/s in other tools with the JIT, 10–12 MB/s
  without.
- **Verified** with zpaq 7.15 on 110 Lizard streams (11 inputs × levels 10, 12,
  15, 17, 19, 20, 22, 25, 27, 29), every token class and stored blocks among
  them.
- **Levels 30–49** add Huffman and stay non-portable: those blocks keep the old
  tag and the `00596!` warning, and zpaq 7.15 rejects them cleanly.
- **Compatibility:** every zpaq-std from pre20 on extracts the new blocks
  (measured on pre20, pre23–pre30); `-ma:lizard` archives written before still
  extract.

### [65.2k-pre30] - 2026-09-24

**`-ma:deflate` and `-ma:hs` open in any zpaq (ZPAQDEFLATE, ZPAQHS).** Eleven
portable `-ma` switches now.

#### ZPAQDEFLATE: `-ma:deflate`

A raw DEFLATE (RFC 1951) decoder in ZPAQL, written for zpaq-std, and the first
portable codec here with Huffman coding that is our own. Canonical Huffman is
decoded one bit at a time from per-length counts — the method of Mark Adler's
puff.c, rewritten in ZPAQL — so there are no big tables. Stored, fixed and
dynamic blocks, with the 16/17/18 repeat codes.

- ZPAQL has no subroutines, so the program is generated by
  `compressors/zpaqdeflate/gen.py`: bit reading, symbol decoding and table
  building are macros expanded in place.
- 2,898 bytes of bytecode; 35–54 MB/s in other tools with the JIT, 2.1–2.7 MB/s
  without.
- **Verified** with zpaq 7.15 on 143 libdeflate streams: 11 inputs × levels
  0–12, all three block types among them.
- The block holds the original size (4 bytes) and libdeflate's raw deflate;
  zpaq-std decodes it natively with libdeflate.

#### ZPAQHS: `-ma:hs`

heatshrink's bit stream decoded one byte at a time, 265 bytes of bytecode,
~64 MB/s with the JIT. The window is the circular M with pm = the window bits
(11, 13 or 14), which starts zeroed like heatshrink's own buffer. Verified on 15
streams, the three levels.

The help text and the README said `-ma:hs` level 2 uses a 32 KB window; it is
16 KB (the wrapper caps it at 14 bits).

#### Compatibility

Every zpaq-std from pre20 on extracts the new blocks (measured on pre20,
pre23–pre29); archives written before with `deflate` or `hs` still extract.

### [65.2k-pre29] - 2026-09-24

**`-ma:lzav` opens in any zpaq (ZPAQLZAV).** Nine portable `-ma` switches now.

A decoder for LZAV's format 3 (what 5.17 writes), in ZPAQL, one byte at a time,
written for zpaq-std. 644 bytes of bytecode; about 100 MB/s in other tools with
the JIT, 10 MB/s without.

The subtle part of the format is its offset carry: literal blocks hold 2 bits of
the *next* reference's offset, 2- and 3-byte offsets hold more in their high
bits, and a reference that follows a literal block may carry no offset bytes at
all — its offset is the carry alone. That is how LZAV's offsets reach far beyond
its nominal 2 MB window; they never go before the start of the block, so the
decoder's window covers the whole block (a foreign zpaq needs the block size in
memory per thread). The block also holds the original size (4 bytes), because
LZAV pads small streams with zeros and the size is what stops the decoder.

- **Verified** with zpaq 7.15 on 22 LZAV streams (11 inputs × both levels),
  checked against a Python port of LZAV's own decoder first.
- **Compatibility:** every zpaq-std from pre20 on extracts the new blocks
  (measured on pre20, pre23–pre28); `-ma:lzav` archives written before still
  extract.
- The help text and the `00602` notice name it ZPAQLZAV.

### [65.2k-pre28] - 2026-09-24

**Three more `-ma` codecs open in any zpaq — `flzma2`, `lz` and `snappy` — and
the portable codecs get names.**

#### ZPAQFLZMA2: `-ma:flzma2`

fast-lzma2 writes LZMA2: LZMA cut into chunks of up to 2 MB, each with its own
header, which can restart the decoder, change properties, reset the dictionary
or be stored uncompressed. No LZMA2 decoder in ZPAQL existed, so zpaq-std wrote
one on top of kaitz's LZMA1 decoder (zpaqf, public domain): his per-symbol loop
is kept verbatim, except that posState and the lp bits count from the last
dictionary reset, and a chunk walker goes around it.

- **Verified** with zpaq 7.15 (zpaqd) on 80 fast-lzma2 streams — 8 inputs ×
  levels 1–10 — which between them use every chunk type: dictionary resets in
  mid-stream (low levels, small dictionaries), state and property resets, and
  uncompressed chunks.
- 2,155 bytes of bytecode; 22–40 MB/s in other tools with the JIT, 1.6–2.3 MB/s
  without.
- The block holds the original size (4 bytes) and FL2_compress's output as is;
  zpaq-std decodes it natively with fast-lzma2.

#### ZPAQLZIP: `-ma:lz`

An lzip member is plain LZMA1 (lc=3 lp=0 pb=2) between a 6-byte header and a
20-byte trailer. zpaq-std now keeps only the LZMA inside, with the header
ZPAQLZMA reads, so **the same ZPAQLZMA program** extracts it in any zpaq, and
zpaq-std decodes it with the LZMA SDK. The blocks are tagged like `-ma:lzma`
blocks, with `:lzip` at the end: pre27 recognises ZPAQLZMA and skips it, so it
needs a tag it knows to decode natively. With a new tag it would have handed
back raw LZMA (the lz6 lesson from pre25).

#### ZPAQSNAPPY: `-ma:snappy`

A decoder for snappy's raw block, written for zpaq-std: one byte at a time, with
a 64 KB circular window, since snappy never emits an offset of 64 KB or more.
307 bytes of bytecode; 50–100 MB/s in other tools with the JIT, 13 MB/s
without. Checked also on the cases snappy does not produce but the format
allows: 4-byte offsets, 3- and 4-byte literal lengths.

#### Names

Each portable codec is named after the ZPAQL decoder its blocks carry, in the
help text, in the `00602` notice and in the README: **ZPAQLZ5** (`lz5`),
**ZPAQLZMA** (`lzma`), **ZPAQLZIP** (`lz`), **ZPAQFLZMA2** (`flzma2`),
**ZPAQSNAPPY** (`snappy`). The switches do not change. `lz6` uses ZPAQLZ5 and
gets its own name when it stops being experimental.

#### Compatibility

- Every zpaq-std from pre20 on extracts the new `flzma2`, `lz` and `snappy`
  blocks (measured on pre20, pre23–pre27): they run the decoder.
- Archives written before with these three codecs (non-portable, tagged
  `zpaqstd-ma:`) still extract: both readers stay.

#### Correction

pre27 said kaitz's LZMA decoder is "about 300 bytes" of bytecode. It is
**1,998**: the 300 came from zpaqd's listing, which does not give the size.
ZPAQLZ5's 433 was right.

### [65.2k-pre27] - 2026-09-24

**New `-ma:lzma`: LZMA that any zpaq can extract, with kaitz's ZPAQL decoder.**

#### `-ma:lzma`

Each block is compressed with the LZMA SDK (26.03, public domain) and carries
**kaitz's LZMA1 decoder written in ZPAQL**, taken unchanged from his
[zpaqf](https://github.com/kaitz/zpaqf) (public domain), where it serves his own
`-m3`. zpaq 7.15 and zpaqfranz extract these archives byte for byte. Thanks to
kaitz, who pointed us to it in issue #1.

- The program zpaq-std compiles is **byte-identical** to the one zpaqf writes.
  Its body is the same for every block size and level; only the `comp` line
  changes (`ph=15` for lc=3 lp=0, `pm` = 2 × the dictionary).
- About **2 KB** of bytecode per block (1,998 bytes; pre27 said ~300, a measuring error). In other tools it decodes at
  13–36 MB/s with the ZPAQL JIT and 0.8–2.3 MB/s without, and needs 2 × the
  dictionary per thread (32 MB for a 16 MB block).
- zpaq-std recognises the program and decodes LZMA natively.
- Levels 0–9 as in the LZMA SDK; default **6**, as xz.

What it adds is LZMA's ratio **and** fast extraction, readable anywhere: on
samba (21.6 MB) it gives 3.93 MB against 4.05 MB for `-m3`, which takes 5 s to
extract against about 0.5 s.

**The native shortcut now needs the tag.** Until pre26 zpaq-std skipped a
program as soon as it recognised the bytecode. zpaqf's own `-m3` blocks carry
this very LZMA program, without any zpaq-std tag, so a zpaq-std that recognised
it would have handed back raw LZMA for them. The shortcut is now allowed only
when the reader has seen a `zpaqstd-ma2:` tag in the block comment; any other
block runs its program as before. Checked: zpaqf `-m3` archives still extract
identically.

**Compatibility.** Tagged `zpaqstd-ma2:lzma:`, which no released version knows,
so every zpaq-std from pre20 on runs the decoder and extracts correctly
(measured on pre20, pre23, pre24, pre25 and pre26).

#### `-innosetup`

- In dark mode, the "Loading..." bar of the first seconds was light: Windows
  only animates a themed marquee, and themed means light. In dark mode the
  marquee is now drawn by zpaq-std, in the bar's own dark trough and green.
- On failure, "Remaining time" shows `-` instead of its last value.

#### Tests

`suite_ma_corre` covers 23 codecs and requires zpaq 7.15 to extract `lzma`;
`difftest` covers `-ma:lzma`.

### [65.2k-pre26] - 2026-09-23

**The `-innosetup` window shows real progress, and a failure looks like one.**
Also shorter, aligned `-ma` notices.

#### `-innosetup`: real progress

With `-m5`, the window jumped to 99% within a second and stayed there for the
whole compression, with "Remaining 0.0 s", the read speed instead of the real
one, and "Compressed size" at `...`: it looked hung. Measured on 43 MB: 2 min
27 s at 99%.

Progress was driven by bytes READ, and one `-m5` block is read in a second and
compressed in minutes. It now counts what has been compressed: libzpaq reports
every 16 KB of input it codes, each block ends by crediting exactly its bytes,
and deduplicated fragments count as done when read. The window recomputes the
percentage, speed and remaining time from that every 80 ms. Checked: the count
closes exactly (compressed = queued, nothing pending) for `-m0`, `-m1`, `-m3`,
`-m5`, `-ma`, one thread and deduplication; on Windows the same 43 MB now climbs
from 11% to 100% over the run.
"Compressed size" still reads `...` until the first block is written: before
that, its real size is not known.

#### `-innosetup`: failures

A failing run looked exactly like a good one: the bar was forced to 100%, green,
and the window closed after a second. The reason only went to stderr, which an
installer hides. Measured: a corrupt archive showed "Extracting... 100%" with
20 of 43 MB processed; a missing archive showed "Compressing... 100%".

Now, when the run returns non-zero:

- the title says **"Extraction failed"** (or Compression / Test), the bar and
  the taskbar button turn **red**, and the window flashes;
- the **first** error or warning is shown in red, without its code — the first
  one is the cause (`bad checksum`), what follows are consequences;
- "Background" goes away and "Cancel" becomes **"Close"**, which closes without
  asking;
- the window stays until closed, **or 10 s**, so an unattended (`/VERYSILENT`)
  install never hangs on it. The exit code is unchanged.

The verb in the title was guessed from the data, because the window opens before
the command is parsed; it is now set from the command.

#### `-silent` / `-innosetup`: file names in messages

In both modes every message naming a file printed a literal `%Z` (or `%`)
instead of the name, on stderr too: `UKONE [very bad] 0/207 %Z`. The silent
path formatted with `vsnprintf()`, which does not know zpaq-std's own `%Z`; it
now rewrites it to `%s`, as the DLL path already did.

#### Shorter `-ma` notices

Creating an archive with a non-portable `-ma` codec printed 9 lines on every
`a`, and its continuation lines came out misaligned:

```
the -ma blocks are marked with a post-processing type no other zpaq
       knows, so zpaq, zpaqfranz and the plugins skip them saying 'unknown
```

A message whose code ends in `:` loses the code on screen (it only shows with
`-debug`), while one ending in `!` keeps it; the continuation lines were indented
for a code that was no longer there. The same was true of the lz5/lz6 notices
added in pre24 and pre25.

Now:

```
00596! -ma:flzma2: this archive will NOT open in any other zpaq, and older zpaq-std
       versions may not read it either: upgrade the machine that RESTORES first.
       Use -m0..-m5, -ma:lz5 or -ma:lz6 if the archive has to be portable
```

- It also names `-ma:lz5` and `-ma:lz6` as the portable alternatives.
- `-ma:lz5`/`lz6` print one line (`00602`), and `-ma:lz6` adds two aligned
  lines (`00603!`) saying lz6 is experimental.
- The detail that was dropped (other zpaq tools reject these blocks cleanly and
  still list the archive) stays in the README.

### [65.2k-pre25] - 2026-09-23

**New `-ma:lz6`: a fast, low-CPU codec whose archives open in any zpaq.**

> **lz6 is experimental and subject to major changes.** What can change is lz6's
> *encoder*: its ratio, speed and levels, so `-ma:lz6` may compress differently
> from one zpaq-std release to the next, and its levels may be renumbered. What
> cannot change is the *block format* `-ma:lz6` writes, which lz6 froze as its
> portable profile: every archive already written carries its own decoder and
> stays readable, by zpaq-std and by any other zpaq. Any future lz6 format would
> get a new name, never this one.

#### `-ma:lz6`

[lz6](https://github.com/YadeWira/lz6) (BSD-2) writes the same block format as
LZ5 v1.5, frozen by lz6 as its portable profile. So `-ma:lz6` blocks carry the
same ZPAQLZ5 decoder as `-ma:lz5`, unchanged, and zpaq 7.15 and zpaqfranz extract
them byte for byte.

- **Level 0 (default)** is lz6's fast encoder: low CPU, the use case of backups
  of servers and VMs. **1–15** are its HC levels.
- The window is capped at **4 MB** (lz6's `*_window` API), so a foreign zpaq
  needs 4 MB per thread, not 16. lz6 measured the cost at +0.13% (dickens) and
  +0.75% (samba) for the fast encoder.
- The code is copied unmodified from lz6 commit `a8e1b51` (`v1.6.4-pre` plus a version-number fix), in `compressors/lz6/`
  (see `VERSION`). Every global symbol is `LZ6`-prefixed, so it links next to
  LZ5 without clashes.

Measured on 19.9 MB (text, binary, 3 MB of random data), one thread:

| method | archive | CPU | opens in zpaq 7.15 |
|---|---|---|---|
| `-m1` | 8.47 MB | 1.11 s | yes |
| `-ma:lz4f` | 13.96 MB | 0.26 s | no |
| `-ma:lz5f` | 10.52 MB | 0.31 s | yes |
| **`-ma:lz6`** | **10.22 MB** | **0.31 s** | **yes** |
| `-ma:lz6:15` | 8.34 MB | 5.70 s | yes |

**Compatibility.** The blocks are tagged `zpaqstd-ma2:lz5-lz6:`. pre24
recognises the ZPAQLZ5 bytecode and does not run it, so it needs to find
`zpaqstd-ma2:lz5` in the comment to decode natively; with a plain `lz6` tag it
would have handed back the compressed bytes. With this tag pre24 decodes them
with its LZ5 decoder, which reads lz6 blocks identically (checked on lz6's 23 test
vectors). **Every version from pre20 on extracts `-ma:lz6` archives** (measured
on pre20, pre23 and pre24).

#### Tests

`suite_ma_corre` covers 22 codecs and requires zpaq 7.15 to extract `lz6`;
`difftest` covers `-ma:lz6`.

### [65.2k-pre24] - 2026-09-23

**`-ma:lz5` archives open in any zpaq: zpaq 7.15, zpaqfranz, and older
zpaq-std.** It is the first `-ma` codec that is portable.

#### ZPAQLZ5: the block carries its own decoder

Every `-ma:lz5`, `-ma:lz5hc` and `-ma:lz5f` block now carries an LZ5 block
decoder written in ZPAQL as its post-processor, the same way zpaq's own `-m1`
carries its LZ77 decoder. Any zpaq runs it without knowing what LZ5 is.

- About **430 bytes** of bytecode per block. The window (4 MB) is declared in
  the block header, not in the program.
- In other tools it decodes at **62–103 MB/s** with the ZPAQL JIT and 11 MB/s
  without.
- **zpaq-std does not run it.** When the post-processor loads a program that
  matches the canonical ZPAQLZ5 bytecode byte for byte, it switches to
  pass-through and decodes LZ5 natively. The paranoid `p` command keeps no such
  shortcut, on purpose.
- The segment SHA-1 is the original data's, which is what a foreign zpaq checks.
- The program is **frozen**: every archive carries its own copy and zpaq-std
  recognises it byte for byte. A different decoder would be added alongside.
- zpaq-std prints `00602:` instead of the non-portable warning `00596!` when it
  creates these archives.

The other 18 `-ma` codecs stay non-portable, still marked so other tools reject
them cleanly. The roadmap for the rest is in issue #2.

**Compatibility.** The new blocks are tagged `zpaqstd-ma2:` instead of
`zpaqstd-ma:`. With the old tag, pre21–pre23 would run the ZPAQL and then decode
LZ5 a second time (measured: `31319`). No released version knows the new tag, so
**every version from pre20 on extracts the new archives** (measured on pre20 and
pre23). Old `-ma:lz5` archives still open in pre24. Each block is about 437
bytes larger.

#### Tests

- `suite_ma_corre` also checks that zpaq 7.15 extracts `lz5`, `lz5hc` and
  `lz5f`; against pre23 it reports all three `NO-PORTABLE`.
- `difftest` also covers `-ma:lz5`.

### [65.2k-pre23] - 2026-09-23

**`-ma:bzip3` works for the first time. It never compressed with bzip3 before —
not once, since the initial commit — and every test said it was fine.**

#### `-ma:bzip3` was dead, and nothing noticed

Asking for `-ma:bzip3` produced an archive **byte-identical to `-m1`**, at every
level. The call to `bz3_compress()` passed `out_size = 0`, and libbz3 reads that
argument as the **capacity** of the output buffer ("make sure to set out_size to
the size of the output buffer"); it returned `BZ3_ERR_DATA_TOO_BIG` every time,
and the block silently fell back to the native method.

It went unnoticed because a codec that does nothing is perfectly reversible:
storing the block natively round-trips too. `suite_core` checked `-ma:bzip3` in
all 263 of its cases and passed. The symptom that gave it away was a README
cell — the documented default level made no difference, because no level did.

Fixing it exposed **two bugs in libbz3 1.5.3** itself, both fixed upstream in
**1.5.4**, which is what now ships:

- when the input is an **exact multiple** of the block size, the compressor wrote
  the **last block empty** (`size = in_size % block_size` is 0) — data that
  cannot be recovered;
- the decompressor **rejected incompressible blocks** (it compared a block's
  compressed size against the uncompressed block size instead of
  `bz3_bound(block_size)`).

Neither ever reached an archive in the field, for the same reason the first bug
was invisible: zpaq-std had never written a bzip3 block. So updating costs no
compatibility. Measured after the fix, on the difftest corpus: text −29 %,
binary −22 %, images −25 %, mixed −9 %.

**Compatibility.** A new `-ma:bzip3` archive **may not open in pre21 or pre22**:
their decoder is 1.5.3, which rejects incompressible blocks. Measured: level 1
over data with random content fails there with `31319 bzip3 decompression
failed` — loudly, never with wrong data. Upgrade the machine that restores first.

#### A test that checks the codec actually ran

`test/testlab/suite_ma_corre.sh`: over compressible text, each of the 21 `-ma`
switches must leave its `zpaqstd-ma:<algo>:` comment in the archive **and** come
back byte for byte. Validated against pre22, where it reports exactly the bug
this release fixes:

```
bzip3    marca=0  ida_vuelta=OK    NO-CORRE
```

The round trip passes and the suite still catches it. `difftest.sh` now covers
`-ma:bzip3` as well.

#### README defaults, all four now match the binary

`lzh` is 4 (the README said 1), `bzip3` is 9 (said 5), `lzfse` is 1 (said 0, and
0 and 1 give the same output — it has one internal level). None of the three
ever had an explicit default in the code; `git log -S` shows the README rows were
written with nothing behind them, so the behaviour users have always had is the
code's, and the README is what changed. (`bsc` was the opposite case, fixed in
the code in pre21.)

#### Reproducible Windows builds

The `.exe` builds are now byte-identical from one build to the next. Before, two
builds of the same source differed in 4 bytes: the PE link timestamp and the
checksum derived from it. `-Wl,--no-insert-timestamp` alone does not fix it —
the post-link `strip` rewrites the header with the current time — so `strip` runs
with `SOURCE_DATE_EPOCH` (default 0). The published binary can now be checked
against the tested one with `sha256sum`.

#### Verification

Full battery green: suite_core 263, flags 117, cmds 38, extra 15, glob 11,
robust 24, **ma_corre 21/21**; golden gate 136/136, 100/100, 116/116; os_msgs
25/25; both pinned corpora clean. `difftest` against pre22: 119 comparisons, 5
divergences, **all of them `-ma:bzip3`, none native**. Real Windows 7 SP1, x64
and x86: bzip3 compresses at levels 1 and 9 over data with random content and an
exact-multiple block, `t` and `x` pass on both, the archives return to Linux
matching by sha256, and they carry the bzip3 comment — the codec really ran.

### [65.2k-pre22] - 2026-09-22

**One fix: an archive whose hashes an older version had already zeroed never
recovered, and `v` reported those files as FAILED forever.**

This is a follow-up to upstream issue #282, whose original symptom was already
fixed in 65.1 and therefore in pre21: when **only a file attribute** changes (not
size, not date), the file is not re-read, and older versions stored a zero hash
and printed `ERROR expected N getted 0 bytes`. It affected **Linux and Windows**
alike, in every release up to and including pre20.

65.1 fixed it by **carrying the hash over** from the previous version instead of
re-reading. That is correct whenever the previous hash is good. When it is not,
`carryoverhash()` rightly refuses it — and the code then wrote the zero anyway.
Two consequences, both measured on pre21:

- **An archive already damaged by pre20 or earlier never heals.** Every later
  attribute-only change carries the zero into the new version, so `v` keeps
  failing no matter which version wrote the latest entry.
- **Changing the hash algorithm between runs** and then changing an attribute
  produces the same zero, on a clean archive.

The root cause is two decisions that do not talk to each other: *which files to
re-read* looks at date and size; *which entries to write* also looks at the
attribute. An attribute-only change falls between them. The fix goes at the
first one: when only the attribute changed **and there is no usable previous
hash**, re-read the file. The content did not change, so dedup finds the same
fragments — it costs one read, not space. The attribute test is **the same
expression** the write side uses, on purpose: if the two drift apart, the gap
reopens.

Verified on Linux and on real Windows 7 SP1 with `attrib -A` (the trigger from
the original report):

| case | pre21 | pre22 |
|---|---|---|
| archive damaged by pre20, then an attribute change | `v` FAIL | `v` OK, 1 re-read |
| hash algorithm changed, then an attribute change | `v` FAIL | `v` OK |
| healthy archive, attribute change | OK | OK, **0 re-reads** |
| file genuinely unreadable | reported | **still reported** |

The last two rows are the ones that must not change: a healthy archive keeps the
fast path, and a file that really cannot be read is still an error.

Full battery green; `difftest` against pre21 gives **0 divergences** — the fix
changes no archive bytes outside the attribute-only path.

Note for archives already affected: the **old** versions keep their zero hash,
because a journaling archive never rewrites history. What heals is the latest
entry, which is what `v` checks. Any change that makes zpaq-std re-read the file
repairs it; an attribute change now does too.

### [65.2k-pre21] - 2026-09-22

**The base moved to zpaqfranz 65.2, two codecs were brought up to date, and an
`-ma` archive now says what it is instead of looking like a corrupt zpaq.**

#### `-ma` archives declare themselves (issue #1, kaitz)

An archive holding `-ma` blocks cannot be extracted by any other zpaq — the
payload is compressed by a codec no other implementation has. That much is
inherent. What was wrong is that it did not *say so*: same `.zpaq` name, same
magic bytes, a header that is byte-for-byte standard, and `zpaq l` listing the
correct original sizes and printing `all OK`. Only extraction failed, and it
failed on a fragment hash — which is what a genuinely corrupt archive looks like.

Two changes, both measured against zpaq 7.15 and zpaqfranz 64.8j:

- **The `-ma` blocks are now tagged with a post-processing type no zpaq knows**,
  so other tools reject them by name: `skipping [2..2] at 1319: unknown post
  processing type`. They still list the archive correctly and, in a mixed
  archive, still recover the native files. Exit status is non-zero and **no file
  is ever written** — verified in every case.
- **Creating one prints a warning** (`00596!`) naming what it means, because that
  is the one moment where choosing `-m0`…`-m5` is still free.

The tag is placed **per block, from the block's own `zpaqstd-ma:` comment** — not
from a global flag. That matters: the first attempt marked by a global and caught
the index blocks too, which corrupted the listing other tools produce (`N
fragments have unknown size`, wrong file count). It also means a block is tagged
only when it really carries external payload: incompressible input under
`-ma:zstd` produces zero tags and stays universally readable. Attempts to forge
the tag through `-comment` or a filename do not work — the field is ours.

**Compatibility is one-way, in the useful direction.** This version reads
everything written before it (verified over pre9…pre20 × 7 codecs, plus native,
on Linux and on Windows 7 x64/x86); older zpaq-std versions cannot read the new
`-ma` blocks. Native `-m0`…`-m5` output is unchanged, so old versions and every
other zpaq still read it. In a mixed or appended archive an old version still
recovers everything it could recover before, file by file. **Upgrade the machine
that restores before the one that compresses.**

Giving these archives their own extension was tried and **backed out**: renaming
breaks two paths that build names by hand — multipart wrote parts zpaq-std itself
could no longer find, and the backup index assumes the exact length of
`_00000001.zpaq`. That is the naming machinery behind the 46 GB CLAAS case, so it
gets its own change and its own test pass.

#### Codecs up to date (rule 3)

- **libdeflate 1.24 → 1.26.** Changes no output at all: the only edit to
  `deflate_compress.c` is accepting level −1 as an alias for 6, the rest is build
  and portability work. `-ma:deflate` is bit-exact against pre20 at every level.
  Note 1.26 now **requires a C11 compiler** — it dropped its own `restrict`
  fallback. All three toolchains here report `__STDC_VERSION__ 201710L`.
- **lzav 5.8 → 5.17.** This one does change its output: archives come out ~0.5%
  smaller at the default level, ~0.3% at `-ma:lzav:1`. Old archives keep working
  in both directions — `LZAV_FMT_MIN` is 2 and the 5.17 decompressor still
  handles format 2 and 3, while 5.8 already wrote format 3.

Both vendored trees were verified pristine against upstream before being
replaced, so nothing local was lost.

#### `-ma:bsc` ran at the wrong default

The clamp block carried `if (g_ma_level<1) g_ma_level=3;`, which was **dead
code**: the generic `else if (g_ma_level<1) g_ma_level=1;` fifty lines above had
already raised the value, so the condition could never be true. A bare `-ma:bsc`
fell through to `else g_ma_level=9` and ran at ST5 instead of the documented ST3.
This is the same defect the `hs`/`lzav` comment in the same function describes
fixing for those two; it had stayed alive for bsc. The default now lives with the
other explicit defaults. It is a real behaviour change: a bare `-ma:bsc` is now
faster with a slightly worse ratio, which is what the README has documented all
along.

Two more README cells were wrong and are corrected: the default for `-ma:lzav`
and `-ma:hs` is 1, not 0 — both pinned to 1 in the source, and measured.

#### Verification

`difftest` covered neither of the codecs being updated — `-ma:deflate` and
`-ma:lzav` were missing from `METHODS`, so the differential tool was blind
exactly where it was needed. Both added. Three testlab scripts had also drifted
between their repo copy and the working copy; `pin_corpus.sh` was the old
one-corpus version, which is why `corpus-raster2` was going unverified.

Full battery green on the release binary: suite_core 263, flags 117, cmds 38,
extra 15, glob 11, robust 24; golden gate 136/136, 100/100, 116/116; os_msgs
25/25; both pinned corpora clean. `difftest` divergences are confined to `-ma`
methods, none native, every one with the signature `bit=NO A_lee_B=NO B_lee_A=SI
l=SI t=SI`. Real Windows 7 SP1, x64 and x86: old archives read, new archives
written there return to Linux matching by sha256, and a native `-m5` written on
Win7 still opens in zpaq 7.15.

### [64.8j-pre20] - 2026-09-18

**Housekeeping. No change to compression and no change to any archive.**

- **The CUDA source in bsc is gone** — or rather, the half of it that could go.
  bsc ships optional GPU support (`libcubwt.cu`, `st.cu`) that this project never
  compiles: `LIBBSC_CUDA_SUPPORT` is defined nowhere, there is no `nvcc` in the
  Makefile, and the binary carries no CUDA symbol and links no CUDA library. The
  two `.cu` implementations (171 KB) are removed. The `.cuh` headers **stay and
  cannot go**: `bwt.cpp:41` and `st.cpp:43` include them with no preprocessor
  guard, so deleting them breaks the build — verified, not assumed. Recorded in
  `compressors/bsc/LEEME-cuda.md` so a future re-vendor knows this copy is no
  longer pristine.
- **`docs/PRECOMP-DESIGN.md` deleted**: the design of `-pc`, removed in pre14.
  Its own first line read "Status: DESIGN / not implemented", so it was
  misleading before the feature even went.
- **The five `## [Unreleased]` headings inherited from zpaqfranz** are relabelled
  `## Planned at the time of [60.x]`. They were never unreleased versions: each is
  a wish-list attached to the release below it, every entry starting with
  "Planned". Giving them version numbers would have been a nicer-looking lie.
- **Two Windows XP leftovers.** The alternate-streams APIs
  (`FindFirstStreamW`/`FindNextStreamW`) are still loaded through
  `GetProcAddress` because XP lacked them; the target is Windows 7 and those APIs
  exist since Vista, so the comment now says the dynamic load is vestigial rather
  than necessary. And the failure message said "Alternate streams not supported in
  Windows XP" — those APIs exist since Vista, so if they are missing it is not
  the version. It now states what the user actually needs: ADS are unavailable
  because `FindFirstStreamW` was not found. (The COM/OLE dynamic-load refactor
  stays deferred.)
- A Makefile comment still credited libdivsufsort's extraction to "fase 0 del
  plan de Rust"; that plan is cancelled and the extraction stands on its own.

Verified: `-m1`/`-m5`/`-ma:bsc`/`-ma:zstd` **bit-exact** against pre19 — `-ma:bsc`
in particular, since bsc is the library whose files were touched.

### [64.8j-pre19] - 2026-09-15

**`-ytool` removed.** It handed files to the external ytool binary to precompress
recompressible streams before fragmentation, never left the experimental stage,
and is gone: the `add()` hook, the container gating, the prefetch encode path,
the parallel reverse post-pass, `compressors/ytool/` and `suite_ytool.sh`.
About 506 lines and 49 KB of binary (6,951,960 → 6,902,808).

**With it goes the last external dependency.** The README used to carry an
exception — "`-ytool`, and only that flag, needs something installed on the
host". There is no exception now: every flag works with nothing installed.

Unlike `-mf`, a `-ytool` archive **does** need code to be read back: it stores the
`zYTL` container, not the original. So the reverse is gone but the *detection*
stays — a 4-byte magic check that warns per file (`00568!`) instead of leaving a
compressed file on disk behind an "all OK" summary. Same treatment `zPCF` already
had. Use pre18 or earlier to recover such files.

The prefetch pool survives, because it does two jobs and only one was `-ytool`:
the other is the front-end parallel fragmentation shipped in pre20. Renamed to
match what is left of it: `YtPrefetch`→`FrontPrefetch`, `YtConsumeGuard`→
`FrontConsumeGuard`, `yt_K`→`front_K`, and the `Kind` enum loses `CONTAINER`.

**A bad rename from the previous change, fixed.** `pc_info()` became `yt_info()`
in the `pc_*`→`yt_*` sweep. It was never the `-pc` precompressor: `pc` there meant
*PC*, the platform — it prints the Windows version, whether the CPU is Intel/AMD
and whether the JIT applies. It is now `platform_info()`. Applying a mechanical
rename without reading each symbol is exactly the failure this whole cleanup was
meant to prevent.

Also corrected: the `-pc` rejection message claimed "archives already made with
-pc still extract normally", which has been **false since pre14**, when the
decoder went. It now says they cannot be reversed by this build.

Verification: `-m0`..`-m5` plus `-ma:zstd`/`ppmd`/`bzip2` **bit-exact** against
pre18; suite_core 263, suite_flags 117, suite_cmds 34, suite_extra 14, suite_glob
11, suite_robust all verdicts correct; difftest 98 comparisons, 0 divergences;
golden gate 136+116+116 with 0 failures; both pinned corpora unchanged. os_msgs
reports 19 differences against pre18 and every one is the **same single line** —
the `-ytool` entry in the `-debug3` flag dump; the new binary against itself is
25/25.

**`pc_*` renamed to `yt_*`, and one dead function removed.** After `-pc` went in
pre14, the code that survived kept its `pc_` prefix even though every one of
those symbols now forwards to `-ytool`. That prefix is a trap: it already nearly
cost `-ytool` once, when `pc_reverse_file()` was about to be deleted by line
number during the `-pc` removal without reading it first — it handles `zYTL`
containers and `-ytool` depends on it.

Renamed, 76 occurrences: `PcfPrefetch`→`YtPrefetch`, `PcfConsumeGuard`→
`YtConsumeGuard`, `PcRev`→`YtRev`, and `pc_K`/`pc_reverse_file`/`pc_reverse_list`/
`pc_transform_encode`/`pc_take_or_encode`/`pc_membuf*`/`pc_tmpname`/`pc_info`/
`flagpc_file` to their `yt_` equivalents. The prefetch `Kind` enum went with
them: `NOTPC`→`NONE`, `PCF`→`CONTAINER`.

`pc_transform_candidate()` is **deleted**. It forwarded to `yt_magic_candidate()`
and nothing called it — the compiler had been saying `defined but not used` on
every build since pre14, and the comment above it claimed both it and its twin
were shared by the prefetch worker and the inline path, which was true of only
one of them.

Also corrected about 15 comments that still described live code in terms of
`preflate` and PCF, neither of which exists any more. The mentions that remain
are the ones that should: the record of the removal, and the `zPCF` magic check
that warns about archives this build can no longer reverse.

No behaviour change, and it is checkable rather than asserted: `-m0`..`-m5` plus
`-ma:zstd`/`ppmd`/`brotli`/`bzip2` are **bit-exact** against pre18.

### [64.8j-pre18] - 2026-09-15

**Last traces of `-mf` gone.** pre17 removed the feature but kept a rejection
handler and a README section for anyone who had used it. There is no one: it was
never used in production, so the compatibility scaffolding protected nobody.

With that out, **this source now differs from pre14 — which predates `-mf`
entirely — only in the 45 `seppuku()` → `seppuku(2)` exit codes from pre16**, and
two blank lines. The feature has left no trace in the code at all.

One consequence worth stating: `-mf5` is now an unrecognised flag like any typo.
It prints `00562! Unknown option ignored`, exits 0, and compresses with the
default method. The pre17 handler existed to stop exactly that; it is gone
because there are no scripts to protect.

`-m0`..`-m5` and `-ma:zstd`/`-ma:ppmd` remain bit-exact against pre17. The
CHANGELOG entries for pre15 through pre17 stay: they are the record that the
feature existed and why it went, which is the one thing worth keeping about it.

### [64.8j-pre17] - 2026-09-14

**`-mf` removed.** The zpaqf model set shipped as `-mf1`..`-mf5` in pre15 and
pre16 and is gone again: `makeConfigF`/`compressBlockF`, the LZMA reader, the
image detector, the `-mf`-gated text test, and `compressors/lzmasdk/` with it.
About 2,550 lines of source and 203 KB of binary (7,155,224 -> 6,951,984).

**Existing `-mf` archives are unaffected and need no old build to read.** A `-mf`
archive is an ordinary zpaq archive: the model travels inside the block header as
ZPAQL bytecode, so decoding never depended on any of the removed code. This was
verified while the feature still existed — pre13, which predates `-mf` entirely,
extracted all five levels across seven corpus shapes, 70 round-trips with zero
failures. That is the opposite of `-pc`, where the decoder *was* code and
removing it orphaned archives.

`-mf1`..`-mf5` now report `00574!` and exit 2 rather than falling through to the
generic "unknown option ignored", which would have silently compressed with the
default `-m1`: a script pinned to `-mf5` would have quietly lost the level.

Everything the feature was gated behind was additive, and the removal is
measurably clean: `-m0`..`-m5` and `-ma:zstd`/`-ma:ppmd`/`-ma:brotli` all produce
**bit-exact** archives against pre16.

Kept from the `-mf` work, because they stand on their own:

- `corpus-raster` is retired and replaced by `corpus-raster2`, filtered by magic
  instead of by extension. The old one had 8 of 10 files that were not the images
  their names claimed, so the raster figures in the pre15 notes measured
  something else. Reason recorded in `corpus-raster-RETIRADO.txt`.
- `pin_corpus.sh` now pins every corpus rather than only the main one, so neither
  can drift unnoticed.
- `suite_extra`'s version count expected 4 from a scenario whose four `a` calls
  include one over identical content, which writes no version -- exactly what the
  assertion one line above demands (`delta=0 bytes`). The test asked for a no-op
  add to both write nothing and create a version. Corrected to 3; pre13, pre16
  and this build all report 3, so it was never a regression.

### [64.8j-pre16] - 2026-09-13

**45 error paths reported failure with exit code 0.** `seppuku()` takes an exit
code that defaults to 0, and its own comment already says command-line errors
must pass a non-zero one — but 45 call sites printed an error and then called it
bare. A script checking `$?` saw success on a failed allocation, a null pointer,
an unreadable file, `cannot write on %s`, even "You must enter the exact
password TWICE". Nine of them were followed by a dead `return 2` that could
never run, which is what made the defect visible.

All 45 now pass 2. They were identified by the message marker the codebase
already uses — `!` for errors, `:` for information — and every one was read
before changing: all are genuine failures, none is a "job done, quit".

Reproducible against pre15, no special setup: give two different passwords when
creating an encrypted archive.

```sh
printf 'uno\ndos\n' | zpaq-std a new.zpaq file.txt -key
# pre15:  51852! You must enter the exact password TWICE   -> exit 0
# now:    51852! You must enter the exact password TWICE   -> exit 2
```

**`make clean` left 135 object files behind.** It removed only the binary, so a
cross build straight after a native one relinked the host's objects and died on
`undefined reference to franz_malloc(unsigned long)` — Linux's `size_t`
surviving in a mangled name MinGW spells differently. It now sweeps `*.o` by
name rather than by an explicit list of the `*OBJ` variables: the objects sit at
five different depths under `compressors/`, and a list goes stale the next time
a library is added, which is how this got in. Verified by running the sequence
that used to fail: native, `clean`, cross, `clean`, native.

### [64.8j-pre15] - 2026-09-13

**zpaqf model set as `-mf1`..`-mf5`.** `makeConfig` and `compressBlock` from
[zpaqf](https://github.com/kaitz/zpaqf) (Kaitz's fork of zpaq 7.15) are carried in
alongside ours as `makeConfigF`/`compressBlockF`, and `-mfN` routes data blocks
through them. Everything is additive: `-m1`..`-m5` are not touched and still
produce byte-identical archives to every previous release, verified by difftest
against pre13. `-mf` output is an ordinary zpaq archive — the model is ZPAQL
bytecode in the block header — and pre13 extracts every `-mf` level correctly.

Measured against `-mN`: `-mf5` is **−4.1% on text, −2.8% on binaries, −14.9% on
non-ASCII names**; `-mf3` is **−6.5% on binaries and −14.3% on raster** but +8.0%
on text; `-mf4` only helps on text; `-mf1`/`-mf2` come out byte-identical to
`-m1`/`-m2` (zpaqf did not change those two levels).

Most of the `-mf5` text gain turned out not to be the models at all but **one line
of type detection**: zpaq only scores a fragment as text when a letter, digit, `.`
or `,` is followed by a *space*, so newline-terminated source files score as binary
and never reach the text models. zpaqf adds the newline test. (Upstream writes it
as a condition ending in `|| '}' || '>'`, which are the constants 125 and 62, so
the whole guard is always true and the test is just the newline.) It is applied
under `-mf` only — applying it to `-m` would change the type byte, hence the
models, hence the bytes of every plain `-m` archive ever published.

`-mf3` needed the LZMA encoder that zpaqf's transform 14 assumes, so the LZMA SDK
(Igor Pavlov, **public domain**) is vendored at `compressors/lzmasdk/`, 6 sources
built single-threaded with `-DZ7_ST`. Only the encoder is involved: decoding is
the ZPAQL postprocessor stored in the archive, which is why `-mf3` archives read
back on binaries that have never heard of the SDK.

Two things from zpaqf are deliberately **not** here. **WBPE** (transform 13) is
GPL-3 against this project's MIT, so it is deleted from the source rather than
left behind an `#ifdef` — shipping it either way would relicense the project.
And zpaqf's image/stream detector is woven through its fragmentation loop instead
of being a liftable function; without it `-mf` never selects the image models,
which is why raster gains nothing at `-mf5` while `-mf3` (which reaches LZMA by a
different route) still gains 14%.

Verification: **70 round-trips** across all five levels and seven corpus shapes,
each extracted with both the new binary and pre13, which knows nothing about
`-mf`; **difftest 98 comparisons against pre13 with 0 divergences**; the golden
gate over all three sets (136 + 116 + 116) with 0 failures; os_msgs 25/25;
suite_core 263 round-trips and suite_flags 117 combinations, no failures. On
Windows: x64 compresses and extracts every `-mf` level under wine, and the
x86 build (extract-only by design) reads them back -- as does the published
pre13 x86.

Also noted while doing this: `make clean` only removes the binary, not the 131
`.o` files under `compressors/`, so a cross build straight after a native one
links host objects and fails with `undefined reference to franz_malloc(unsigned
long)`. Wipe `*.o` between targets.

### [64.8j-pre14] - 2026-09-10

**`-pc` removed entirely — decoder included.** pre13 kept the decoder so existing
`-pc` archives would still extract; that reasoning assumed archives in the field.
There are none, so the rest went too: `compressors/preflate/` and
`compressors/zlib/`, **87 source files and 2.3 MB**, and about **410 KB off the
binary** (7,357,480 -> 6,947,888 on Linux; similar on both Windows targets).

A `.zpaq` written with `-pc` by pre13 or earlier can no longer be reversed.
Extraction leaves the PCF container on disk and warns per file with `00566!`,
naming pre13 as the version that can still do it. Detecting that case needs only
the 4-byte `zPCF` magic, so the warning costs nothing.

What did **not** change: `pc_reverse_file()` and the parallel reverse post-pass
stay, because `-ytool` uses them. Reading that function before deleting it by line
number is the only reason `-ytool` did not break — it handles `zYTL` containers
first and only then fell through to PCF.

Tested across every algorithm: **263 core round-trips and 117 flag combinations
with no failures** (all 21 `-ma` codecs plus `-m0..-m5`), difftest 98 comparisons
against pre13 with 0 divergences, the golden gate 9 cross-checks with 0 failures,
and os_msgs 25/25.

The `pc-legacy` golden set is retired with its reason recorded: by design it can
no longer pass, and the archives are kept as evidence that the decoder existed.

---

### [64.8j-pre13] - 2026-09-10

**`-pc` removed as an encoder.** The older preflate/PCF precompressor no longer
creates anything; `-ytool` handles DEFLATE and more, so there is no reason to keep
two parallel paths through the compressor. Passing `-pc` (or `-pcc`) now says what
to use instead rather than reporting an unknown option.

**Archives already made with `-pc` still extract normally, and keeping that true
is why preflate and the vendored stock zlib stay compiled.** Reversing a PCF
container re-encodes it to prove the container is authentic — otherwise a verbatim
file that merely begins with the `zPCF` magic could be wrongly "reversed" — so the
decoder needs preflate's encoder and zlib. Dropping them would make existing
archives unreadable, so only the encoder is gone.

A golden set (`pc-legacy`) was created *before* the removal for exactly this: six
`-pc` archives written by pre12, which every later build must still extract
byte-for-byte. All three targets pass it 6/6.

Also fixed a real limitation in the golden gate found while adding that set: it
compared the **whole** corpus manifest, so adding a new corpus case invalidated
every earlier golden set — the corpus could never grow. It now compares only the
cases each set actually uses.

---

### [64.8j] - 2026-09-10

Eleven pre-releases. The first half added the `-ytool` precompressor and removed
`-sa`; the second half is almost entirely bug fixes, most of them found by
building a test harness and pointing it at the *published* binaries.

**The archive format is unchanged throughout.** One behaviour change is worth
calling out: since `pre11`, filenames with characters outside the Basic
Multilingual Plane are written correctly on Windows, so those bytes differ from
every earlier release (see below).

#### Filenames and the OS boundary

- **`pre11`** — `wtou()` (UTF-16 → UTF-8, Windows only) emitted a 3-byte sequence
  for every UTF-16 unit ≥ 2048, **surrogates U+D800–U+DFFF included, without
  pairing them**. A character outside the BMP *is* a surrogate pair, so it was
  stored as CESU-8 rather than UTF-8 — `f0 9f 8e 89` became
  `ed a0 bc ed be 89`. Its inverse `utow()` always handled the 4-byte case
  correctly, so Windows → Windows round-tripped by accident while
  Windows → archive → anywhere else produced a corrupted name. Affects emoji, CJK
  from extension B up, most mathematical and musical symbols. Romanian ș/ț, BMP
  CJK, Greek and Cyrillic were never affected, which is why it went unnoticed.
  A *lone* surrogate is deliberately left on the old 3-byte path: it cannot be
  represented in UTF-8 at all, and that encoding is exactly what `utow()`
  reverses — mapping it to `?` would lose the file's name. Archives written
  before this release keep their bytes and still extract as they did.

- **`pre8`** — seven Windows fixes, all found chasing a report that an archive
  "would not extract in Romanian". **It was never about the language**: a 46 GB
  multi-part archive, a destination without room for it, and an installer running
  the one mode that hides every error message. `fopen()` now goes through
  `_wfopen(utow(...))`, so paths outside the system codepage work; the free-space
  check measures the volume that actually contains the destination rather than
  truncating to the drive letter; a full disk aborts the run instead of
  continuing; and `-innosetup` no longer swallows errors and warnings.

- **`pre9`** — four pre-existing bugs. The serious one: `jidacreset()` cleared
  `edt` but not `vf`, which holds iterators *into* `edt`, so the next scan
  appended to a stale `vf` and `add()` read a file nobody had selected. On
  Windows `-append` died with an access violation and silently dropped the
  appended file; on Linux it segfaults or reports a bogus
  `HOUSTON expected/done`. The other three: the writability probe tested the
  filesystem **root** for any bare relative name, the POSIX branch of the
  free-space check reported 0 bytes free for any destination that did not exist
  yet, and the Windows branch gave up on a bare relative name.

#### Precompression

- **`pre4`** — new **`-ytool`**, superseding `-pc`. Instead of the built-in
  preflate path, zpaq-std shells out to
  [ytool](https://github.com/YadeWira/ytool) (a Free Pascal recreation of xtool),
  which detects far more embedded streams: gzip / zlib / ZIP / PDF DEFLATE
  **plus** JPEG, PNG, MP3, raw WAV/PCM and LZO. Measured **−12.1% vs plain and
  −5.2% vs `-pc`** on a mixed corpus with `-ma:flzma2`. Safe by construction: a
  file is stored as a ytool container only if `decode(encode(x)) == x` was proven
  byte-for-byte at encode time, and the container carries the original's size and
  CRC-32 so extraction re-checks the reversed bytes.
- **`pre5`** — container gating. `-ytool` used to look only at a file's first
  bytes, so a **`.tar`** was a no-op and the recompressible files inside it were
  invisible. Now a file with no offset-0 magic that looks like a container gets
  ytool's cheap detect-only `-scan` probe. Also made the output invariant across
  thread counts.
- **`pre3`** — **`-sa` removed entirely**, along with the vendored packJPG.
- **`pre2`** — `-pc` no longer touches the PNG family, reserved for a dedicated
  transform.

#### Other

- **`pre10`** — `libdivsufsort-lite` lifted out of the monolith into its own
  module and namespace. No behaviour change: byte-identical output, verified with
  84 differential comparisons. This unblocks separating the format core.
- **`pre6`** — six bugs from a full `-ma`/`-m` sweep: a `heatshrink` window size
  that overflowed its `int16_t` search index and spun forever on inputs ≥ 64 KB,
  short-alias flags in their space form, an invalid `-ma` name that carried on
  instead of stopping, password handling at EOF, and an exit code that claimed
  success after errors.
- **`pre7`** — `-innosetup` GUI: Cancel now runs the same abort path as Ctrl+C
  instead of killing the process, keyboard and `[x]` work, and the progress
  readouts are honest.
- **`pre1`** — version bump to 64.8j, and a password can be passed through the
  `FRANZKEY` environment variable.

#### Verification harness

Added under `test/testlab/`, and worth mentioning because two of the bugs above
were found by it rather than by a user: `golden_gate.sh` checks that the current
build still extracts `.zpaq` files written by *published* releases; `os_msgs.sh`
covers destination shapes and the numbered messages that nothing else looked at;
`difftest.sh` compares two binaries for byte-identical output and
cross-readability; `pin_corpus.sh` pins the corpus so a comparison cannot
silently run on different inputs.

---

### [64.7g] - 2026-06-22

The `-innosetup` progress window, the `-pc` speed arc, and a parallel front-end.

- **`-innosetup`** (`pre4`–`pre14`) — a native Win32 progress window for
  installer use, modelled on 7-Zip's 7zG and styled like an Inno Setup wizard
  page: comctl32 v6 progress bar, the verb and percentage in the title bar, two
  columns of stat rows, Background / Cancel buttons, and automatic dark/light
  theme detection. `-innosetup:FILE` writes progress to a file instead.
- **Parallel front-end** (`pre20`) — read, hash and fragment now run in a worker
  pool ahead of the main thread, which had been the bottleneck on many small
  files.
- **`-pc` speedups** (`pre15`–`pre18`, `pre22`) — DEFLATE streams under 4 KB are
  stored verbatim; cross-file prefetch overlaps preflate with the rest of
  compression (prefetch cap later raised 8 → 32, ~2.2×); the reverse pass at
  extract time is parallel and needs no temp file; the original is hashed in the
  prefetch worker; and a zlib fast-path tries stock zlib configurations before
  paying for preflate analysis. A `-pcc` deep-scan variant was tried and
  **reverted** — it did not pay for itself.
- **`-ma:ppmd`** (`pre3`) — PPMd var.H from the 7-Zip SDK as an external codec.
- **32-bit builds are extract-only** (`pre15`) — heavy compression does not fit a
  ~2 GB address space reliably, so `a` is disabled there.
- **packJPG** (`pre19`) was added as an `-sa` step and later removed together
  with `-sa` in 64.8j-pre3.

---

### [64.7g] - 2026-06-08

**`-pc` faster.** Two speedups for the precompressor: (1) DEFLATE streams smaller
than 4 KB are stored verbatim instead of run through preflate — tiny streams cost
the full analyze+verify pass but save almost nothing, so this removes most `-pc`
overhead on archives with many small streams (ZIP members, small PDF/PNG streams)
at negligible ratio cost; (2) on 64-bit, `-pc` now runs preflate on upcoming files
in a small worker pool *ahead* of the main loop (cross-file prefetch), overlapping
the expensive encode with the rest of compression — ~1.5× on deflate-heavy sets.
The pool size is tied to `-t` (so it honours `-t0` and the 32-bit core cap), uses a
bounded RAM cache, consumes results strictly in order, and falls back to inline for
large files. Round-trip is bit-exact and the archive format is unchanged.

**32-bit build is now extract-only.** Heavy compression (large `-ma` dictionaries,
`-pc` loading whole files into RAM) does not fit a ~2 GB address space reliably, and
the 32-bit binary's real use is extraction (old Windows, installers). On a 32-bit
build the `a` command now exits with a clear message; **extract / list / test /
`-innosetup x` are unchanged**. Create or modify archives with the 64-bit build.

**New `-ma:ppmd` external compressor** — PPMd var.H (public-domain Ppmd7 from the
7-Zip / LZMA SDK), bundled under `compressors/ppmd/`. A context-modeling (PPM) codec,
a different family from the existing LZ/LZMA/BWT set; strong on natural-language text
(beats brotli/flzma2 by ~20% on prose) and a good pair with `-pc`. `-ma:ppmd:N`
selects the model order (2–32, default 6); 64 MB model, thread-safe, round-trip
verified. Bundled external algorithms: 17 → 18.

**New `-pc` precompressor (preflate stream recompression).** Reversibly decodes
embedded DEFLATE streams to raw before compression and re-encodes them bit-exactly
on extraction, so the `-ma`/zpaq stage compresses the underlying data instead of an
opaque blob. Auto-detected by content: whole-file **gzip/zlib**, **ZIP** members
(so `.jar/.apk` and OOXML `.docx/.xlsx/.pptx/.odt`), **PDF** FlateDecode streams, and
**PNG** IDAT (re-split across the original chunks with recomputed CRC-32). Bundles
[preflate](https://github.com/deus-libri/preflate) (Apache-2.0) under
`compressors/preflate/`. Self-describing (auto-reverses on a plain extract) and safe
(verify-then-fallback: non-round-tripping streams are stored verbatim). The per-file
franz hash records the original (so `-test`/`-verify` work); `file_crc32` records the
stored PCF stream (so the `t` test passes). Composes with `-ma` and `-chunk`. Typical
gain ~12–18% on already-compressed inputs with a strong second stage (e.g.
`-ma:flzma2`). Verified bit-exact on Linux, Windows 10 and Windows 7 SP1, and across
x64/x86. Targets Windows 7+ (`_WIN32_WINNT 0x0601`).

**New `-innosetup` flag** — replaces all normal output with *only* the progress
percentage: a single integer `0..100` per line, written to stdout and flushed
only when it changes, ending with a guaranteed `100` on success. Implies
`-silent` so nothing else reaches stdout. Designed for an Inno Setup installer
that runs zpaq-std (compress or extract) and reads the pipe with `StrToInt()` to
drive a progress bar. Works for both `a` (add) and `x`/`t` (extract), since both
go through the shared `print_progress()` hook. On **Windows**, `-innosetup` shows
zpaq-std's **own native progress window**, modelled on 7-Zip's *7zG.exe* and styled
like an Inno Setup wizard page: a comctl32 v6 progress bar on its own thread (embedded
RT_MANIFEST `win/zpaq-std.manifest`, links comctl32) with the operation and percentage
in the **title bar** (`Compressing... NN%%` / `Extracting... NN%%`), two columns of stat
rows — **Elapsed time, Remaining time, Total size, Speed, Processed, Compressed size,
Compression ratio** (the last two on `a`; shown as `-` on extract) — and **Background**
(minimise, keep working) and **Cancel** (confirm, then abort) buttons. It **auto-detects the OS dark/light theme**: on Windows 10+ it reads
`AppsUseLightTheme` and, when dark, paints a dark background + dark title bar (via
`dwmapi`) and a dark progress trough (via `uxtheme`), both loaded at run time so there
is no extra link dependency; on **Windows 8.1 and older** (no such setting) it stays
light. On **non-Windows the flag is ignored** (runs as if not passed). Verified on Linux + a Win10 VM (headless: no
crash/hang, round-trip bit-exact; window appearance is visual). *(Earlier dev builds
had stdout/file progress reporting and a `-innosetup:FILE` form; those were dropped in
favour of the self-contained GUI window.)*

**`-ma:hs` (heatshrink) and `-ma:lzfse` restored** — they had been removed
(see 2026-06-07 below) after crashing on Windows, but that crash was the *same*
`CC` cross-prefix bug as the other Windows `-ma` failures. With it fixed they work
on Windows too, so they are back. Bundled algorithms: 15 → 17.

**Windows: full `-ma` parity (all bundled external compressors)**

- Fixed a Makefile bug where `CC` was not cross-prefixed (only `CXX` was), so the
  bundled **C** codecs (flzma2, lz5, lizard, bzip2, bzip3, brotli, libdeflate, lzlib)
  were compiled with the host `cc` into host ELF objects and linked into the Windows
  PE — their relocations were wrong for the target and the codec functions returned
  garbage, so `-ma` silently fell back to zpaq's internal codec. C++ codecs (zstd,
  snappy, bsc, lzham) were unaffected (they use `$(CXX)`). Now all bundled C codecs
  build as proper target objects.
- Fixed the Windows `LZ4_compress_fast` stub (512-byte workspace → full `LZ4_stream_t`),
  so `-ma:lz4/lz4hc/lz4f` apply instead of falling back.
- Result: **full `-ma` round-trip verified on real Windows 10**, matching Linux.

### [64.7g] - 2026-06-07

**Windows 7+ cross-compile support**

- `make CROSS_COMPILE=x86_64-w64-mingw32-` now produces a self-contained
  `zpaq-std.exe`: static MinGW runtime (`-static -static-libgcc -static-libstdc++`),
  links only `msvcrt` + core system DLLs, `.comment` section stripped post-link so
  the image loads. bzip2 built with `-DBZ_NO_STDIO` (+ `bz_internal_error()`).
- Fixed a real cross-platform bug: 16 `sscanf` sites read an `int64_t` with `%ld`
  (32-bit on Windows) — now `SCNd64` + an unconditional `#include <cinttypes>`.
- Verified on real Windows 10 LTSC: `lz4`, `lzav`, `bsc`, `lzh` round-trip with
  matching SHA-1. Native Linux build unchanged.

**Removed `-ma:hs` (heatshrink) and `-ma:lzfse`**

- Both crashed on the Windows build (access violation / heap corruption from a
  build-/ABI-specific bug; valgrind-clean and working on Linux). Rather than ship
  a platform-divergent feature set, both algorithms were dropped entirely — sources
  removed from `compressors/`, dispatch/validation/help removed from `zpaq-std.cpp`.
- Bundled algorithm count: 17 → 15. Use `-ma:lzh`/`-ma:bsc` for high ratio,
  `-ma:lzav`/`-ma:lz4` for speed.

### [64.7g] - 2026-06-03

**Bundled external compression algorithms (no system dependencies)**

- New `-ma:<algo>:<level>` switch family for 18 bundled compression algorithms
- All libraries copied verbatim into `compressors/` (no `apt install`, no system libs)
- Each algo adds ~10 lines of C++ glue around a single one-shot compress/decompress API
- Per-segment marker `zpaqstd-ma:<algo>:<level>:<origSize>` in segment comment, so archives are self-describing and tolerate mixed algos in the same .zpaq
- Default level per algo; if external output is larger than `orig - 16` the original is kept (no regression)
- **Fail-loud validation**: unknown `-ma:` algo name (e.g. `-ma:lz6:9`) now errors out with the full list of valid algos, instead of silently doing nothing (zpaq's internal DCE+CM still runs, masking the typo)

**Algorithms added**

| Switch | Lib | Levels | Default | Source files |
|---|---|---|---|---|
| `lz4` / `lz4hc` / `lz4f` | LZ4 v1.10.0 | 1–12 | 9 | 2 .c |
| `zstd` | zstd v1.5.7 (amalgamated) | 1–22 | 3 | 1 .c |
| `flzma2` | fast-lzma2 v1.0.1 | 1–10 | 5 | 13 .c |
| `lz5` / `lz5hc` / `lz5f` | LZ5 v1.5 | 1–15 | 9 | 2 .c |
| `lizard` | Lizard v2.1 | 10–49 | 17 | 10 .c |
| `bzip2` | bzip2 v1.0.8 | 1–9 | 9 | 7 .c |
| `bzip3` | bzip3 v1.5.3 (block_size = level × 100 KB) | 1–9 | 5 | 1 .c |
| `brotli` | brotli v1.2.0 | 0–11 | 11 | 35 .c |
| `snappy` | Snappy v1.2.1 (Google, BSD-3) | 1–2 | 1 | 9 .cpp/.h (C++ with C wrapper) |
| `deflate` | libdeflate v1.24 (ebiggers, MIT) | 0–12 | 6 | 39 .c (core + lib/x86 + lib/arm) |
| `lz` | lzlib v1.16 (lzip maintainers, BSD-2) | 0–9 | 6 | 14 .c (single-TU wrapper) |
| `lzav` | LZAV v5.8 (avaneev, MIT, header-only) | 0–1 | 0 | 1 .h |
| `hs` | heatshrink v0.4.1 (atomicobject, ISC) | 0–2 | 0 | 2 .c + 1 .h wrapper |
| `lzfse` | LZFSE (Apple, BSD-3) | 0–1 | 0 | 7 .c |
| `bsc` | libbsc v3.3.12 (IlyaGrebnov, Apache-2.0) | 1–9 | 3 | 12 .cpp + libsais |
| `lzh` | LZHAM (richgel999, Public Domain) | 1–4 | 1 | 19 .cpp |
| ~~`igzip`~~ | ~~igzip / Intel ISA-L~~ (~~x86_64 only, no 32-bit — skipped per portability goal~~) | — | — | — |
| ~~`zop`~~ | ~~zopfli~~ (~~KrzYmod fork's deflate output not parseable by libdeflate; removed in commit <sha>~~) | — | — | — |

**Compression ratios on 10KB `/usr/share/dict/words` (best level)**

| Algo | Compressed | Ratio |
|---|---|---|
| `zstd:22` (zpaqfranz default) | ~3.5KB | ~35% |
| `brotli:11` | ~3.4KB | ~33% |
| `lzh:3` | 3.83KB | 37.4% |
| `bsc:3` | 4.10KB | 40.0% |
| `lzfse` | 3.90KB | 38.0% |
| `hs:2` | 5.26KB | 51.3% |
| `lzav:1` | 110 bytes (header+segment, but deflate-better on dict/words) | varies |
| ~~`igzip`~~ | — | — |
| ~~`zop:N`~~ | — (removed) | — |

**32-bit support**

- `make m32` builds a 32-bit i386 ELF binary using `g++-multilib`. Auto-sets `CXXFLAGS=-m32 CFLAGS=-m32`.
- Requires `-D_GLIBCXX_USE_CXX11_ABI=0` to link against the older 32-bit C++ runtime (the new `std::__cxx11::` symbols are not exported in `libstdc++-32`). Applied via `ZPAQ_CXXFLAGS` and `ZPAQ_CFLAGS` in Makefile.
- Verified in wine: lzav:1, hs:2, lzfse, bsc:3, lzh:3 all round-trip on 5KB /usr/share/dict/words.
- **igzip is excluded from 32-bit** (it requires x86_64 nasm assembly).
- **zop is excluded from 32-bit** (zopfli removed entirely — see commit).

**Windows 7+ support (partial)**

- Cross-compile to Windows via `make CROSS_COMPILE=x86_64-w64-mingw32-` (or `i686-w64-mingw32-` for 32-bit).
- Requires `g++-mingw-w64-x86-64 g++-mingw-w64-i686 mingw-w64-tools nasm wine` packages.
- **Status: all 5 newly added algos (lzav, hs, lzfse, bsc, lzh) compile cleanly on Windows**, plus the existing 12 (lz4, zstd, flzma2, lz5, lizard, bzip2/3, brotli, snappy, libdeflate, lzlib). The pre-existing inline LZ4 code in `zpaq-std.cpp` (~1500 lines) collides with the newly bundled `compressors/lz4/lz4.c` (the codebase predates the bundled-compressors architecture). Full Windows support requires removing the inline LZ4 in favor of `compressors/lz4/lz4.c` — tracked as a separate refactor.

**Build system**

- Makefile extended with 4 pattern-rule styles: single-dir (lz4/zstd/lzlib), multi-dir (fl2/lz5/lizard), multi-subdir with disjoint static pattern rules (brotli common/enc/dec; libdeflate core/x86/arm), and C++ with `$(CXX)` (snappy uses Google C++ code with a C wrapper)
- All 3 brotli subdirs and 3 libdeflate subdirs use separate `*_OBJ` variables to avoid "overriding recipe" warnings
- `BZIP3INC` adds `-Wno-unused-function` to silence `libsais.h` static-include noise
- `SNAPPYINC` adds `-Wno-sign-compare` to silence Google's deliberate `unsigned < 0` checks
- lzlib single-TU wrapper pattern: 13 sub-`*.c` files all `#included` from one `lzlib.c` translation unit, exposing only `lzlib_compress_wrapper` / `lzlib_decompress_wrapper` to the rest of zpaq
- Bonus: fixed pre-existing `%.o: compressors/X/%.c` pattern rules (path only on prereq side) that silently matched the default `cc -c` rule and skipped our flags. The fl2/lz5/lizard .o files were only working because they were pre-built and never recompiled.

**Documentation**

- New `WORKFLOW.md` with a 5-step recipe for adding a new algorithm, a round-trip test script, and a troubleshooting section (for your siblings continuing the work)
- `README.md` rewritten to highlight the 12 bundled algos and the no-system-deps philosophy
- `BENCHMARKS.md` updated with per-algo and mixed-archive test results for all 12 algos
- `.gitignore` added (excludes `zpaq-std` binary, `tmp/`, `test-files/`, editor cruft)

**Tested**

- 11 single-algo round-trips on 4 MiB of zeros: all MATCH
- 1 mixed archive with 12 files (one per algo): all MATCH
- `-ma:lz6:9` (typo) now errors out with the list of valid algos
- Clean build with `make` produces 0 warnings, 0 errors
- Binary ~6.09 MB
- Total bundle: 93 source files, ~9.7 MB

<!-- Everything below is zpaqfranz's own changelog, by Franco Corbelli, up to the version
     zpaq-std forked from; its links point to github.com/fcorbelli/zpaqfranz. -->

### [63.3b] - 2025-09-23

FRANZEN Enhancements

**Added**
- Experimental FRANZEN function now stores CRC-32 of encrypted file blocks in the header.
- New `work crc32` command for quick integrity checks without requiring the encryption password.

**Improved**
- CRC-32 computation uses multi-threaded block processing, similar to zpaqfranz.
- Verification function skips the first 140 bytes (128 + 12) and processes the rest efficiently.
- Supports high-speed integrity checks for cloud transmission on standard machines.

**Notes**
- CRC-32 is **not cryptographic**; it only provides a fast integrity check.
- Full verification still requires `work test` with the encryption password.
- Additional checks are planned for future refinements.


### [63.2t] - 2025-09-22

## SFTP Bandwidth Limitation
SFTP bandwidth limitation, distributed across multiple threads, using the `-bandwidth` switch.

## New Switches and Features
- `-sparse`: On Windows, attempts to create a sparse file (typically for NTFS). This can halve the extraction time for gigantic files.
- `-huge`: Uses a different algorithm for file preparation. Useful for few but enormous files on filesystems that do not support sparse files.

Details: [Discussion #213](https://github.com/fcorbelli/zpaqfranz/discussions/213)

- In the `dir` command, the `-nodir` switch now displays only files, excluding folders.
- In the `hash` command, a new `-norecursion` switch performs as expected (non-recursive hashing).
- The `-always` switch forces adding files even if their timestamp has not changed. Conceptually similar to `-only`, it can be repeated and used with wildcards.

## Compatibility and Performance Improvements

- Enhanced `iswindowsxp` function for improved compatibility (in theory).
- Improved wide character support on Windows, including some emojis.
- Rewritten output function (potential for introduced bugs, but refactoring was necessary).
- Most source code comments are now in English.
- Improved local time handling, including for negative UTC offsets (e.g., USA).
- Added support for file hash calculations with an offset (implementation for future FRANZEN testing).

## New Functions and Builds

- New `kickstart` function for downloading files from the internet or extracting them (if available) on Windows.

Details: [Discussion #205](https://github.com/fcorbelli/zpaqfranz/discussions/205)

- Added release of `zpaqfranz-full.exe` (for 64-bit Windows), which includes statically linked resources (useful for offline systems; no other functional differences).

## FRANZEN Encryptor
Details: [Encode.su Thread](https://encode.su/threads/4431-sodio-file-encryption-my-way)

Essentially, this is an early (very immature) version of a future capability to encrypt zpaqfranz files (losing backward compatibility with zpaq) using a different encryption system and a separate password.

In the future (not yet implemented), it will enable **double encryption** for files: an outer layer (FRANZEN) and an inner layer (standard zpaq). This allows GDPR-compliant cloud storage where the provider knows the outer password, but only the user knows the inner one.

Key feature: Parallel integrity testing of the encrypted file. Instead of single-threaded hashing (reading one byte at a time to compute e.g., SHA-256), FRANZEN reads the encrypted file in blocks, achieving real-world performance exceeding 2GB/s on consumer hardware on non-spinning drives

This is a highly complex topic—treat it as experimental (which it is).

### [62.4e] - 2025-07-23

# New `sync` command
This command compares the content of an archive, or one of its subfolders, with a filesystem.  
It is generally recommended to use absolute paths rather than relative ones.  
It essentially serves two purposes:  
1) **Test or verification**: After performing an archive with the `a` command, a "heavy" verification can be done with the `sync` command (use `-quick` to skip hash checking and only compare sizes, or `-ssd` to enable multithreading on non-rotational disks).  
2) **Estimate data**: Estimate how much data would be archived if an update for a new version were performed.  
It differs from the `v` (verify) command because it also shows new files not present in the archive and those that are missing.

# Multithread support for the `t` (test) command
It is now possible to use all cores in the second phase (CRC-32 reconstruction).  
This has no significant impact if there are few archived files (e.g., a single virtual disk image), but it can reduce processing time by up to ten times in optimal cases (e.g., millions of small files, such as on a file server).  
**Note**: This feature is not extensively tested.

## Default progress is now displayed at one-second intervals  
Instead of updating based on ETA changes, this reduces console impact for very large jobs.

### Attempt (harder) to restore text color when pressing Ctrl+C

## Using `-stat` adds `|STAT|` to output lines  
This facilitates the removal of sensitive information for privacy purposes (e.g., using `grep`, `awk`, etc.) when sending logs via email.

### Renamed the key file for the `sftp` command to `-ssh`

### Further refactoring, likely introducing new bugs

### Various minor internal improvements

### [62.3a] - 2025-07-19
### Version Number Change for Macintosh Users
To address an issue affecting Homebrew users on Macintosh who were "stuck" due to a versioning error, a significant version number increment has been implemented. 
This should resolve the issue for those users. 
If you see version 62.3 instead of 61.7, know that it’s for a good cause.

### Internal Changes to Reduce False Positives in Kaspersky and Other Antivirus Software
Various program analysis systems use heuristics to detect viruses. 
After reverse-engineering Kaspersky’s detection methods, which flagged false positives for some versions of zpaqfranz, I introduced source code fixes. 
Unfortunately, due to known reasons, Kaspersky is no longer installed on any of my machines, so I hadn’t noticed this earlier.

### Autotest Command: Default Quick Hash Check for Moderate File Sizes
The `autotest` command now performs a quick hash check by default, even for moderately sized files. 
This should help detect errors like hexadecimal conversion issues.

### Autotest Command: Additional Information with `-all` Switch
The `autotest` command now displays additional details when using the `-all` switch, particularly the execution time of operations. 
This is useful for performance comparisons.

### Info Command (`i`): File Size Display for Encrypted Files
The `i` (info) command now shows the file size (or sizes for multipart archives) including the additional 32 bytes for encrypted versions. 
For example, if an archive is 10,000 bytes but encrypted, the actual size is 10,032 bytes, and this is now displayed.

### SFTP Command: Support for Key-Based Authentication
The `sftp` command now supports the `-key` option to use keys for connecting to an SFTP server. 
Significant changes to the SFTP interface are ongoing, with plans to make it the primary interface for ransomware-resistant systems in the future.

### SFTP Command: Bandwidth Limiting for Uploads
The `sftp` command now allows limiting the total upload bandwidth using the `-bandwidth` switch. 
Note that this limit is divided by the number of threads if using `-ssd`. For example, setting a 100K limit with 10 threads results in a 10K limit per thread.
Use -tX to cap to X threads (with -ssd)

### Fixed a Specific Case in the `t` Command for CRC32 Block Recalculation
A particular issue with the `t` command for recalculating CRC32 blocks has been addressed. 
This should resolve the issue permanently.
Who knows. 
In the future, a multithreaded checker might be developed.

### Refactoring from Static Analysis
Static analysis refactoring has been performed. 
While I hope it hasn’t introduced too many bugs, issues are possible. 
Compilation tests were limited to two environments (Windows and Debian). 
Full certification across all platforms will wait until the SFTP module is further developed.

### [61.6] - 2025-07-10
Fixed a bug due to refactoring, false positive in t

### [61.5] - 2025-07-10
There are many new features in this build, so particular attention should be paid to the possibility of new bugs being introduced.

## Main Change
The primary change is the overhaul of the interface with CURL and the management of SFTP commands, which now (mostly) support the `-ssd` switch for parallel operations.
### Supported commands for sftp
- **upload**: Uploads a single file to SFTP.
- **verify**: Quickly compares a local file to a remote file.
- **quick**: Retrieves the QUICK hash of a remote file.
- **ls**: Lists the contents of a remote folder.
- **delete**: Deletes a remote file.
- **size**: Retrieves the size of a remote file.
- **rsync**: Performs an rsync-like operation to sync local files to a remote folder (`-ssd` supported).
  - `-force`: Prevents appending.
- **1on1**: Quickly compares local files to a remote folder (`-ssd` supported).

## New Switches
- **-appendoutput**: Appends data to the `-out` file instead of recreating it each time.
- **-writeonconsole**: Writes output to stderr, allowing data to be displayed on the console even when redirected.
- **-last**: Operates on the last file in a selection, typically used for the last part of a multipart archive.
- **-home**: Now works with the `l` (list) command, showing the sizes of virtual folders inside an archive at one level deep.

## Other Additions
- Introduced `work devart` for highly visible on-screen text.
- In the `utf` command, the `-fix255` switch checks the maximum length of specified file names with `maxsize`.
- New `drive` command on Windows: Displays the list of connected physical disks with their respective numbers.
- The `-all` switch (with `-image`) on Windows operates on an entire disk image, similar to `dd`, rather than a single partition.
- New commands: `work datebig` and `work datetimebig`.

## Additional Features
It is now possible to extract only the files added in a specific version, marked with a textual comment, using the following example format:
```
c:\zpaqfranz\zpaqfranz x z:\2.zpaq -to z:\wherever -comment "something" -range
```

## Miscellaneous Changes
- Improved OpenBSD support.
- On Windows, `decodewinerror` is no longer hardcoded (now respects the local language).
- Fixed the `test` command to address occasional false positives.
- Improved alignment of help text lines.
- Removed comments from the CURL library and unused defines.

## Additional Notes
- Reduced the size of the source code.
  
### [61.4] - 2025-06-16

# - Many features in this release (e.g., `-image`, `-ntfs`, `ntfs` command, `work resetacl`) are experimental and not fully tested. Use with caution and report issues.

#### Added

##### For *nix (Linux, etc.)
- **`-image` Switch**: Added to the `a` (add) command to create a sector-by-sector copy of a device, similar to the `dd` command.
  - Restored images can be mounted on Linux using a snippet like:
    ```bash
    fdisk -l image.img
    losetup -fP _dev_sda.img
    losetup -a
    mkdir -p /ripristinato
    mount /dev/loop0p1 /ripristinato
    (...)
    umount /ripristinato
    losetup -d /dev/loop0
    ```
  - Experimental feature; not thoroughly tested.
- **`-tar` Switch**: Available during archive creation (`a`) and extraction (`x`) to preserve file access rights, group, and user metadata.
  - When used with the `l` (list) command, displays the added metadata.
  - Simplifies metadata restoration for *nix systems.
- **Improved ZFS Backup Handling**: Enhanced automatic integration with `pv` for better user feedback on backup progress during ZFS operations.

##### For Windows
- **`-ntfs` Switch**: When used with `-image`, stores only the used sectors of an NTFS partition in the zpaq archive.
  - Format is experimental and not yet optimized.
  - Intended for emergency image-based backups of Windows systems.
- **New `ntfs` Command**: Regenerates the original file from a zpaqfranz-created image, filling unused sectors with zeros.
  - Experimental and under active development.
- **`-ntfs` Switch (without `-image`)**: Scans an NTFS drive by reading and decoding its NTFS data directly, bypassing file-by-file enumeration.
  - Similar to the behavior of the "Everything" utility.
  - Significantly speeds up file enumeration on large, slow servers with magnetic disks.
- **New `work resetacl` Command**: Generates a batch file to reset folder permissions to administrators.
  - Useful for normalizing access after restoring NTFS folders with restricted permissions.
  - Experimental; intended to address post-restore access issues.

#### Changed
- **Code Refactoring**: Reduced compilation warnings for both Windows and *nix platforms.
- **Dropbox Cache Handling**: Skips `.dropbox.cache` folders during operations to avoid unnecessary processing.
- **Command Path Detection (*nix)**: Adopted a smarter strategy to locate *nix commands in likely directories, improving reliability.

#### Notes
- The `-ntfs` switch is designed for specific use cases like large server enumeration or emergency backups but may evolve in future releases.
- The `-tar` switch enhances metadata handling for *nix, making it easier to restore complex file permissions.
- The `pv` integration for ZFS backups improves user experience but requires `pv` to be installed.
- Feedback and bug reports are welcome via GitHub issues.

  

## [61.3] - 2025-04-05

### Added
- **Power-Saving Features**: Introduced new switches and functions to reduce energy consumption during operations.
  - **`-slow` Switch**: Disables TurboBoost on modern CPUs (tested on AMD, untested on Intel) to limit maximum frequency.
    - Reduces power consumption by up to 30% during deduplication-heavy tasks (e.g., SHA1 calculation) with minimal impact on execution time.
    - Decreases noise on systems with variable cooling (fans, pumps).
    - Reliable on Windows; experimental on Linux (hardware interaction varies).
  - **`-monitor` Switch (Windows only)**: Puts the monitor into standby mode to save power during long sessions.
    - Not tested on multi-monitor setups (planned for future testing).
    - Not implemented for non-Windows systems due to complexity (X, non-X, consoles, etc.).
  - **`-shutdown` Switch**: Performs a "merciless" system shutdown after completing an `add` command.
    - Windows: Attempts to terminate all processes (success not guaranteed).
    - Non-Windows: Uses heuristic methods to handle `sudo` availability (not universally present).
  - **New `work` Commands**:
    - `zpaqfranz work shutdown`: Triggers a merciless system shutdown.
    - `zpaqfranz work big turbo`: Activates CPU turbo mode.
    - `zpaqfranz work big noturbo`: Deactivates CPU turbo mode (same as `-slow`).
    - `zpaqfranz work monitoroff`: Turns off the monitor (Windows only).
    - `zpaqfranz work monitoron`: Turns on the monitor (Windows only).
- **Example Usage**: `zpaqfranz a z:\1.zpaq c:\pippo -slow -monitor -shutdown`

### Changed
- **Shutdown Logic**: Improved system shutdown mechanism with platform-specific heuristics (e.g., `sudo` detection on non-Windows systems).

### Notes
- The `-slow` switch is most effective when deduplication dominates over compression, offering power savings with negligible performance impact.
- The `-monitor` feature is Windows-only due to the complexity of non-Windows display systems; no plans to extend it currently.
- The `-shutdown` feature may not always succeed on Windows due to process termination challenges.
- Feedback or suggestions are welcome via GitHub issues or direct contact.

---

## [61.2] - 2025-04-05

### Added
- **New `mysqldump` Command**: Introduced a new command to automatically generate backup scripts for MySQL/MariaDB databases, saving each database as a separate file within a single `.zpaq` archive.
  - Default behavior: Dumps all databases (excluding system databases like `information_schema`, `performance_schema`, and `sys`) as the root user.
  - Filtering options:
    - `-only <pattern>`: Include only databases matching the specified pattern (e.g., `-only 2015` matches `db2015`, `test2015prod`).
    - `-not <pattern>`: Exclude databases matching the specified pattern (e.g., `-not temp` excludes `temporary`, `temp_db`).
  - Compression and encryption support via `-mX` (compression level 0-5) and `-key <pwd>` (archive encryption).
  - Heuristic executable detection:
    - **Windows**: Searches `c:\program files` for `mysql.exe` and `mysqldump.exe`. Use `-space` to download 64-bit versions from [www.francocorbelli.it](http://www.francocorbelli.it/) or `-bin <path>` to specify a custom location.
    - **Non-Windows**: Searches typical directories (`/bin`, `/usr/local/bin`, etc.) or allows manual specification with `-bin <path>`.
  - Connection options: `-u <user>`, `-p <password>`, `-h <host>`, `-P <port>`.
  - Verbose mode with `-verbose`.
  - Example usage:
    - Windows: `mysqldump z:\1.zpaq -u root -p pluto -h 127.0.0.1 -P 3306 -key pippo -m2`
    - Linux: `mysqldump /tmp/test.zpaq -u root -p pluto -bin "/bin"`
    - Filtered: `mysqldump test.zpaq -u root -p pluto -only prod -not backup`
- **Solaris Compatibility**: Added support for Solaris systems.
- **ESXi Support**: Included compatibility improvements for ESXi environments.

### Changed
- **Deduplication Optimization**: Emphasized that deduplication occurs before compression, significantly speeding up subsequent backups of unchanged databases, especially with high compression levels like `-m4`.

### Fixed
- Minor bug fixes (details not specified in the release notes).

### Notes
- The `mysqldump` command is still under development but already provides significant utility.
- The `-fragment` switch is not compatible with this command due to its piping mode.
- Parallel dumping was considered but not implemented to maintain a single `.zpaq` file per RDBMS for convenience.
- Suggestions and issues can be reported via GitHub or direct contact.

---

## [61.1] - 2025-02-14

### Added
- **SFTP Support with libcurl**: Enabled SFTP functionality by compiling with `-DSFTP` to dynamically use the libcurl library.
  - **Windows**: Automatically downloads `libcurl-x64.dll`/`libcurl.dll` from the author's website (`zpaqfranz sftp`) if not found.
  - **Non-Windows**: Requires manual installation of `libcurl.so` (e.g., `apt install libcurl` on Debian, `pkg install curl` on FreeBSD). Searches heuristically in common paths (`/usr/lib/`, `/usr/local/lib/`, etc.).
  - **Use Case**: Direct uploads to SFTP servers (username/password only; key file support planned), reducing ransomware risks compared to Samba shares.
  - **Note**: Do not use `-static` with `-DSFTP` on *nix systems due to inconsistent behavior across platforms.
- **TUI Command**: Added a minimal text-based user interface (`tui`) to list, select, and extract files from archives.
  - Replaces the previous ncurses-based GUI with a simpler, DOS-like interface.
  - Works on most *nix systems (not very old ones). Use `h` or `?` for help.
  - Development status: ~50% complete, with many edge cases still needing debugging.
- **LS Command**: Introduced the `ls` command to navigate `.zpaq` archives like a filesystem.
  - Supports `ls (/dir)` to list directories, `cd` to change directories, and `get` to extract files.
  - Development status: ~30% complete, very immature, lacks TAB support and requires significant work.
  - Use `help` or `?` for command list.
- **New Switches**:
  - `-noonedrive`: Disables Windows OneDrive placeholders to prevent automatic downloads to the local drive.
  - `-norecursion` with `-only` in `list`: Prevents recursion into folders when listing with `-only` (fixes [issue #156](https://github.com/fcorbelli/zpaqfranz/issues/156)).
  - `-DNOLM` (experimental): Uses a software implementation for numeric functions, bypassing the `lm` library for compatibility with unusual systems.

### Removed
- **Server Code**: Dropped `zpaqfranz-over-TCP` functionality, replaced by SFTP.
- **Windows GUI with ncurses**: Replaced by the new `tui` command.

### Fixed
- **Linuxsettime Issues**: Addressed some unspecified bugs in `linuxsettime` functionality.

### Changed
- **Branch Introduction**: This release marks the start of branch 61 with significant new features and potential instability.

### Notes
- **Development Status**:
  - `sftp`: ~70% complete and tested.
  - `tui`: ~50% complete, needs extensive debugging.
  - `ls`: ~30% complete, highly experimental.
- **User Feedback**: As this is the first release of branch 61, bugs are expected. Please report issues on GitHub to help improve stability and functionality.
- **SFTP Installation Examples**:
  - Debian: `apt install libcurl`
  - Fedora: `dnf install libcurl`
  - FreeBSD: `pkg install curl`
  - macOS: `brew install curl`
  - See documentation for full list of package manager commands.

## Planned at the time of [60.10]
- Planned SFTP key file support.
- Multi-monitor testing for future releases.
- Enhanced `tui` and `ls` functionality (e.g., TAB support for `ls`).

---

## [60.10] - 2024-12-20

### Added
- **`-tmp` Switch**: Now enabled by default for backups. Creates archives with a `.tmp` extension during compression, renaming them to `.zpaq` only upon successful completion.
  - Mitigates corruption risks from unexpected shutdowns or crashes by ensuring incomplete archives remain as `.tmp`.
  - On restart, existing `.tmp` files are "parked," allowing the process to resume and complete.
- **`-notrim` Flag**: Disables automatic correction of incomplete transactions in the last transaction, restoring zpaq 7.15 behavior.
- **`-destination` Switch in `consolidate` Command**: Allows renaming of `.zpaq` backup files (e.g., from `pippo` to `pluto`).
  - Complements the existing `-to` switch, which merges multipart files into a single file (labeled 01).
  - **Warning**: Always use full paths (e.g., `c:\zpaqfranz\pippo.zpaq`) with `consolidate`.
- **Enhanced `i` (info) Command**:
  - Now displays totals by default.
  - Added `-n` switch to show the last few lines of info output.
- **`-nopid` Switch**: Disables creation of `.pid` files during backups to prevent multiple executions.
- **Windows Progress Display**: Shows download progress in the calling console during updates from the author's website.
- **`-big` Switch Enhancement**: During backups, displays the last day of the backup in a larger format for easier log checking.

### Changed
- **Default Backup Behavior**: Backup command now uses `.tmp` files by default to protect against corruption from interruptions.
- **Incomplete Transaction Handling**: 
  - zpaqfranz now issues a prominent warning for incomplete transactions.
  - Automatically attempts to correct the archive if the interrupted transaction is the last one (unless `-notrim` is used).
  - For severe cases, users can use `consolidate` (multipart) or `trim` (single file) to remove corrupted parts.

### Fixed
- **`-stdin` Bug**: Resolved an issue that disabled the deduplicator when using `-stdin`.
- **Windows XP Support**: Restored compatibility for the 32-bit version on Windows XP.
- **Minor Source Code Fixes**: Addressed various unspecified issues in the codebase.

### Notes
- The `.tmp` feature addresses zpaq's historical fragility with corrupted archives due to shutdowns or crashes, improving reliability for both single and multipart backups.
- For further details or to report issues, refer to the GitHub issues section.
- Future plans include a switch to convert "normal" `.zpaq` archives directly into backups.

## Planned at the time of [60.9]
- Planned switch to convert "normal" `.zpaq` archives into backups.

---

## [60.9] - 2024-11-13

### Added
- **`-nojit` Switch**: Replaces the `-DNOJIT` compilation flag. Automatically detects JIT support at both CPU and OS levels (e.g., NetBSD may block `PROT_EXEC`).
  - JIT accelerates data extraction (compression speed unaffected).
  - Not fully tested on virtualized systems with "fake" CPUs; a `forcejit` switch is planned for the future.
- **`-tmp` Switch for Multipart Files**: Names multipart files as `.tmp` during creation, renaming them to `.zpaq` upon completion.
  - Enables parallel testing/updates and compatibility with file-sync tools like Syncthing.
- **Improved Password Handling**: Enhanced `-key` switch with support for delete key and cursor movement.
  - Prompts for password twice during archive creation to ensure consistency (e.g., `zpaqfranz a z:\1.zpaq *.cpp -key`).
- **1980 Timestamp**: Sets file dates to 1/1/1980 during creation, updated only when the `jidac` header is written, aiding identification of incomplete files.
- **Windows Placeholders**: Added filename placeholders `$pcname`, `$computername`, and `$username` (e.g., `zpaqfranz a z:\pippo_$username c:\nz`).
- **ZETA Hasher with `-backupzeta`**: New pseudo XXHASH64 hash calculation during backup generation.
  - Avoids re-reading large multipart files (e.g., virtual disks) for integrity checks, also calculates CRC-32.
  - Not yet supported for encrypted multipart archives (planned for future).
- **`-nomore` Switch**: Disables the internal `more` command for faster external text processing (e.g., `zpaqfranz h h -nomore | less`).
  - On 64-bit Windows, enables experimental LargePages support (no noticeable improvement; may be removed).
- **Common Switches List**: Accessible via `zpaqfranz h common`.
- **P7M Signature Check**: Windows option to verify FEQ digital signatures for hash files during updates (see [wiki](https://github.com/fcorbelli/zpaqfranz/wiki/Windows-update)).
- **IPv6 Support**: Experimental support with `-DIVP6` compilation flag for the upgrade command (untested due to lack of IPv6 environment).

### Changed
- **JIT Handling**: Moved from compile-time `-DNOJIT` to runtime `-nojit` switch for broader compatibility.
- **Command Rename**: `consolidatebackup` renamed to `consolidate`.

### Fixed
- **Old Compiler Compatibility**: Minor fixes for very old compilers (e.g., Slackware) and 32-bit systems.
- **HPPA CPU Support**: Resolved a potential CRC-32 alignment issue on strict-memory CPUs (e.g., 32-bit HP RISC), slightly slower but more reliable.

### Notes
- **Compatibility Efforts**: Ongoing support for old systems and compilers remains a challenge but is maintained with minimal divergence from modern versions.
- **ZETA Hasher Details**: See GitHub issues for a full explanation of `-backupzeta` functionality.
- **IPv6**: Untested due to lack of test environment; feedback welcome.
- **Hints**: Additional context for changes can be found in [GitHub issues](https://github.com/fcorbelli/zpaqfranz/issues?q=is%3Aissue).
- **Request**: Testing on Apple Silicon (Mx) systems is desired; contact the author if you can provide access.

## Planned at the time of [60.8]
- Planned `forcejit` switch for overriding JIT detection.
- Support for `-backupzeta` with encrypted multipart archives.
- Potential removal of `-nomore` LargePages experiment.

---


## [60.8] - 2024-10-21

### Added
- **`-backupzeta` Switch**: Generates checksums (almost XXHASH64 and CRC-32) on-the-fly during `.zpaq` file creation in the backup command.
  - Saves time by avoiding post-creation reads, especially on slow HDDs.
  - Future support planned for encrypted volumes ([issue #139](https://github.com/fcorbelli/zpaqfranz/issues/139)).
- **Creation Date Set to 1/1/1980**: `.zpaq` archives are now stamped with 1/1/1980 to easily identify incomplete files ([issue #138](https://github.com/fcorbelli/zpaqfranz/issues/138)).
- **New Hash Algorithms**: Added ZETA and ZETAENC, selectable with `-zeta` and `-zetaenc`.
  - Details in [issue #139, comment](https://github.com/fcorbelli/zpaqfranz/issues/139#issuecomment-2425010093).
- **`-destination` Switch**: Allows loading multiple `-to` options from a text file for batch processing.
  - Explanation in [issue #136, comment](https://github.com/fcorbelli/zpaqfranz/issues/136#issuecomment-2422947782).
- **`-nodelete` Switch**: Prevents marking files as deleted if not found during path scanning, useful for bulk file list manipulation.
  - Details in [issue #136, comment](https://github.com/fcorbelli/zpaqfranz/issues/136#issuecomment-2416220823).
- **`-salt` Switch**: Forces an empty salt (32 zero bytes) for development purposes (not recommended for general use).
- **`-hdd` Switch**: Uses RAM (including virtual memory/swap) to buffer extracted data before sequential writing to HDD.
  - Reduces seek times on HDDs, halving extraction time for medium-sized files (not suitable for very large files).
  - Details in [issue #135](https://github.com/fcorbelli/zpaqfranz/issues/135).
- **`-ramdisk`**: Internal support for `-hdd` functionality.

### Changed
- **Build Compatibility**: Improved support for BSD operating systems:
  - OpenBSD
  - NetBSD
  - DragonFly BSD
- **Warnings Display**: Warnings are now highlighted in yellow for better visibility.

### Fixed
- **`-input` Bug**: Minor fix for Windows-specific issue with the `-input` switch.

### Notes
- The `-backupzeta` switch significantly improves performance on slow drives by eliminating the need to re-read files for checksums.
- The `-hdd` switch leverages RAM/SSD speed for faster HDD writes but is limited by available memory for large files.
- The `-salt` switch is intended for development and debugging, not end-user scenarios.
- Additional context and explanations for many features can be found in the linked GitHub issues.

## Planned at the time of [60.7]
- Planned support for `-backupzeta` with encrypted volumes.

---

## [60.7] - 2024-10-08

### Added
- **`-errorlog` Switch**: Creates a file listing errors to reduce log clutter.
- **`-nocaptcha` Switch**: Bypasses captchas during operations.
- **`-ht` Switch**: Overrides the default use of physical CPU cores (no Hyperthreading) to revert to the previous Hyperthreading-enabled method.
- **`-input` Switch**: Loads a list of files to be added from a specified input file.
- **`-715` Switch in `l` (list) Command**: Restores an output nearly identical (binary-wise) to zpaq 7.15.
- **`-to` Switch in `sfx` Command (Windows)**: Extracts the `.zpaq` file from a self-extracting executable.
- **`-home` Switch in `sum` Command**: Replaces the previous `-checksum` switch.
- **`-fixreserved` Switch (Windows)**: Removes the `:` character from filenames during extraction to handle reserved character issues.
- **Memory Usage Tracking**: Displays approximate memory usage in the final output line.
- **UTF8 Output Work Command**: Added a new `work` command for improved UTF8 file output handling on Windows.

### Changed
- **License Update**: Modified the license of one component to comply with Fedora policies.
- **CPU Detection**:
  - Now defaults to using physical CPU cores only (no Hyperthreading); use `-ht` to revert.
  - Improved CPU count detection on Solaris (untested).
- **Error Messages**: 
  - Displayed in red by default for better visibility.
  - More descriptive messages for out-of-memory errors caused by overly small fragments.
- **UTF8 File Output**: Completely rewritten for Windows to enhance compatibility and functionality.
- **Output Lines**: Renumbered for clarity.
- **Backup Naming**: Heuristically adopts the name of an existing backup in some cases.

### Notes
- This release introduces numerous features; expect potential bugs as testing continues.
- The wiki is being updated with more details; for now, this changelog provides a high-level overview.
- Feedback and bug reports are welcome via [GitHub issues](https://github.com/fcorbelli/zpaqfranz/issues).

---

## [60.6] - 2024-08-25

### Added
- **Improved `-stdin` Management**: Files added via `-stdin` are now deduplicated as efficiently as manually added files.
- **`comparehex` Command**: Compares hexadecimal hash codes between two files, exiting with "OK" if they match.
  - Ignores non-hex characters; optional hash length specification.
  - Example: `zpaqfranz comparehex z:\1.txt z:\2.txt "GLOBAL SHA256:" 64`
- **`count` Command**: Counts occurrences of a string across multiple files, returning "OK" if the count matches the expected value.
  - Defaults to counting "OK" with `-big` if no string is specified.
  - Example: `zpaqfranz count z:\*.txt 3 "all OK"`
- **`work` Command Verbs**: Added utility functions for log automation.
  - Examples: `work big "count the ok"`, `work pad 123 -n 4`, `work date "%year_%month_%day" -terse`.
- **`-crc32` Switch for `t` (test) Command**: Performs a triple CRC-32 check against the filesystem.
  - Compares original, recomputed, and re-read CRC-32 values for integrity verification.
  - Supports `-find`/`-replace` for path adjustments and `-ssd` for multithreading.
  - Example: `t z:\\1.zpaq -crc32 -find "x:/memme/" -replace "c:/nz/"`
- **`-terse` Switch**: Reduces output verbosity across commands for easier redirection.
- **`-csv` and `-csvhf` Switches for `l` (list) Command**: Outputs file lists in a CSV-like format.
  - `-csvhf` adds header/footer strings; uses `\t` for TABs.
  - Example: `l z:\1.zpaq -terse -csv "\",\"" -csvhf "\""`
- **`-external` Switch in `a` (add) Command**: Executes an external command before adding files, saving its output to a virtual file (e.g., `VFILE-l-external.txt`).
  - Useful for snapshots or independent hash checks (e.g., with `hashdeep`).
  - Example: `zpaqfranz a z:\2.zpaq c:\nz -external "c:\nz\hashdeep64 -r -c sha256 %files"`
- **`-external` Switch in `x` (extract) Command**: Extracts the virtual external file directly.
  - Example: `x z:\2.zpaq -external -silent > mygoodoutput.txt`
- **`-symlink` Switch in `a` (add) Command (Windows)**: Ignores NTFS symlinks during addition.
- **`-touch X` Switch**: Forces a specific timestamp (date or date+time) on files added during the `a` command, including `-stdin`.
- **Execution Dates in Backups**: Stores execution dates in backups; `testbackup` shows the latest date.
- **Franzomips CPU Support**: Added new CPUs to the `franzomips` list.

### Changed
- **Control-C Handling**: Improved cleanup of `-chunk` files and potential `.zpaq` rollback on termination (portability unconfirmed).
- **`gettempdirectory`**: Creates temporary files in timestamped subfolders to avoid collisions with multiple `zpaqfranz` instances.
- **Output with `-big`**: Ensures the final "OK" output remains visible even with reduced verbosity switches.
- **Maximum Versions in `i` Command**: Increased the limit of displayed versions.

### Fixed
- Various minor bugs (unspecified).

### Notes
- This release adds many features tailored to the developer's needs, potentially replicable with tools like `awk` or `grep`, but integrated for convenience in environments lacking such utilities (e.g., ESXi, NAS).
- New features may introduce bugs; users should verify archive integrity after use.
- Report issues or suggestions at [GitHub issues](https://github.com/fcorbelli/zpaqfranz/issues).

## Planned at the time of [60.5]
- Potential `.zpaq` rollback on Control-C termination.
- Future evolution of `-symlink` handling.

---


## [60.5] - 2024-07-20

### Added
- **Faster Windows 64-bit Binary**: Improved performance on AMD CPUs, with average speed gains of 5% and up to 20% in best cases.
  - Example: Compression time reduced from 21.938s (v60.1k) to 18.875s (v60.5d) for identical tasks.
- **`-stat` Switch in `a` (add) Command**: Displays statistics on files added, removed, or updated.
  - Example: `zpaqfranz a z:\test.zpaq c:\zpaqfranz\*.cpp -stat`
- **`-stat` Switch in `i` (info) Command**: Shows uncompressed data size (slower operation).
  - Example: `zpaqfranz i z:\test.zpaq -stat`
- **`-quick` Switch in `t` (test) Command with Paths**: Performs a quick test using only file size and date, skipping hash computation.
  - Example: `zpaqfranz t z:\test.zpaq c:\zpaqfranz\*.cpp -quick`
- **`testbackup` Command Enhancement**: Now displays a global SHA256 hash of backup hashes during verification.
  - Facilitates quick comparison between local and remote backups (e.g., Synology vs. FreeBSD server).
  - Example output shows identical SHA256 (`EDBEE1D3...`) for consistency checks.
  - Full rehashing available with `-verify` for thorough validation.

### Changed
- **`fclose()` De-overloading**: Modified to assist with debugging, reducing potential conflicts.

### Fixed
- **Chunked Add Bug**: Resolved a possible double file close issue in chunked addition operations.

### Notes
- Performance improvements are most notable on Windows 64-bit systems, particularly with AMD CPUs.
- The global SHA256 in `testbackup` provides a fast integrity check; use `-paranoid` or `-verify` for deeper verification, especially if backup paths differ.
- Report bugs or feedback at [GitHub issues](https://github.com/fcorbelli/zpaqfranz/issues).

---

## [60.4] - 2024-07-14

### Added
- **`-nosynology` Switch**: Excludes hidden Synology system folders during the `a` (add) command.
  - Ignores paths like `*/@recycle/*`, `*/#snapshot/*`, `*/@SynologyDrive/*`, etc. (full list in documentation).
- **`isjitable` in `b` (benchmark) Command**: Issues a warning if compiled without `-DNOJIT` but the CPU does not appear to be Intel/AMD (e.g., virtual or ARM CPUs).
  - Enhanced with `-debug` for additional CPU information (e.g., vendor ID, endianness).
  - Examples:
    - `zpaqfranz b` (normal Intel/AMD CPU detection).
    - `zpaqfranz b -debug` (detailed output with warning for non-Intel/AMD CPUs).
- **Celeron J4125 Benchmark**: Added `franzomips` support for Synology DS224+ NAS with Celeron J4125 CPU.

### Fixed
- **Compatibility Fixes**: Resolved issues for "strange" platforms, ensuring compilation and execution on:
  - Haiku
  - Macintosh
  - Solaris

### Notes
- The `-nosynology` switch improves usability on Synology NAS systems by skipping system-specific folders.
- CPU detection in `isjitable` is not fully reliable across all platforms due to portability challenges; future improvements are planned.
- Report bugs or suggestions at [GitHub issues](https://github.com/fcorbelli/zpaqfranz/issues).

---

## [60.3] - 2024-07-07

### Fixed
- **Microfixes for Compilability**: Applied small corrections to ensure compatibility across various systems.
  - Supported builds:
    - `zpaqfranz.exe`: Windows 64-bit
    - `zpaqfranz32.exe`: Windows 32-bit
    - `zpaqfranzhw.exe`: Windows 64-bit with SHA-1 assembly optimizations (AMD)
    - `zpaqfranz_armv8`: ARM-NAS compatible build (e.g., QNAP, Synology)
    - `zpaqfranz_esxi`: ESXi build
    - `zpaqfranz_freebsd`: FreeBSD 64-bit
    - `zpaqfranz_linux32`: Generic Linux 32-bit
    - `zpaqfranz_linux64`: Generic Linux 64-bit
    - `zpaqfranz_nas`: Generic Linux 64-bit for Intel-powered NAS
    - `zpaqfranz_openbsd`: OpenBSD 64-bit
    - `zpaqfranz_haiku`: Haiku 64-bit

### Notes
- No macOS build included in this release ("Sorry, no Mac today 😄").
- These microfixes enhance portability; specific changes are minor and focused on compilation stability.
- Report issues or feedback at [GitHub issues](https://github.com/fcorbelli/zpaqfranz/issues).


---

## [60.2] - 2024-07-03

### Added
- **Improved `dump` Command**: Enhanced to display archive technical details in a more readable format.
  - Shows archive format type and compatibility level:
    - `60+`: zpaqfranz v60 and later (circa July 2024).
    - `<60`: zpaqfranz up to v59.x.
    - `715`: Standard zpaq 7.15 or zpaqfranz with `-715`.
  - Switches:
    - **`-summary`**: Brief output.
    - **`-verbose`**: Detailed useful information.
    - **`-all`**: Deeper technical details.
  - Examples:
    - `zpaqfranz dump z:\715.zpaq -summary`: Identifies as `715 archive (original zpaq format)`.
    - `zpaqfranz dump z:\v59.zpaq -summary`: Shows `<60 archive (older zpaqfranz v59)` with `XXHASH64`.
    - `zpaqfranz dump z:\v60.zpaq -summary`: Shows `60+ archive (newer zpaqfranz v60)` with `XXHASH64B`.
    - `zpaqfranz dump z:\v60_mixed.zpaq -summary`: Detects mixed block sizes (`050`, `190`) and hash types (`WHIRLPOOL`, `XXHASH64B`), warns against `-frugal`.

### Fixed
- **Backup Command Bug**: Prevented creation of unnecessarily large backup files when no files were added.

### Notes
- The `dump` command is a debugging tool, not designed for large (multi-gigabyte) archives; it may crash due to its naive implementation. Future improvements are possible but not prioritized.
- Mixed block sizes/hashes (e.g., `v60_mixed.zpaq`) can cause crashes with `-frugal` unless explicitly managed. Use `-frugal` only if you understand the implications; automatic controls may be added later.

---

## [60.1] - 2024-07-01

### Added
- **New Binary FRANZBLOCK Format**: Smaller storage format for FRANZBLOCKs.
  - Slightly reduces archive size; default is `-xxhash64b`.
  - New switches with `b` suffix (e.g., `-blake3b`); old formats (e.g., `-blake3`) retained.
  - Warning: `-xxhash64b` is default; explicitly specify old formats (e.g., `-xxhash64`) for pre-v60 compatibility.
- **`-frugal` Switch**: Reduces memory usage for large archives (10M–100M files).
  - Risk of crashes if mixing FRANZBLOCK sizes/hashes (e.g., `blake3`, `whirlpool`, `sha3`).
  - Safe with consistent hashes; unnecessary for smaller archives.
- **`-date` Switch**: Stores file creation dates in new format.
  - Default on Windows; optional on *nix with `-date` (slower processing).
  - Uses heuristics for *nix birth dates (accuracy not guaranteed).
- **File Change Tracking**: Stores counts of added, modified, and deleted files per version.
- **Enhanced `l` (list) Command**: Rewritten with richer output.
  - Displays compression ratio, file counts (`+` added, `#` modified, `-` deleted).
  - Auto-resizes columns; uses colors (disabled with `NO_COLOR` or `-nocolor`).
  - Supports `-attr`, `-checksum` (e.g., `-crc32`), `-date`, `-terse`.
  - Slower due to added features; faster version may be considered later.
  - Details: [GitHub #111](https://github.com/fcorbelli/zpaqfranz/issues/111).
- **Backup with `-index`**: Detachable index files for Worm systems.
  - Indexes storable separately (e.g., `-index <path>`); fragile if mismatched.
  - Details: [GitHub #109](https://github.com/fcorbelli/zpaqfranz/issues/109).
- **Enhanced `t` (test) Command**: Supports `-test` with `-find`, `-replace`, `-to`.
  - Enables string substitution during testing; see [GitHub #112](https://github.com/fcorbelli/zpaqfranz/issues/112).
- **`-DNAS` Compilation Switch**: Optimizes memory usage for NAS (e.g., Synology, QNAP).
- **Extended `autotest`**: Enhanced `autotest -all -to <path>`.
  - More tests, including expected failures; requires ~15GB.
  - Tested on Windows, Debian, FreeBSD, QNAP ARM; untested on macOS, Solaris.
  - May produce false positives; runtime varies (minutes to hours on slow NAS).

### Changed
- **Backward Compatibility**: New format readable by zpaq and zpaqfranz ≤ v59 for listing, extraction, and addition.
  - Pre-v60 cannot test CRC32 or read hashes from v60 archives.
  - Use non-`b` switches (e.g., `-xxhash64`) for full v59 compatibility.
- **`l` (list) Command**: Slower due to enhanced features and operations.

### Notes
- This branch introduces new features and potential bugs; use with caution.
- `-frugal` is for advanced users with consistent hashes and massive file counts; avoid mixing hash types.
- ADS management not yet updated for new format; recalculation can be forced.
- Autotest reliability depends on system; feedback encouraged for untested platforms.

---

## [59.9] - 2024-06-22

### Added
- **`-index` for `backup` Command**: Allows storing backup indexes in a separate folder for WORM storage.
  - User must ensure correct file pairing.
  - Example: `zpaqfranz backup z:\pippo *.cpp -index c:\temp`.
- **`-thunderbird` Flag (Windows)**: Automatically includes Thunderbird folders from `AppData\Local` and `AppData\Roaming`.
  - Optionally terminates `thunderbird.exe` before backup with `-kill`.
  - Example: `zpaqfranz a z:\email.zpaq c:\users\utente -thunderbird -kill`.
- **NO_COLOR Support on *nix**: Disables output coloring via shell variable `NO_COLOR`.

### Fixed
- Resolved an error when listing non-standard hashes.

### Notes
- Use `-index` with caution to avoid mismatching indexes and `.zpaq` files.

 ---

## [59.8] - 2024-06-19

### Added
- **`-ifexist <X>` Switch in `a` (add)**: Prevents adding files if folder `X` does not exist.
  - Useful for *nix systems to avoid backups to local disk when external mounts (e.g., NFS) fail.
  - Example: `zpaqfranz a /monta/mygoodnas/thebackup.zpaq /home -ifexist /monta/mygoodnas/rar`.
- **Console Color Support on *nix**: Adds color output to console; intended to work across most *nix systems.
- **`-nocolors` on Redirect**: Automatically disables colors when output is redirected to a file.

### Changed
- **New `l` (list) Format**: Updated display format.
  - Autosizes file size column.
  - Shows estimated compression ratio.
  - Provides enhanced details with `-all`; hides attributes by default.
  - Reverts to old format with `-attr`.
- **Win32/Win64hw Updates**: `zpaqfranz32.exe` (32-bit) and `zpaqfranzhw.exe` (64-bit SHA-1 ASM-accelerated) now support automatic updates via the `upgrade` command.

### Notes
- `-ifexist` helps prevent disk saturation on *nix by checking for sentinel folders (e.g., `/monta/mygoodnas/rar`) on mounted filesystems.
- Visual examples of the new `l` format and `-attr` behavior available in GitHub assets: [Image 1](https://github.com/fcorbelli/zpaqfranz/assets/77727889/df8e60c6-a6a3-4071-93c8-31c9982fb467), [Image 2](https://github.com/fcorbelli/zpaqfranz/assets/77727889/242b07ec-941f-462d-877d-ecd44c17fd11), [Image 3](https://github.com/fcorbelli/zpaqfranz/assets/77727889/3164b036-f779-4be9-be60-cf80b543434c).

---

## [59.7] - 2024-06-06

### Added
- **`zfssize` Command**: Displays the size of ZFS snapshots quickly.
- **`-pause` Switch in `a` (add)**: Pauses the archiver, waiting for a keystroke before proceeding.
- **Runhigh with VSS (Windows)**: Automatically elevates privileges for `-vss` add operations from a non-elevated command line.
- **AMD 3950X Benchmark**: Added performance benchmark for AMD Ryzen 3950X.

### Changed
- **Reduced RAM Usage for File Enumeration**: Now uses ~400 bytes per file on average.
  - Example: ~4GB RAM for 10 million files.
  - Details: [GitHub #104](https://github.com/fcorbelli/zpaqfranz/issues/104).
- **VSS Info Update**: Less alarming messages displayed during Volume Shadow Copy Service (VSS) operations.
- **Compiler Compatibility**: Refactored code for better support with modern compilers and fortification layers.


---

## [59.6] - 2024-05-17

### Fixed
- Minor bugs resolved, including warnings encountered with some cross-compilers.
- Improved Debian compatibility for better integration with Debian-based systems.

### Notes
- Released on a Friday the 17th.

---

## [59.5] - 2024-05-14

### Added
- **`hash` Command**: New simplified command for file hashing.
  - Outputs hashes as computed with alphabetical sorting (unlike `sum` which processes all files first).
  - Supports: `-ssd` (multithread), `-xxh3`, `-sha256`, `-stdout`, `-out <file>`.
  - Examples:
    - `hash z:\knb`: SHA1 of all files.
    - `hash z:\knb -ssd -xxh3`: XXH3 multithreaded.
    - `hash z:\knb -ssd -sha256 -stdout -out 1.txt`: SHA256 to file.
  - Without `-ssd`, hashes are written immediately.
- **`-home` Switch in `s` Command**: Calculates total folder size from depth 1.
  - Useful for sizing `/home`, `/users`, or VM stores.
  - Example: `zpaqfranz s c:\users -home -ignore`.
- **`-orderby` in `hash` Command**: Sorts output (e.g., by size with `-desc`).
  - Example: `zpaqfranz sum * -xxh3 -orderby size -desc`.
- **`-ignore` Switch**: Suppresses error messages (e.g., permission issues) during scanning.
  - Example: `zpaqfranz hash c:\users -ignore` vs. verbose errors with `-ssd`.

### Changed
- **Time Format**: Simplified `timetohuman` output (e.g., `00:00:00` instead of `0:00:00:00`).
- **Speed Units**: Replaced `/sec` with `/s` in speed information.

### Fixed
- Minor issues in `-noeta` switch.
- Improved update command on *nix systems.
  - Provides clearer update availability info (e.g., `Your 59.5h (2024-05-14) is not older...`).

### Notes
- Released version: `zpaqfranz v59.5h-JIT-GUI-L,HW BLAKE3,SHA1/2,SFX64 v55.1`.
- `-ignore` is risky as it hides errors; use cautiously.

---

## [59.4] - 2024-05-11

### Added
- **`crop` Command**: Deletes the latest version(s) from a non-multipart archive.
  - Dry run by default (test only).
  - Switches:
    - **`-kill`**: Performs an effective (wet) run.
    - **`-to <file>`**: Outputs to a new file (e.g., `tiny.zpaq`).
    - **`-until X`**: Discards versions beyond `X`.
    - **`-maxsize X`**: Cuts at size `X` (risky).
    - **`-force`**: Crops in-place without backup (very risky).
  - Examples:
    - `crop z:\1.zpaq`: Dry run info.
    - `crop z:\1.zpaq -to d:\2.zpaq -until 100 -kill`: Reduce to version 100.
    - `crop z:\1.zpaq -to d:\2.zpaq -maxsize 100k -kill`: Reduce to 100,000 bytes.
    - `crop z:\1.zpaq -until 2 -kill -force`: In-place crop to version 2.
- **Range in `l` (list) Command**: Filters files by version range.
  - Syntax:
    - `-range X:Y`: Versions X to Y.
    - `-range X:`: Versions X to last.
    - `-range :X`: Versions 1 to X.
    - `-range X`: Single version X.
    - `-range ::X`: Last X versions.
  - Examples:
    - `l z:\1.zpaq -range 2:3`: Files from versions 2–3.
    - `l z:\1.zpaq -range ::1`: Files from last version.
- **`-sfx` Flag (Win32)**: Creates a self-extracting archive directly.
  - Example: `zpaqfranz a z:\test.zpaq *.cpp -sfx`.
- **`-nomac` Flag**: Skips macOS `.DS_Store`, `Thumbs.db`, and similar files.
- **Cortex `franzomips` Benchmark**: Added benchmark for QNAP low-cost NAS CPUs.
- **`-verbose` in `dump` Command**: Now displays block offsets from file start.

### Changed
- **`c` Command**: Renamed `-verify` switch to `-checksum` to avoid collisions.

### Fixed
- **Backup Command on *nix**: Improved `./` auto-add functionality.
- **VSS Filename Handling (Win32)**: Automatically renames Volume Shadow Copy Service files.

### Notes
- Use `-force` and `-maxsize` in `crop` with caution due to risk of data loss.
- `-nomac` addresses clutter from macOS files on Samba NAS shares.

---

## [59.3] - 2024-04-19

### Added
- **`update`/`upgrade` Command**: Checks for newer zpaqfranz versions across platforms; downloads and updates on Win64.
  - Default source: `http://www.francocorbelli.it/zpaqfranz`.
  - Examples:
    - `zpaqfranz update`: Check for updates (all platforms).
    - `zpaqfranz update -force`: Update if newer (Win64).
    - `zpaqfranz update -force -kill`: Force download (Win64).
    - `zpaqfranz update <hash_url> <exe_url>`: Custom source (e.g., `https://www.pippo.com/ugo.sha256 http://www.pluto.com/zpaqnew.exe`).
- **`download` Command (Win64)**: Downloads files with optional hash verification.
  - Supports MD5/SHA-1/SHA-256; detects hash type by length (32=MD5, 40=SHA-1, 64=SHA-256).
  - Defaults: No overwrite (use `-force`), checks output path (use `-space` to bypass).
  - Examples:
    - `zpaqfranz download https://www.1.it/2.cpp ./2.cpp`: Download to `./2.cpp`.
    - `zpaqfranz download http://www.1.it/3.cpp z:\3.cpp -checktxt http://www.1.it/3.sha256`: Download with SHA-256 check.
    - `zpaqfranz download http://www.francocorbelli.it/zpaqfranz/win64/zpaqfranz.exe ./thenewfile.exe -checktxt http://www.francocorbelli.it/zpaqfranz/win64/zpaqfranz.md5`: Download with MD5 check.
- **Enhanced `ads` Command (Windows)**: Manages Alternate Data Streams (ADS).
  - Options: List (`ads z:\1.zpaq`), remove all (`-kill`), remove specific (`-only <name> -kill`), rebuild (`-force`).
  - Example: `zpaqfranz ads z:\*.zpaq -kill`.
- **`-fasttxt` with ADS**: Stores updated CRC-32 in ADS for archive integrity checks without decryption.
  - Example: `zpaqfranz a z:\pippo.zpaq c:\dropbox -fasttxt -ads -key pippo`, then `zpaqfranz versum z:\pippo.zpaq`.
- **`pause` Command Enhancement**: Waits for a specific keypress.
  - Example: `zpaqfranz pause -find z` (waits for 'z').
- **Updated `franzomips` Benchmark**: Added AMD Ryzen 7950X3D CPU results.

### Fixed
- Improved compatibility and stability for Windows 7 64-bit.

### Notes
- **Security Warning**: Use trusted sources for `update`/`download` (e.g., GitHub, SourceForge, or `https://www.francocorbelli.it/zpaqfranz/win64/`).
- `ads` command is under development; expect further refinements.
- `-fasttxt` enables fast integrity checks (e.g., >2GB/s on NVMe) without needing encryption keys; Samba/PAKKA integration in progress.
- `franzomips` disables HW-acceleration by default; use specific flags (e.g., `-sha256`) for HW benchmarks.

---

## [59.2] - 2024-02-23

### Added
- **`pakka` Command**: Integrates with PAKKA, a Windows GUI for zpaqfranz.
  - Supports newer PAKKA versions without requiring `zpaqlist`.
  - Features in development: file addition, testing, and full functionality beyond extraction.
  - Examples:
    - `zpaqfranz pakka h:\zarc\1.zpaq -out z:\default.txt`: Lists to file.
    - `zpaqfranz pakka h:\zarc\1.zpaq -all -distinct -out z:\default.txt`: Lists without deduplication.
    - `zpaqfranz pakka h:\zarc\1.zpaq -until 10 -out z:\10.txt`: Lists up to version 10.

### Fixed
- Minor unspecified issues.

### Notes
- PAKKA is a freeware Windows GUI available at [https://www.francocorbelli.it/pakka/build/latest/pakka_latest.zip](https://www.francocorbelli.it/pakka/build/latest/pakka_latest.zip) with built-in auto-update functionality.
- Ongoing development includes online help and ADS (Alternate Data Stream) support for small NAS systems like TrueNAS.
- PAKKA, written in Delphi, evolves faster than zpaqfranz core.

---
## [59.1] - 2024-01-16

### Added
- **`-chunk` Switch in `a` (add)**: Creates fixed-size multipart archives.
  - Supports sizes: raw numbers (e.g., `2000000`), `K`/`M`/`G`, `KB`/`MB`/`GB` (e.g., `-chunk 1G`, `-chunk 500MB`).
  - Chunks approximate multiples of 64KB; not fully integrated (e.g., unsupported in `backup`).
  - Examples:
    - `zpaqfranz a z:\ronko_?? whatever-you-like -chunk 1G`.
    - `zpaqfranz a z:\ronko_?? who-knows -chunk 500m`.
- **ADS Filelists (Windows, NTFS)**: Stores file lists in Alternate Data Streams for unencrypted archives.
  - Uses LZ4 compression for speed and chunked storage.
  - Example: `zpaqfranz a z:\1.zpaq *.cpp -ads`, then `zpaqfranz l z:\1.zpaq`.
  - Force standard listing: `zpaqfranz l z:\1.zpaq -ads`.
- **`ads` Command (Windows)**: Manipulates ADS filelists.
  - Show: `ads z:\1.zpaq`.
  - Rebuild: `ads z:\1.zpaq -force`.
  - Remove: `ads z:\*.zpaq -kill`.
- **`-fast` Switch in `a` (add)**: Experimental feature to store a partial file list in the archive.
  - Aims for faster extraction; maintains compatibility with zpaq 7.15.
  - Example: `zpaqfranz a z:\1.zpaq c:\dropbox -fast`, then `zpaqfranz l z:\1.zpaq` (auto-detects `-fast`, else `-fast` to force).
- **Console Colors (Windows)**: Limited color support for black-background consoles.
  - Disabled with `NO_COLOR` env variable or `-nocolor` switch.
- **Debug Switches**: Enhanced debugging options.
  - `-debug`, `-debug2`, `-debug3`: Increasing verbosity.
  - `-debug4`: Writes debug files to `z:\` if available.
- **`-longpath` for Files**: Rudimentary support for individual files >255 characters on Windows.
  - Uses `GetFinalPathNameByHandleW` from `KERNEL32.DLL`.
  - Details: [GitHub #90](https://github.com/fcorbelli/zpaqfranz/issues/90).

### Changed
- **Password Prompt**: Unified at the file-handling class level.
  - Applies to all commands (e.g., `dump`); prompts if `-key` omitted, avoiding command history exposure.

### Notes
- This is a new branch with untested features; bugs are expected—report them at [GitHub Issues](https://github.com/fcorbelli/zpaqfranz/issues).
- `-chunk` aims for optical media compatibility (e.g., Blu-ray); Ctrl+C handling and part estimation are incomplete.
- ADS with LZ4 enables potential filesystem mounting in future; encryption support untested.
- `-fast` is experimental and currently provides minimal utility; full implementation is complex.
- Color support on *nix is under consideration but challenging due to interoperability.
- Additional discussions: [Color Support](https://encode.su/threads/4182-Color-or-not), [Format Hacking](https://encode.su/threads/4178-hacking-zpaq-file-format-(!)), [Data Storage](https://encode.su/threads/4168-Virus-like-data-storage-(!)).

---
 
## [58.12.s] - 2023-12-08

### Changed
- Improved execution speed and deduplication (`redup`).
- Utilizes point-in-time copy mechanisms (e.g., hourly snapshots), eliminating the need to scan the entire filesystem.
- Previously, ZFS backup support operated at the block level, requiring full restoration to recover individual files. The new `-dataset` switch enables efficient file-level updates by leveraging ZFS snapshots.
- Ideal for large fileservers or systems with magnetic disks where filesystem scans are slow (e.g., tar, 7z, srep, etc.).

### Performance Example
- For a mid-sized file server with 1M files:
- Spinning drives: ~500 files/sec → ~30 minutes just to enumerate files.
- SSDs: ~5K files/sec.
- NVMe: ~30K files/sec.
- Traditional tools require full enumeration before processing, making frequent backups (e.g., every 10 minutes) impractical.
- With `-dataset`, `zpaqfranz` uses ZFS snapshots to identify changes instantly, enabling rapid updates.

### How It Works
- On first run: Creates a base snapshot (e.g., `tank/d@franco_base`).
- Subsequent runs: Generates a temporary snapshot (e.g., `tank/d@franco_diff`), compares it with the base, and processes only changed files.
- Example output:
---


## [58.11.s] - 2023-11-10

## Big "news": Developing (underway) to handle SHA-1 collisions
- Work in progress to address SHA-1 collision handling in `zpaqfranz`.

### Disclaimer: Is this a real issue? Can my backups become broken?
- SHA-1 collisions have been demonstrated in controlled lab environments, but in real-world scenarios, they are extremely unlikely (bordering on impossible).
- Backups made with `zpaqfranz` are considered safe. The `t` command has included collision detection for years, ensuring archive integrity.
- The new `collision` command offers a faster collision-specific test compared to the comprehensive `t` command, which also checks file integrity.
- Paranoid-level commands and switches are available for extra caution.
- Maintaining backward compatibility with `zpaq 7.15` remains a significant challenge.

## New switch `-collision` in add
- `zpaqfranz` can now recover from SHA-1 collisions within the current archive version, ensuring correct file extraction for paranoid users.

### Collision-aware `zpaqfranz` in action: Detecting and fixing
#### Older `zpaqfranz` (default behavior):
- No collision detection by default:

---


## [58.10] - 2023-09-21

## New `-home` switch for add
- Enables archiving different folders into separate `.zpaq` files, useful for splitting individual users (e.g., within `/home` or `c:\users`) into distinct archives.
- Examples:
```
  zpaqfranz a z:\utenti.zpaq c:\users -home
  zpaqfranz a /temp/test1 /home -home -not franco
  zpaqfranz a /temp/test2 /home -home -only "*SARA" -only "*NERI"
```

## Support for selections in `r` (robocopy) command
- File selection now mirrors the `add` command functionality.
- Examples:
```
  zpaqfranz r c:\d0 z:\dest -kill -minsize 10GB
  zpaqfranz r c:\d0 z:\dest -kill -only *.e01 -only *.zip
```

## Fixes and Improvements
### Fix for Mac PowerPC
- Added support for compiling `zpaqfranz` on PowerPC Macs.

### Improved compatibility with ancient compilers on Slackware
- Enhanced support for very old GCC versions commonly used in Slackware.

### Workaround for buggy GCC versions
- Addressed issues in newer GCC releases.

### Refactoring
- Codebase cleaned up for better maintainability, though slightly slower.

## Variable Replacements
### Replaced `$` with `%` in variables
- Linux scripts do not handle `$` well, so variables now use `%`.
- Supported variables:
- `%hour`
- `%min`
- `%sec`
- `%weekday`
- `%year`
- `%month`
- `%day`
- `%week`
- `%timestamp`
- `%datetime`
- `%date`
- `%time`
- Example:
```
  zpaqfranz r c:\d0 z:\backup_%day -kill
```

## Enhanced `-orderby` switch in `add`
- Examples:
```
  zpaqfranz a z:\test.txt c:\dropbox -orderby ext;name
  zpaqfranz a z:\test.txt c:\dropbox -orderby size -desc
```

## Filecopy with variable buffer size (`-buffer`)
- Added for testing across different platforms.

## Updated `versum` command
- Now processes only files starting with `|`.

## New Disclaimer After Help
- Added reminder to use double quotes for arguments:
```
  ************ REMEMBER TO USE DOUBLE QUOTES! ************
  *** -not .cpp    is bad,    -not ".cpp"    is good ***
  *** test_???.zpaq is bad,    "test_???.zpaq" is good ***
```



## [55.6] - 2022-07-26

### Added
- **HW-Accelerated SHA1 (Windows 64)**: New executable `zpaqfranzhw.exe` with `-hw` switch.
  - Utilizes CPU SHA1 instructions (common on AMD Ryzen since 2017; limited Intel support).
  - Modest performance gain; requires `-hw` on supported CPUs.
- **Advanced Error Reporting (Windows)**: Filesystem errors logged after `add()`.
  - Brief output with `-verbose`; detailed with `-debug`.
  - Example:
    - `-verbose`: `Error 00000032 #1 |sharing violation|`
    - `-debug`: Includes file attributes (e.g., `c:/pagefile.sys>> ARCHIVE;HIDDEN;SYSTEM;`).
- **Refactored Help**: Improved readability and conciseness.
  - "No command" output tightened.
  - Help accessible via `/?`, `h`, or `-h`.
- **C: Drive Backup Commands (`g` and `q`)**: Refined with default exclusions:
  - `c:\windows`, `RECYCLE BIN`, `%TEMP%`, `ADS`, `.zfs`, `pagefile.sys`, `swapfile.sys`, `System Volume Information`, `WindowsApps`.
  - Switches:
    - `-frugal`: Excludes `Program Files` and `Program Files (x86)`.
    - `-forcewindows`: Includes `C:\WINDOWS`, `$RECYCLE.BIN`, `%TEMP%`, `ADS`, `.zfs`.
    - `-all`: Includes all except `pagefile.sys`, `swapfile.sys`, `System Volume Information`, `WindowsApps`.
- **Reparse Point Support**: Initial implementation for handling Windows special files (e.g., in `WindowsApps`).

---

## [55.4] - 2022-07-20

### Added
- **`q` (paQQa) Command (Windows)**: Archives C: drive with exclusions (`swap files`, `System Volume Information`, `Windows`).
  - Requires admin rights; deletes pre-existing VSS; creates `C:\FRANZSNAP`.
  - Example: `zpaqfranz q z:\pippo.zpaq -only *.cpp -key mightypassword`.
  - Supports most `add()` switches except `-to`.
  - `-forcewindows`: Adds `c:\windows`, `%TEMP%`, `ADS`.

### Notes
- Not a bare-metal backup; optimized for fast snapshot archiving (~2 minutes for 200GB on test PC).
- Some folders (e.g., Windows Defender) inaccessible; under investigation.

---

## [55.2] - 2022-07-16

### Changed
- **`r` (robocopy) Command**: Tentative `-longpath` support on Windows (use with caution).
- Source code converted to Unix text format (no CR/LF) for compatibility with old `make` systems.

### Fixed
- Minor help text corrections.

---

## [55.2] - 2022-07-15

### Added
- **`-touch` Switch in `a` (add)**: Forces timestamp changes to convert zpaq 7.15 archives to zpaqfranz format in-place.
  - Example: `zpaqfranz a z:\1.zpaq c:\nz\ -touch` then `zpaqfranz a z:\1.zpaq c:\nz\`.

### Changed
- Improved ETA computation accuracy.
- Enhanced `-verify` handling for legacy zpaq 7.15 archives.
- **`-verbose`**: Shows progress for files >100MB (10%) or >1GB (1%).

### Notes
- Addresses lack of feedback during large file updates (e.g., virtual disks).

---

## [55.1] - 2022-07-09

### Added
- **OpenBSD 6.6+ and OmniOS Support**: Compilation support added.
- **SFX Module Update (Windows)**: Prompts for extraction location if `-to` omitted.
- **`-flagflat`**: Uses mime64-encoded filenames for NTFS reserved word issues.
- **`-fixcase` and `-fixreserved` (Windows)**: Handles case collisions and reserved filenames.
- **`-ssd`**: Replaces `-all` for multithread computation.
- **`d` Command**: Supports various hashes (e.g., `-blake3`).
  - Example: `zpaqfranz d c:\dropbox\ -ssd -blake3`.
- **`dir` Command**: Hash-based duplicate detection.
  - Example: `zpaqfranz dir c:\dropbox\ /s -checksum -blake3`.
- **`a` (add) Debug Switches**:
  - `-debug -zero`: Adds zero-filled files.
  - `-debug -zero -kill`: Adds 0-byte files for debugging.
- **`i` (info)**: ~30% faster; `-stat` shows collision stats.
- **`rd` Command (Windows)**: Deletes stubborn folders.
  - Switches: `-force`, `-kill`, `-space`.
- **`w` Command**: Chunked extraction/testing to disk or RAM.
  - Scenarios:
    1. HDD extraction: `zpaqfranz w z:\1.zpaq -to p:\muz7\ -ramdisk -longpath`.
    2. Hash checking: `zpaqfranz w z:\1.zpaq -ramdisk -test -checksum -ssd -frugal -verbose`.
    3. Large archive check: `zpaqfranz w z:\1.zpaq -to z:\muz7\ -paranoid -verify -verbose -longpath`.
    4. SSD/RAM check: `zpaqfranz w z:\1.zpaq -to z:\kajo -ramdisk -paranoid -verify -checksum -longpath -ssd`.
  - Switches: `-maxsize`, `-ramdisk`, `-frugal`, `-ssd`, `-test`, `-verbose`, `-checksum`, `-verify`, `-paranoid`.

### Changed
- Reduced execution output; controlled with `-noeta`, `-pakka`, `-summary` (less) or `-verbose`, `-debug` (more).
- **`dir` Command**: Defaults to European date format (e.g., `25/12/2022`).
- Disabled slow checks; re-enabled with `-stat`.

### Notes
- Primarily tested on Windows; BSD/Linux focus planned for 55.2+.
- `w` command designed for large archives and HDDs; requires empty `-to` folder.

---

## [54.10] - 2021-12-20

### Added
- Media full check.
- `franzomips` support.
- **`-checksum` in `t` (test)**.

---

## [54.9] - 2021-11-04



