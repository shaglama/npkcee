/* npkcee: -fopenmp */
// Code between the loops of one directive, and loops of different lengths.
#include <stdio.h>
int main(void) {
    int n = 0, j = 7;
#pragma omp for collapse(2)
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 2; j++) { if (j) continue; n++; }
        printf("after %d %d\n", i, j++);
    }
#pragma omp parallel for collapse(3) lastprivate(j)
    for (int i = 0; i < 3; i++) { { }
        for (j = 0; j < 2; j++) {
            _Atomic int x = i;
            for (int k = i; k < j + 4; k++) {
#pragma omp atomic
                n += k;
            }
            x++;
        }
    }
    printf("%d %d\n", n, j);
    n = 0;
#pragma omp simd collapse(2) reduction(+: n)
    for (int i = 0; i < 30; i++) { int t = i; for (int j = 0; j < 20; j++) n += i * j + t; }
    printf("%d\n", n);
#pragma omp taskloop collapse(2) reduction(+: n)
    for (int i = 0; i < 30; i++) { int t = i; for (int j = 0; j < 20; j++) n += i * j + t; t = 0; }
    printf("%d\n", n);
#pragma omp parallel num_threads(3)
#pragma omp single
#pragma omp taskloop grainsize(2) reduction(+: n)
#pragma omp tile sizes(4, 3)
    for (int i = 0; i < 30; i++) for (int j = 0; j < 20; j++) n += i * j;
    printf("%d\n", n);
    return 0;
}
