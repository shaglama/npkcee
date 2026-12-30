/* __float128 and _Float16: every operator, conversions, calls, constants, complex numbers and what's built in. */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#ifdef __clang__
#define _Float128 __float128
#endif

static void show(const char *what, const void *p, int n)
{
    printf("%s ", what);
    for (int i = n - 1; i >= 0; i--) printf("%02x", ((const unsigned char *)p)[i]);
    printf("\n");
}
/* A long double has 6 bytes that say nothing. */
#define SHOW(e) do { __typeof__(e) v_; memset(&v_, 0, sizeof v_); v_ = (e); show(#e, &v_, __builtin_types_compatible_p(__typeof__(v_), long double) ? 10 : (int)sizeof v_); } while (0)

__float128 q = 1.1Q, p = 3.14159265358979323846264338327950288Q, large = 1e4000Q;
_Float16 h = 1.1f16, g = 2.5f16;
double d = 0.1;
float f = 0.3f;
long double l = 0.7L;
struct one { __float128 a; } one = { 5.5Q };
struct two { _Float16 a, b; } two = { 1, 2 };
struct mixed { _Float16 a; float b; int c; } mixed = { 3, 4, 5 };
struct three { char c; __float128 q; _Float16 h; } three = { 1, 2, 3 };

__float128 add(__float128 a, _Float16 b, int n, __float128 c) { return a + b * n - c; }
struct one twice(struct one x) { x.a *= 2; return x; }
struct two turned(struct two x) { struct two r = { x.b, x.a }; return r; }
struct mixed more(struct mixed x) { x.a++; x.b++; x.c++; return x; }
struct three by_memory(struct three x) { x.q += x.h; return x; }
_Complex _Float128 times(_Complex _Float128 a, _Complex _Float128 b) { return a * b; }
_Complex _Float128 over(_Complex _Float128 a, _Complex _Float128 b) { return a / b; }
_Complex _Float16 half_and(_Complex _Float16 a) { return a + 1; }

__float128 sum(int n, ...)
{
    va_list ap;
    __float128 r = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) {
        r += va_arg(ap, _Float16);
        r += va_arg(ap, __float128);
        r += va_arg(ap, int);
    }
    va_end(ap);
    return r;
}

int main(void)
{
    SHOW(q + p); SHOW(q * p); SHOW(q / p); SHOW(q - p); SHOW(-q);
    SHOW(h + g); SHOW(h * g); SHOW(h / g); SHOW(h - g); SHOW(-h);
    SHOW(q + d); SHOW(q + l); SHOW(q + h); SHOW(q + 1); SHOW(h + f); SHOW(h + d); SHOW(h + 1); SHOW(l * h);
    SHOW((__float128)d); SHOW((__float128)f); SHOW((__float128)l); SHOW((__float128)h);
    SHOW((_Float16)q); SHOW((_Float16)d); SHOW((_Float16)l); SHOW((_Float16)f);
    SHOW((double)p); SHOW((float)p); SHOW((long double)p); SHOW((double)large);
    SHOW((int)p); SHOW((long)p); SHOW((unsigned long)p); SHOW((__int128)(p * 1e30Q)); SHOW((unsigned char)g); SHOW((_Bool)h);
    SHOW((__float128)(__int128)12345678901234567890ull); SHOW((__float128)-7); SHOW((__float128)18446744073709551615ull); SHOW((_Float16)300); SHOW((_Float16)100000L);
    SHOW(q < p); SHOW(q == 1.1Q); SHOW(q != q); SHOW(h > g); SHOW(!q); SHOW(h ? 1 : 2); SHOW(q >= d);
    SHOW(add(q, h, 3, p)); SHOW(twice(one).a); SHOW(turned(two)); SHOW(more(mixed)); SHOW(by_memory(three).q);
    SHOW(sum(3, h, q, 1, g, p, 2, h, q, 3)); SHOW(sum(5, h, q, 1, g, p, 2, h, q, 3, h, h + 1.0Q, 4, g, p, 5));
    _Complex _Float128 z = q, w = p;
    __imag__ z = 2;
    __imag__ w = -0.5Q;
    SHOW(times(z, w)); SHOW(over(z, w)); SHOW(half_and(h)); SHOW(z == w);
    // what's known before the program starts
    static __float128 table[] = { 1, 2.5, 1e4000Q, 1.1Q + 2.2Q, 1 / 3.0Q, (__float128)0.1, 0x1.8p-16400Q };
    static _Float16 small[] = { 1.0f16 / 3.0f16, 0x1.8p-14f16, 1e-7f16, 70000.0f16, (_Float16)1.1Q, 2049, 65519.0f16, 65520.0f16 };
    for (int i = 0; i < 7; i++) SHOW(table[i]);
    for (int i = 0; i < 8; i++) SHOW(small[i]);
    SHOW((float)1.1Q); SHOW((double)0x1.00000000000008p0Q); SHOW((int)1.9f16);
    SHOW(__builtin_isnan(q)); SHOW(__builtin_isnormal(small[2])); SHOW(__builtin_isinf_sign(-large * large)); SHOW(!!__builtin_signbit(-q)); SHOW(__builtin_isfinite(small[3]));
    q++; SHOW(q); h--; SHOW(h); q += h; SHOW(q); h *= 2.5; SHOW(h); q /= 3; SHOW(q); d += q; SHOW(d); int n = 7; n *= q; SHOW(n);
    volatile _Float16 v = 0.1f16; v += v; SHOW(v + v);
    printf("%d %d %d %d\n", (int)sizeof(_Float16), (int)_Alignof(__float128), _Generic(h, _Float16: 1, default: 0), _Generic(q + 1.0L, __float128: 1, default: 0));
    printf("%d %d\n", (int)sizeof(struct three), (int)sizeof(_Complex _Float16));
    return 0;
}
