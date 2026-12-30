/* npkcee: -fopenmp */
// OpenMP: what threads, tasks and teams do together. It prints the same however many threads there are.
#include <stdio.h>
#include <string.h>
#include <omp.h>
struct point { long x, y; };
static int own = 7;
#pragma omp threadprivate(own)
#pragma omp declare reduction(+ : struct point : omp_out.x += omp_in.x, omp_out.y += omp_in.y) initializer(omp_priv = { 0, 0 })
#pragma omp declare reduction(longest : int : omp_out = omp_in > omp_out ? omp_in : omp_out) initializer(omp_priv = -1)

static long fib(int n) {
    long a, b;
    if (n < 2) return n;
    if (n < 12) return fib(n - 1) + fib(n - 2);
#pragma omp task shared(a)
    a = fib(n - 1);
#pragma omp task shared(b) if (n > 14) final(n < 13) mergeable
    b = fib(n - 2);
#pragma omp taskwait
    return a + b;
}

static void grow(int *sum, int n) {
    if (n == 0) return;
#pragma omp task in_reduction(+ : sum[0])
    { sum[0] += n; grow(sum, n - 1); }
}

static int varying(int n, int m) {                    // arrays whose length is only known here
    int a[n][m], bad = 0, line[m];
    for (int j = 0; j < m; j++) line[j] = j;
#pragma omp parallel for firstprivate(line) shared(a)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) a[i][j] = i * line[j];
        line[0] = 0;
    }
#pragma omp parallel
#pragma omp single
#pragma omp task firstprivate(line) shared(bad)
    for (int j = 0; j < m; j++) if (line[j] != j) bad = 1;
#pragma omp parallel for collapse(2) reduction(+ : bad)
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) bad += a[i][j] != i * j;
    return bad;
}

int main(void) {
    enum { N = 1000 };
    int v[N], n = 0, i, last = -1, most = -5, five = 5;
    double sum = 0;
#pragma omp parallel for reduction(+ : sum) schedule(static, 7) firstprivate(five) private(n)
    for (i = 0; i < N; i++) { n = i; v[i] = n; sum += n * 0.5 + five; }
    printf("%g\n", sum);
#pragma omp parallel for lastprivate(last) reduction(max : most) schedule(dynamic, 3)
    for (i = N - 1; i >= 10; i -= 3) { last = i; if (v[i] > most) most = v[i]; }
    printf("%d %d\n", last, most);
#pragma omp parallel for collapse(2) reduction(+ : n)
    for (int a = 0; a < 10; a++) for (int b = 10; b > a; b--) n += a * b;            // as long as the outer one says
    printf("%d\n", n);
    struct point p = { 1, 2 };
    int long_one = 0, rows[4][3] = { { 0 } }, *row = rows[1];
#pragma omp parallel for reduction(+ : p, row[1 : 4]) reduction(longest : long_one) reduction(- : n)
    for (int k = 0; k < 100; k++) { p.x += k; p.y -= k; row[1 + k % 4] += k; if (k == 77) long_one = k; n -= 1; }
    printf("%ld %ld %d %d: %d %d %d %d %d\n", p.x, p.y, long_one, n, rows[1][0], rows[1][1], rows[1][2], rows[2][0], rows[2][1]);
    long f = 0;
#pragma omp parallel num_threads(4) default(none) shared(f)
#pragma omp single nowait
    f = fib(20);
    printf("%ld\n", f);
    // One after the other, in the middle of what's done together.
#pragma omp parallel for ordered schedule(static, 1) num_threads(3)
    for (int k = 0; k < 6; k++) {
#pragma omp ordered
        printf("%d ", k);
    }
    int grid[8][8] = { { 0 } };
#pragma omp parallel for ordered(2) schedule(dynamic)
    for (int a = 0; a < 8; a++) for (int b = 0; b < 8; b++) {
#pragma omp ordered depend(sink : a - 1, b) depend(sink : a, b - 1)
        grid[a][b] = a && b ? grid[a - 1][b] + grid[a][b - 1] : 1;
#pragma omp ordered depend(source)
    }
    printf(": %d\n", grid[7][7]);
    int parts = 0, sections = 0;
#pragma omp parallel sections reduction(+ : parts) lastprivate(sections)
    {
        parts += 1;
#pragma omp section
        parts += 10;
#pragma omp section
        { parts += 100; sections = 3; }
    }
    printf("%d %d\n", parts, sections);
    own = 40;
    int owned = 0, copied = 0;
#pragma omp parallel num_threads(4) copyin(own) reduction(+ : owned, copied)
    {
        int mine = 0;
        own += omp_get_thread_num();
#pragma omp barrier
        owned += own;
#pragma omp single copyprivate(mine)
        mine = 25;
        copied += mine;
    }
    printf("%d %d %d\n", owned, copied, own);
    int hits = 0, named = 0, taken[64] = { 0 }, at = 0;
    long double wide = 1;
#pragma omp parallel for
    for (int k = 0; k < 64; k++) {
        int mine;
#pragma omp atomic capture
        mine = at++;
        taken[mine]++;
#pragma omp critical
        hits += k;
#pragma omp critical(other)
        named -= k;
#pragma omp atomic
        wide += k;
    }
    for (int k = 0; k < 64; k++) if (taken[k] != 1) puts("one was taken twice");
    printf("%d %d %Lg\n", hits, named, wide);
    // Tasks that wait for each other by what they read and write.
    int one = 0, two = 0, pair[2] = { 0, 0 };
#pragma omp parallel
#pragma omp master
    {
#pragma omp task depend(out : one) shared(one)
        one = 21;
#pragma omp task depend(in : one) depend(out : two) shared(one, two)
        two = one * 2;
#pragma omp task depend(iterator(q = 0 : 2), inout : pair[q]) depend(inout : one, two) shared(one, two)
        one = two + 1;
    }
    printf("%d %d\n", one, two);
    int group = 0, turns = 0;
#pragma omp parallel
#pragma omp single
    {
#pragma omp taskgroup task_reduction(+ : group)
        grow(&group, 20);
#pragma omp taskloop grainsize(5) reduction(+ : turns)
        for (int k = 0; k < 50; k++) turns += k;
    }
    printf("%d %d\n", group, turns);
    int before[10], after[10], scan = 0;
#pragma omp parallel for reduction(inscan, + : scan)
    for (int k = 0; k < 10; k++) {
        scan += k;
#pragma omp scan inclusive(scan)
        after[k] = scan;
    }
#pragma omp simd reduction(inscan, + : scan)
    for (int k = 0; k < 10; k++) {
        before[k] = scan;
#pragma omp scan exclusive(scan)
        scan += k;
    }
    printf("%d %d %d\n", after[9], before[0], before[9]);
    int teams = 0, target = 3;
#pragma omp teams distribute parallel for num_teams(2) reduction(+ : teams)
    for (int k = 0; k < 100; k++) teams++;
#pragma omp target map(tofrom : target)
    { target += five; five = 9; }                      // `five` is the region's own
    printf("%d %d %d\n", teams, target, five);
    int found = 0;
#pragma omp parallel for shared(found)
    for (int k = 0; k < 100; k++) {
        if (k == 50) {
#pragma omp atomic write
            found = k;
#pragma omp cancel for
        }
#pragma omp cancellation point for
    }
    int least = 100;
#pragma omp parallel for
    for (int k = 0; k < 100; k++) {
#pragma omp atomic compare
        if (k - 30 < least) { least = k - 30; }
    }
    printf("%d %d\n", found, least);
    for (int m = 1; m < 40; m += 19) printf("%d ", varying(m, m + 3));
    i = 5;
#pragma omp simd
    for (i = 0; i < 10; i++) v[i] = i * i;
    printf("%d %d %s\n", i, v[9], ({ const char *name = 0;
#pragma omp parallel
#pragma omp single
        name = __func__;
        name; }));
    return 0;
}
