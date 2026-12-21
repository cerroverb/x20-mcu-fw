"""Python models of per_tick.c routines, used to check the pseudocode against emulated firmware runs."""
import os, struct

# STOCK_FIRMWARE names the ASUS v322 image (or its first half, keyA.bin of VENDOR-FILES.md); default ana/keyA.bin.
IMAGE = os.environ.get('STOCK_FIRMWARE') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'ana', 'keyA.bin')
_img = open(IMAGE, 'rb').read()
TAN_TABLE = _img[0x1b178:0x1b178 + 92]


def s32(v):
    v &= 0xffffffff
    return v - (1 << 32) if v & 0x80000000 else v


def div_trunc(a, b):
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b >= 0) else -q


def isqrt(n):
    n = s32(n)
    if n < 2:
        return n & 0xffffffff
    v = s32(n * 100)
    bit = 1 << 30
    while v < bit:
        bit >>= 2
    res = 0
    while bit:
        if not (v < s32(res + bit)):          # slts45: signed 32-bit compare
            v = s32(v - s32(res + bit))
            res = s32(s32(res + bit) + bit)   # wraps past 2^31 like the chip
        res = div_trunc(res, 2)
        bit = div_trunc(bit, 4)
    q, r = div_trunc(res, 10), res - div_trunc(res, 10) * 10
    return (q + (1 if r >= 5 else 0)) & 0xffffffff


def atan_tab(ratio):
    ratio &= 0xff
    i = 0x35 if ratio >= 0x80 else 0
    while TAN_TABLE[i] < ratio:
        i += 1
    return i


def atan_deg(a, b):
    a, b = s32(a), s32(b)
    if a == 0:
        return 180 if b >= 0 else 540
    if b == 0:
        return 0 if a > 0 else 360
    if a > 0 and b > 0:
        if b == a:
            return 90
        if b < a:
            return atan_tab(div_trunc(b << 8, a))
        return (180 - atan_tab(div_trunc(a << 8, b))) & 0xffff
    if a <= 0 and b > 0:
        a = -a
        if b < a:
            return (360 - atan_tab(div_trunc(b << 8, a))) & 0xffff
        return (180 + atan_tab(div_trunc(a << 8, b))) & 0xffff
    if a <= 0 and b <= 0:
        a, b = -a, -b
        if b < a:
            return (360 + atan_tab(div_trunc(b << 8, a))) & 0xffff
        return (540 - atan_tab(div_trunc(a << 8, b))) & 0xffff
    b = -b
    if b < a:
        return (540 - atan_tab(div_trunc(b << 8, a))) & 0xffff
    return (540 + atan_tab(div_trunc(a << 8, b))) & 0xffff
