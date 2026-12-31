/* npkcee: -fopenmp */
// What a region for another device has a copy of, and what tasks in tasks are about.
#include <stdio.h>

int g = 1, given = 1, *p; static int s = 1; double d = 1; _Complex double z = 1; int a[3]; struct { int x; } r;
extern int later;
int reached = 1, *to_it = &reached;
#pragma omp declare target to(given, to_it)
#pragma omp begin declare target
int between = 1;
#pragma omp end declare target

static void globals(void)
{
    static int in = 1;
    int l = 1;
#pragma omp target
    { g = 5; given = 5; s = 5; d = 5; z = 5; p = a; a[1] = 5; r.x = 5; in = 5; l = 5; later = 5; reached = 5; between = 5; }
    // Numbers and pointers are copies, and arrays, structs and what a `declare target` is about aren't.
    printf("%d %d %d %g %g %d %d %d %d %d %d %d %d\n", g, given, s, d, __real__ z, p == a, a[1], r.x, in, l, later, reached, between);
#pragma omp target map(tofrom: g)
    g = 6;
#pragma omp target defaultmap(tofrom: scalar)
    s = 6;
#pragma omp target defaultmap(firstprivate: aggregate)
    { a[1] = 7; r.x = 7; }
    printf("%d %d %d %d\n", g, s, a[1], r.x);
#pragma omp target teams distribute parallel for reduction(+: g)
    for (int i = 0; i < 4; i++) g += i;
    printf("%d\n", g);
#pragma omp target
#pragma omp parallel for reduction(+: g)
    for (int i = 0; i < 4; i++) g += i;
    printf("%d\n", g);
    for (int i = 0; i < 3; i++)
#pragma omp target map(from: l)
    {
        static int own = 5;             // it's the region's, and there's one of it
        l = ++own;
    }
    printf("%d\n", l);
#pragma omp target map(from: l)
    {
        int *q = &g;                    // the copy
        *q = 40;
#pragma omp task shared(g)
        g += 2;
#pragma omp taskwait
        l = g;
    }
    printf("%d %d\n", l, g);
}

static void tasks(void)
{
    int n = 1000, own = 1;
#pragma omp parallel num_threads(4)
#pragma omp single
#pragma omp task
    {
#pragma omp task
        {
#pragma omp task
#pragma omp atomic
            n += 1;                     // everybody's, however far in
#pragma omp atomic
            n += 10;
        }
#pragma omp atomic
        n += 100;
    }
#pragma omp parallel num_threads(1) firstprivate(own)
    {
#pragma omp task shared(own)
        {
            own = 2;
#pragma omp task
            own = 3;                    // the task's own copy, since it's one thread's variable
#pragma omp taskwait
        }
#pragma omp taskwait
        printf("%d\n", own);
    }
    printf("%d %d\n", n, own);
}

int later = 1;
int main(void) { globals(); tasks(); return 0; }
