// Which function __builtin_tgmath calls: the one for that very type, or the first in the list that holds all of its values. The answers are GCC's.
#include <stdio.h>

typedef _Float32 F32; typedef _Float64 F64; typedef _Float32x F32x; typedef _Float64x F64x; typedef _Float128 F128; typedef long double LD;
static const char *called;
#define ONE(name, back, type) static back name(type x) { (void)x; called = #name; return 0; }
ONE(f, float, float) ONE(d, double, double) ONE(l, LD, LD) ONE(f32, F32, F32) ONE(f64, F64, F64) ONE(f32x, F32x, F32x) ONE(f64x, F64x, F64x) ONE(f128, F128, F128)
ONE(cf, float, _Complex float) ONE(cd, double, _Complex double) ONE(cl, LD, _Complex long double) ONE(cf32, F32, _Complex _Float32) ONE(cf64x, F64x, _Complex _Float64x)
// These make a number narrower: all of them give a float back.
ONE(nf64, F32, F64) ONE(nf128, F32, F128) ONE(nf32x, F32, F32x) ONE(nf64x, F32, F64x) ONE(nd, F32, double) ONE(nl, F32, LD)
#define TWO(name, back, type) static back name(type x, type y) { (void)x; (void)y; called = #name; return 0; }
TWO(f2, float, float) TWO(d2, double, double) TWO(l2, LD, LD) TWO(f64x2, F64x, F64x) TWO(f128_2, F128, F128) TWO(f32x2, F32x, F32x)

static float a1; static double a2; static LD a3; static F32 a4; static F64 a5; static F32x a6; static F64x a7; static F128 a8; static int a9; static _Complex float b1; static _Complex double b2; static _Complex _Float32 b3;
static unsigned long long a10;

#define KIND(e) _Generic((e), float: "float", double: "double", LD: "long double", F32: "_Float32", F64: "_Float64", F32x: "_Float32x", F64x: "_Float64x", F128: "_Float128")
#define SHOW(...) do { (void)__builtin_tgmath(__VA_ARGS__); printf(" %s:%s", called, KIND(__builtin_tgmath(__VA_ARGS__))); } while (0)
#define REALS(...) do { SHOW(__VA_ARGS__, a1); SHOW(__VA_ARGS__, a2); SHOW(__VA_ARGS__, a3); SHOW(__VA_ARGS__, a4); SHOW(__VA_ARGS__, a5); SHOW(__VA_ARGS__, a6); \
    SHOW(__VA_ARGS__, a7); SHOW(__VA_ARGS__, a8); SHOW(__VA_ARGS__, a9); SHOW(__VA_ARGS__, a10); puts(""); } while (0)
#define SMALL(...) do { SHOW(__VA_ARGS__, a1); SHOW(__VA_ARGS__, a2); SHOW(__VA_ARGS__, a3); SHOW(__VA_ARGS__, a4); SHOW(__VA_ARGS__, a5); SHOW(__VA_ARGS__, a6); SHOW(__VA_ARGS__, a7); SHOW(__VA_ARGS__, a9); puts(""); } while (0)
#define OLD(...) do { SHOW(__VA_ARGS__, a1); SHOW(__VA_ARGS__, a2); SHOW(__VA_ARGS__, a3); SHOW(__VA_ARGS__, a9); SHOW(__VA_ARGS__, a10); puts(""); } while (0)
#define PAIRS(...) do { SHOW(__VA_ARGS__, a1, a1); SHOW(__VA_ARGS__, a1, a9); SHOW(__VA_ARGS__, a4, a9); SHOW(__VA_ARGS__, a6, a9); SHOW(__VA_ARGS__, a7, a9); SHOW(__VA_ARGS__, a3, a7); \
    SHOW(__VA_ARGS__, a2, a8); SHOW(__VA_ARGS__, a9, a10); SHOW(__VA_ARGS__, a3, a1); puts(""); } while (0)

int main(void)
{
    REALS(f, d, l, f32, f64, f128, f32x, f64x);
    OLD(f, d, l, f128);
    OLD(f128, f64x, f, d, l);
    SMALL(nf64, nf128, nf32x, nf64x);
    SMALL(nf128, nf64x);
    SMALL(nf64x, nf128, nf64);
    SMALL(nd, nl);
    SMALL(nl, nd);
    OLD(cf, cd, cl, cf32, cf64x);
    OLD(f, d, l, cf, cd, cl);
    SHOW(f, d, l, cf, cd, cl, b1); SHOW(f, d, l, cf, cd, cl, b2); SHOW(cf, cd, cl, cf32, cf64x, b3); puts("");
    PAIRS(f2, d2, l2, f64x2, f128_2, f32x2);
    SHOW(f2, d2, l2, f128_2, a1, a2); SHOW(f2, d2, l2, f128_2, a3, a9); SHOW(f2, d2, l2, f128_2, a8, a9); SHOW(f2, d2, l2, f128_2, a8, a3); puts("");
    return 0;
}
