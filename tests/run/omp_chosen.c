/* npkcee: -fopenmp */
// `lastprivate(conditional: x)`: what x gets in the last turn that gives it anything, whichever thread that was. And memory of another kind for a thread's own ones.
#include <omp.h>
#include <stdint.h>
#include <stdio.h>
int main(void) {
    int x = -1, y = -1, z = 5; double d = 0; char c = 'a';
#pragma omp parallel for lastprivate(conditional: x, d) schedule(dynamic, 3) num_threads(4)
    for (int i = 0; i < 1000; i++) { if (i % 7 == 3) x = i; if (i < 500 && i % 11 == 0) d += i; else if (i == 777) d = 7.5; }
    printf("%d %g\n", x, d);
#pragma omp parallel num_threads(3)
    {
#pragma omp for lastprivate(conditional: y) nowait
        for (int i = 0; i < 100; i++) if (i == 42 || i == 13) { int x = 3; x++; y = i; (void)x; }
#pragma omp barrier
#pragma omp for lastprivate(conditional: z) collapse(2)
        for (int i = 0; i < 10; i++) for (int j = 0; j < 10; j++) if (i * j == 100) z = i;
#pragma omp sections lastprivate(conditional: c)
        {
#pragma omp section
            c = 'b';
#pragma omp section
            { if (z == 5) c = 'c'; }
#pragma omp section
            { if (z == 6) c = 'd'; }
        }
    }
    int w = 1;
#pragma omp simd lastprivate(conditional: w)
    for (int i = 0; i < 50; i++) if (i % 9 == 4) w++, w = i;
    printf("%d %d %c %d\n", y, z, c, w);
    int first = 4, sum = 0, odd = 0;
#pragma omp parallel for private(y) firstprivate(first) reduction(+: sum) allocate(allocator(omp_default_mem_alloc), align(256): y, first, sum) reduction(+: odd)
    for (int i = 0; i < 20; i++) {
        y = i; sum += y + first;
        if (((uintptr_t)&y | (uintptr_t)&first | (uintptr_t)&sum) % 256 != 0) odd++;
    }
    printf("%d %d %d\n", first, sum, odd);
#pragma omp parallel for ordered num_threads(3)
    for (int i = 0; i < 6; i++) {
#pragma omp ordered doacross(sink: i - 1)
        printf("%d ", i);
#pragma omp ordered doacross(source:)
    }
    puts("");
    return 0;
}
