/* npkcee: -O2 -lm */
// Functions with the attributes `pure` and `const` that return a struct in memory, or are given one there.
#include <stdio.h>
#include <complex.h>
struct big { long a, b, c, d; }; struct mid { long a, b; }; struct huge { char s[200]; };
struct big glob = {1, 2, 3, 4};
#define PURE __attribute__((pure, noinline))
#define CONST __attribute__((const, noinline))
PURE struct big p1(struct big x) { x.a += glob.b; return x; }
PURE struct big p2(void) { return glob; }
PURE long p3(struct big x) { return x.a * 10 + x.d + glob.a; }
PURE struct mid p4(struct huge x, int i) { return (struct mid){ x.s[i], x.s[i + 1] }; }
CONST struct big c1(int x) { return (struct big){ x, x + 1, x + 2, x + 3 }; }
CONST long c2(struct big x) { return x.a * 100 + x.d; }
CONST struct huge c3(struct huge x, char c) { x.s[c] = c; return x; }
CONST _Complex long double c4(_Complex long double z) { return z * z; }
CONST struct mid c5(struct mid x) { return (struct mid){ x.b, x.a }; }
PURE struct big later(int);
CONST long later2(struct huge);
int main(void) {
    struct big r = p1(glob); printf("%ld %ld\n", r.a, r.d);
    glob.b = 20; r = p1(r); printf("%ld %ld\n", r.a, r.b); r = p2(); printf("%ld %ld\n", r.a, r.b);
    for (int i = 0; i < 3; i++) { struct big s = { i, 0, 0, i * 2 }; printf("%ld %ld ", p3(s), c2(s)); s.a = 7; printf("%ld ", c2(s)); r = c1(i); printf("%ld %ld\n", r.b, r.d); }
    struct huge h = { "0123456789" }; struct mid m = p4(h, 3); printf("%ld %ld\n", m.a, m.b); h.s[3] = 'x'; m = p4(h, 3); printf("%ld %ld\n", m.a, m.b); m = c5(m); printf("%ld %ld\n", m.a, m.b);
    h = c3(h, 65); h.s[64] = 'y'; printf("%s %s\n", h.s, h.s + 64);
    _Complex long double z = 1.0L + 2.0iL; for (int i = 0; i < 3; i++) { z = c4(z) / 5; printf("%.5Lf %.5Lf %.5Lf %.5Lf\n", creall(z), cimagl(z), cabsl(z), creall(csqrtl(z))); }
    printf("%ld %ld\n", later(3).c, later2(h));
}
struct big later(int x) { return (struct big){ glob.a, x, glob.b + x, 0 }; }
long later2(struct huge x) { return x.s[65]; }
