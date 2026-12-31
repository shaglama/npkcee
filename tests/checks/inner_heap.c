// The same as inner.c with that code in a page of its own, by libgcc: nothing is before it that could be looked at.
//
// options: -fsanitize=function -ftrampoline-impl=heap only=npkcee
// options: -O2 -fsanitize=undefined,address -ftrampoline-impl=heap only=npkcee
#include <stdio.h>
#define T(n, ...) __VA_ARGS__
static volatile long sink;
static void call(int n) {
  int in(int a) { return n + a; }
  int (*volatile p)(int) = in;
  T(1, sink = p(3);)
}
int main(void) {
  call(5);
  puts("fine");
  return 0;
}
