// What compares two __float128 and what asks of which kind one is, with the "invalid" that it raises: only `<` and its like do for what's no number, and not
// isless and its like, nor the rest. The answers are GCC's.
#include <stdio.h>
#include <fenv.h>

volatile _Float128 a = 1, b = 2, n;
volatile int r[20];

int main(void)
{
    n = __builtin_nanf128(""); 
#define T(k, e) feclearexcept(FE_ALL_EXCEPT); r[k] = (e); printf(#e " %d %d\n", r[k], !!fetestexcept(FE_INVALID));
    T(0, a < b)
    T(1, a > b)
    T(2, a <= b)
    T(3, a >= b)
    T(4, a == b)
    T(5, a != b)
    T(6, a < n)
    T(7, a == n)
    T(8, a != n)
    T(9, n >= a)
    T(0, __builtin_isless(a, b))
    T(0, __builtin_isless(a, n))
    T(0, __builtin_isless(n, a))
    T(0, __builtin_isless(b, a))
    T(0, __builtin_isgreater(a, b))
    T(0, __builtin_isgreater(a, n))
    T(0, __builtin_isgreater(n, a))
    T(0, __builtin_isgreater(b, a))
    T(0, __builtin_islessequal(a, b))
    T(0, __builtin_islessequal(a, n))
    T(0, __builtin_islessequal(n, a))
    T(0, __builtin_islessequal(b, a))
    T(0, __builtin_islessequal(a, a))
    T(0, __builtin_isgreaterequal(a, b))
    T(0, __builtin_isgreaterequal(a, n))
    T(0, __builtin_isgreaterequal(n, a))
    T(0, __builtin_isgreaterequal(b, a))
    T(0, __builtin_isgreaterequal(a, a))
    T(0, __builtin_islessgreater(a, b))
    T(0, __builtin_islessgreater(a, n))
    T(0, __builtin_islessgreater(n, a))
    T(0, __builtin_islessgreater(b, a))
    T(0, __builtin_islessgreater(a, a))
    T(0, __builtin_isunordered(a, b))
    T(0, __builtin_isunordered(a, n))
    T(0, __builtin_isfinite(a))
    T(0, __builtin_isfinite(n))
    T(0, __builtin_isnormal(a))
    T(0, __builtin_isnormal(n))
    T(0, __builtin_isinf(a))
    T(0, __builtin_isinf(n))
    T(0, __builtin_isinf_sign(n))
    T(0, __builtin_isinf_sign(-1/(a-a)))
    T(0, __builtin_isnan(n))
    T(0, __builtin_isnan(a))
    T(0, __builtin_fpclassify(0, 1, 2, 3, 4, a))
    T(0, __builtin_fpclassify(0, 1, 2, 3, 4, n))
    T(0, __builtin_fpclassify(0, 1, 2, 3, 4, a - a))
    T(0, __builtin_fpclassify(0, 1, 2, 3, 4, 0x1p-16390F128 * a))
    T(0, __builtin_fpclassify(0, 1, 2, 3, 4, a / (a - a)))
    T(0, __builtin_signbit(n))
    T(0, __builtin_signbit(-a) != 0)
    T(0, __builtin_iseqsig(a, n))
    T(0, __builtin_iseqsig(a, a))
    T(0, __builtin_iseqsig(a, b))
    return 0;
}
