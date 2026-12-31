/* npkcee: -fopenmp -w */
// `atomic capture`: what a variable was or is, for every type and what can be done with it.
#include <stdio.h>
#include <limits.h>
#define SHOW(x) printf(_Generic((x), float: "%g\n", double: "%g\n", long double: "%Lg\n", char *: "%s\n", default: "%lld\n"), _Generic((x), float: (x), double: (x), long double: (x), char *: (x), default: (long long) (x)))
#define P(...) _Pragma(#__VA_ARGS__)
#define ALL(T, start, e) { T x = start, v; \
    P(omp atomic capture) v = x += e; SHOW(v); SHOW(x); \
    P(omp atomic capture) { v = x; x += e; } SHOW(v); SHOW(x); \
    P(omp atomic capture release) { v = x; x -= e; } SHOW(v); SHOW(x); \
    P(omp atomic capture seq_cst) { x -= e; v = x; } SHOW(v); SHOW(x); \
    P(omp atomic capture) { v = x; x = e; } SHOW(v); SHOW(x); \
    P(omp atomic capture) v = x++; SHOW(v); SHOW(x); \
    P(omp atomic capture acq_rel) v = --x; SHOW(v); SHOW(x); \
    P(omp atomic capture) { v = x; x = e - x; } SHOW(v); SHOW(x); \
    P(omp atomic capture) v = x *= e; SHOW(v); SHOW(x); }
#define WHOLE(T, start, e) ALL(T, start, e) { T x = start, v; \
    P(omp atomic capture) { v = x; x ^= e; } SHOW(v); SHOW(x); \
    P(omp atomic capture) v = x ^= e; SHOW(v); SHOW(x); \
    P(omp atomic capture) { v = x; x &= e; } SHOW(v); SHOW(x); \
    P(omp atomic capture) { v = x; x |= e; } SHOW(v); SHOW(x); \
    P(omp atomic capture) { v = x; x <<= 1; } SHOW(v); SHOW(x); }
enum e { A, B, C };
int main(void) {
    WHOLE(char, 127, 3) WHOLE(unsigned char, 250, 9) WHOLE(short, -32768, 70000) WHOLE(int, INT_MAX, 3) WHOLE(unsigned, 0, 5) WHOLE(long, LONG_MAX, 7) WHOLE(unsigned long long, 1, -1)
    WHOLE(_Bool, 0, 1) WHOLE(_Bool, 1, 2) WHOLE(enum e, B, 5) ALL(int, 4, 2.7) ALL(char, 100, 1.5f) ALL(float, 1.5, 2) ALL(double, 0.1, 0.2) ALL(long double, 1, 2.5L) WHOLE(int, 7, 'a') WHOLE(int, 7, 1ll << 33) WHOLE(__int128, 7, 5)
    char s[] = "abcdefgh", *x = s, *v;
    P(omp atomic capture) { v = x; x += 2; } SHOW(v); SHOW(x);
    P(omp atomic capture) v = x++; SHOW(v); SHOW(x);
    P(omp atomic capture) { v = x; x -= 1; } SHOW(v); SHOW(x);
}
