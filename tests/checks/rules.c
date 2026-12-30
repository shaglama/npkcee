// What -fsanitize=undefined finds: each case does one thing that C gives no meaning, or one that looks like it. See tests/checks.py.
//
// options: -fsanitize=undefined,float-cast-overflow -fno-sanitize=function
// options: -O2 -fsanitize=undefined,float-cast-overflow,float-divide-by-zero -fno-sanitize=function
// options: -O1 -std=c99 -D_GNU_SOURCE -fsanitize=undefined -fno-sanitize=function -fno-sanitize-recover=all
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
struct S { int a; long b; char c[4]; struct { int d; } e; };
struct F { int n; char t[]; };
struct C { int n; short v[] __attribute__((counted_by(n))); };
volatile int one = 1, zero, big = INT_MAX, small = INT_MIN, m1 = -1, i40 = 40;
volatile unsigned u40 = 40; volatile long lbig = LONG_MAX; volatile unsigned long ul = ~0ul;
volatile double dbig = 1e30, dneg = -1.5, dnan; volatile float f300 = 300.f; volatile long double ldneg = -2147483649.0L;
volatile signed char scm = -128; volatile short sh = 3; volatile __int128 hug = ((__int128)1 << 126);
int arr[4], mat[2][3];
void takes(int *p, int *q) __attribute__((nonnull(2)));
void takes(int *p, int *q) { puts("takes"); }
int *gives(int *p) __attribute__((returns_nonnull));
int *gives(int *p) { return p; }
#define T(n, ...) case n: { __VA_ARGS__; break; }
long sink; void *volatile np; void *volatile vp;
int main(int argc, char **argv) {
  int i = zero, j = one; int *p = np; struct S *s = np; struct S obj = { 0 };
  char buf[40] __attribute__((aligned(16))) = { 0 }; int loc[5] = { 0 };
  vp = &obj;
  switch (argc > 1 ? atoi(argv[1]) : 0) {
  T(1, sink = big + one)
  T(2, sink = small - one)
  T(3, sink = big * 2)
  T(4, sink = lbig + 1)
  T(5, sink = -small)
  T(6, sink = j / i)
  T(7, sink = small / m1)
  T(8, sink = small % m1)
  T(9, sink = one << i40)
  T(10, sink = one << m1)
  T(11, sink = one >> u40)
  T(12, sink = m1 << 1)
  T(13, sink = big << 1)
  T(14, sink = one << 31)
  T(15, sink = 1u << 31; puts("fine"))
  T(16, sink = arr[one + 3])
  T(17, sink = arr[m1])
  T(18, arr[one + 4] = 1)
  T(19, sink = mat[one][one + 2])
  T(20, sink = mat[one + 1][0])
  T(21, sink = loc[one * 5])
  T(22, sink = *p)
  T(23, *p = 1)
  T(24, sink = s->b)
  T(25, vp = &s->b)
  T(26, sink = *(int *)(buf + one))
  T(27, *(long *)(buf + 4) = 1)
  T(28, sink = ((struct S *)(buf + 4))->a)
  T(29, sink = (int)dbig)
  T(30, sink = (unsigned char)f300)
  T(31, sink = (unsigned)dneg)
  T(32, sink = (int)(dnan / dnan))
  T(33, char n[i]; vp = n)
  T(34, int n[m1 + zero]; vp = n)
  T(35, takes(np, np))
  T(36, gives(np))
  T(37, memcpy(buf, np, zero))
  T(38, sink = __builtin_ctz(zero))
  T(39, sink = __builtin_clzl(zero))
  T(40, __builtin_unreachable())
  T(41, buf[0] = 5; sink = *(_Bool *)buf)
  T(42, i = big; i++; sink = i)
  T(43, i = small; i--; sink = i)
  T(44, i = big; i += 5; sink = i)
  T(45, vp = (char *)vp + lbig; vp = (char *)vp + lbig)
  T(46, vp = (char *)np + one)
  T(47, vp = p + zero; puts("fine"))
  T(48, struct F *f = malloc(20); sink = (long)&f->t[10]; sink = f->t[10]; puts("fine"))
  T(49, struct C *q = malloc(40); q->n = 3; sink = q->v[one + 2])
  T(50, sink = hug + hug)
  T(51, sink = ul + 1; puts("fine"))
  T(52, sh = sh << 14; puts("fine"))
  T(53, scm--; puts("fine"))
  T(54, int w[one + 3]; w[0] = 1; sink = w[one + 3])
  T(55, sink = s->e.d)
  T(56, sink = strlen(np))
  T(57, i = 5; i <<= i40; sink = i)
  T(58, sink = abs(small))
  T(59, *(struct S *)vp = *s)
  T(60, p++; sink = (long)p)
  T(61, vp = &arr[4]; vp = arr + 4; puts("fine"))
  T(62, vp = &arr[one + 4])
  T(63, sink = 1.0 / dnan; puts("fine"))
  T(64, sink = obj.c[one + 3])
  T(65, struct S *o = &obj; sink = o->c[one + 3])
  T(66, (*p)++)
  T(67, unsigned char uc = dbig; sink = uc)
  T(68, sink = INT_MAX + 1)
  T(69, sink = one / 0)
  T(70, sink = (int)ldneg; sink = (int)-2147483648.9)
  T(71, sink = (long)-9223372036854775808.0f; puts("fine"))
  T(72, sink = ((long)big + 1 << 32))
  T(73, sink = mat[m1][1])
  T(74, sink = *(volatile char *)&arr[1]; puts("fine"))
  T(75, vp = (char *)vp - (unsigned long)vp)
  T(76, sink = (_Bool)dbig; sink = (int)-0.9; puts("fine"))
  T(77, sink = (__int128)lbig * 2; puts("fine"))
  T(78, sink = lbig * lbig)
  T(79, i = small; i /= m1; sink = i)
  T(80, unsigned char c = 200; c += 100; c <<= 1; sink = c; puts("fine"))
  T(81, sink = (s == 0 ? 7 : s->a) + (p && *p); puts("fine"))
  T(82, _Bool b = 1; b += 2; sink = b; puts("fine"))
  T(83, sink = ({ int k = big; k + one; }))
  T(84, struct S copy = *(struct S *)(buf + 1); sink = copy.a)
  }
  return 0;
}
