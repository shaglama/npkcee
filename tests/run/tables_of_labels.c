/* npkcee: -fopenmp */
// Tables of labels in a function and in those inside it, before and after each other. Each has to name its own function's.
#include <stdio.h>
static int twice(int n) {
    static void *const first[] = { &&a, &&b };
    int in(int k) {
        static void *const t[] = { &&x, &&y, &&z };
        int deeper(int m) { static const short t[] = { &&p - &&p, &&q - &&p }; goto *(&&p + t[m & 1]); p: k += 5; q: return k * 3 + n; }
        static const int apart[] = { &&y - &&x, &&z - &&y };
        goto *t[k]; x: k += deeper(k); y: k += 10; z: return k + n + (apart[0] != 0) + (apart[1] != 0);
    }
    static void *const second[] = { &&d, &&c };
    goto *first[n & 1]; a: n += 100; b: n += in(n % 3);
    goto *second[n & 1]; c: n += 1000; d: return n;
}
static int threads(int n) {
    int all = 0;
    static void *const t[] = { &&a, &&b };
    #pragma omp parallel for reduction(+ : all) num_threads(2)
    for (int i = 0; i < 6; i++) {
        static void *const t[] = { &&x, &&y, &&z };
        goto *t[i % 3]; x: all += 1; y: all += 10; z: all += 100;
    }
    goto *t[n]; a: all += 1000; b: return all;
}
static int after(int n) { static void *const t[] = { &&x, &&y }; goto *t[n]; x: n += 7; y: return n; }
int main(void) {
    for (int i = 0; i < 6; i++) printf("%d ", twice(i));
    printf("%d %d %d %d\n", threads(0), threads(1), after(0), after(1));
}
