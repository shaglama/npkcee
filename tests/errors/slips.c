/* npkcee: -std=gnu17 -Wall -Wextra -Wduplicated-branches -Wlogical-op -Walloc-zero */
// Slips that a program can compile with.
#include <string.h>
#include <stdarg.h>
void g(int); int h(int);
void f1(int i) { if (i > 10) { g(1); } else { g(1); } } //~ warning TYP-372
void f2(int i) { if (i > 10) g(1); else g(2); }
int f3(int i) { return i ? h(1) : h(1); } //~ warning TYP-372
int f4(int i) { return i ? 2 : 3; }
void f5(int i) { if (i) { g(1); g(2); } else { g(1); g(2); } } //~ warning TYP-372
void f6(int i) { if (i) { } else { } }
void f7(int i) { if (i) { int x = 1; g(x); } else { int x = 1; g(x); } }
void s1(unsigned char c) { switch (c) { case 300: g(1); case 1: g(2); } } //~ warning TYP-374 TYP-232
void s2(char c) { switch (c) { case -300: g(1); break; case 128: g(1); break; case 127: g(3); } } //~ warning TYP-374 TYP-374
void s3(unsigned char c) { switch (c) { case 250 ... 260: g(1); } } //~ warning TYP-374
void s4(int c) { switch (c > 1) { case 1: g(1); } }
void s5(_Bool c) { switch (c) { case 1: g(1); } }
void s6(int c) { switch ((int) (c > 1)) { case 1: g(1); } }
void s7(int c) { switch (!c) { case 0: g(1); } }
int p1 = 2^16, p2 = 10^6, p3 = 2^3, p4 = 0x2^16, p5 = 3^4, p6 = 2 ^ 31, p7 = 2^0x10, p8 = 10^2, p9 = (2)^16; //~ warning TYP-375 TYP-375 TYP-375 TYP-375 TYP-375 TYP-375
int l1(int x) { return x < 0 && x > 10; } //~ warning TYP-322
int l2(int x) { return x > 0 || x < 5; } //~ warning TYP-322
int l3(int x) { return x > 0 && x < 5; }
int l4(int x) { return x < 0 || x > 5; }
int l5(int x) { return x != 1 || x != 2; } //~ warning TYP-322
int l6(unsigned x) { return x > 5 && x < 3; } //~ warning TYP-322
int l7(int x) { return x >= 3 || x < 3; } //~ warning TYP-322
__attribute__((nonnull)) void n1(int *p) { if (!p) g(1); } //~ warning TYP-376
__attribute__((nonnull)) void n2(int *p) { if (p == 0) g(1); } //~ warning TYP-376
__attribute__((nonnull)) void n3(int *p) { if (p) g(1); p = 0; }
__attribute__((nonnull(2))) void n4(int *p, int *q) { if (p) g(1); if (q) g(2); } //~ warning TYP-376
char b4[4], b6[6];
int t1(void) { return strcmp(b4, "hello") == 0; } //~ warning TYP-377
int t2(void) { return strcmp(b6, "hello") == 0; }
int t3(void) { if (!strcmp(b4, "hello")) return 1; return 0; } //~ warning TYP-377
int t4(void) { return strncmp(b4, "hello", 4) == 0; }
int t5(void) { return strncmp(b4, "hello", 5) == 0; } //~ warning TYP-377
int t6(char *p) { return strcmp(p, "hello") == 0; }
int a; int m1(void) { return __atomic_load_n(&a, 3); } //~ warning TYP-378
void m2(void) { __atomic_store_n(&a, 1, 2); } //~ warning TYP-378
int m3(int *e) { return __atomic_compare_exchange_n(&a, e, 1, 0, 0, 5); } //~ warning TYP-378
int m4(int *e) { return __atomic_compare_exchange_n(&a, e, 1, 0, 5, 3); } //~ warning TYP-378
int m5(void) { return __atomic_fetch_add(&a, 1, 7); } //~ warning TYP-378
void m6(_Bool *p) { __atomic_clear(p, 2); } //~ warning TYP-378
int m7(int *e) { return __atomic_compare_exchange_n(&a, e, 1, 0, 3, 2); }
#define TWO g(1); g(2)
#define ONE g(1)
void q1(int x) { if (x) TWO; } //~ warning TYP-324
void q2(int x) { if (x) ONE; g(2); }
void q3(int x) { while (x--) TWO; } //~ warning TYP-324
void q4(int x) { if (x) { TWO; } }
void q5(int x) { if (x) g(1); else TWO; } //~ warning TYP-324 TYP-372
#define IFTWO if (a) g(1); g(2)
void q6(void) { IFTWO; }
#define SWAP(x, y) t = x; x = y; y = t
void q7(int x, int y) { int t; if (x) SWAP(x, y); } //~ warning TYP-234 TYP-324
void *r1(void) { return __builtin_frame_address(1); } //~ warning TYP-380
void *r2(void) { return __builtin_return_address(0); }
void v1(int n, int m, ...) { va_list ap; va_start(ap, n); va_end(ap); } //~ warning TYP-384 TYP-230
void v2(int n, ...) { va_list ap; va_start(ap, n); va_end(ap); }
void v3(register int n, ...) { va_list ap; va_start(ap, n); va_end(ap); } //~ warning TYP-384
int c1(char *p) { return p == '\0'; } //~ warning TYP-381
int c2(char *p) { return p == 0; }
int sh1 = -9 << 31, sh2 = -1 << 31, sh3 = 1 << 31, sh4 = 3 << 30, sh5 = -2 << 30, sh6 = -3 << 30; //~ warning TYP-316 TYP-317 TYP-316 TYP-316 TYP-316 TYP-317
void *al1(void) { return __builtin_malloc(-1); } //~ warning TYP-382
void *al2(void) { return __builtin_malloc(0); } //~ warning TYP-383
void *al3(int n) { return __builtin_malloc(n * -1); }
void *al4(void) { return __builtin_calloc(0x7fffffffffffffff, 3); } //~ warning TYP-382
void *lab(void) { l: return &&l; } //~ warning TYP-307
int last = ; //~ error SYN-032
