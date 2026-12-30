/* npkcee: -std=gnu23 */
/* What only a constant does, with more than 128 bits: cases, what a const has, conversions, and bit-fields. */
#include <stdio.h>

#define BIG 0x123456789abcdef0123456789abcdef0123456789abcdefwb

static int which(_BitInt(256) v)
{
    switch (v) {
    case 0: return 1;
    case BIG: return 2;
    case BIG + 1 ... BIG + 100: return 3;
    case -BIG - 5 ... -BIG: return 4;
    case -1: return 5;
    default: return 6;
    }
}

static int unsigned_one(unsigned _BitInt(300) v)
{
    switch (v) {
    case ~(unsigned _BitInt(300))0: return 1;
    case 5 ... ((unsigned _BitInt(300))1 << 299): return 2;
    }
    return 3;
}

constexpr _BitInt(256) known = BIG;
static const unsigned _BitInt(140) also = 0xffffffffffffffffffffffffffffffffffuwb;
static_assert(known == BIG && known + 1 > BIG && known / BIG == 1 && known % 16 == 15);
static_assert((double)known == 0x1.23456789abcdfp+184);
static_assert((_BitInt(300))0x1p290 == (_BitInt(300))1 << 290 && (_BitInt(300))-1e3 == -1000 && (_BitInt(300))0.99L == 0);

static double d = BIG;
static float f = -(BIG >> 100);
static long double l = 0xffffffffffffffffffffffffffffffffffffffffffffffffuwb;
static unsigned _BitInt(256) back = 0x1.fffffffffffff8p+200L;
static _BitInt(137) neg = -1e40;

static struct {
    unsigned char c;
    _BitInt(200) a : 170;
    unsigned _BitInt(300) b : 131;
    _BitInt(200) : 0;
    _BitInt(200) e : 3;
} parts = { 1, -BIG / 4, 0x7abcdef0123456789abcdef0123456789uwb, -2 };

static void show(const char *what, _BitInt(400) v)
{
    printf("%s%s", what, v < 0 ? " -" : " ");
    if (v < 0) v = -v;
    for (int i = 384; i >= 0; i -= 32) printf("%08x", (unsigned)(v >> i));
    printf("\n");
}

int main(void)
{
    volatile _BitInt(256) v[] = { 0, BIG, BIG + 1, BIG + 100, BIG + 101, -BIG, -BIG - 5, -BIG - 6, -1, 1 };
    for (int i = 0; i < 10; i++) printf("%d ", which(v[i]));
    volatile unsigned _BitInt(300) u[] = { 0, 4, 5, (unsigned _BitInt(300))1 << 299, ((unsigned _BitInt(300))1 << 299) + 1, -1 };
    for (int i = 0; i < 6; i++) printf("%d ", unsigned_one(u[i]));
    printf("\n%a %a %La\n", d, f, l);
    show("back", back);
    show("neg", neg);
    show("also", also);
    show("a", parts.a); show("b", parts.b); show("e", parts.e);
    parts.a += 1; parts.b = ~parts.b; parts.e++;
    show("a", parts.a); show("b", parts.b); show("e", parts.e);
    printf("%zu %d\n", sizeof parts, parts.c);
    return 0;
}
