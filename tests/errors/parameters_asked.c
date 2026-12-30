/* npkcee: -std=gnu17 -Wall -Wextra */
// What parameters say of where they point: `int a[4]`, `int a[static 4]`, access(read_only, 1, 2) and restrict.
#include <string.h>
#include <stdio.h>
int a1[1], a2[2], a4[4]; char c3[3];
void g1(int a[2]); void g2(int a[static 2]); void g3(int n, int a[n]); void g4(int n, int a[static n]);
__attribute__((access(read_only, 1, 2))) void g5(const int *, int);
__attribute__((access(write_only, 1, 2))) void g6(void *, int);
__attribute__((access(write_only, 1))) void g7(int *);
__attribute__((access(read_write, 1))) void g8(int *);
void f1(void) { g1(a1); } //~ warning TYP-367
void f2(void) { g1(a2); g1(0); g1(a4); }
void f3(void) { g2(a1); } //~ warning TYP-367
void f4(void) { g2(0); } //~ warning TYP-267
void f5(void) { g3(4, a2); } //~ warning TYP-367
void f6(void) { g5(a2, 3); } //~ warning TYP-367
void f7(void) { g5(0, 3); g5(0, 0); } //~ warning TYP-267
void f8(void) { g6(c3, 4); } //~ warning TYP-367
void f9(void) { g7((int *) c3); } //~ warning TYP-367
void f10(void) { g8(0); }
void f11(char *b) { sprintf(b, "%s", b); } //~ warning TYP-302
void f12(char *b) { snprintf(b, 4, "%d%s", 1, b); } //~ warning TYP-302
void f13(char *b) { sprintf(b, "%p", b); }
void f14(void) { printf("%s\n", (char *) 0); } //~ warning TYP-368
void f15(int c, char *p) { printf("%s\n", c ? p : 0); } //~ warning TYP-368
void h1(int *restrict p, int *q); void f16(int *p) { h1(p, p); h1(p, p + 1); } //~ warning TYP-302
void h2(const int *restrict p, int *q); void f17(int *p) { h2(p, p); }
void f18(void) { g2(a4 + 3); } //~ warning TYP-367
void f19(void) { g1(&a4[3]); } //~ warning TYP-367
void f20(void) { int x; g1(&x); g2(&x); } //~ warning TYP-367 TYP-367
int f21(void) { return strcmp("a", 0); } //~ warning TYP-267
int f22(int a[static 3]) { return a[0]; }
int f23(void) { return f22(a2); } //~ warning TYP-367
void f24(struct { int x[4]; } *p) { g1(p->x); g2(p->x + 3); } //~ warning TYP-325
int last = ; //~ error SYN-032
