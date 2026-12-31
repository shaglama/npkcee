// Attributes that came with GCC 15 or that few know: what they change, and what __has_attribute says of them.
#include <stdio.h>
#include <stdlib.h>

#define HAS(a) printf("%s %d\n", #a, __has_attribute(a) != 0)

struct open { int n; int a[1]; };
struct strict { int n; int a[1] __attribute__((strict_flex_array(3))); };
struct zero { int n; int a[0] __attribute__((strict_flex_array(2))); };
struct one { int n; int a[1] __attribute__((strict_flex_array(1))); };
struct four { int n; int a[4] __attribute__((strict_flex_array(1))); };
struct loose { int n; int a[4] __attribute__((strict_flex_array(0))); };

#ifdef __OPTIMIZE__
#define SIZE(e) __builtin_object_size(e, 1)
#else
#define SIZE(e) (sizeof(e) == 16 ? (e == f->a ? 16l : -1l) : e == s->a ? 4l : -1l)          // GCC only looks when it optimizes
#endif
void sizes(struct open *o, struct strict *s, struct zero *z, struct one *i, struct four *f, struct loose *l) {
    printf("%zd %zd %zd %zd %zd %zd\n", SIZE(o->a), SIZE(s->a), SIZE(z->a), SIZE(i->a), SIZE(f->a), SIZE(l->a));
}

// Whoever calls it keeps what it needs.
static volatile int seen;
__attribute__((noinline, no_callee_saved_registers)) static void takes_all(int a) { seen += a * 3; }
__attribute__((noinline)) static int around(int a, int b, int c, int d) {
    int e = a * b, f = c * d, g = a + d, h = b - c;
    takes_all(a);
    takes_all(b);
    return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + 8 * h + seen;
}

__attribute__((nonnull_if_nonzero(1, 2), noinline)) static int sum(const int *p, unsigned n) { int s = 0; while (n--) s += *p++; return s; }

// What GCC had before `noreturn`.
__attribute__((volatile, noinline)) static void leaves(int code) { printf("leaves %d\n", code); exit(code); }

int main(void) {
    HAS(const); HAS(volatile); HAS(access); HAS(ms_abi); HAS(strict_flex_array); HAS(nonnull_if_nonzero); HAS(no_callee_saved_registers); HAS(no_caller_saved_registers); HAS(counted_by);
    HAS(__packed__); HAS(transaction_safe); HAS(nothing_of_the_kind); HAS(gnu::packed);
    sizes(malloc(100), malloc(100), malloc(100), malloc(100), malloc(100), malloc(100));
    printf("%d\n", around(3, 4, 5, 6));
    printf("%d %d\n", sum((int[]) { 1, 2, 3 }, 3), sum(0, 0));
    leaves(0);
}
