#include <stdio.h>
typedef __SIZE_TYPE__ size_t;
static inline __attribute__((always_inline)) int abs(int v) { return __builtin_abs(v); }
static long labs(long v) { return __builtin_labs(v); }
long long llabs(long long v) { return __builtin_llabs(v); }
static double fabs(double v) { return __builtin_fabs(v); }
static float fabsf(float v) { return __builtin_fabsf(v); }
static double copysign(double v, double w) { return __builtin_copysign(v, w); }
int ffs(int v) { return __builtin_ffs(v); }
// What's always put into its callers leaves its name to another function.
void *wrapped(void *d, const void *s, size_t n) __asm__("memcpy");
static inline __attribute__((always_inline)) void *memcpy(void *d, const void *s, size_t n) { char *p = d; const char *q = s; while (n--) *p++ = *q++; return d; }
void *wrapped(void *d, const void *s, size_t n) { return memcpy(d, s, n); }
int main(void)
{
    volatile int a = -5;
    volatile double d = -2.5;
    char b[8];
    memcpy(b, "abcd", 5);
    void *(*volatile p)(void *, const void *, size_t) = wrapped;
    p(b + 1, "xy", 2);
    printf("%d %ld %lld %g %g %g %d %s\n", abs(a), labs(a), llabs(a), fabs(d), fabsf(d), copysign(3, d), ffs(8 - 5 - a), b);
}
