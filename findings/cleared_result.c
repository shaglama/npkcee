/* Correct C that Clang 20.1.8 gets wrong with -fzero-call-used-regs=all, at every level: it should print 6. See FINDINGS.md. */
#include <stdio.h>
__attribute__((noinline)) long double twice(long double x) { return x * 2; }
int main(void) { printf("%Lg\n", twice(3)); }
