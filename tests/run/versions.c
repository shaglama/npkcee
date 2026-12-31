/* npkcee: -Wall */
// Functions that are there once for each kind of processor, by `target_clones`. Whichever is chosen, what comes of it is the same, and what's `static` in them is there once.
#include <stdio.h>
#include <string.h>
#define CLONES __attribute__((target_clones("default", "avx512f", "avx2", "arch=haswell", "arch=x86-64-v2")))
extern CLONES double dot(const double *a, const double *b, int n);
double dot(const double *a, const double *b, int n) {
    static int calls;
    calls++;
    double s = calls * 1000;
    for (int i = 0; i < n; i++) s += a[i] * b[i];
    return n > 10 ? s + dot(a, b, 3) : s;
}
__attribute__((target_clones("avx2,default"), noinline)) static int fibonacci(int n) { return n < 2 ? n : fibonacci(n - 1) + fibonacci(n - 2); }
CLONES int jumps(int n) {
    static void *const where[] = { &&one, &&two };
    goto *where[n & 1];
one: return 1;
two: return 2;
}
struct pair { long a; double b; };
CLONES struct pair both(const char *s, ...) { struct pair p = { strlen(s), 1.5 }; return p; }
int main(void) {
    double x[40], y[40];
    for (int i = 0; i < 40; i++) { x[i] = i; y[i] = 40 - i; }
    double first = dot(x, y, 40), second = dot(x, y, 5);
    printf("%g %g\n", first, second);
    printf("%d %d %d\n", fibonacci(20), jumps(4), jumps(5));
    double (*p)(const double *, const double *, int) = dot;
    struct pair b = both("four", 1);
    printf("%g %ld %g %d\n", p(x, y, 1), b.a, b.b, p == dot);
    return 0;
}
