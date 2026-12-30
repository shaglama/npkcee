/* `defer` of TS 25755, in every way out of a block. */
#include <stddefer.h>
#include <stdio.h>
#include <stdlib.h>
#define P(...) printf(__VA_ARGS__)
void f1(int n) { defer P("a%d ", n); defer { P("b"); P("c "); } n++; P("body%d ", n); }
int f2(int n) { int r = 1; defer { r = 5; P("r%d ", r); } if (n) return r; r = 2; return r + 1; }
void f3(void) { for (int i = 0; i < 4; i++) { defer P("i%d ", i); if (i == 1) continue; if (i == 3) break; P("x%d ", i); } P("\n"); }
void f4(int c) { if (c) defer P("now "); P("then\n"); }
void f5(void) { int *p = malloc(4); defer free(p); *p = 3; { defer P("inner "); P("in "); } P("%d\n", *p); }
void f6(int n) { int a[n]; defer P("a%d\n", a[0]); a[0] = 7; { defer { defer P("deep "); a[0]++; P("up "); } } a[0]++; }
void f7(int n) { switch (n) { case 1: { defer P("one "); break; } default: { defer P("other "); P("d "); } } P("\n"); }
int f8(void) { int i = 0; again: { defer i++; if (i < 3) goto again; } return i; }
void f9(void) { defer P("last\n"); int k = 2; while (k--) { defer { for (int j = 0; j < 2; j++) { if (j) break; P("j%d ", j); } } } }
int main(void) { f1(1); P("\n"); P("%d ", f2(1)); P("%d\n", f2(0)); f3(); f4(1); f4(0); f5(); f6(2); f7(1); f7(2); P("%d\n", f8()); f9(); }
void f10(int n) { switch (n) { case 2: P("b "); case 1: { defer P("A"); P("a "); } } P("|"); l: defer P("L "); P("l "); }
void f11(void) { for (int i = 0; i < 2; i++) { defer { static int k = 0; k += 10; P("k%d ", k); } } }
struct s { int a[3]; }; struct s f12(void) { struct s x = {{1, 2, 3}}; defer x.a[1] = 9; return x; }
__attribute__((constructor)) void f13(void) { f10(2); f11(); struct s y = f12(); P("%d\n", y.a[1]); }
