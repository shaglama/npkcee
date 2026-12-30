// What -fsanitize=address finds: see tests/checks.py.
//
// options: -g -fsanitize=address
// options: -g -O1 -fsanitize=address
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int glob[10]; static char little[3] = "ab"; int *volatile keep; volatile int zero;
#define N __attribute__((noinline))
N void heap(int i) { int *volatile p = malloc(40); p[i] = 1; free(p); }
N void gone(void) { int *volatile p = malloc(40); free(p); *p = 1; }
N int stack(int i) { int a[10]; memset(a, 0, sizeof a); keep = a; return a[i]; }
N int global(int i) { return glob[i]; }
N int letter(int i) { return little[i]; }
N int block(void) { int *p; { int x = zero + 3; p = &x; keep = p; } return *p; }
N int varying(int n) { char v[n]; memset(v, 1, n); return v[n + zero]; }
N void leaks(void) { keep = malloc(77); keep = 0; }
N int round(int n) { int r = 0; again: { int y = n; if (n > 0) { n--; keep = &y; goto again; } r = y; } return r + *keep; }
N int by_case(int n) { switch (n) { int in; case 1: in = 4; keep = &in; return *keep; } return 0; }
N int loops(void) { int s = 0; for (int i = 0; i < 9; i++) { int a[3] = { i, i, i }; keep = a; if (i == 7) break; if (i & 1) continue; s += keep[i % 3]; } return s; }
N int late(void) { for (int i = 0; i < 2; i++) { int a = i; keep = &a; } return *keep; }
N int value(void) { return ({ int a[2] = { 5, zero }; keep = a; keep[1]; }); }
N int ends(void) { keep = 0; { int a = 3; keep = &a; if (*keep) return *keep + *keep; } return 0; }
struct f { int a : 3; int b : 7; char c; } *volatile fp;
N int bits(void) { fp = malloc(1); fp->a = 1; int r = fp->a; fp->b = 3; free(fp); return r; }
int main(int argc, char **argv) {
#define T(n, ...) case n: { __VA_ARGS__; break; }
  switch (atoi(argv[1])) {
  T(1, heap(10)) T(2, gone()) T(3, return stack(10)) T(4, return global(10)) T(5, return letter(3)) T(6, return block() & 0) T(7, return varying(5) & 0)
  T(8, leaks()) T(9, return round(2) & 0) T(10, heap(9); stack(9); global(9); puts("fine")) T(11, by_case(1); loops(); value(); ends(); puts("fine"))
  T(12, return late() & 0) T(13, bits()) T(14, heap(-1)) T(15, return stack(-1) & 0)
  }
  return 0;
}
