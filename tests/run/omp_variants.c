/* npkcee: -fopenmp */
// Functions and directives that are others in some places: `declare variant` and `metadirective`.
#include <stdio.h>
int one(void) { return 1; } int two(void) { return 2; } int three(void) { return 3; } int four(void) { return 4; } int five(void) { return 5; } int six(void) { return 6; } int seven(void) { return 7; } int eight(void) { return 8; }
#pragma omp declare variant(one) match(device={isa("avx512f")})
#pragma omp declare variant(two) match(construct={parallel})
#pragma omp declare variant(three) match(construct={parallel,for})
#pragma omp declare variant(four) match(implementation={vendor(gnu)}, user={condition(0)})
int f(void) { return 0; }
#pragma omp declare variant(five) match(implementation={vendor(score(3):gnu)}, device={kind(host)})
#pragma omp declare variant(six) match(implementation={vendor(score(1):gnu)}, device={kind(cpu)})
#pragma omp declare variant(seven) match(device={kind(nohost)})
int g(void);
#pragma omp declare variant(eight) match(device={isa(avx2)})
int h(void) { return 9; }
__attribute__((target("avx2"))) int wide(void) { return h(); }
int main(void) {
    int r[8] = { 0 };
    r[0] = f(); r[1] = g();
#pragma omp parallel num_threads(2)
    {
#pragma omp single
        r[2] = f();
#pragma omp for
        for (int i = 0; i < 2; i++) r[3 + i] = f();
    }
    r[5] = h(); r[6] = wide();
    int (*p)(void) = f; r[7] = p();
    for (int i = 0; i < 8; i++) printf("%d ", r[i]);
#pragma omp metadirective when(user={condition(0)}: parallel for) otherwise(for)
    for (int i = 0; i < 3; i++) printf("%d ", i);
    int n = 0;
#pragma omp metadirective when(device={kind(nohost)}: nothing) when(device={arch(x86_64)}: parallel reduction(+: n) num_threads(3)) otherwise(nothing)
    n++;
    printf("%d\n", n);
    return 0;
}
