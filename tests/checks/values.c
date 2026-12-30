// What -fsanitize=memory finds, which GCC doesn't have: values that nobody has given. See tests/checks.py.
//
// options: -g -fsanitize=memory
// options: -g -O1 -fsanitize=memory -fsanitize-memory-track-origins
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct s { char c; int i; }; struct b { unsigned a : 3, b : 9; };
#define T(n, ...) case n: { __VA_ARGS__; break; }
int main(int argc, char **argv) {
  volatile int a[4]; struct s x, y; x.c = 1; x.i = 2; y = x;
  switch (atoi(argv[1])) {
  T(1, for (int i = 0; i < 4; i++) a[i] = 0; if (a[2]) puts("no"); if (y.i == 2) puts("fine"))
  T(2, a[0] = 1; if (a[argc]) puts("yes"))
  T(3, int *volatile p = malloc(8); if (p[1]) puts("yes"); free(p))
  T(4, struct b *volatile q = malloc(8); q->a = 3; if (q->a == 3) puts("fine"); if (q->b == 3) puts("yes"))
  T(5, char *volatile t = malloc(9); t[0] = 'a'; if (strlen(t) == 4) puts("yes"))
  }
  return 0;
}
