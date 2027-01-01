#!/usr/bin/env python3
# Builds THIRD-PARTY-LICENSES.txt: what the release binary of zpaq-std contains from
# other authors, and the full text of each licence. Run from the repository root:
#     python3 tools/third_party_licenses.py > THIRD-PARTY-LICENSES.txt
# The list follows the Makefile (what is compiled in) and the -ma table of README.md
# (versions). Each bundled library keeps its licence next to its code, in
# compressors/<dir>/LICENSE; the part inherited from zpaqfranz is the credits block at
# the top of zpaq-std.cpp, without the NOSFTP sections that the "open" build leaves out.
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# (name, version, licence, authors, licence file(s), note)
BUNDLED = [
    ('zstd', '1.6.0', 'BSD-3-Clause (dual BSD / GPLv2: BSD chosen)', 'Meta Platforms, Inc. and affiliates',
     ['compressors/zstd/LICENSE'], ''),
    ('brotli', '1.2.1', 'MIT', 'Google Inc.', ['compressors/brotli/LICENSE'], ''),
    ('LZMA SDK', '26.07', 'Public domain', 'Igor Pavlov', ['compressors/lzmasdk/LICENSE'], ''),
    ('fast-lzma2', '1.2.2', 'BSD-3-Clause (dual BSD / GPLv2: BSD chosen)', 'Conor McCarthy; maintained by YadeWira',
     ['compressors/fl2/LICENSE'], 'Parts based on zstd, copyright Yann Collet. Version 1.2.0 is maintained in\n'
     'ultra-fast-lzma2 (fast-lzma2/), with its fixes: see compressors/fl2/VERSION.txt.'),
    ('ultra-fast-lzma2', '1.7.1', 'BSD-3-Clause', 'Conor McCarthy (fast-lzma2), fork by YadeWira',
     ['compressors/uflzma2/LICENSE'], ''),
    ('lzlib', '1.16', 'BSD-2-Clause', 'Antonio Diaz Diaz', ['compressors/lzlib/LICENSE'], ''),
    ('bzip2 / libbzip2', '1.0.8', 'bzip2 licence (BSD-style)', 'Julian R Seward', ['compressors/bzip2/LICENSE'], ''),
    ('bz2-ng', 'commit 517948e (no release yet)', 'MIT; parts BSD-style (bzip2), MIT (libdeflate), MIT (sais-lite), Apache-2.0 WITH LLVM-exception (libsais)',
     'Tim Fennell; Julian R Seward (bzip2); Eric Biggers (libdeflate); Yuta Mori (sais-lite); Ilya Grebnov (libsais)',
     ['compressors/bz2ng/LICENSE', 'compressors/bz2ng/licenses/bzip2-1.0.8.txt', 'compressors/bz2ng/licenses/libdeflate-1.26.txt',
      'compressors/bz2ng/licenses/sais-lite-2.4.1.txt', 'compressors/bz2ng/third_party/libsais/LICENSE'],
     'libbz2 1.0.8\'s format and API with a new encoder and decoder; used by -ma:bz2.'),
    ('libdeflate', '1.27', 'MIT', 'Eric Biggers', ['compressors/libdeflate/LICENSE'], 'its CRC-32 (lib/crc32.c) is in the core too, through compressors/crc32hw'),
    ('lizard-ex (Lizard)', '2.4.0', 'BSD-2-Clause (library)', 'Yann Collet, Przemyslaw Skibinski (Lizard); YadeWira (lizard-ex)', ['compressors/lizard/LICENSE'],
     'The maintained successor of Lizard 2.1, same format: see compressors/lizard/VERSION.txt.'),
    ('lz5-ex', '1.5.8', 'BSD-2-Clause', 'Yann Collet, Przemyslaw Skibinski (LZ5), YadeWira (lz5-ex)',
     ['compressors/lz5/LICENSE'], 'A fork of LZ5 1.5 with the same block format.'),
    ('LZ4', '1.12.0', 'BSD-2-Clause (library)', 'Yann Collet', ['compressors/lz4/LICENSE'], 'zpaq-std\'s own again since 2.0.0 (-ma:lz4, lz4hc, lz4f).'),
    ('LZAV', '7.2', 'MIT', 'Aleksey Vaneev', ['compressors/lzav/LICENSE'], 'zpaq-std\'s own again since 2.0.0 (-ma:lzav).'),
    ('lz6', 'see compressors/lz6/VERSION.txt', 'BSD-2-Clause; its seq engine (entropy/) and hc v2 codec (hc2/) MIT', 'Yann Collet (LZ4), Przemyslaw Skibinski (LZ5), Yade Bravo (YadeWira)',
     ['compressors/lz6/LICENSE', 'compressors/lz6/entropy/LICENSE', 'compressors/lz6/hc2/LICENSE'],
     'lz6.c and lz6hc.c (BSD-2-Clause) are the LZ5 v1.5 profile of -ma:lz6hc1 and the match finders;\n'
     'entropy/ (MIT) is the seq engine of -ma:lz6; hc2/ (MIT) the hc v2 codec of -ma:lz6hc.'),
    ('Snappy', '1.3.1', 'BSD-3-Clause', 'Google Inc.', ['compressors/snappy/LICENSE'], ''),
    ('lzfse-ex (LZFSE)', '1.0.4', 'BSD-3-Clause', 'Apple Inc.; maintained by YadeWira', ['compressors/lzfse/LICENSE'], ''),
    ('heatshrink-ex', '0.7.2', 'ISC', 'Scott Vokes (heatshrink); YadeWira (heatshrink-ex)', ['compressors/hs/LICENSE'], 'A maintained fork of heatshrink 0.4.1, same stream: see compressors/hs/VERSION.txt.'),
    ('bzip3', '1.5.5', 'LGPL-3.0-or-later', 'Kamila Szewczyk',
     ['compressors/bzip3/LICENSE', 'compressors/bzip3/COPYING.GPL-3'],
     'bzip3 is linked statically. Its source, as built, is part of zpaq-std\'s source\n'
     'code (compressors/bzip3/ in https://github.com/YadeWira/zpaq-std), so a modified\n'
     'bzip3 can be built into zpaq-std from it. The LGPL is an addition to the GNU GPL,\n'
     'so the text of both follows. bzip3 includes libsais (Ilya Grebnov, Apache-2.0,\n'
     'text under libbsc below).'),
    ('libbsc', '3.4.1, patched', 'Apache-2.0', 'Ilya Grebnov', ['compressors/bsc/LICENSE'],
     'Includes libsais (Ilya Grebnov), also Apache-2.0. No NOTICE file is distributed\n'
     'with either. Modified by zpaq-std (bounds checks in the decoder): every change\n'
     'is marked ZPAQSTD-PATCH in the sources, listed in compressors/bsc/PATCHES.'),
    ('lzham-ex (LZHAM 1.0)', '1.1.1', 'Public domain', 'Richard Geldreich, Jr.; maintained by YadeWira',
     ['compressors/lzham/LICENSE'], ''),
    ('PPMd var.H (Ppmd7)', '7-Zip / LZMA SDK', 'Public domain', 'Dmitry Shkarin, Igor Pavlov',
     ['compressors/ppmd/LICENSE-PPMD.txt'], ''),
    ('kanzi', '2.6.0', 'Apache-2.0', 'Frederic Langlet', ['compressors/kanzi/LICENSE'],
     'No NOTICE file is distributed with kanzi. kanzi_zpaqstd.cpp/.h are zpaq-std\'s own.'),
    ('libdivsufsort', '2.0 (stripped)', 'MIT', 'Yuta Mori', ['libdivsufsort/LICENSE'], ''),
    ('BLAKE3 (SIMD implementations)', '1.8.9', 'CC0-1.0 OR Apache-2.0 (with LLVM exceptions)', 'The BLAKE3 team (Jack O\'Connor, Samuel Neves and others)',
     ['compressors/blake3/LICENSE_CC0', 'compressors/blake3/LICENSE_A2', 'compressors/blake3/LICENSE_A2LLVM'],
     'The assembly for x86-64 and the NEON code, unmodified, linked into the x86-64 and AArch64\n'
     'builds since 2.14.0. BLAKE3\'s portable code and dispatch are in zpaq-std.cpp, from zpaqfranz.'),
    ('zxc', '1.1.0', 'BSD-3-Clause; rapidhash MIT', 'Bertrand Lebonnois and contributors; Nicolas De Carli (rapidhash)',
     ['compressors/zxc/LICENSE', 'compressors/zxc/LICENSE-rapidhash'], ''),
    ('sylz and sylzec', 'syc v1.0.0', 'MIT', 'Yade Bravo (YadeWira)', ['compressors/sylz/LICENSE'],
     'Free Pascal, built only as plugins (both in codecs/sylz.dll or sylz.so): in the\n'
     'extra-codecs and plugins downloads, not in the full program.'),
    ('PJA', '0.9.27', 'MIT; parts after libjpeg (IJG), CharLS (BSD-3-Clause) and OpenJPH (BSD-2-Clause)', 'Yade Bravo (YadeWira)',
     ['compressors/pja/LICENSE', 'compressors/pja/NOTICE'],
     'The -sa codecs: pjax78 and pja78 (JPEG), pjall8 (lossless JPEG), pjals8 and pjalsx8 (JPEG-LS),\n'
     'pja2k (JPEG 2000). Free Pascal and C, built only as a plugin\n'
     '(codecs/pja.dll or pja.so): it is in the extra-codecs and plugins downloads, not in\n'
     'the full program. NOTICE has the third-party notes (IJG, CharLS, OpenJPH).'),
    ('PPA', '0.9.5', 'MIT; parts ported from zlib (zlib license); copies of PJA, of libdeflate 1.26\'s compressor (MIT), of zlib-ng 2.3.3\'s deflate (zlib license) and of zopfli 1.0.3\'s deflate (Apache-2.0)', 'Yade Bravo (YadeWira)',
     ['compressors/ppa/LICENSE', 'compressors/ppa/NOTICE', 'compressors/ppa/vendor/libdeflate/COPYING',
      'compressors/ppa/vendor/zlib-ng/LICENSE.md',
      'compressors/ppa/vendor/zopfli/COPYING', 'compressors/ppa/vendor/zopfli/CONTRIBUTORS'],
     'The -sa codecs ppa3 and ppa1 (PNG, APNG, MNG) and ppa2 (JNG, MNG with JNG). Free Pascal and C, built only as a plugin\n'
     '(codecs/ppa.dll or ppa.so): it is in the extra-codecs and plugins downloads, not in\n'
     'the full program. NOTICE has the third-party notes (zlib; its own copies of PJA in vendor/pja, for\n'
     'ppa2\'s JPEG, and of libdeflate\'s, zlib-ng\'s and zopfli\'s deflate in vendor/libdeflate,\n'
     'vendor/zlib-ng and vendor/zopfli, which ppa1 and ppa2 never call).'),
    ('POA', '0.8.3', 'MIT; libopus\'s range coder and CELT/SILK tables, libtheora\'s and libspeex\'s stream layouts and libvorbis\'s setup headers (BSD); copies of PJA and PPA (MIT), with PPA\'s libdeflate (MIT), zlib-ng (zlib) and zopfli (Apache-2.0)', 'Yade Bravo (YadeWira)',
     ['compressors/poa/LICENSE', 'compressors/poa/NOTICE'] + ['compressors/poa/vendor/ppa/' + f for f in (
      'vendor/libdeflate/COPYING', 'vendor/zlib-ng/LICENSE.md', 'vendor/zopfli/COPYING', 'vendor/zopfli/CONTRIBUTORS')] + sorted('compressors/poa/doc/' + f for f in __import__('os').listdir('compressors/poa/doc') if f.endswith('COPYING')),
     'The -sa codec poa1 (Ogg with Vorbis audio), experimental. Free Pascal and C, built only as a plugin\n'
     '(codecs/poa.dll or poa.so): it is in the extra-codecs and plugins downloads, not in\n'
     'the full program. NOTICE has the third-party notes (BSD licences in doc/; its own copies of PJA and PPA in\n'
     'vendor/, for cover art, which poa1 never calls).'),
    ('PMPA', '0.9.6', 'MIT; copies of PPA and PJA (MIT), with PPA\'s libdeflate (MIT), zlib-ng (zlib) and zopfli (Apache-2.0)', 'Yade Bravo (YadeWira)',
     ['compressors/pmpa/LICENSE', 'compressors/pmpa/NOTICE'] + ['compressors/pmpa/vendor/ppa/' + f for f in (
      'NOTICE', 'vendor/pja/NOTICE', 'vendor/libdeflate/COPYING', 'vendor/zlib-ng/LICENSE.md', 'vendor/zopfli/COPYING', 'vendor/zopfli/CONTRIBUTORS')],
     'The -sa codec pmpa1 (MPEG audio: MP1, MP2, MP3). Free Pascal and C, built only as a plugin\n'
     '(codecs/pmpa.dll or pmpa.so): it is in the extra-codecs and plugins downloads, not in\n'
     'the full program. Its copies of PPA and PJA in vendor/ are for cover art, which pmpa1 never calls.'),
    ('PZA', '0.4.0', 'MIT; a port of parts of libzpaq (public domain); copies of PPA\'s deflate engine and of a unit of PJA (MIT), with libdeflate (MIT), zlib-ng (zlib) and zopfli (Apache-2.0)', 'Yade Bravo (YadeWira)',
     ['compressors/pza/LICENSE', 'compressors/pza/NOTICE', 'compressors/pza/vendor/pja/LICENSE'] + ['compressors/pza/vendor/ppa/' + f for f in (
      'NOTICE', 'vendor/libdeflate/COPYING', 'vendor/zlib-ng/LICENSE.md', 'vendor/zopfli/COPYING', 'vendor/zopfli/CONTRIBUTORS')],
     'The -sa codec pza1 (the deflate of zip, gzip and zlib files), experimental, only with -sa:pza. Free Pascal\n'
     'and C, built only as a plugin (codecs/pza.dll or pza.so): it is in the extra-codecs and plugins\n'
     'downloads, not in the full program.'),
    ('ZPAQLZMA decoder', '-', 'see text', 'kaitz', ['compressors/zpaqlzma/LICENSE'],
     'The ZPAQL program that decodes -ma:lzma blocks in any zpaq.'),
]

def read(rel):
    with open(os.path.join(ROOT, rel), encoding='utf-8', errors='replace') as f:
        return f.read().rstrip('\n') + '\n'

def inherited():
    src = read('zpaq-std.cpp').split('\n')
    a = next(i for i, l in enumerate(src) if l.startswith('Credits and copyrights and licenses and links'))
    b = next(i for i in range(a + 1, len(src)) if '_____ _____  ______ ______ _______ _____' in src[i])
    # curl (entry 24) is only used by the full build's SFTP/HTTP code: not in the open build
    out, skip, drop = [], False, False
    for l in src[a:b]:
        if '///NOSFTPSTART' in l.replace(' ', ''): skip = True; continue
        if '///NOSFTPEND' in l.replace(' ', ''): skip = False; continue
        m = re.match(r'\s?\d+ \[', l)
        if m: drop = 'curl.se' in l
        if skip or drop or re.match(r'\s*///\s*LICENSE_(START|END)\.\d+', l): continue
        out.append(l.rstrip())
    while out and out[-1] == '': out.pop()
    return '\n'.join(out) + '\n'

def main():
    # --without a,b: leave those bundled entries out (libzpaqstd without bzip3: what is not linked into it)
    global BUNDLED
    if '--without' in sys.argv:
        fuera = [x.strip() for x in sys.argv[sys.argv.index('--without') + 1].split(',')]
        nombres = [b[0] for b in BUNDLED]
        for f in fuera:
            if f not in nombres: sys.exit('--without: no entry named ' + repr(f) + ' (' + ', '.join(nombres) + ')')
        BUNDLED = [b for b in BUNDLED if b[0] not in fuera]
    w = sys.stdout.write
    bar = '=' * 79 + '\n'
    w('THIRD-PARTY LICENSES of zpaq-std\n' + bar)
    w('zpaq-std itself is MIT (see LICENSE). Its release binaries also contain the\n'
      'software below, each under its own licence. Part 1 lists the compressors that\n'
      'zpaq-std bundles under compressors/ (and libdivsufsort); part 2 is what zpaq-std\n'
      'inherits from zpaqfranz, as zpaqfranz itself credits it; part 3 is the runtime\n'
      'that MinGW-w64 links into the Windows binaries (and plugin DLLs). The full text\n'
      'of every licence follows its entry. Generated by tools/third_party_licenses.py.\n\n')
    w('PART 1 - BUNDLED COMPRESSORS\n' + bar)
    for n, v, lic, who, _, _ in BUNDLED:
        w(f'  {n:<20} {v:<28} {lic}\n')
    w('\n')
    for n, v, lic, who, files, note in BUNDLED:
        w(bar + f'{n} {v}\nLicence: {lic}\nCopyright: {who}\n')
        if note: w(note + '\n')
        w('\n')
        for f in files:
            if len(files) > 1: w(f'--- {os.path.basename(f)} ---\n')
            w(read(f) + '\n')
    w(bar + 'PART 2 - INHERITED FROM ZPAQFRANZ (embedded in zpaq-std.cpp)\n' + bar)
    w(inherited())
    w('\n' + bar + 'PART 3 - WINDOWS BUILDS: THE MINGW-W64 RUNTIME (linked statically)\n' + bar)
    w(read('win/licenses/mingw-w64-runtime.txt'))

main()
