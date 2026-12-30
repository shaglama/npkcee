/* npkcee: -std=gnu17 -Wall -Wextra */
// Names that nobody uses, and some that are only given values.
#include <stdarg.h>
int g(int); void h(int *);
static int sv1; static int sv2 = 3; static const int sc1 = 4; static int sa[3]; extern int ev; const int ec = 3;
static int sf1(void) { return 1; }
static int sf2(void);
static inline int sf3(void) { return 1; }
static int sf4(int n) { return n ? sf4(n - 1) : 0; }
static int sf5(void) { return 1; }
int f0(void) { return sizeof(sf5()); }
int f1(void) { int a; int b = 1; int c; c = 1; int d = g(1); int e = 1; e++; int f = 1; f += 2; int k = 2; k = k + 1; return 0; } //~ warning TYP-230 TYP-230 TYP-230 TYP-230
int f2(void) { int arr[3]; arr[0] = 1; struct { int x; } st; st.x = 1; int *p; p = 0; int *q = 0; *q = 1; int *r = 0; r++; return 0; } //~ warning TYP-230 TYP-230 TYP-230
int f3(int p1, int p2, int p3) { p2 = 1; p3++; return 0; } //~ warning TYP-230 TYP-230
int f4(int p1 __attribute__((unused)), int) { int x __attribute__((unused)); int y; (void)y; int z; sizeof(z); typeof(z) w; h(&w); return 0; } //~ warning TYP-223
int f5(void) { static int s1; static int s2 = 1; s2 = 2; extern int ev2; typedef int T; typedef int U; U u = 1; enum { A, B }; struct X { int a; }; return u; } //~ warning TYP-230 TYP-230 TYP-230 TYP-230
int f6(void) { lab1: g(1); goto lab2; lab2: lab3: __attribute__((unused)); return 0; } //~ warning TYP-230
int f7(void) { for (int i = 0; ; ) { int j; } } //~ warning TYP-230 TYP-230
int f8(void) { volatile int v; volatile int v2 = 1; register int r; const int c = 1; int x = x; return 0; } //~ warning TYP-230 TYP-230 TYP-230 TYP-230
int f9(void) { int a, b; a = b = 1; int c; c = 3, c = 4; int d; h((d = 1, &d)); int e = 1; e = -e; int f[2] = {1, 2}; int g1[2] = {1}, h1; h1 = g1[0]; return 0; } //~ warning TYP-230 TYP-230 TYP-230 TYP-230
int f10(void) { int x; asm("" : "=r"(x)); int y = 1; asm("" : : "r"(y)); int z = 1; asm("" : "+r"(z)); return 0; }
void f11(int n) { int vla[n]; int vl2[n]; vl2[0] = 1; int q; { int q; q = 1; } } //~ warning TYP-230 TYP-230 TYP-230 TYP-230
int f12(int a) { extern int zz(void); int zy(void); return 0; } //~ warning TYP-230
void f13(int a[], void (*cb)(int)) { } //~ warning TYP-230 TYP-230
int f14(a, b) int a, b; { return 0; } //~ warning TYP-230 TYP-230
int f15(int n) { int x; if (n) x = 1; else x = 2; int y = 0, z; y ? (z = 1) : (z = 2); return 0; } //~ warning TYP-230
void f16(void) { int x = 1; x == 2; int y; y; } //~ warning TYP-223 TYP-223 TYP-233
static __attribute__((unused)) int sf6(void) { return 1; }
static __attribute__((constructor)) void sf7(void) { }
static __attribute__((used)) int sv8;
static int sv9 = 1; int f17(void) { sv9 = 2; return 0; }
static int sv10[2]; int *f18(void) { return &sv10[1]; }
static int (*sfp)(void);
static volatile int sv11;
void f19(void) { int c __attribute__((cleanup(h))); int d = 1; __auto_type e = 2; } //~ warning TYP-230 TYP-230
int last = ; //~ error SYN-032
