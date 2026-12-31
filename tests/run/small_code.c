/* npkcee: -Os */
// A command that asks for small code, and functions that ask for something else.
#include <stdio.h>

__attribute__((optimize(0))) static int slowly(int x) { return x + 1; }
__attribute__((optimize("O0"), noinline)) static int more_slowly(int x) { return slowly(x) * 2; }
__attribute__((optimize("O3"))) static int fast(int x) { int n = 0; for (int i = 0; i < x; i++) n += more_slowly(i); return n; }
__attribute__((optimize("Oz"))) static int smallest(int x) { return fast(x) - 1; }
#pragma GCC push_options
#pragma GCC optimize("O0")
static int by_pragma(int x) { return smallest(x) + 3; }
#pragma GCC pop_options
__attribute__((cold)) static int rarely(int x) { return by_pragma(x) / 2; }

int main(void) { printf("%d %d %d\n", fast(10), rarely(20), by_pragma(5)); return 0; }
