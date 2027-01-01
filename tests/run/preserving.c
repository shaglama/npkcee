// Functions that keep no registers for who calls them, or most of them, and a chain of them by `musttail`.
#pragma GCC diagnostic ignored "-Wattributes"
#include <stdio.h>
#include <stdarg.h>
#define NONE __attribute__((preserve_none))
#define MOST __attribute__((preserve_most))
#define ALL __attribute__((__preserve_all__))

typedef NONE long handler(const unsigned char *at, long *stack, long a, long b, long c, double d, void *table);
#define HANDLER(NAME) static NONE __attribute__((noinline)) long NAME(const unsigned char *at, long *stack, long a, long b, long c, double d, void *table)
#define NEXT __attribute__((musttail)) return ((handler **)table)[*at](at + 1, stack, a, b, c, d, table)
HANDLER(push) { *stack++ = *at++; NEXT; }
HANDLER(add) { stack--; stack[-1] += stack[0]; a++; NEXT; }
HANDLER(mul) { stack--; stack[-1] *= stack[0]; b += 2; d *= 1.5; NEXT; }
HANDLER(stop) { return stack[-1] * 1000000 + a * 10000 + b * 100 + c + (long)d; }

struct big { long a[5]; };
struct two { long a; double b; };
NONE __attribute__((noinline)) struct big bigger(struct big b, int i) { b.a[i]++; return b; }
NONE __attribute__((noinline)) struct two other(struct two t, long a, long b, long c, long d, long e, long f, float g) { t.a += a + b + c + d + e + f; t.b += g; return t; }
// The last struct finds no registers left for it, and the vector and the number of 80 bits never have one.
typedef int wide __attribute__((vector_size(32)));
NONE __attribute__((noinline)) struct big late(long a, long b, long c, long d, long e, struct two t, struct big g, struct two u, wide w, long double l) {
    t.a++; u.a += 2; g.a[0] += t.a + u.a + w[7] + (long)l; w[7] = 0; l = 0; g.a[1] = a + b + c + d + e; return g;
}
MOST __attribute__((noinline)) int sum(int n, ...) { va_list ap; int s = 0; va_start(ap, n); while (n--) s += va_arg(ap, int); va_end(ap); return s; }
MOST __attribute__((noinline)) long most(long a, long b) { return a * b; }
ALL __attribute__((noinline)) double all(double a, long b) { return a * b; }
int plain(int a) { return a + 1; }

int main(void) {
    static handler *table[] = { stop, push, add, mul };
    const unsigned char code[] = { 1, 7, 1, 3, 2, 1, 5, 3, 0 };
    long stack[8];
    register long kept = 11;
    printf("%ld\n", table[code[0]](code + 1, stack, 0, 0, 3, 2.0, table));
    struct big b = bigger((struct big) { { 1, 2, 3, 4, 5 } }, 3);
    struct two t = other((struct two) { 1, 0.5 }, 1, 2, 3, 4, 5, 6, 0.25f);
    printf("%ld %ld %g\n", b.a[3], t.a, t.b);
    wide w = { 0, 0, 0, 0, 0, 0, 0, 9 };
    long double l = 2.5L;
    struct big g = late(1, 2, 3, 4, 5, t, b, t, w, l);
    printf("%ld %ld %ld %ld %ld %d %g\n", g.a[0], g.a[1], g.a[4], t.a, b.a[0], w[7], (double)l);
    printf("%d %ld %g\n", sum(8, 1, 2, 3, 4, 5, 6, 7, 8), most(kept, 3), all(1.5, kept));
    MOST int (*odd)(int, ...) = sum;
    MOST long (*p)(long, long) = most;
    printf("%d %ld %d %ld\n", odd(2, 20, 22), p(6, 7), plain((int)kept), kept);
    return 0;
}
