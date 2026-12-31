/* npkcee: -frounding-math -std=gnu23 */
// Where the rounding can be another one, the numbers that a processor has no instructions for: whole ones of more than 128 bits, and __bf16.
#include <fenv.h>
#include <stdio.h>
#include <string.h>

static unsigned bits(__bf16 x) { unsigned short u; memcpy(&u, &x, 2); return u; }

typedef double d4 __attribute__((vector_size(32)));
typedef float f4 __attribute__((vector_size(16)));
typedef __bf16 b4 __attribute__((vector_size(8)));

int main(void)
{
    int modes[] = { FE_TONEAREST, FE_UPWARD, FE_DOWNWARD, FE_TOWARDZERO };
    volatile _BitInt(300) a = ((_BitInt(300)) 1 << 200) + 1, b = -a;
    volatile unsigned _BitInt(200) c = (unsigned _BitInt(200)) -1;
    volatile double x = 1e80, y = -123456789.75;
    volatile long double z = 3e70L;
    for (int i = 0; i < 4; i++) {
        fesetround(modes[i]);
        double p = a, q = b, r = c;
        float s = a;
        long double t = c;
        _BitInt(300) d = x, e = y, f = z;
        fesetround(FE_TONEAREST);
        printf("%a %a %a %a %La %lx %lx %ld %lx\n", p, q, r, s, t, (long) (d >> 210), (long) (d >> 140), (long) e, (long) (f >> 170));
    }
    volatile __bf16 tenth = 0.1bf16, one = 1.0bf16, large = 65535;
    volatile float f = 1.1f;
    volatile double d = 1.1;
    volatile long double l = 1.1L;
    volatile _Float128 q = 1.1f128;
    volatile _Float16 h = 1.1f16;
    volatile int i = 65535;
    volatile __bf16 r;
    r = f; printf("%x", bits(r));
    r = d; printf(" %x", bits(r));
    r = l; printf(" %x", bits(r));
    r = q; printf(" %x", bits(r));
    r = h; printf(" %x", bits(r));
    r = i; printf(" %x", bits(r));
    r = large * tenth - one; printf(" %x", bits(r));
    r = tenth / one; printf(" %x %g\n", bits(r), (double) tenth);
    volatile d4 many = { 1.1, -2.2, 3e9, 0.7 };
    volatile f4 fewer = { 1.1f, -2.2f, 3e9f, 0.7f };
    b4 u = __builtin_convertvector(many, b4), v = __builtin_convertvector(fewer, b4);
    for (int k = 0; k < 4; k++) printf("%x %x ", bits(u[k]), bits(v[k]));
    printf("\n");
    return 0;
}
