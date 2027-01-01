// A built-in function can be called through brackets, and where _Generic or __builtin_choose_expr chooses it.
#include <alloca.h>
#include <stdarg.h>
#include <stdio.h>
#define ONES(x) _Generic((x), unsigned: __builtin_popcount, unsigned long: __builtin_popcountl, default: (__builtin_popcountll))(x)
#define ADD(x, y, in, out) (_Generic((x), unsigned: __builtin_addc, unsigned long: __builtin_addcl, unsigned long long: __builtin_addcll))((x), (y), (in), (out))
#define SIZE(x) (_Generic((x), float: __builtin_fabsf, double: __builtin_fabs, int: __builtin_abs, long double: __builtin_fabsl)(x))
#define PICK(c) __builtin_choose_expr(c, __builtin_ctz, (__builtin_clz))
static double kept = SIZE(-2.5);
static int ones[ONES(7u)] = { ONES(255ul), (__extension__ ((__builtin_bswap32)))(0x01000000) };
enum { FOUR = ((__builtin_popcount))(15), LAST = _Generic(0, int: _Generic(0L, long: __builtin_ctz, int: 7), default: __builtin_puts)(8) };
static int sum(int n, ...) { va_list a; (__builtin_va_start)(a, n); int s = 0; while (n--) s += __builtin_va_arg(a, int); _Generic(n, int: __builtin_va_end)(a); return s; }
static int calls;
static int once(void) { return ++calls; }
int main(void)
{
    unsigned o; unsigned long p; unsigned a = ADD(0xffffffffu, 1u, 1u, &o); unsigned long b = ADD(~0ul, 1ul, 0ul, &p);
    printf("%u %u %lu %lu\n", a, o, b, p);
    printf("%g %d %zu %d %d\n", kept, ones[0], sizeof ones / sizeof *ones, FOUR, LAST);
    printf("%d %d %d %d\n", ones[1], PICK(1)(8), PICK(0)(1), sum(3, 1, 2, 3));
    int i = 5, was = _Generic(&i, int *: __atomic_fetch_add, long *: __sync_fetch_and_add)(&i, 3, __ATOMIC_SEQ_CST); printf("%d %d\n", was, i);
    int r, over = _Generic(i, int: __builtin_mul_overflow, long: __builtin_add_overflow)(i, 1 << 29, &r); printf("%d %d\n", over, r);
    char *t = (alloca)(20), *u = ((__builtin_alloca))(20); (__builtin_strcpy)(t, "chosen"); _Generic(1, int: __builtin_memcpy, default: __builtin_memmove)(u, t, 7); printf("%s %s %zu\n", t, u, (__builtin_strlen)(u));
    printf("%d %d %d\n", _Generic(i, int: __builtin_constant_p, default: 0)(i++ * 0 + 3) >= 0, i, (__builtin_expect)(once(), 1) + calls > 1);
    void *(*copy)(void *, const void *, __SIZE_TYPE__) = (__builtin_memcpy), *(*other)(void *, const void *, __SIZE_TYPE__) = _Generic(1, int: __builtin_memmove, long: __builtin_popcount); copy(t, "CH", 2); other(u, "ab", 2); printf("%s %s\n", t, u);
    printf("%g %g %Lg\n", SIZE(-3.5f), (double)SIZE(-4), SIZE(-1.25L));
}
