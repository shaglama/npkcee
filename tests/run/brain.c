// __bf16: a float's exponent, and the upper 8 of its 24 bits. src/lower/brain.npk says why LLVM isn't given the type.
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef __bf16 b; typedef __bf16 v8 __attribute__((vector_size(16))); typedef _Float16 h8 __attribute__((vector_size(16)));
static unsigned bits(b x) { unsigned short u; memcpy(&u, &x, 2); return u; }
b table[] = {1.0bf16, 0.1bf16, 3.4e38bf16, 1e-40bf16, 65535, -0.0, 1.00390625, 1.01171875f, 1e39, 123456789012345678LL};
static const _BitInt(300) big = 1;
__attribute__((noinline)) b fl(float x) { return x; } __attribute__((noinline)) b db(double x) { return x; } __attribute__((noinline)) b ld(long double x) { return x; } __attribute__((noinline)) b q(__float128 x) { return x; } __attribute__((noinline)) b ll(long long x) { return x; }
__attribute__((noinline)) b hf(_Float16 x) { return x; } __attribute__((noinline)) _Float16 hb(b x) { return x; } __attribute__((noinline)) unsigned long long ub(b x) { return x; } __attribute__((noinline)) __int128 ib(b x) { return x; }
__attribute__((noinline)) long double xl(b x) { return x; } __attribute__((noinline)) __float128 xq(b x) { return x; }
typedef short s8 __attribute__((vector_size(16))); typedef float f8 __attribute__((vector_size(32)));
__attribute__((noinline)) v8 neg(v8 a) { return -a; } __attribute__((noinline)) s8 cmp(v8 a, v8 b) { return a < b; } __attribute__((noinline)) f8 up(v8 a) { return __builtin_convertvector(a, f8); } __attribute__((noinline)) v8 down(f8 a) { return __builtin_convertvector(a, v8); }
__attribute__((noinline)) v8 mix(v8 a, __bf16 b) { a += b; a *= a; a[3] /= 3; return a; }
struct p { __bf16 a, b; int c; }; __attribute__((noinline)) struct p st(struct p x) { x.a++; x.b = -x.b; return x; } __attribute__((noinline)) int tr(__bf16 x) { return x ? 1 : !x ? 2 : 3; } _Bool bo(__bf16 x) { return x; }
_Thread_local __bf16 tl = 2.5bf16; volatile __bf16 vo; _Atomic __bf16 at;
static void more(void) { v8 a = {1, -2, 3.5, -0.0, 1e30, 6, 7, 8}; v8 b = {2, 2, 2, 2, 2, 2, 7, 9}; v8 r = neg(a); s8 c = cmp(a, b); f8 f = up(mix(a, 2)); v8 d = down(f * 1.1f);
 for (int i = 0; i < 8; i++) printf("%g %d %g %g\n", (double)r[i], c[i], (double)f[i], (double)d[i]);
 struct p q = st((struct p){1, 2, 3}); printf("%g %g %d %d %d %d\n", (double)q.a, (double)q.b, q.c, tr(0), tr(-0.0), tr(1e-40)); tl *= 2; vo = tl; vo -= 1; at = 3; at = at + 2; printf("%g %g %g %d %d\n", (double)tl, (double)vo, (double)at, bo(0.5f), bo(-0.0f));
 printf("%d %d %d %d\n", __builtin_isnan(a[0]), __builtin_isinf(a[4] * a[4]) != 0, __builtin_signbit(a[3]) != 0, __builtin_isless(a[0], a[2])); }
int main(void) {
    more();
    for (int i = 0; i < 10; i++) printf("%x %g %x\n", bits(table[i]), (double)table[i], bits(table[i] * table[1] - table[0]));
    double tries[] = {1.00390625, 1.01171875, 1.0039062500001, 1e300, 1e-45, 3.39e38, -7.3e-39, 0.3333333333333333, 100000.5};
    for (int i = 0; i < 9; i++) printf("%x %x %x %x %x %x\n", bits(fl(tries[i])), bits(db(tries[i])), bits(ld(tries[i])), bits(q(tries[i])), bits(ll((long long)(fabs(tries[i]) < 1e18 ? tries[i] * 7919 : 5))), bits(hf((_Float16)tries[i])));
    printf("%g %llu %lld %Lg %g\n", (double)hb(table[1]), ub(table[4]), (long long)ib(table[4]), xl(table[3]), (double)xq(table[2]));
    b s = 0; for (int i = 0; i < 100; i++) s += 0.5bf16; printf("%g %d %d\n", (double)s, s > 1, __builtin_isnan(s - s) != 0); s++; --s; printf("%g %d %g\n", (double)s, !s, (double)(s ? s : 1));
    v8 v = {1, 2, 3, 4, 5, 6, 7, 8}; v8 w = v * v - 1; printf("%g %g\n", (double)w[3], (double)w[7]); h8 z = __builtin_convertvector(w, h8); printf("%g\n", (double)z[7]);
    printf("%g %d %d\n", (double)__BFLT16_MAX__, (int)sizeof(struct { char c; b x; }), __builtin_types_compatible_p(b, __bf16));
    _BitInt(300) e = table[4]; b f = e; printf("%g\n", (double)f);
}
