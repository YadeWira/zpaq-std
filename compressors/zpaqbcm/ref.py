#!/usr/bin/env python3
# Reference decoder of a bcm-ex raw block, method 0, written the way the ZPAQL will do
# it: 32-bit registers only (the 64-bit product split into 16-bit pieces).
import sys
M32 = 0xFFFFFFFF
def mulshr18(r, p):            # floor(r*p / 2^18), r < 2^32, p < 2^18, 32-bit steps only
    rh, rl = r >> 16, r & 0xFFFF
    p1, p2 = p >> 2, p & 3     # p = 4*p1 + p2, p1 < 2^16
    X = rl * p1; Y = (rh * p1 + (X >> 16)) & M32; Xr = X & 0xFFFF
    Z = 4 * Xr + p2 * rl
    res = (Y + ((p2 * rh + (Z >> 16)) >> 2)) & M32
    assert res == (r * p) >> 18, (r, p)
    return res
def decode(raw):
    method, flags = raw[0], raw[1]
    assert method == 0
    src = raw[2:]; pos = 0
    def nb():
        nonlocal pos
        b = src[pos] if pos < len(src) else 255
        pos += 1; return b
    low, high, code = 0, M32, 0
    for _ in range(4): code = ((code << 8) | nb()) & M32
    def bit(plog, p):
        nonlocal low, high, code
        r = (high - low) & M32
        mid = (low + (mulshr18(r, p) if plog == 18 else (r * p) >> plog)) & M32
        b = 1 if code <= mid else 0
        if b: high = mid
        else: low = (mid + 1) & M32
        while (low ^ high) < (1 << 24):
            low = (low << 8) & M32; high = ((high << 8) | 255) & M32; code = ((code << 8) | nb()) & M32
        return b
    def get32():
        x = 0
        for _ in range(32): x = 2 * x + bit(1, 1)
        return x
    n = get32()
    if n == 0: return b''
    idx = get32()
    c0 = [32768] * 256; c1 = [32768] * 65536
    c2 = [(k << 12) - (k == 16) for _ in range(512) for k in range(17)]
    p1c = p2c = 0; run = 0
    L = bytearray(n)
    for i in range(n):
        f = 1 if run > 2 else 0; ctx = 1
        while ctx < 256:
            q0 = c0[ctx]; q1 = c1[p1c * 256 + ctx]; q2 = c1[p2c * 256 + ctx]
            p = (((q0 + q1) * 7) + q2 + q2) >> 4
            j = p >> 12; base = (f * 256 + ctx) * 17
            x1 = c2[base + j]; x2 = c2[base + j + 1]
            ssep = x1 + (((x2 - x1) * (p & 4095)) >> 12)
            b = bit(18, p + 3 * ssep)
            for (arr, k, R) in ((c0, ctx, 2), (c1, p1c * 256 + ctx, 4), (c2, base + j, 6), (c2, base + j + 1, 6)):
                if b: arr[k] += (arr[k] ^ 0xFFFF) >> R
                else: arr[k] -= arr[k] >> R
            ctx = 2 * ctx + b
        p2c = p1c; p1c = ctx - 256
        run = run + 1 if p1c == p2c else 0
        L[i] = p1c
    # inverse BWT, libsais_unbwt convention: L without the sentinel, idx = its row (1..n)
    cnt = [0] * 256
    for c in L: cnt[c] += 1
    C = [0] * 256; s = 1
    for c in range(256): C[c] = s; s += cnt[c]
    # straightforward LF: row j (0..n, idx is the sentinel row) -> previous
    T = bytearray(n)
    # build LF over n+1 rows
    Lf = list(L[:idx]) + [None] + list(L[idx:])   # row idx: the suffix at 0 (outputs nothing)
    cnt2 = [0] * 256
    for c in L: cnt2[c] += 1
    C2 = [0] * 256; s = 1
    for c in range(256): C2[c] = s; s += cnt2[c]
    LF = [0] * (n + 1); occ = [0] * 256
    for r in range(n + 1):
        c = Lf[r]
        if c is None: LF[r] = 0; continue
        LF[r] = C2[c] + occ[c]; occ[c] += 1
    r = 0
    for k in range(n - 1, -1, -1):
        T[k] = Lf[r]; r = LF[r]
    if flags & 1:
        T = x86(T, 0)
    return bytes(T)
def x86(data, ip):
    data = bytearray(data); size = len(data)
    if size < 5: return data
    conv = lambda b: b == 0 or b == 0xFF
    pos = 0; mask = 0; size -= 4; ip = (ip + 5) & M32
    while True:
        p = pos
        while p < size and (data[p] & 0xFE) != 0xE8: p += 1
        d = p - pos; pos = p
        if p >= size: break
        if d > 2: mask = 0
        else:
            mask >>= d
            if mask != 0 and (mask > 4 or mask == 3 or conv(data[p + (mask >> 1) + 1])):
                mask = (mask >> 1) | 4; pos += 1; continue
        if conv(data[p + 4]):
            v = data[p+1] | data[p+2] << 8 | data[p+3] << 16 | data[p+4] << 24
            cur = (ip + pos) & M32; pos += 5
            v = (v - cur) & M32
            if mask != 0:
                sh = (mask & 6) << 2
                if conv((v >> sh) & 255):
                    v ^= ((0x100 << sh) - 1); v = (v - cur) & M32
                mask = 0
            data[p+1] = v & 255; data[p+2] = (v >> 8) & 255; data[p+3] = (v >> 16) & 255
            data[p+4] = (0 - ((v >> 24) & 1)) & 255
        else:
            mask = (mask >> 1) | 4; pos += 1
    return data
if __name__ == '__main__':
    raw = open(sys.argv[1], 'rb').read()
    out = decode(raw)
    open(sys.argv[2], 'wb').write(out)
