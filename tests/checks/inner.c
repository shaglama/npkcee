// -fsanitize=function and GNU's functions inside others: called by a pointer, they're a little code on the stack, which has to say what type it is as
// other functions do, and whose surroundings aren't the program's. Neither GCC nor Clang can be asked: see DIFFERENT in tests/checks.py.
//
// options: -fsanitize=function only=npkcee
// options: -O2 -fsanitize=undefined,address only=npkcee
#include <stdio.h>
#include <stdlib.h>
#define T(n, ...) case n: { __VA_ARGS__; break; }
typedef long (*other)(long);
typedef int (*same)(int);
static volatile long sink;
static void call(int which, int n) {
  int in(int a) { return n + a; }
  long wide(long a) { return n * a; }
  void *volatile p = (void *) in, *volatile q = (void *) wide;
  switch (which) {
  T(1, sink = ((same) p)(3); sink = ((other) q)(4))
  T(2, sink = ((same) q)(3))
  }
}
int main(int argc, char **argv) {
  call(argc > 1 ? atoi(argv[1]) : 0, 5);
  puts("fine");
  return 0;
}
