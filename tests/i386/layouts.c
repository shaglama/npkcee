/* npkcee: -std=gnu23 */
// How types are aligned on the i386: a double and a long long to 4 bytes in a struct, and to 8 where they are alone. GCC says the rest.
#include <stdio.h>
#include <stddef.h>
enum big { B = 1LL << 40 };
struct a { char c; long long x __attribute__((aligned(1))); char d; }; struct b { char c; double x __attribute__((aligned(2))); char d; }; struct c { int i; double x[2] __attribute__((aligned(2))); char d; };
struct d { int i; _Complex double x __attribute__((aligned(4))); }; struct e { int i; _Decimal64 x; }; struct f { int i; _Decimal64 x __attribute__((aligned(4))); }; struct g { char c; _Complex long long x; }; struct h { char c; _Decimal64 x[2]; }; struct i { char c; struct e e; };
struct j { char c; __float128 q; }; struct k { char c; _BitInt(40) q; }; struct l { char c; _BitInt(100) q; }; struct m { char c; _Atomic long long q; }; struct n { char c; _Atomic double q; }; struct o { char c; int *_Atomic q; }; struct p { char c; _Atomic struct { int a, b; } q; }; struct q { char c; enum { A = 1LL << 40 } q; }; struct r { char c; long double q; };
struct s { char c; int q __attribute__((vector_size(8))); }; struct t { char c; _Atomic _Complex float q; }; struct u { char c; _Decimal64 x __attribute__((aligned(2))); }; struct v { int c; _Atomic long long x[2]; }; typedef double d2 __attribute__((aligned(2))); struct w { char c; d2 x; }; typedef long long l8 __attribute__((aligned(8))); struct x { char c; l8 x; }; struct y { char c; l8 x : 5; }; struct z { char c; long long x : 5; };
#define P(t) printf(#t " %zu %zu %zu; ", sizeof(struct t), _Alignof(struct t), __alignof__(struct t));
#define O(t, m) printf(#t " %zu; ", offsetof(struct t, m));
#define A(t) printf(#t " %zu %zu; ", _Alignof(t), __alignof__(t));
static void first(void) { P(a) P(b) P(c) P(d) P(e) P(f) P(g) P(h) P(i) P(j) P(k) P(l) P(m) P(n) P(o) P(p) P(q) P(r) P(s) P(t) P(u) P(v) P(w) P(x) P(y) P(z) puts(""); O(a,x) O(b,x) O(c,x) O(d,x) O(e,x) O(f,x) O(g,x) O(h,x) O(j,q) O(k,q) O(l,q) O(m,q) O(n,q) O(p,q) O(q,q) O(r,q) O(s,q) O(t,q) O(u,x) O(v,x) O(w,x) O(x,x) puts("");
A(double) A(long long) A(double[2]) A(_Complex double) A(_Decimal64) A(_Decimal128) A(__float128) A(long double) A(_Complex long double) A(_BitInt(40)) A(_BitInt(100)) A(_Atomic long long) A(_Atomic double) A(d2) A(l8) A(int *) A(void *) A(long) A(_Complex long long) A(unsigned long long) A(enum big) puts(""); double dd; long long ll; struct z zz; printf("%zu %zu %zu %zu\n", __alignof__(dd), __alignof__(ll), __alignof__(zz), _Alignof(dd)); }
typedef int v2s __attribute__((vector_size(8)));
union u1 { _Decimal64 a; int b; }; union u2 { v2s a; char c[8]; }; struct s1 { _Decimal64 a; }; struct s2 { union u1 u; }; struct s3 { v2s v; }; struct s4 { struct { v2s v; } x[1]; }; union __attribute__((aligned(8))) u5 { int a[2]; }; struct s6 { int a __attribute__((aligned(8))); }; union u7 { struct s1 s; }; struct s8 { union u1 u; } __attribute__((aligned(8))); struct s9 { long long a; };
#define TT(t) { struct o { char c; t x; }; struct p { int c; t x[2]; char d; }; printf(#t " %zu %zu %zu %zu %zu\n", offsetof(struct o, x), offsetof(struct p, x), sizeof(struct o), _Alignof(t), _Alignof(struct o)); }
int main(void) { first(); TT(union u1) TT(union u2) TT(struct s1) TT(struct s2) TT(struct s3) TT(struct s4) TT(union u5) TT(struct s6) TT(union u7) TT(struct s8) TT(struct s9) }
