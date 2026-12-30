// What's fine in C, but not always meant: -fsanitize=unsigned-integer-overflow, which only Clang has, and bounds-strict, which only GCC has. See tests/checks.py.
//
// options: -fsanitize=unsigned-integer-overflow only=clang
// options: -O2 -fsanitize=bounds-strict only=gcc
// options: -O2 -fsanitize=bounds
// options: -O2 -fsanitize=undefined -fno-sanitize=shift,function -fstrict-flex-arrays=2
#include <stdio.h>
#include <stdlib.h>
volatile unsigned big = ~0u, one = 1, zero; volatile unsigned long lbig = ~0ul; long sink; volatile unsigned char uc = 255;
struct E { int n; int last[4]; }; struct G { int n; int last[1]; }; struct H { int n; int last[0]; }; struct I { struct E e; int more; };
#define T(n, ...) case n: { __VA_ARGS__; break; }
int main(int argc, char **argv) {
  struct E *e = calloc(1, 200); struct G *g = calloc(1, 200); struct H *h = calloc(1, 200); struct I *in = calloc(1, 200); struct E own = { 0 }; int four = one * 4;
  switch (atoi(argv[1])) {
  T(1, sink = big + one) T(2, sink = zero - one) T(3, sink = big * 2) T(4, sink = lbig + one) T(5, sink = -one; puts("fine")) T(6, uc++; puts("fine"))
  T(7, sink = big << 3; puts("fine")) T(8, unsigned k = big; k++; k--; sink = k) T(9, sink = e->last[four]; puts("fine")) T(10, sink = g->last[four]; puts("fine"))
  T(11, sink = h->last[four]; puts("fine")) T(12, sink = own.last[four]; puts("fine")) T(13, sink = in->e.last[four]; puts("fine")) T(14, sink = g->last[0]; puts("fine"))
  }
  return 0;
}
