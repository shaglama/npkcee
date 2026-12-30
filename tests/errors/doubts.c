/* npkcee: -std=gnu17 -Wall -Wextra */
// What C allows and hardly anyone means. The lines are the ones that GCC 15 has something to say of.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
int g0(int);
static int never(void) { return 1; }
static int unvar;
enum E { A, B, C };
struct S { int a, b; };
int f1(int x) { if (x) return 1; } //~ warning TYP-231
int f2(int x) { int y; return y + x; } //~ warning TYP-233
int f3(int x) { int y; if (x) y = 1; return y; } //~ warning TYP-234
int f4(enum E e) { switch (e) { case A: return 1; case B: return 2; } return 0; } //~ warning TYP-240
int f5(int x) { if (x = 3) return 1; return 0; } //~ warning TYP-221
int f6(int a, int b, int c) { if (a && b || c) return 1; return a << b + c; } //~ warning TYP-210 TYP-210
int f7(int x) { x == 3; x + 1; return x; } //~ warning TYP-223 TYP-223
int f8(void) { int unused; int set = 3; int set2; set2 = 4; return 0; } //~ warning TYP-230 TYP-230 TYP-230
void f9(int x) { if (x) ; { puts("a"); } if (x) if (x > 1) puts("b"); else puts("c"); } //~ warning TYP-237 TYP-238
void f10(long l, unsigned u, char *p, void *v, size_t z) { //~ warning TYP-230
  printf("%d\n", l); printf("%s\n"); printf("%d\n", 1, 2); printf("%u %x %ld\n", 1, -1, 1); printf("%p\n", p); //~ warning TYP-251 TYP-250 TYP-262 TYP-251
  printf("%s\n", 3); printf("%lu\n", z); printf("%y\n", 3); printf(p); printf("%d\n", 1.0); printf("%f\n", 3); printf("%.*s\n", l, p); //~ warning TYP-251 TYP-255 TYP-262 TYP-263 TYP-251 TYP-251 TYP-251
  scanf("%d", &l); scanf("%s", v); scanf("%f", (double*)v); printf("%hhd %hd\n", 1, 2); printf("%"); printf(""); //~ warning TYP-251 TYP-251 TYP-251 TYP-254 TYP-259
}
int f11(void) { int a[4]; a[7] = 1; return a[4]; } //~ warning TYP-320 TYP-320
int f12(void) { char c = 300; unsigned char u = 256; short s = 70000; signed char k = 200; unsigned z = -1; return c + u + s + k + z; } //~ warning TYP-225 TYP-225 TYP-225
int f13(int x) { switch (x) { case 1: x = 2; case 2: return 3; default: ; } return x; } //~ warning TYP-232
int f14(int x, unsigned y) { if (x < y) return 1; if (y < 0) return 2; if (y >= 0) return 3; return 0; } //~ warning TYP-216 TYP-215 TYP-215
void f15(int unusedp) { } //~ warning TYP-230
struct S g16 = { 1 }; //~ warning TYP-271
int f17() { return 1; }
void f18(void) { lab: ; } //~ warning TYP-230
int f19(int x) { return x == 1 ? x = 2 : 3, x; }
void f20(char *p) { if (p == "abc") puts(p); memset(p, 0, sizeof(p)); strncpy(p, "abc", 3); } //~ warning TYP-218 TYP-300 TYP-390
int f21(int x) { if (x) //~ warning TYP-236
    return 1;
    x++;
    if (x) x++; x--; //~ warning TYP-236
  return x; }
int f22(int i) { i = i++ + 1; return i + i++; } //~ warning TYP-299 TYP-299
char f23(void) { char *p = "abc"; return *p; }
int *f24(void) { int x = 1; return &x; } //~ warning TYP-307
void f25(void) { int a[3] = {1,2,3,4}; char s[2] = "abc"; (void)a; (void)s; } //~ warning TYP-121 TYP-120
int f26(int x) { return !x == 3; } //~ warning TYP-212 TYP-214
int f27(int x) { if (x == 1 && x == 2) return 1; if (x != 1 || x != 2) return 3; return x & 1 == 0; } //~ warning TYP-210
int f28(float f) { return f == 0.1; }
void f29(void *p) { p++; free(p); int *q = malloc(3); *q = 1; } //~ warning TYP-306 TYP-320
int f30(int a) { int a2 = a; { int a = 3; a2 += a; } return a2; }
void f31(int a[10]) { printf("%zu\n", sizeof a); } //~ warning TYP-291
int f32(int *p) { return *p++; }
void f33(int *p) { *p++; } //~ warning TYP-224
int f34(int x) { return x < 3 < 4; } //~ warning TYP-211 TYP-214
int f35(int x) { if (x) { } else ; for (int i = 0; i < 3; i++); return x / 0; } //~ warning TYP-237 TYP-010
int f36(void) { return 1; return 2; }
int main(void) { return 0; /* /* */ } //~ warning LEX-060
void a1(int a, int b) { if (a) if (b) g0(1); else g0(2); } //~ warning TYP-238
void a2(int a, int b) {
  if (a) //~ warning TYP-238
    if (b)
      g0(1);
    else
      g0(2);
}
void a3(int a, int b) {
  if (a) //~ warning TYP-238
    if (b) g0(1); else g0(2);
  if (a) //~ warning TYP-238
    if (b)
      g0(1);
  else
    g0(2);
  if (a) //~ warning TYP-238
    for (;;)
      if (b)
        g0(1);
      else
        g0(2);
}
int last = ; //~ error SYN-032
// What the Linux kernel does, and means.
int as_meant(int x, unsigned y, _Bool b, int *p) {
  int n = x * 100 ?: 3;
  n += (x << 2) ?: 4;
  n += (x ? 2 : 3) ?: 4;
  p = &x ?: p; //~ warning TYP-218
  n += !!x == n;
  n += !!(y & 4) != n;
  n += !b != n;
  n += !x == n; //~ warning TYP-212
  n += !!!x == n; //~ warning TYP-212
  switch (x) { case 0xCDEF0123: return 1; case 4294967295u: return 2; }
  switch (x) { case 0x1CDEF0123: return 1; } //~ warning TYP-225
  return n;
}
