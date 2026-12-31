// The ways to call a function on the i386: `stdcall`, `fastcall`, `thiscall` and `regparm`, which take structs and large numbers too, and a list that goes along the stack.
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
struct one { int a; }; struct two { int a, b; }; struct three { int a, b, c; }; struct many { int a[9]; }; struct f { float f; }; struct c { char c[3]; }; struct empty { };
#define STD __attribute__((stdcall))
#define FAST __attribute__((fastcall))
#define THIS __attribute__((thiscall))
#define REG(n) __attribute__((regparm(n)))
#define KEEP __attribute__((noinline, noclone))
KEEP STD int s1(int a, struct three b, long long c, double d) { return a + b.c + (int) c + (int) d; }
KEEP STD struct many s2(struct two a, char b) { struct many r = { { a.a, a.b, b } }; return r; }
KEEP FAST int f1(int a, int b, int c) { return a * 100 + b * 10 + c; }
KEEP FAST int f2(struct one a, int b, int c) { return a.a * 100 + b * 10 + c; }
KEEP FAST int f3(long long a, int b) { return (int) (a >> 32) * 100 + b; }
KEEP FAST struct many f4(float a, short b, struct f c) { struct many r = { { a, b, c.f } }; return r; }
KEEP THIS int t1(void *a, int b) { return *(int *) a + b; }
KEEP REG(3) int r1(int a, long long b, int c) { return a + (int) (b >> 32) + c; }
KEEP REG(3) int r2(struct three a, int b) { return a.a * 1000 + a.b * 100 + a.c * 10 + b; }
KEEP REG(2) int r3(struct c a, double b, unsigned char c) { return a.c[2] * 100 + (int) b * 10 + c; }
KEEP REG(1) STD struct many r4(int a, int b) { struct many r = { { a, b } }; return r; }
KEEP REG(3) int r5(int n, ...) { va_list l; va_start(l, n); int r = 0; while (n--) r = r * 10 + va_arg(l, int); va_end(l); return r; }
KEEP struct empty e1(int a, struct empty b, int c) { printf("%d %d\n", a, c); return b; }
struct even { int a; __float128 q; }; typedef int v4 __attribute__((vector_size(16)));
KEEP double loose(int n, ...) {
    va_list l, m; va_start(l, n); va_copy(m, l);
    double r = va_arg(l, int); r += va_arg(l, long long); r += va_arg(l, double); r += va_arg(l, struct three).b; r += (double) va_arg(l, long double); r += (double) va_arg(l, struct even).q; r += va_arg(l, v4)[3]; r += va_arg(l, struct c).c[1]; r += va_arg(l, int);
    r += va_arg(m, int) * 1000; va_end(l); va_end(m); return r;
}
typedef STD int (*takes_all)(int, struct three, long long, double);
static int through(takes_all f) { struct three t = { 1, 2, 3 }; return f(1, t, 5000000000ll, 2.5); }
KEEP long long wide(long long a, unsigned long long b, int c) { return a / 7 * c + b % 1000003 + (a << c) + (long long) (b >> (c + 30)); }
KEEP _Complex float cf(_Complex float a) { return a * a; }
KEEP _Complex double cd(_Complex double a) { return a / 2; }
KEEP long double ld(long double a, float b) { return a * b; }
KEEP v4 vec(v4 a, v4 b, v4 c, v4 d) { return a + b * c - d; }
KEEP _BitInt(100) big(_BitInt(100) a, _BitInt(40) b) { return a * b + 1; }
int main(void) {
    struct three t = { 1, 2, 3 }; struct two u = { 4, 5 }; struct one o = { 6 }; struct f f = { 7.5f }; struct c c = { { 1, 2, 3 } }; int n = 40;
    printf("%d %d %d %d %d\n", s1(1, t, 10, 2.5), s2(u, 'a').a[2], f1(1, 2, 3), f2(o, 2, 3), f3(5000000000ll, 7));
    printf("%d %d %d %d %d\n", f4(1.5f, 2, f).a[2], t1(&n, 2), r1(1, 8000000000ll, 3), r2(t, 4), r3(c, 4.5, 200));
    printf("%d %d %d\n", r4(8, 9).a[1], r5(5, 1, 2, 3, 4, 5), through(s1)); e1(1, (struct empty) { }, 2);
    printf("%g\n", loose(1, 1, 5000000000ll, 2.5, t, 3.5L, (struct even) { 1, 4 }, (v4) { 1, 2, 3, 4 }, c, 9));
    printf("%lld\n", wide(-1234567890123ll, 9876543210987ull, 5)); _Complex float a = cf(1 + 2i); _Complex double b = cd(1 + 2i); printf("%g %g %g %g %Lg\n", __real a, __imag a, __real b, __imag b, ld(1.5L, 2));
    v4 v = vec((v4) { 1, 2, 3, 4 }, (v4) { 5, 6, 7, 8 }, (v4) { 1, 2, 3, 4 }, (v4) { 9, 9, 9, 9 }); printf("%d %d %d %d %lld\n", v[0], v[1], v[2], v[3], (long long) (big((_BitInt(100)) 1 << 70, -3) >> 60));
}
