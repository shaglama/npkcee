// The digits of a NaN: written down, wrong, and only known when the program runs. The library's functions read those.
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SHOW(type, e) do { type v = (e); unsigned long w[2] = { 0 }; memcpy(w, &v, _Generic(v, long double: 10, default: sizeof v)); printf("%lx %lx  %s\n", w[1], w[0], #e); } while (0)

static const char *volatile later = "0x123";

int main(void) {
    const char *s = later;
    static const char number[] = "77";
    int i = 0;
    SHOW(double, __builtin_nan(s));
    SHOW(float, __builtin_nanf(s));
    SHOW(long double, __builtin_nanl(s));
    SHOW(_Float128, __builtin_nanf128(s));
    SHOW(double, __builtin_nan(number));
    SHOW(double, __builtin_nan((i++, "0x55")));
    SHOW(double, __builtin_nan(i ? "1" : "2"));
    SHOW(double, __builtin_nan("abc"));
    SHOW(double, __builtin_nan("0x12z"));
    SHOW(double, __builtin_nan("089"));
    SHOW(double, __builtin_nan("12a"));
    SHOW(double, __builtin_nan(""));
    SHOW(double, __builtin_nan("017"));
    SHOW(double, __builtin_nan("0XfF"));
    SHOW(double, __builtin_nan("0x"));
    SHOW(double, __builtin_nans("0x55"));
    SHOW(double, __builtin_nans(""));
    SHOW(float, __builtin_nansf("0x7fffff"));
    SHOW(double, nan("0x77"));
    static const double early = __builtin_nan("0x99");
    SHOW(double, early);
    printf("%d\n", i);
    return 0;
}
