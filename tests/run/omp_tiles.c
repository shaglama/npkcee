/* npkcee: -fopenmp */
// `tile` and `unroll`: which turn comes after which.
#include <stdio.h>
static int calls[4];
static int see(int d, int i) { calls[d]++; for (int k = 0; k < 2; k++) calls[3]++; return i; }
int main(void) {
    int n = 0;
#pragma omp tile sizes(2, 3)
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 7; j++) printf("%d%d ", i, j);
    puts("");
    int i, j;
#pragma omp tile sizes(3)
    for (i = 10; i > -8; i -= 4) { if (i == 2) continue; printf("%d ", i); }
    printf("then %d\n", i);
#pragma omp tile sizes(2, 2)
    for (i = 0; i < 3; i++) {
        for (j = 4; j >= 0; j--) { printf("%d%d ", i, j); }
    }
    printf("then %d %d\n", i, j);
#pragma omp unroll partial(3)
    for (i = 0; i < 4; i++) printf("%d ", i);
    printf("then %d\n", i);
    char *text = "tiles and more";
#pragma omp tile sizes(4)
#pragma omp unroll partial(2)
    for (char *p = text; p < text + 14; p++) putchar(*p);
    puts("");
#pragma omp for collapse(2)
    for (int i = 0; i < 3; i++) {
        int x = i * 10;
        see(0, i);
        {
            if (x) { n++; } else n += 5;
            for (int j = 0; j < 2; j++) { if (j) continue; printf("  %d %d %d\n", i, j, x); }
            see(1, j);
        }
        printf("after %d %d\n", i, j);
    }
    printf("%d %d %d %d n %d\n", calls[0], calls[1], calls[2], calls[3], n);
    long sum = 0;
#pragma omp parallel for collapse(2) reduction(+: sum)
#pragma omp tile sizes(4, 5)
    for (int i = 0; i < 100; i++) for (long j = 3; j < 60; j += 2) sum += i * j;
    printf("%ld\n", sum);
    sum = 0;
#pragma omp parallel for collapse(3) reduction(+: sum) private(j)
    for (int i = 0; i < 10; i++) {
        sum++;
#pragma omp tile sizes(4, 5)
        for (j = 0; j < 10; j++) for (long k = 3; k < 60; k += 2) sum += i * j + k;
    }
    printf("%ld %d\n", sum, j);
#pragma omp for collapse(2)
    for (int i = 0; i < 2; i++) {
#pragma omp tile sizes(2)
        for (int j = 0; j < 5; j++) printf("  %d %d", i, j);
        puts(" end");
    }
    return 0;
}
