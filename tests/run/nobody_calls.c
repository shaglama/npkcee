/* npkcee: -w -std=gnu23 -frounding-math -fno-math-errno -lm */
// What's one instruction gives what the library's function gives, however numbers are rounded, and the sums that are checked are right for each mixture of types.
#define _GNU_SOURCE
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#define EACH(X) X(floor) X(ceil) X(trunc) X(rint) X(nearbyint) X(roundeven) X(sqrt) X(fabs)
#define ONE(F) __attribute__((target("sse4.1"), noinline)) static double d_##F(double x) { return F(x); } __attribute__((target("sse4.1"), noinline)) static float f_##F(float x) { return F##f(x); }
EACH(ONE)
__attribute__((target("fma"), noinline)) static double d_fma(double x, double y, double z) { return fma(x, y, z); }
__attribute__((target("fma"), noinline)) static float f_fma(float x, float y, float z) { return fmaf(x, y, z); }
__attribute__((noinline)) static double d_copysign(double x, double y) { return copysign(x, y); }
__attribute__((noinline)) static _Float128 q_copysign(_Float128 x, _Float128 y) { return copysignf128(fabsf128(x), y); }
__attribute__((noinline)) static long l_rint(double x) { return lrint(x); }
#define WIDE(F) { #F, d_##F, F },
#define NARROW(F) { #F, f_##F, F##f },
static struct { const char *name; double (*mine)(double), (*volatile theirs)(double); } wide[] = { EACH(WIDE) };
static struct { const char *name; float (*mine)(float), (*volatile theirs)(float); } narrow[] = { EACH(NARROW) };
static int same(double a, double b) { return a != a && b != b || !memcmp(&a, &b, sizeof a); }

static const double numbers[] = { 0.0, -0.0, 0.5, -0.5, 1.5, 2.5, -2.5, 0.49999999999999994, 1e-310, -1e-310, 4503599627370497.5, -4503599627370495.5, 1e300, 3.0000000000000004, 0.1, 7.0, __builtin_inf(), -__builtin_inf(), __builtin_nan("") };
#define COUNT (int)(sizeof numbers / sizeof *numbers)

#define MIX(name, A, B, R) \
    __attribute__((noinline)) static void name(A a, B b) \
    { \
        R r, p, q; \
        int x = __builtin_add_overflow(a, b, &r), y = __builtin_sub_overflow(a, b, &p), z = __builtin_mul_overflow(a, b, &q); \
        _BitInt(200) s = (_BitInt(200))a + b, d = (_BitInt(200))a - b, m = (_BitInt(200))a * b; \
        if (x != (s != (R)s) || r != (R)s || y != (d != (R)d) || p != (R)d || z != (m != (R)m) || q != (R)m) printf(#name ": %lld %lld\n", (long long)a, (long long)b); \
    }
MIX(three_ints, int, int, int) MIX(three_unsigned, unsigned, unsigned, unsigned) MIX(three_longs, long, long, long) MIX(three_sizes, unsigned long, unsigned long, unsigned long)
MIX(into_unsigned, int, int, unsigned) MIX(into_short, int, unsigned, short) MIX(both_ways, long, unsigned long, long) MIX(wider, unsigned, long, __int128) MIX(shorts, short, unsigned short, int)
MIX(bits, _BitInt(31), _BitInt(31), _BitInt(31)) MIX(odd_bits, unsigned _BitInt(33), unsigned, unsigned _BitInt(127)) MIX(chars, signed char, unsigned char, unsigned char)
static const long long whole[] = { 0, 1, 2, -1, -2, 127, 128, 255, 46341, 65535, 65536, 2147483647, 2147483648, 4294967295, 4294967296, -2147483648ll, 3037000500, 9223372036854775807, -9223372036854775807 - 1, -128, -32768 };

int main(void)
{
    static const int modes[] = { FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO };
    int wrong = 0;
    if (__builtin_cpu_supports("sse4.1")) for (int m = 0; m < 4; m++) {
        fesetround(modes[m]);
        for (int i = 0; i < COUNT; i++) {
            for (int k = 0; k < (int)(sizeof wide / sizeof *wide); k++) {
                if (!same(wide[k].mine(numbers[i]), wide[k].theirs(numbers[i]))) { wrong++; printf("%s(%a), mode %d: %a\n", wide[k].name, numbers[i], m, wide[k].mine(numbers[i])); }
                if (!same(narrow[k].mine(numbers[i]), narrow[k].theirs(numbers[i]))) { wrong++; printf("%sf(%a), mode %d\n", narrow[k].name, numbers[i], m); }
            }
            double (*volatile theirs)(double, double, double) = fma; float (*volatile shorter)(float, float, float) = fmaf;
            if (__builtin_cpu_supports("fma")) for (int j = 0; j < COUNT; j++) {
                wrong += !same(d_fma(numbers[i], numbers[j], 0.3), theirs(numbers[i], numbers[j], 0.3)) + !same(f_fma(numbers[i], numbers[j], 0.3f), shorter(numbers[i], numbers[j], 0.3f));
            }
        }
        printf("%ld %ld\n", l_rint(2.5), l_rint(-3.5));
    }
    fesetround(FE_TONEAREST);
    printf("%d wrong; %g %g %g\n", wrong, d_copysign(3, -0.0), d_copysign(-4, 1), (double)q_copysign(-5, -1));
    for (int i = 0; i < (int)(sizeof whole / sizeof *whole); i++) for (int j = 0; j < (int)(sizeof whole / sizeof *whole); j++) {
        long long a = whole[i], b = whole[j];
        three_ints(a, b); three_unsigned(a, b); three_longs(a, b); three_sizes(a, b); into_unsigned(a, b); into_short(a, b); both_ways(a, b); wider(a, b); shorts(a, b); bits(a, b); odd_bits(a, b); chars(a, b);
    }
    puts("done");
}
