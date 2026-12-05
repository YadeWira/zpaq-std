# Generator of ZPAQBCM0: the decoder of a bcm-ex raw block, method 0 (BCM 1.65's model),
# in ZPAQL, for zpaq-std -ma:bcm. Same algorithm as ref.py (doc/STREAM.md of bcm-ex 2.3.0).
#   python3 gen.py out.cfg
# Segment: the original size (u32le), then the raw block: method (0), flags (bit 0 = x86
# filter), the arithmetic-coded block. M: the input from 0, 16 zeros, L (n bytes), the
# output (n bytes). H: counter0 (256), counter1 (65536), counter2 (2*256*17) from 0, and P
# (the inverse BWT, n words) from 2^17. ZPAQL has no subroutines: everything is a macro.
import sys
out = []
def e(s): out.append(s)

NIN, RP, CODE, LOW, HIGH, N, IDX, TB, OB, ORIG, FLAGS = 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11
I, CTX, C1, C2, RUN, F, BIT, PP, RR = 12, 13, 14, 15, 16, 17, 18, 19, 20
T1, T2, T3, T4, T5, T6, T7, T8 = 21, 22, 23, 24, 25, 26, 27, 28
KFFFF, K24, K80000000, KC1B, KC2B, KPB, K32768 = 70, 71, 72, 73, 74, 75, 76
C1B, C2B, PB = 256, 256 + 65536, 1 << 17

def LOADK(v):
    v &= 0xFFFFFFFF
    if v < 256: e(f"a= {v}"); return
    bs = []
    while v: bs.append(v & 255); v >>= 8
    e(f"a= {bs[-1]}")
    for b in reversed(bs[:-1]):
        e(f"a<<= 8 a+= {b}" if b else "a<<= 8")

def ASR12():                  # a = a >> 12, signed (floor)
    e(f"b=r {K80000000} a<b ifl a>>= 12 elsel b=a a=0 a-- a^=b a>>= 12 b=a a=0 a-- a^=b endif")

def NEXTBYTE():               # a = next input byte, 255 past the end
    e(f"a=r {RP} b=r {NIN} a<b ifl c=a a=*c elsel a= 255 endif r=a {T8} a=r {RP} a++ r=a {RP} a=r {T8}")

def RENORM():                 # while ((low ^ high) < 2^24): shift in a byte
    e(f"a=r {LOW} b=r {HIGH} a^=b b=r {K24} a<b ifl")
    e("do")
    e(f"  a=r {LOW} a<<= 8 r=a {LOW} a=r {HIGH} a<<= 8 a+= 255 r=a {HIGH}")
    NEXTBYTE(); e(f"  r=a {T7} a=r {CODE} a<<= 8 b=r {T7} a+=b r=a {CODE}")
    e(f"  a=r {LOW} b=r {HIGH} a^=b b=r {K24} a<b")
    e("while")
    e("endif")

def DECIDE():                 # r T1 = (high-low)*p >> P_LOG already; mid = low + it; bit
    e(f"a=r {LOW} b=r {T1} a+=b r=a {T1}")                 # mid
    e(f"a=r {CODE} b=r {T1} a>b ifl")
    e(f"  a=r {T1} a++ r=a {LOW} a=0")
    e("elsel")
    e(f"  a=r {T1} r=a {HIGH} a= 1")
    e("endif")
    e(f"r=a {BIT}")
    RENORM()

def BIT1():                   # p = 1/2: (high - low) >> 1
    e(f"a=r {HIGH} b=r {LOW} a-=b a>>= 1 r=a {T1}")
    DECIDE()

def BIT18():                  # p in r PP (< 2^18): floor((high-low)*p / 2^18) in 32-bit pieces
    e(f"a=r {HIGH} b=r {LOW} a-=b r=a {RR}")
    e(f"a=r {RR} a>>= 16 r=a {T2}")                         # rh
    e(f"a=r {RR} b=r {KFFFF} a&=b r=a {T3}")                # rl
    e(f"a=r {PP} a>>= 2 r=a {T4}")                          # p1
    e(f"a=r {PP} a&= 3 r=a {T5}")                           # p2
    e(f"a=r {T3} b=r {T4} a*=b r=a {T6}")                   # X = rl*p1
    e(f"a=r {T2} b=r {T4} a*=b r=a {T1} a=r {T6} a>>= 16 b=r {T1} a+=b r=a {T1}")  # Y
    e(f"a=r {T6} b=r {KFFFF} a&=b a<<= 2 r=a {T6} a=r {T5} b=r {T3} a*=b b=r {T6} a+=b r=a {T6}")  # Z
    e(f"a=r {T5} b=r {T2} a*=b r=a {T7} a=r {T6} a>>= 16 b=r {T7} a+=b a>>= 2 b=r {T1} a+=b r=a {T1}")
    DECIDE()

def GET32(dst):
    e(f"a=0 r=a {dst} a= 32 r=a {T5}")
    e("do")
    BIT1()
    e(f"  a=r {dst} a+=a b=r {BIT} a+=b r=a {dst}")
    e(f"  a=r {T5} a-- r=a {T5} a> 0")
    e("while")

def UPD(addr_reg, rate):      # H[r addr] updated with r BIT, rate R
    e(f"a=r {addr_reg} d=a a=*d r=a {T7}")
    e(f"a=r {BIT} a> 0 ifl")
    e(f"  a=r {T7} b=r {KFFFF} a^=b a>>= {rate} b=r {T7} a+=b *d=a")
    e("elsel")
    e(f"  a=r {T7} a>>= {rate} b=a a=r {T7} a-=b *d=a")
    e("endif")

def FOR(i, lim, body):        # for r i in 0..lim-1 (lim: 'rN' or an integer 1..256)
    e(f"a=0 r=a {i}")
    if isinstance(lim, str):
        e(f"a=r {lim[1:]} a> 0 ifl")
    e("do")
    body()
    if isinstance(lim, str):
        e(f"  a=r {i} a++ r=a {i} b=r {lim[1:]} a<b while")
        e("endif")
    elif lim == 256:
        e(f"  a=r {i} a++ r=a {i} a> 255 until")
    else:
        e(f"  a=r {i} a++ r=a {i} a< {lim} while")

def TG(ireg, dst):            # r dst = L[r ireg]
    e(f"a=r {ireg} b=r {TB} a+=b c=a a=*c r=a {dst}")
def PG(ireg, dst):            # r dst = P[r ireg]
    e(f"a=r {ireg} b=r {KPB} a+=b d=a a=*d r=a {dst}")

def UNBWT():
    """Inverse BWT (libsais_unbwt): L without the sentinel, r IDX (1..n) its row. The counts
    in H[0..255] (the model is done by now); P[j] = the row before row j, without the
    sentinel's; walk from row 0 and write from the last byte to the first."""
    CNT = "d=a"
    FOR(T1, 256, lambda: e(f"  a=r {T1} {CNT} a=0 *d=a"))
    def cnt():
        TG(T1, T2); e(f"  a=r {T2} {CNT} *d++")
    FOR(T1, f"r{N}", cnt)
    e(f"a= 1 r=a {T3}")
    FOR(T1, 256, lambda: e(f"  a=r {T1} {CNT} a=*d r=a {T4} a=r {T3} *d=a b=r {T4} a+=b r=a {T3}"))
    def lf():
        TG(T1, T2); e(f"  a=r {T2} {CNT} a=*d r=a {T4} *d++")
        e(f"  a=r {T4} b=r {IDX} a<b ifnot a-- r=a {T4} endif")
        e(f"  a=r {T1} b=r {KPB} a+=b d=a a=r {T4} *d=a")
    FOR(T1, f"r{N}", lf)
    e(f"a=0 r=a {T2} a=r {N} r=a {T1}")
    e("do")
    e(f"  a=r {T1} a-- r=a {T1}")
    e(f"  a=r {T2} b=r {TB} a+=b c=a a=*c r=a {T4} a=r {T1} b=r {OB} a+=b c=a a=r {T4} *c=a")
    PG(T2, T2)
    e(f"  a=r {T1}")
    e("a> 0 while")

def OBG(ireg, off, dst):      # r dst = OUT[r ireg + off]
    e(f"a=r {ireg} b=r {OB} a+=b a+= {off} c=a a=*c r=a {dst}")
def CONV(src):                # a = 1 if r src is 0 or 255
    e(f"a=r {src} a== 0 ifl a= 1 elsel a=r {src} a== 255 ifl a= 1 elsel a=0 endif endif")

# x86 decoder (x86_Convert of the LZMA SDK, decoding), on OUT[0..n-1], ip = 0, state = 0
XPOS, XMASK, XSIZE, XP, XD, XV, XCUR, XSH = 30, 31, 32, 33, 34, 35, 36, 37
def X86():
    e(f"a=r {N} a> 4 ifl")
    e(f"a=0 r=a {XPOS} r=a {XMASK} a=r {N} a-= 4 r=a {XSIZE}")
    e("do")
    # p = first position >= pos, < size, with (b & 0xFE) == 0xE8
    e(f"  a=r {XPOS} r=a {XP}")
    e(f"  a=r {XP} b=r {XSIZE} a<b ifl")
    e("  do")
    OBG(XP, 0, T1); e(f"    a=r {T1} a>>= 1 a== 116 ifl a=0 a> 0 elsel a=r {XP} a++ r=a {XP} b=r {XSIZE} a<b endif")  # 0xE8>>1 = 116
    e("  while")
    e("  endif")
    e(f"  a=r {XP} b=r {XPOS} a-=b r=a {XD} a=r {XP} r=a {XPOS}")
    e(f"  a=r {XP} b=r {XSIZE} a<b ifl")      # found
    e(f"    a= 1 r=a {T6}")                   # T6: 1 = go on to the conversion test
    e(f"    a=r {XD} a> 2 ifl a=0 r=a {XMASK}")
    e("    elsel")
    e(f"      a=r {XMASK} b=r {XD} a>>=b r=a {XMASK}")
    e(f"      a=r {XMASK} a> 0 ifl")
    e(f"        a=0 r=a {T5}")
    e(f"        a=r {XMASK} a> 4 ifl a= 1 r=a {T5} endif")
    e(f"        a=r {XMASK} a== 3 ifl a= 1 r=a {T5} endif")
    e(f"        a=r {XMASK} a>>= 1 a++ b=r {XP} a+=b b=r {OB} a+=b c=a a=*c r=a {T2}"); CONV(T2); e(f"        a> 0 ifl a= 1 r=a {T5} endif")
    e(f"        a=r {T5} a> 0 ifl")
    e(f"          a=r {XMASK} a>>= 1 a+= 4 r=a {XMASK} a=r {XPOS} a++ r=a {XPOS} a=0 r=a {T6}")
    e("        endif")
    e("      endif")
    e("    endif")
    e(f"    a=r {T6} a> 0 ifl")
    OBG(XP, 4, T2); CONV(T2)
    e("      a> 0 ifl")
    OBG(XP, 4, T1); e(f"        a=r {T1} a<<= 8 r=a {XV}")
    OBG(XP, 3, T1); e(f"        a=r {XV} b=r {T1} a+=b a<<= 8 r=a {XV}")
    OBG(XP, 2, T1); e(f"        a=r {XV} b=r {T1} a+=b a<<= 8 r=a {XV}")
    OBG(XP, 1, T1); e(f"        a=r {XV} b=r {T1} a+=b r=a {XV}")
    e(f"        a=r {XPOS} a+= 5 r=a {XCUR}")                 # cur = ip + pos, ip = 0 + 5
    e(f"        a=r {XPOS} a+= 5 r=a {XPOS}")
    e(f"        a=r {XV} b=r {XCUR} a-=b r=a {XV}")
    e(f"        a=r {XMASK} a> 0 ifl")
    e(f"          a=r {XMASK} a&= 6 a<<= 2 r=a {XSH}")
    e(f"          a=r {XV} b=r {XSH} a>>=b a&= 255 r=a {T2}"); CONV(T2)
    e("          a> 0 ifl")
    e(f"            a= 1 a<<= 8 b=r {XSH} a<<=b a-- b=r {XV} a^=b b=r {XCUR} a-=b r=a {XV}")
    e("          endif")
    e(f"          a=0 r=a {XMASK}")
    e("        endif")
    e(f"        a=r {XP} b=r {OB} a+=b a++ c=a a=r {XV} *c=a c++ a>>= 8 *c=a c++ a>>= 8 *c=a c++ a>>= 8 a&= 1 r=a {T1} a=0 b=r {T1} a-=b *c=a")
    e("      elsel")
    e(f"        a=r {XMASK} a>>= 1 a+= 4 r=a {XMASK} a=r {XPOS} a++ r=a {XPOS}")
    e("      endif")
    e("    endif")
    e("    a= 1")
    e("  elsel")
    e("    a=0")
    e("  endif")
    e("a> 0 while")
    e("endif")

# ---------------------------------------------------------------------------
e("hcomp")
e("halt")
e("pcomp zpaqbcm0 ;")
e("""(ZPAQBCM0: decoder of a bcm-ex raw block, method 0 (BCM 1.65's model: order-0 and order-1
 counters with an SSE stage, a 32-bit arithmetic coder), then the inverse BWT and the x86
 filter. For zpaq-std -ma:bcm. zpaq-std, 2026. Input: the original size (u32le) and the raw
 block; kept in M and decoded at the end.)""")
e("a> 255 ifl")
e(f"  a=c r=a {NIN}")
e("  a=0 r=a 44 do *c=a c++ a=r 44 a++ r=a 44 a< 16 while")
LOADK(0xFFFF); e(f"  r=a {KFFFF}")
e(f"  a= 1 a<<= 24 r=a {K24} a= 128 a<<= 24 r=a {K80000000}")
LOADK(C1B); e(f"  r=a {KC1B}"); LOADK(C2B); e(f"  r=a {KC2B}"); LOADK(PB); e(f"  r=a {KPB}"); LOADK(32768); e(f"  r=a {K32768}")
# header: the original size, the method, the flags
e(f"  a=0 c=a a=*c r=a {ORIG} c++ a=*c a<<= 8 b=r {ORIG} a+=b r=a {ORIG}")
e(f"  c++ a=*c a<<= 16 b=r {ORIG} a+=b r=a {ORIG} c++ a=*c a<<= 24 b=r {ORIG} a+=b r=a {ORIG}")
e(f"  a= 5 c=a a=*c r=a {FLAGS}")
e(f"  a= 4 c=a a=*c a== 0 ifl a=r {NIN} a> 9 ifl")
# the coder
e(f"  a= 6 r=a {RP} a=0 r=a {LOW} r=a {CODE} a-- r=a {HIGH}")
for _ in range(4):
    NEXTBYTE(); e(f"  r=a {T7} a=r {CODE} a<<= 8 b=r {T7} a+=b r=a {CODE}")
GET32(N)
e(f"  a=r {N} b=r {ORIG} a==b ifl a=r {N} a> 0 ifl")
GET32(IDX)
e(f"  a=r {IDX} a> 0 ifl a=r {IDX} b=r {N} a>b ifnotl")
e(f"  a=r {NIN} a+= 16 r=a {TB} b=r {N} a+=b r=a {OB}")
# the model
FOR(T1, 256, lambda: e(f"    a=r {T1} d=a a=r {K32768} *d=a"))
e(f"    a=0 r=a {T1}")
e("    do")
e(f"      a=r {T1} b=r {KC1B} a+=b d=a a=r {K32768} *d=a a=r {T1} a++ r=a {T1} a>>= 16 a== 0")
e("    while")
e(f"    a=0 r=a {T1}")                # 512 contexts of 17
e("    do")
e(f"      a=0 r=a {T2}")
e("      do")
e(f"        a=r {T1} a*= 17 b=r {T2} a+=b b=r {KC2B} a+=b d=a a=r {T2} a<<= 12 r=a {T3} a=r {T2} a== 16 ifl a=r {T3} a-- r=a {T3} endif a=r {T3} *d=a")
e(f"        a=r {T2} a++ r=a {T2} a< 17")
e("      while")
e(f"      a=r {T1} a++ r=a {T1} a>>= 9 a== 0")
e("    while")
e(f"    a=0 r=a {C1} r=a {C2} r=a {RUN} r=a {I}")
e("    do")
e(f"      a=r {RUN} a> 2 ifl a= 1 elsel a=0 endif r=a {F}")
e(f"      a= 1 r=a {CTX}")
e("      do")
# p0, p1, p2 -> p
e(f"        a=r {CTX} d=a a=*d r=a {T1}")
e(f"        a=r {C1} a<<= 8 b=r {CTX} a+=b b=r {KC1B} a+=b r=a 40 d=a a=*d b=r {T1} a+=b a*= 7 r=a {T1}")
e(f"        a=r {C2} a<<= 8 b=r {CTX} a+=b b=r {KC1B} a+=b d=a a=*d a+=a b=r {T1} a+=b a>>= 4 r=a {PP}")
# SSE: j = p >> 12, base = C2B + (f*256 + ctx)*17
e(f"        a=r {F} a<<= 8 b=r {CTX} a+=b a*= 17 b=r {KC2B} a+=b r=a 41 a=r {PP} a>>= 12 b=r 41 a+=b r=a 41 d=a a=*d r=a {T2} d++ a=*d r=a {T3}")
e(f"        a=r {T3} b=r {T2} a-=b r=a {T4} a=r {PP} a&= 255 r=a {T5} a=r {PP} a>>= 8 a&= 15 a<<= 8 b=r {T5} a+=b b=r {T4} a*=b")
ASR12()
e(f"        b=r {T2} a+=b r=a {T4} a+=a b=r {T4} a+=b b=r {PP} a+=b r=a {PP}")
BIT18()
e(f"        a=r {CTX} r=a 42")
UPD(42, 2); UPD(40, 4); UPD(41, 6); e(f"        a=r 41 a++ r=a 41"); UPD(41, 6)
e(f"        a=r {CTX} a+=a b=r {BIT} a+=b r=a {CTX} a> 255")
e("      until")
e(f"      a=r {C1} r=a {C2} a=r {CTX} a-= 255 a-- r=a {C1}")
e(f"      b=r {C2} a==b ifl a=r {RUN} a++ elsel a=0 endif r=a {RUN}")
e(f"      a=r {I} b=r {TB} a+=b c=a a=r {C1} *c=a")
e(f"      a=r {I} a++ r=a {I} b=r {N} a<b")
e("    while")
UNBWT()
e(f"    a=r {FLAGS} a&= 1 a> 0 ifl")
X86()
e("    endif")
e(f"    a=0 r=a {T1} do a=r {T1} b=r {OB} a+=b c=a a=*c out a=r {T1} a++ r=a {T1} b=r {N} a<b while")
e("  endif endif")
e("  endif endif")
e("  endif endif")
e("  a=0 c=a")
e("elsel")
e("  *c=a c++")
e("endif")
e("halt")
e("end")
open(sys.argv[1], 'w').write('\n'.join(out) + '\n')
