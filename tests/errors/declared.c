/* npkcee: -std=gnu17 -Wall -Wextra -Wmissing-prototypes -Wmissing-declarations -Wstrict-prototypes -Wredundant-decls -Wnested-externs -Wshadow -Wdeclaration-after-statement -Wvla -Wwrite-strings -Wpointer-arith -Wcast-qual -Wcast-align=strict -Wbad-function-cast -Wold-style-definition */
// Declarations, initializers, pointers, casts and what memset and its like are given.
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
struct S { int a, b; }; struct T { struct S s; int c; int d[2]; }; struct N { int x; struct S s[2]; char *n; };
struct S i1 = {1}; struct S i2 = {.a = 1}; struct S i3 = {0}; struct S i4 = {}; struct T i5 = {{1, 2}}; struct T i6 = {1, 2, 3}; struct T i7 = {{1}, 2, {3}}; struct S i8[2] = {{1, 2}}; struct S i9[2] = {1, 2, 3, 4}; int i10[2][2] = {1, 2, 3, 4}; //~ warning TYP-271 TYP-271 TYP-273 TYP-271 TYP-271 TYP-273 TYP-273
struct T i11 = {0}; int i12[2][2] = {0}; struct N i13 = {1, 2, 3}; struct N i14 = {0, {{0}}}; struct S i15 = {.a = 1, 2}; struct T i16 = {.s = {1}}; struct T i17 = {.c = 1, 2}; struct S i18[] = {{1}, {2, 3}}; //~ warning TYP-273 TYP-271 TYP-271 TYP-271 TYP-273 TYP-271
int o1[3] = {1, 2, [1] = 3}; struct S o2 = {.a = 1, .a = 2}; struct S o3 = {1, 2, .a = 3}; int o4[4] = {[0 ... 3] = 1, [2] = 2}; struct T o5 = {.s = {1, 2}, .s.a = 3}; //~ warning TYP-272 TYP-272 TYP-272 TYP-272 TYP-272
int sp1(); int sp2() { return 1; } int sp3(void); void sp4(int (*f)()); int (*sp5)(); struct { int (*m)(); } sp6; typedef int sp7(); //~ warning TYP-278 TYP-285 TYP-285 TYP-275 TYP-285 TYP-285 TYP-285 TYP-285
int mp1(void) { return 1; } int mp2(int a) { return a; } static int mp3(void) { return 1; } int sp3(void) { return 1; } inline int mp4(void) { return 1; } extern int rd1; extern int rd1; int rd2(void); int rd2(void); int rd3; int rd3; //~ warning TYP-275 TYP-275 TYP-277 TYP-277 TYP-277
void ne(void) { extern int ne1; int ne2(void); ne2(); ne1++; } //~ warning TYP-275 TYP-279 TYP-279
int sh1; int sh2(int); void sh(int p, int sh2) { int p2 = 1; { int p2 = 2; int sh1 = 3; p2++; sh1++; } int q = p + p2 + sh2; { int p = q; p++; } for (int q = 0; q < 1; q++) ; int printf = 1; printf++; } //~ warning TYP-275 TYP-274 TYP-274 TYP-281 TYP-274 TYP-274 TYP-281
void das(int n) { n++; int m = n; m++; int v[n]; v[0] = m; v[0]++; n = v[0]; } //~ warning TYP-275 TYP-281 TYP-281 TYP-280
const int iq1(void); volatile int iq2(void) { return 1; } const char *iq3(void); const void iq4(void); int *const iq5(void); typedef const int ci; ci iq6(void); int iq7(const int, int *const p); void iq8(void) { int x = (const int)3; (void)x; } //~ warning TYP-284 TYP-284 TYP-275 TYP-284 TYP-284 TYP-284 TYP-275
int static osd1; const static int osd2 = 1; int extern osd3; int typedef osd4; const const int dds1 = 1; int const const dds2 = 1; typedef const int cint; const cint dds3 = 1; volatile const volatile int dds4; //~ warning TYP-282 TYP-282 TYP-282 TYP-282 TYP-283 TYP-283 TYP-283
mpt(a, b) int a; { return a; } //~ error SYN-015 SYN-015 warning TYP-275 TYP-278
long long ll1 = 1LL; char *ws1 = "abc"; const char *ws2 = "abc"; void ws(char *p) { ws("abc"); p = "x"; ws(p); }  //~ warning TYP-003 TYP-275 TYP-003 TYP-003
int main(int argc, char *argv) { return argc + !argv; } //~ warning TYP-276
void ps(unsigned char *u, signed char *s, char *c, unsigned *ui, int *i) { c = u; s = c; ui = i; i = ui; strlen(u); (void)c; (void)s; (void)ui; (void)i; } //~ warning TYP-275 TYP-293 TYP-293 TYP-293 TYP-293 TYP-293 TYP-223
void pa(void *v, void (*f)(void)) { v++; v = v + 1; (void)sizeof(void); (void)sizeof(*v); (void)sizeof(f); (void)(v - v); f++; (void)sizeof(*f); v += 2; } //~ warning TYP-275 TYP-290 TYP-290 TYP-290 TYP-290 TYP-290 TYP-290 TYP-290 TYP-290
void cq(const char *c, const int *i, volatile int *v, char **cc) { char *p = (char *)c; int *q = (int *)i; int *r = (int *)v; const char **d = (const char **)cc; (void)p; (void)q; (void)r; (void)d; } //~ warning TYP-275 TYP-295 TYP-295 TYP-295 TYP-295
void ca(char *c, short *s) { int *i = (int *)c; int *j = (int *)s; char *k = (char *)i; (void)i; (void)j; (void)k; } //~ warning TYP-275 TYP-296 TYP-296
void bfc(void) { void *p = (void *)strlen("a"); (void)p; int d = (int)atof("1"); (void)d; } //~ warning TYP-275 TYP-294 TYP-281 TYP-294
void cs(int *a, char c, unsigned char uc, signed char sc) { a[c] = 1; a[uc] = 1; a[sc] = 1; a['a'] = 1; c[a] = 1; a[+c] = 1; } //~ warning TYP-275 TYP-298
void sz(int a[10], int *p, int n) { int b[10]; char buf[20]; (void)sizeof(a); (void)(sizeof(p) / sizeof(p[0])); (void)(sizeof(b) / sizeof(p)); (void)(sizeof(b) / sizeof(char)); (void)(sizeof(p) / sizeof(*p)); (void)(sizeof(buf) / sizeof(int)); //~ warning TYP-275 TYP-291 TYP-292 TYP-292 TYP-292 TYP-292
  memset(p, 0, sizeof(p)); memset(buf, sizeof buf, 0); memset(b, 0, 10); memset(p, n, 0); memcpy(p, b, sizeof(p)); memset(&p, 0, sizeof(&p)); strncpy(buf, "abcdef", sizeof("abcdef")); memset(buf, 0, sizeof(buf)); memset(b, 1, 10); memcpy(&b, p, sizeof(&b)); } //~ warning TYP-300 TYP-301 TYP-301 TYP-301 TYP-300 TYP-300 TYP-301 TYP-300
int *rl1(void) { int x = 1; return &x; } char *rl2(void) { char b[3] = "ab"; return b; } int *rl3(int p) { return &p; } int *rl4(void) { static int s; return &s; } int *rl5(int c) { int x[2]; return c ? &x[1] : 0; } struct S *rl6(void) { return &(struct S){1, 2}; } int *rl7(void) { int x; int *p = &x; return p; } //~ warning TYP-275 TYP-307 TYP-275 TYP-307 TYP-275 TYP-307 TYP-275 TYP-275 TYP-307 TYP-275 TYP-307 TYP-275
int main2(void) { abs(1.5); abs(3u); labs(3); long l = 1; abs(l); fabs(1); return 0; } //~ warning TYP-223 TYP-223 TYP-223 TYP-223 TYP-223 TYP-275 TYP-281 TYP-303 error TYP-100
int last = ; //~ error SYN-032
