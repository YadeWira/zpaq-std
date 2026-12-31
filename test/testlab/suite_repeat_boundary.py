#!/usr/bin/env python3
"""flzma2 and uflzma2: a two byte repeat across a 1 MiB block of the dictionary (level 1) must not hang a.
suite_repeat_boundary.py <zpaq-std>        up to 2.28.1 the case -1 never ended. Last line: MALOS 0"""
import os, subprocess, sys, tempfile
z = os.path.abspath(sys.argv[1])
M, s, b, malos = 1 << 20, 0x9E3779B97F4A7C15, bytearray(), 0
for i in range(2 * M):
    s = (s * 6364136223846793005 + 1442695040888963407) & (2**64 - 1)
    b.append(s >> 56)
with tempfile.TemporaryDirectory() as d:
    os.chdir(d)
    for o in range(-4, 2):
        c = bytearray(b)
        c[M + o:M + o + 601] = bytes(0x31 if i & 1 else 0x20 for i in range(601))
        open('in', 'wb').write(c)
        for m in ('flzma2:1', 'uflzma2:1'):
            a, x = '%s%d.zpaq' % (m[:-2], o), '%s%d/' % (m[:-2], o)
            try:
                for q in (['a', a, 'in', '-ma:' + m], ['x', a, '-to', x]):
                    subprocess.run([z] + q + ['-nomore'], stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, timeout=60, check=True)
                ok = open(x + 'in', 'rb').read() == c
            except (subprocess.SubprocessError, OSError) as e:
                ok = False
                print('MAL', m, o, type(e).__name__)
            malos += not ok
print('MALOS', malos)
sys.exit(malos != 0)
