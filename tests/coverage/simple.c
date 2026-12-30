// The simplest of functions: see tests/coverage.py.
#include <stdio.h>
static int never(int x) { return x + 1; }
int f(int n) {
  int r = 0;
  for (int i = 0; i < n; i++) {
    if (i % 3 == 0) r += i;
    else r -= 1;
  }
  return r > 100 ? never(r) : r;
}
int main(int c, char **v) {
  switch (c) { case 1: printf("%d\n", f(10)); break; case 2: puts("two"); break; default: puts("more"); }
  return 0;
}
