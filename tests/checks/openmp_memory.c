// What -fsanitize=memory finds in threads of OpenMP and in functions inside others: see tests/checks.py. It doesn't see what libgomp writes, nor what a call by a pointer passes
// on to such a function, unless it's told.
//
// options: -g -fopenmp -fsanitize=memory only=npkcee
// options: -g -O2 -fopenmp -fsanitize=memory only=npkcee
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#define T(n, ...) if (which == n) { __VA_ARGS__ }
#define LOOP(what, type) _Pragma("omp parallel num_threads(3)") { _Pragma(what) for (type i = 0; i < 64; i++) { if (i % 3) u[i] = i; } }
static long u[64];
static int (*volatile by)(int, int);
static int (*volatile by_many)(int, long, char, double, int, int, int, int, int);
__attribute__((noinline)) static void leave(int *p) { p[3] = 7; }
__attribute__((noinline)) static int take(int a, int b) { return b; }
int main(int argc, char **argv) {
    int which = atoi(argv[1]), none[4];
    long sum = 0;
    leave(none);
    T(1, LOOP("omp for schedule(dynamic)", int) LOOP("omp for schedule(guided, 2)", long) LOOP("omp for schedule(static, 3)", unsigned) LOOP("omp for schedule(runtime)", int))
    T(2, LOOP("omp for schedule(dynamic)", unsigned long) LOOP("omp for schedule(nonmonotonic: guided)", unsigned long long) LOOP("omp for schedule(auto)", unsigned long))
    T(3,
        #pragma omp parallel for ordered schedule(dynamic, 2) reduction(+: sum)
        for (int i = 0; i < 50; i++) {
            #pragma omp ordered
            sum += i;
        }
        if (sum > 5) u[1] = 2;
    )
    T(4,
        #pragma omp parallel
        #pragma omp for ordered(1) schedule(dynamic)
        for (unsigned long i = 1; i < 60; i++) {
            #pragma omp ordered depend(sink: i - 1)
            u[i] = u[i - 1] + 1;
            #pragma omp ordered depend(source)
        }
        if (u[59] > 5) u[1] = 2;
    )
    T(5,
        #pragma omp parallel
        #pragma omp single
        #pragma omp taskloop reduction(+: sum) grainsize(3)
        for (int i = 0; i < 50; i++) if (i & 1) sum += i;
        if (sum > 5) u[1] = 2;
    )
    T(6,
        #pragma omp parallel
        #pragma omp single
        for (int i = 0; i < 20; i++) {
            #pragma omp task firstprivate(i) depend(inout: sum)
            { if (i & 1) sum += i; }
        }
        if (sum > 5) u[1] = 2;
    )
    T(7,
        #pragma omp parallel
        #pragma omp sections reduction(max: sum)
        {
            #pragma omp section
            sum = 4;
            #pragma omp section
            sum = 5;
        }
        if (sum > 4) u[1] = 2;
    )
    T(8,
        #pragma omp parallel
        #pragma omp for schedule(nonmonotonic: dynamic) reduction(task, +: sum) lastprivate(which)
        for (int i = 0; i < 40; i++) {
            #pragma omp task in_reduction(+: sum)
            { if (i & 2) sum += i; }
            which = i;
        }
        if (sum > 4 && which) u[1] = 2;
    )
    T(9,
        #pragma omp target teams distribute parallel for reduction(+: sum) map(u)
        for (int i = 0; i < 64; i++) if (i & 2) sum += u[i] + i;
        if (sum > 5) u[1] = 2;
    )
    T(10,
        #pragma omp parallel
        {
            if (none[omp_get_thread_num() & 1]) u[1] = 2;                               // found by 10
        }
    )
    T(11,
        #pragma omp parallel
        #pragma omp single
        #pragma omp task firstprivate(none)
        { if (none[2]) u[1] = 2; }                                                      // found by 11
    )
    T(12,
        #pragma omp parallel for schedule(dynamic)
        for (int i = 0; i < 4; i++) if (none[i]) u[i] = 2;                              // found by 12
    )
    T(13,
        int inner(int a, int b) { if (b) u[1] = a; return which + a; }
        by = inner;
        take(none[0], 3);
        if (by(3, 4) == 16) u[2] = by(5, 0);
    )
    T(14,
        int inner(int a, int b) { if (b) u[1] = which; return a; }                      // found by 14
        by = inner;
        u[2] = by(3, none[1]);
    )
    T(15,
        int inner(int a, int b) { return which + a; }
        by = inner;
        if (by(none[2], 1)) u[1] = 2;                                                   // found by 15
    )
    T(16,
        int inner(int a, long b, char c, double d, int e, int f, int g, int h, int i) { return which + a + b + c + e + f + g + h + i; }
        by_many = inner;
        take(none[0], 3);
        if (by_many(1, 2, 3, 4, 5, 6, 7, 8, 9)) u[1] = 2;
        if (by_many(1, 2, 3, none[1], 5, 6, 7, 8, 9)) u[1] = 2;
        if (by_many(1, 2, 3, 4, 5, 6, 7, 8, none[1])) u[1] = 2;                         // found by 16
    )
    T(17,
        int outer(int a, int b) {
            int more(int c, int d) { if (d) u[1] = b; return which + a + c; }
            by = more;
            take(none[0], none[1]);
            return more(1, 2) + by(2, 1);
        }
        int (*volatile it)(int, int) = outer;
        if (it(1, 2) == 40) u[1] = 2;
    )
    T(18,
        // What the thread has called last leaves notes on what it passed on.
        for (int k = 0; k < 4; k++) {
            #pragma omp parallel for num_threads(3) schedule(static, 1)
            for (int i = 0; i < 4; i++) { take(none[0], none[1]); u[i] = k + which; }
        }
    )
    puts("fine");
    return 0;
}
