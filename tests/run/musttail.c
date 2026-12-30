// The attribute `musttail`: a call that takes its caller's place on the stack. A hundred million of them would need more than there is.
#include <stdio.h>
struct pair { long a, b; }; struct large { long v[5]; }; struct mixed { double d; int i; };
long even(long n, long steps), odd(long n, long steps);
long even(long n, long steps) { if (n == 0) return steps; __attribute__((musttail)) return odd(n - 1, steps + 1); }
long odd(long n, long steps) { if (n == 0) return -steps; __attribute__((musttail)) return even(n - 1, steps + 1); }
void down(int n) { static char here[100]; { int inner[50]; inner[n % 50] = n; here[n % 100] = inner[n % 50]; } if (n) __attribute__((musttail)) return down(n - 1); }
struct pair two(long n, struct pair p) { if (n == 0) return p; struct pair next = { p.a + n, p.b ^ n }; __attribute__((musttail)) return two(n - 1, next); }
struct large five(long n, struct large *p) { if (n == 0) return *p; p->v[n % 5] += n; __attribute__((musttail)) return five(n - 1, p); }
struct mixed other(int n, struct mixed m) { if (!n) return m; m.d += 0.5; m.i ^= n; __attribute__((musttail)) return other(n - 1, m); }
typedef long step(const unsigned char *code, long value);
static step add, twice, stop, *const steps[] = { stop, add, twice };
static long next(const unsigned char *code, long value) { __attribute__((musttail)) return steps[*code](code, value); }
static long add(const unsigned char *code, long value) { __attribute__((musttail)) return next(code + 2, value + code[1]); }
static long twice(const unsigned char *code, long value) { __attribute__((musttail)) return next(code + 1, value * 2); }
static long stop(const unsigned char *code, long value) { return value; }
#if !__has_attribute(musttail)
#error it is there
#endif
int main(void) {
    printf("%ld %ld\n", even(20000001, 0), odd(20000001, 0));
    down(20000000);
    struct pair p = two(20000000, (struct pair){ 1, 2 });
    struct large l = { { 0 } }; l = five(20000000, &l);
    struct mixed m = other(20000000, (struct mixed){ 1.5, 7 });
    printf("%ld %ld, %ld %ld, %g %d\n", p.a, p.b, l.v[0], l.v[4], m.d, m.i);
    printf("%ld\n", next((const unsigned char[]){ 1, 5, 2, 2, 1, 1, 0 }, 10));
}
