/* npkcee: -fopenmp -std=c23 */
// Directives as attributes.
#include <stdio.h>
#include <omp.h>
int counter [[omp::decl(threadprivate)]] = 5;
[[omp::directive(declare reduction(most : int : omp_out = omp_in > omp_out ? omp_in : omp_out) initializer(omp_priv = -1))]];
[[omp::decl(declare simd)]] int f(int x) { return x; }
int main(void) {
    int n = 0, x = 0;
    [[omp::directive(parallel for, reduction(+: n), num_threads(4))]]
    for (int i = 0; i < 100; i++) n += i;
    [[omp::sequence(directive(parallel, num_threads(3)), directive(single))]]
    { x = omp_get_num_threads(); }
    [[omp::sequence(omp::directive(parallel num_threads(2)), omp::directive(for reduction(most : n)))]]
    for (int i = 0; i < 100; i++) if (n < i * 60) n = i * 60;
    if (n) { [[omp::directive(barrier)]]; } else n = 3;
    [[omp::directive(target parallel for, collapse(2)), maybe_unused]]
    for (int i = 0; i < 3; i++)
        [[omp::directive(tile, sizes(2, 3))]]
        for (int j = 0; j < 3; j++) for (int k = 0; k < 4; k++) {
            [[omp::directive(atomic)]] x += j + k; }
    [[omp::directive(parallel sections)]] {
        [[omp::directive(section)]] { [[omp::directive(atomic)]] x++; }
        [[omp::directive(section)]] { [[omp::directive(atomic)]] x--; }
    }
    [[omp::directive(parallel num_threads(4), copyin(counter))]] { counter += omp_get_thread_num(); }
    static int s1, s2 [[omp::decl(threadprivate)]], s3;
    [[omp::decl(threadprivate)]] static int t1 = 4, t2[3] = {1, 2}, t3;
    s1 = s2 = s3 = t1 = t2[1] = t3 = 9;
    [[omp::sequence(directive(parallel num_threads(2)), directive(critical))]] { s1 += s2 + s3 + t1 + t2[1] + t3; }
    printf("%d %d %d %d\n", n, x, counter, s1);
    [[maybe_unused]] int q [[gnu::unused]] = f(3);
    int a[2][3] = {0};
    return a[1][2];
}
