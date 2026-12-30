/* npkcee: -std=gnu23 */
// _BitInt with more than 64 bits: constants of every width, passing them, and all the operators.
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
typedef _BitInt(256) T; typedef unsigned _BitInt(256) U; typedef _BitInt(100) S; typedef unsigned _BitInt(130) V; typedef _BitInt(1000) W;
static void hex(const char *name, U v) { char t[65]; for (int i = 63; i >= 0; i--) { t[i] = "0123456789abcdef"[(int)(v & 15)]; v >>= 4; } t[64] = 0; char *p = t; while (*p == '0' && p[1]) p++; printf("%s %s\n", name, p); }
#define H(x) hex(#x, (U)(x))
static T large = 0x123456789abcdef0123456789abcdef0123456789abcdefwb, small = -5; static U all = ~(U)0; static const V v130 = (V)1 << 129; static S s100 = -((S)1 << 98);
static T power = (T)1 << 200, quotient = ((T)1 << 200) / 12345 - 7 * 3, rest = -(((T)1 << 250) - 1) % 1000003;
struct in { char c; T t; S s; char d; } in = { 1, -1, 2, 3 };
_Static_assert(sizeof(T) == 32 && _Alignof(T) == 8 && sizeof(S) == 16 && _Alignof(S) == 8 && sizeof(V) == 24 && sizeof(W) == 128 && sizeof(struct in) == 64);
_Static_assert(((T)1 << 200) > ((T)1 << 199) && -(T)1 < 0 && (U)-1 > 0 && ((U)1 << 255) >> 255 == 1);
_Static_assert(BITINT_MAXWIDTH >= 256 && _Generic(1wb, _BitInt(2): 1) && _Generic(0x1ffffffffffffffffwb, _BitInt(66): 1) && _Generic(340282366920938463463374607431768211456uwb, unsigned _BitInt(129): 1));
__attribute__((noinline)) T add(T a, T b) { return a + b; }
__attribute__((noinline)) S other(int a, S b, long c, S d, S e, S f) { return b * a + c - d + e % 1000 - f; }
__attribute__((noinline)) U mix(U a, U b, int n) { return (a << n | a >> (256 - n)) ^ (b * 3 + 1) & ~a; }
__attribute__((noinline)) T sum(int n, ...) { va_list l; va_start(l, n); T r = 0; for (int i = 0; i < n; i++) r += i & 1 ? (T)va_arg(l, S) : va_arg(l, T); va_end(l); return r; }
__attribute__((noinline)) struct in both(struct in a, T b) { a.t += b; a.s -= 1; return a; }
int main(void) {
    H(large); H(small); H(all); H(v130); H(s100); H(power); H(quotient); H(rest); H(in.t); H(in.s);
    volatile T one = 1; volatile int n = 77; T x = large, y = -large / 7;
    H(add(x, y)); H(add(all, one)); H(x * y); H(y / 1000); H(y % 1000); H((U)y / 1000u); H(x << n); H(y >> n); H((U)y >> n); H(x & y); H(x | y); H(x ^ y); H(~x); H(-y); H(!x);
    H(other(3, s100, 5, 6, -12345, 7)); H(mix(large, all, 13)); H(sum(4, x, (S)-3, y, (S)9)); struct in r = both(in, x); H(r.t); H(r.s); printf("%d %d\n", r.c, r.d);
    printf("%d %d %d %d %d\n", x > y, x < y, (U)x > (U)y, x == large, one != 1);
    x++; H(x); --x; x += 1000000007; x *= -3; H(x); x /= one + 1; x %= power; x <<= 3; x >>= 1; x ^= 5; x |= 64; x &= ~(T)1; H(x);
    printf("%d %lld %g %g %d\n", (int)y, (long long)x, (double)large, (double)(float)y, (int)(T)-3.9); H((T)1e70); H((U)1e20f); H((T)(char)-3); H((S)large); H((V)small); H((T)(V)small); H((_BitInt(65))large);
    W w = 1; for (int i = 1; i < 60; i++) w *= i; H(w); H(w >> 200); w = -w; H(w / 1000000007 / 1000000007); printf("%d\n", w < 0); int k = 0; while (w) { w /= 10; k++; } printf("%d\n", k);
    T a[3] = { 1, [2] = -2 }; T *p = a; H(*++p); H(p[1]); H(*p-- - a[2]); printf("%d %d\n", (int)(p - a), x ? 1 : 2); T c = 5; switch (c) { case 5: puts("five"); break; default: puts("other"); }
    U z; memset(&z, 0, sizeof z); z = (z - 1) / 3; H(z); H(z * z); struct { _BitInt(90) f : 70; unsigned _BitInt(120) g : 50; } bits = { -1, 5 }; bits.f -= 1; bits.g <<= 40; H(bits.f); H(bits.g);
    _Bool q = power; printf("%d %d\n", q, (int)sizeof(x + 1)); T cond = q ? x : 3; H(cond); H(({ T in_here = 9; in_here * 2; }));
}
