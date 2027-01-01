/* npkcee: -w */
// An alias of an `ifunc` is that function, and not the one that says which one it is.
#include <stdio.h>
static int one(int a) { return a + 1; }
static int two(int a) { return a + 2; }
static int which = 1;
static int (*choose(void))(int) { return which ? two : one; }
int f(int) __attribute__((ifunc("choose")));
extern int g(int) __attribute__((alias("f")));
extern __typeof(f) h __attribute__((alias("g"), visibility("hidden")));
static __typeof(f) i __attribute__((alias("f")));
extern __typeof(f) w __attribute__((weak, alias("f")));
int (*p)(int) = g; static int (*const q)(int) = h;
int main(void) { printf("%d %d %d %d %d %d %d\n", f(1), g(1), h(1), i(1), w(1), p(1), q(1)); }
