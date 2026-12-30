// What -fsanitize=function finds: a function called by a pointer to another type. See tests/checks.py.
//
// options: -fsanitize=function only=clang
// options: -O2 -fsanitize=undefined -fno-sanitize-recover=function only=clang
#include <stdio.h>
#include <stdlib.h>
struct S { int a; }; struct Other { int a; }; typedef int number;
int one(int x) { return x; }
void none(void) { }
long both(struct S *p, unsigned x) { return p->a + x; }
int many(const char *f, ...) { return f[0]; }
static int list(int a[3]) { return a[0]; }
static double real(double d, float f, long double l) { return d + f + (double) l; }
static struct S whole(struct S s, int n) { s.a += n; return s; }
int by_name(int (*f)(int), int x) { return f(x); }
#define CALL(T, f, ...) ((T) (void *) (f))(__VA_ARGS__)
#define T(n, ...) case n: { __VA_ARGS__; break; }
volatile long sink;
int main(int argc, char **argv) {
  struct S s = { 1 }; int a[3] = { 7 };
  void *volatile p1 = (void *) one, *volatile p2 = (void *) none, *volatile p3 = (void *) both, *volatile p4 = (void *) many;
  void *volatile p5 = (void *) list, *volatile p6 = (void *) real, *volatile p7 = (void *) whole, *volatile p8 = (void *) puts;
  switch (argc > 1 ? atoi(argv[1]) : 0) {
  T(1, sink = CALL(int (*)(int), p1, 1))
  T(2, sink = CALL(long (*)(int), p1, 1))
  T(3, sink = CALL(int (*)(long), p1, 1))
  T(4, sink = CALL(number (*)(const number), p1, 1))
  T(5, sink = by_name((int (*)(int)) p1, 1))
  T(6, CALL(void (*)(void), p2))
  T(7, CALL(void (*)(int), p2, 1))
  T(8, sink = CALL(long (*)(struct S *, unsigned), p3, &s, 1))
  T(9, sink = CALL(long (*)(void *, unsigned), p3, &s, 1))
  T(10, sink = CALL(long (*)(struct Other *, unsigned), p3, (struct Other *) &s, 1))
  T(11, sink = CALL(int (*)(const char *, ...), p4, "a", 1))
  T(12, sink = CALL(int (*)(const char *, int), p4, "a", 1))
  T(13, sink = CALL(int (*)(int *), p5, a))
  T(14, sink = CALL(int (*)(const int *), p5, a))
  T(15, sink = CALL(double (*)(double, float, long double), p6, 1, 2, 3))
  T(16, sink = CALL(struct S (*)(struct S, int), p7, s, 1).a)
  T(17, sink = CALL(struct S (*)(struct S), p7, s).a)
  T(18, CALL(int (*)(const char *), p8, "of the library"))
  T(19, sink = one(1))
  T(20, sink = ((long (*)(int)) one)(1))
  }
  puts("fine");
}
