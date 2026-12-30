/* npkcee: -fopenmp */
// Calls after `dispatch`, for which there are variants that no other call gets, objects for getting at other devices, and variables in memory of the program's own allocator.
#include <omp.h>
#include <stdint.h>
#include <stdio.h>
static int plain(int a, int b) { return a * 10 + b; }
static int gone(int a, int b) { return 1000 + a * 10 + b; }
static int seen(int a, int b, omp_interop_t x, omp_interop_t y) { return 2000 + a * 10 + b + (x == omp_interop_none) + (y == omp_interop_none); }
static int listed(int a, omp_interop_t x, ...) { return 3000 + a + (x == omp_interop_none); }
int level;
#pragma omp declare variant(gone) match(construct={dispatch}, user={condition(level > 2)})
#pragma omp declare variant(seen) match(construct={dispatch}) append_args(interop(target), interop(targetsync, prefer_type("cuda"))) adjust_args(nothing: a, b)
static int work(int a, int b) { return plain(a, b); }
#pragma omp declare variant(listed) match(construct={dispatch}) append_args(interop(target))
static int more(int a, ...) { return a; }
struct pair { int a, b; };
static int rooms(int n) {
    omp_alloctrait_t traits[] = { { omp_atk_alignment, 256 } };
    omp_allocator_handle_t own = omp_init_allocator(omp_default_mem_space, 1, traits);
    int sum = 0;
    {
        int a[n], b[4] = { 1, 2, 3, 4 };
        struct pair p = { 5, 6 };
#pragma omp allocate(a, b) allocator(own)
#pragma omp allocate(p) align(1024) allocator(own)
        if ((uintptr_t) a % 256 || (uintptr_t) b % 256 || (uintptr_t) &p % 1024 || _Alignof(b) != _Alignof(int)) return -1;
        for (int i = 0; i < n; i++) a[i] = b[i % 4] + p.b;
#pragma omp parallel for reduction(+: sum) firstprivate(p)
        for (int i = 0; i < n; i++) sum += a[i] * p.a;
    }
    omp_destroy_allocator(own);
    return sum;
}
int main(void) {
    int x = 0, calls = 0;
    omp_interop_t o = (omp_interop_t) 7, other;
#pragma omp interop init(target, targetsync: o, other)
    printf("%d %d\n", o == omp_interop_none, other == omp_interop_none);
    printf("%d\n", work(1, 2));
    for (level = 0; level < 5; level += 4) {
#pragma omp dispatch
        x = work(1, calls++);
        printf("%d ", x);
#pragma omp dispatch nocontext(level > 2)
        x = work(3, calls++);
        printf("%d ", x);
#pragma omp dispatch novariants(level > 2) device(omp_get_num_devices())
        x = work(4, calls++);
        printf("%d ", x);
#pragma omp dispatch novariants(1)
        x = work(5, 5);
        printf("%d ", x);
#pragma omp dispatch interop(o)
        x = more(5, 5, 6);
        printf("%d, %d calls\n", x, calls);
    }
#pragma omp interop destroy(o) nowait
    printf("%d\n", rooms(100));
    return 0;
}
