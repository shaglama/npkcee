/* npkcee: -fopenmp */
// Metadirectives and variants whose conditions only the running program knows.
#include <stdio.h>
#include <omp.h>
int base(int x) { return x; }
int fast(int x) { return x + 100; }
int quick(int x) { return x + 200; }
int level;
#pragma omp declare variant(fast) match(user={condition(score(2): level > 1)})
#pragma omp declare variant(quick) match(user={condition(level > 5)})
int work(int x);
int work(int x) { return base(x); }
static int which(int n, int m) {
    int in = -1, k = 0;
#pragma omp metadirective when(user={condition(n > 10)}: parallel num_threads(3)) when(user={condition(m)}: critical) otherwise(nothing)
    {
#pragma omp atomic write
        in = omp_get_num_threads();
        if (n == 3) goto end;
        for (int i = 0; i < 3; i++) if (i == 1) k = i; else k += 0;
        end: ;
    }
    return in * 10 + k;
}
int main(void) {
    printf("%d %d %d\n", which(20, 0), which(5, 1), which(3, 0));
    for (level = 0; level < 8; level += 3) printf("%d ", work(1));
    int d = 0;
#pragma omp metadirective when(target_device={device_num(d), kind(host)}: parallel num_threads(2)) default(nothing)
#pragma omp single
    printf("\n%d\n", omp_get_num_threads());
    d = 7;
#pragma omp metadirective when(target_device={device_num(d), kind(host)}: parallel num_threads(2)) default(taskwait)
#pragma omp single
    printf("%d\n", omp_get_num_threads());
    if (d == 7)
#pragma omp metadirective when(user={condition(d < 3)}: barrier) default(taskyield)
    else puts("no");
    return 0;
}
