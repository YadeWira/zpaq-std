#!/usr/bin/env python3
"""A byte taken away, added or changed in the ZPAQL program of a block (-ma, -m1, -m2): an error, never a hang.
suite_damaged_program.py <libzpaqstd.so> [cases per codec and kind, 8] [processes, 6] [seed]
A hang is a case over 20 s. "bad" also counts a damaged piece decoded without an error to other bytes."""
import ctypes, os, random, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
H = b'\x37\x6b\x53\x74\xa0\x31\x83\xd3\x8c\xb2\x28\xb0\xd3'
CODECS = '-m1 -m2 zstd:3 lzma:3 brotli:3 bsc:3 bsc:10 bzip2:1 bz2:1 bzip3:1 deflate:3 flzma2:3 uflzma2:3 hs:1 kanzi:1 kanzi:3 kanzi:5 kanzi:7 kanzi:8 lizard:10 lizard:30 lz5:1 lz6:1 lz6hc:1 lz6hc1:1 lzfse:1 lzh:1 lzav:1 lz4:1 ppmd:3 snappy:1 zxc:1'.split()


def llama(lib, args, entra, sale, err):
    run = ctypes.CDLL(lib).zpaqstd_run
    run.argtypes = [ctypes.c_int, ctypes.POINTER(ctypes.c_char_p)] + [ctypes.c_ssize_t] * 3
    a = [x.encode() for x in args]
    w = os.O_WRONLY | os.O_CREAT | os.O_TRUNC
    return run(len(a), (ctypes.c_char_p * len(a))(*a), os.open(entra, os.O_RDONLY), os.open(sale, w), os.open(err, w))


if sys.argv[1] == '-uno':
    sys.exit(llama(sys.argv[2], sys.argv[6:], *sys.argv[3:6]))


def corre(lib, args, entra, sale, err, seg=20):
    try:
        return subprocess.run([sys.executable, '-I', __file__, '-uno', lib, entra, sale, err] + args, timeout=seg).returncode
    except subprocess.TimeoutExpired:
        return 'HANG'


def main():
    lib = os.path.abspath(sys.argv[1])
    n = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    procs = int(sys.argv[3]) if len(sys.argv) > 3 else 6
    r = random.Random(int(sys.argv[4]) if len(sys.argv) > 4 else 1)
    d = tempfile.mkdtemp(prefix='sdp_')
    dati = open(lib, 'rb').read()[4096:4096 + 300000]
    plano = d + '/in'
    open(plano, 'wb').write(dati)
    casos, malos = [], 0
    for c in CODECS:
        z = d + '/' + c.replace(':', '_') + '.z'
        if corre(lib, ['c', c if c[0] == '-' else '-ma:' + c, '-t1'], plano, z, d + '/e') != 0:
            print('skipped', c, open(d + '/e').read().strip()[:70])
            continue
        b = open(z, 'rb').read()
        if corre(lib, ['d', '-t1'], z, d + '/o', d + '/e') != 0 or open(d + '/o', 'rb').read() != dati:
            print('BAD', c, 'does not decode undamaged')
            malos += 1
            continue
        # the program: after the comment, 0 0, then (stored) 4 bytes of length, 1 and the 2 bytes of its size
        # (lz4 and lzav have no tag: the program follows the one of the block's head)
        p = b.find(b'zpaqstd-ma2:')
        if p < 0 and c[0] != '-' and c[:3] not in ('lz4', 'lza'):
            print('BAD', c, 'has no tag: not its block')
            malos += 1
            continue
        p = b.index(b'\0\0', p if p > 0 else b.index(b'\1\0', 25) + 2) + 2 + 4
        assert b[p] == 1, c
        largo = b[p + 1] + 256 * b[p + 2]
        q = p + 3
        sitios = [q, q + 1, q + largo - 1, p + 1, p + 2] + [q + r.randrange(largo) for _ in range(n)]
        for tipo in ('del', 'add', 'mod'):
            for s in sitios:
                x = {'del': b[:s] + b[s + 1:], 'add': b[:s] + bytes([r.randrange(256)]) + b[s:],
                     'mod': b[:s] + bytes([b[s] ^ (1 + r.randrange(255))]) + b[s + 1:]}[tipo]
                if x != b:
                    casos.append((c, tipo, s - q, largo, x))

    def uno(k):
        c, tipo, s, largo, x = casos[k]
        f = '%s/%d' % (d, k)
        open(f, 'wb').write(x)
        rc = corre(lib, ['d', '-t1'], f, f + '.o', f + '.e')
        ok = rc == 4 or (rc == 0 and open(f + '.o', 'rb').read() == dati)   # 4: damaged data
        nota = '' if ok else 'BAD %s %s at %d of %d: %s' % (c, tipo, s, largo, rc)
        for e in ('', '.o', '.e'):
            os.unlink(f + e)
        return nota
    with ThreadPoolExecutor(procs) as ex:
        notas = [x for x in ex.map(uno, range(len(casos))) if x]
    print('\n'.join(notas))
    print('cases', len(casos), 'bad', len(notas) + malos)
    subprocess.run(['rm', '-rf', d])
    return 1 if notas or malos else 0


sys.exit(main())
