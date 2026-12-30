/* npkcee: -std=gnu17 -lquadmath */
/* GCC's library for __float128, and what's built in for it. */
#include <float.h>
#include <quadmath.h>
#include <stdio.h>

static void show(const char *what, __float128 v)
{
    char text[128];
    quadmath_snprintf(text, sizeof text, "%.33Qg", v);
    printf("%s %s\n", what, text);
}

int main(void)
{
    show("root", sqrtq(2));
    show("pi", 4 * atanq(1) - M_PIq);
    show("e", expq(1));
    show("power", powq(1.5Q, 100));
    show("read", strtoflt128("3.14159265358979323846264338327950288", 0));
    __complex128 z = 3.0Q + 4.0Qi;
    show("size", cabsq(z));
    show("part", cimagq(csqrtq(z)));
    show("largest", FLT128_MAX);
    show("smallest", FLT128_DENORM_MIN);
    int n;
    show("frexp", frexpq(1e100Q, &n));
    printf("%d %d %d\n", n, isnanq(nanq("")), isinfq(-HUGE_VALQ));
    show("abs", __builtin_fabsq(-5.5Q));
    show("signed", __builtin_copysignq(1, -2.0Q));
    printf("%d %d %.3f\n", __FLT16_MANT_DIG__, (int)__SIZEOF_FLOAT128__, (double)__FLT16_MAX__);
    return 0;
}
