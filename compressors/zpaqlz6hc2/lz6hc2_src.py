"""lz6hc2: decoder of lz6 "hc v2" blocks (lz6_HC2_format.md, version 1 of the format) as a ZPAQL post-processor.

This file is BOTH the Python model (run by zref.py) and the source that gen.py compiles to ZPAQL
(lz6hc2.cfg). It is written in the subset of Python described at the top of gen.py: every lower-case
name is one global 32-bit register, M is the byte array, functions are macros expanded in line.

Input (container):  [n_chunks:4 LE]  then per chunk  [csize:4 LE][one hc v2 block of csize bytes]

Each chunk is one self-contained hc v2 block of at most 16 MiB of output. It is decoded into M and
written out only once it decoded and passed every check of section 7 of the format document; after a
failure the rest of the input is ignored (zpaq-std then reports the block as damaged).
"""

# ---- sizes of the two arrays (the `comp 0 0 PH PM 0` line)
PM = 26                    # M: 64 MiB
PH = 0                     # H: not used

# ---- M layout
INMAX = 0x1000010          # the compressed chunk is at 0; csize may not exceed 16 MiB + 16 (LZ6HC2_COMPRESSBOUND)
OUT = 0x1100000            # output of an LZ block (at most OMAX bytes)
OMAX = 0x1000000           # largest block: 2^24 bytes (LZ6HC2_MAXBLOCK)


def varint(lim):
    """v = unsigned LEB128 at p, at most 5 bytes, value below 2^32; p moves past it."""
    v = 0
    lsh = 0
    while True:
        if p >= lim:
            fail(1)
        lt = M[p]
        p += 1
        if lsh == 28:
            if lt > 15:                  # 5th byte: bits 4..6 must be 0 and there is no 6th byte
                fail(2)
        v = v | (((lt & 127) << lsh) & MASK32)
        if lt < 128:
            break
        lsh += 7


def ext():
    """x = a length extension from the side stream: one byte, or 255 then 3 bytes (255 + u24)."""
    if sp >= send:
        fail(3)
    x = M[sp]
    sp += 1
    if x == 255:
        if send - sp < 3:
            fail(4)
        x = 255 + (M[sp] | (M[sp + 1] << 8) | (M[sp + 2] << 16))
        sp += 3


def lz_segment():
    """An LZ segment of ln bytes at block position pos; p is behind its h varint."""
    varint(end)
    nseq = v
    varint(end)
    slen = v
    varint(end)
    llen = v
    rem = end - p
    if nseq > rem:
        fail(10)
    rem -= nseq
    if slen > rem:
        fail(11)
    rem -= slen
    if llen > rem:
        fail(12)
    tp = p
    tend = p + nseq
    sp = tend
    send = sp + slen
    lp = send
    lend = lp + llen
    p = lend
    segend = pos + ln
    while tp < tend:
        t = M[tp]
        tp += 1
        osz = 0
        llb = 0
        if t < 64:                       # rep0: ll 1..3, 4+ext; ml 3..17, 18+ext
            a = t >> 4
            b = t & 15
            nb = 15
            llb = 1
            mm = 3
            k = 0
        elif t < 96:                     # rep1: ll 0..2, 3+ext; ml 3..9, 10+ext
            u = t - 64
            a = u >> 3
            b = u & 7
            nb = 7
            mm = 3
            k = 1
        elif t < 128:                    # o8
            u = t - 96
            a = u >> 3
            b = u & 7
            nb = 7
            mm = 3
            osz = 1
            k = 2
        elif t < 192:                    # o16
            u = t - 128
            a = u >> 4
            b = u & 15
            nb = 15
            mm = 4
            osz = 2
            k = 2
        else:                            # o24
            u = t - 192
            a = u >> 4
            b = u & 15
            nb = 15
            mm = 5
            osz = 3
            k = 2
        if k == 2:
            if send - sp < osz:
                fail(13)
            off = M[sp]
            if osz > 1:
                off = off | (M[sp + 1] << 8)
            if osz > 2:
                off = off | (M[sp + 2] << 16)
            sp += osz
            r1 = r0
            r0 = off
        elif k == 1:
            off = r1
            r1 = r0
            r0 = off
        else:
            off = r0
        ll = llb + a
        if a == 3:
            ext()
            ll += x
        ml = mm + b
        if b == nb:
            ext()
            ml += x
        if ll > lend - lp or ll > segend - pos:
            fail(14)
        q = OUT + pos
        copy(q, lp, ll)
        lp += ll
        pos += ll
        if off == 0 or off > pos:
            fail(15)
        if ml > segend - pos:
            fail(16)
        q = OUT + pos
        w = q - off
        copy(q, w, ml)
        pos += ml
    if sp != send:
        fail(17)
    t = lend - lp                        # the trailing literals fill the segment exactly
    if t != segend - pos:
        fail(18)
    q = OUT + pos
    copy(q, lp, t)
    pos += t


def decode_chunk():
    end = need
    typ = M[0]
    if typ == 0:                         # RAW: the rest of the block is the output
        if end - 1 > OMAX:
            fail(20)
        q = end - 1
        emit(1, q)
        return
    if typ != 1:
        fail(21)
    p = 1
    varint(end)
    osize = v
    if osize > OMAX:
        fail(22)
    pos = 0
    r0 = 1
    r1 = 1
    while pos < osize:
        varint(end)
        ln = v >> 1
        if ln < 1 or ln > osize - pos:
            fail(23)
        if v & 1:                        # STORED segment
            if ln > end - p:
                fail(24)
            q = OUT + pos
            copy(q, p, ln)
            p += ln
            pos += ln
        else:
            lz_segment()
    if p != end:
        fail(25)
    q = OUT
    emit(q, osize)


# =====================================================================================================
# entry: one call per input byte, and one with inp > 255 at the end of the segment
#   st: 0 reading n_chunks, 1 reading csize, 2 reading the chunk, 3 finished or failed (input ignored)
# =====================================================================================================
def step(inp):
    if inp > 255:
        st = 0
        hsh = 0
        hval = 0
        return
    if st == 2:
        M[wp] = inp
        wp += 1
        if wp == need:
            st = 3
            try:
                decode_chunk()
                nch -= 1
                if nch != 0:
                    st = 1
            except Fail:
                dbg(ferr)
        return
    if st < 2:
        hval = hval | (inp << hsh)
        hsh += 8
        if hsh == 32:
            hsh = 0
            if st == 0:
                nch = hval
                st = 1
                if nch == 0:
                    st = 3
            else:
                need = hval
                wp = 0
                st = 2
                if need < 1 or need > INMAX:
                    st = 3
            hval = 0
