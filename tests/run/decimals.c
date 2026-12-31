// Decimal floating point: constants, what goes on when the program runs, conversions, calls and questions.
#include <stdio.h>
#include <string.h>
_Decimal32 a32 = 1.10df; _Decimal64 a64 = 12345678.90123456789dd; _Decimal128 a128 = -1.5e-10dl;
_Decimal64 sum = 1.1dd + 2.25dd, prod = 1.10dd * 3, quot = 1.dd / 3, neg = -(1.dd - 1), big = 9.999999999999999e384dd * 10, conv = 0.1, ci = 1234567890123456789;
_Decimal32 narrow = (_Decimal32) 1.23456789dd, tiny = 1e-101df, sub = 1e-101df / 3; double back = 1.1dd; float fback = 0.1df; int whole = (int) -12.9dd; long double lb = 1e10dl; unsigned long ul = 18446744073709551615.dl;
_Decimal128 third = 1.dl / 3, mixed = 1e30dl + 1e-10dl, far = 1e100dl + 1.dl; _Bool yes = 0.1dd, no = 0.00dd; int cmp = 1.10dd == 1.1dd, less = 1.dd < 2.df;
void show(const char *n, const void *p, int k) { const unsigned char *b = p; printf("%s ", n); while (k--) printf("%02x", b[k]); puts(""); }
#define S(x) show(#x, &x, sizeof x)
_Decimal64 add(_Decimal64 x, _Decimal64 y) { return x + y; }
_Decimal128 mix(int i, _Decimal32 a, _Decimal128 b, _Decimal64 c, double d) { return a * b - c + i + (_Decimal128) d; }
struct p { _Decimal32 a; _Decimal64 b; }; struct p pass(struct p v) { v.a++; v.b--; return v; }
int main(void) {
  S(a32); S(a64); S(a128); S(sum); S(prod); S(quot); S(neg); S(big); S(conv); S(ci); S(narrow); S(tiny); S(sub); S(third); S(mixed); S(far);
  printf("%.17g %.9g %d %Lg %lu %d %d %d %d\n", back, fback, whole, lb, ul, yes, no, cmp, less);
  volatile _Decimal64 x = 1.1dd, y = 2.25dd; volatile _Decimal32 z = 3.5df; volatile _Decimal128 w = 7.125dl; volatile int i = 3; volatile double d = 0.5; volatile unsigned long u = ~0ul; volatile __int128 q = -5; volatile signed char c = -7; volatile long double l = 2.5L; volatile float f = 0.1f;
  _Decimal64 r = add(x, y); S(r); _Decimal128 m = mix(i, z, w, x, d); S(m); struct p s = pass((struct p) { z, x }); S(s.a); S(s.b);
  _Decimal64 v1 = u, v2 = d, v3 = (_Decimal64) w, v4 = z, v5 = q, v6 = c; S(v1); S(v2); S(v3); S(v4); S(v5); S(v6); _Decimal128 t1 = l, t2 = f, t3 = u, t4 = q; S(t1); S(t2); S(t3); S(t4); _Decimal32 k1 = d, k2 = f, k3 = l, k4 = i; S(k1); S(k2); S(k3); S(k4);
  printf("%d %ld %lu %d %g %g %Lg\n", (int) x, (long) y, (unsigned long) w, (signed char) z, (double) x, (float) w, (long double) y);
  printf("%d%d%d%d%d%d %d%d\n", x < y, x <= y, x == y, x != y, x > y, x >= y, !x, x && y); x += 1; x *= z; y -= d == 0.5; y /= 3; S(x); S(y);
  _Decimal64 g = -x; S(g); _Decimal64 inf = __builtin_infd64(), nan = __builtin_nand64(""); S(inf); S(nan); printf("%d%d%d%d%d%d %d%d\n", __builtin_isnan(nan), __builtin_isinf(inf), __builtin_isfinite(x), __builtin_signbit(g), nan == nan, __builtin_isunordered(x, nan), __builtin_isnormal(x), __builtin_isnormal(1e-398dd * i));
  printf("%zu %zu %zu %d\n", sizeof(_Decimal32), sizeof(_Decimal64), _Alignof(_Decimal128), _Generic(1.0dd + 1, _Decimal64: 1, default: 0)); if (x) puts("true"); for (_Decimal32 e = 0; e < 1; e += 0.25df) printf("."); puts("");
  // Between these and whole numbers of any size, to the last digit, and rounded once
  _BitInt(1500) w1 = 1e400dl, w2 = 1; for (int j = 0; j < 400; j++) w2 *= 10; _BitInt(300) w3 = -1234567890123456789e70dl; volatile _Decimal128 far = -1234567890123456789e70dl; volatile _BitInt(300) w4 = 100000000000000050000000000000000000000000000000000000000001wb, w5 = 100000000000000050000000000000000000000000000000000000000000wb;
  _Decimal64 h1 = 100000000000000050000000000000000000000000000000000000000001wb, h2 = 100000000000000050000000000000000000000000000000000000000000wb; printf("%d%d %d%d %d%d\n", w1 == w2, w3 == (_BitInt(300)) far, h1 == (_Decimal64) w4, h2 == (_Decimal64) w5, h1 > h2, h2 == 1e59dd); S(h1); S(h2);
  return (int) __DEC64_MAX_EXP__ - 385;
}
