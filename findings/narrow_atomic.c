/* What Clang 20.1.8 makes of `a >>= 1`, `a /= 3` and `a %= 7` when `a` is an _Atomic signed char or short: it takes -9 for 247 or 65527. And an _Atomic int
   that's divided by an unsigned long long is divided as if both were unsigned int. This prints "-5 -3 -2" twice and then "-5 0" with GCC and npkcee, and
   "123 82 2", "32763 21842 0" and "2147483643 2" with Clang, at every level. See FINDINGS.md. */
#include <stdio.h>
#define TRY(type) { volatile int m = -9; _Atomic(type) a = m, b = m, c = m; a >>= 1; b /= 3; c %= 7; printf("%d %d %d\n", a, b, c); }
int main(void) {
    TRY(signed char)
    TRY(short)
    volatile int m = -9;
    _Atomic(int) a = m, b = m;
    a /= 2ULL;
    b %= 7ULL;
    printf("%d %d\n", a, b);
}
