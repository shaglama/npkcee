/* npkcee: -fopenmp -Wall */
// OpenMP: what can be between loops, and what `tile` and `unroll` can be about.
void f(int, int); int omp_get_thread_num(void);
void a(int n) {
#pragma omp for collapse(2)
    for (int i = 0; i < n; i++) { int v = 8, *p, w[3]; f(v, i); for (int j = v; j < n; j++) f(i, j); } //~ error SYN-112
#pragma omp for collapse(2)
    for (int i = 0; i < n; i++) { while (n) f(1, 2); for (int j = 0; j < n; j++) f(i, j); } //~ error SYN-112
#pragma omp for collapse(2)
    for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) f(i, j); do f(1, 1); while (n); } //~ error SYN-112
#pragma omp for collapse(2)
    for (int i = 0; i < n; i++) { if (n) { for (int j = 0; j < n; j++) f(i, j); } for (int j = 0; j < n; j++) f(i, j); } //~ error SYN-112
#pragma omp for collapse(2)
    for (int i = 0; i < n; i++) { f(1, i); } //~ error SYN-112
#pragma omp for collapse(2)
    for (int i = 0; i < n; i++) f(1, i); //~ error SYN-112
#pragma omp for collapse(2)
    for (int i = 0; i < n; i++) ; for (int j = 0; j < n; j++) f(1, j); //~ error SYN-112
}
void b(int n) {
#pragma omp for collapse(2)
    for (int i = 0; i < n; i++) { if (n) continue; for (int j = 0; j < n; j++) f(i, j); } //~ error SYN-115
#pragma omp for collapse(2)
    for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) { f(i, j); break; } //~ error SYN-115
        if (n) break; } //~ error SYN-115
#pragma omp for collapse(2)
    for (int i = 0; i < n; i++) { f(1, omp_get_thread_num()); for (int j = 0; j < n; j++) f(i, omp_get_thread_num()); } //~ error SYN-112
#pragma omp for collapse(2)
    for (int i = 0; i < n; i++) {
#pragma omp barrier //~ error SYN-112
        for (int j = 0; j < n; j++) f(i, j); }
#pragma omp for ordered(2)
    for (int i = 0; i < n; i++) { f(1, 2); for (int j = 0; j < n; j++) f(i, j); } //~ error SYN-112
}
void c(int n) {
#pragma omp tile sizes(2, 2)
    for (int i = 0; i < n; i++) { f(1, 2); for (int j = 0; j < n; j++) f(i, j); } //~ error SYN-112
#pragma omp tile sizes(2, 2) //~ error SYN-113
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) f(i, j);
#pragma omp for collapse(2)
    for (int i = 0; i < n; i++)
#pragma omp tile sizes(2) //~ error SYN-113
        for (int j = i; j < n; j++) f(i, j);
#pragma omp for collapse(2)
#pragma omp tile sizes(2) //~ error SYN-112
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) f(i, j);
#pragma omp for
#pragma omp unroll //~ error SYN-112
    for (int i = 0; i < n; i++) f(i, 1);
#pragma omp for
#pragma omp unroll full //~ error SYN-112
    for (int i = 0; i < n; i++) f(i, 1);
}
void d(int n) {
#pragma omp tile //~ error SYN-111
    for (int i = 0; i < n; i++) f(i, 1);
#pragma omp tile sizes(0) //~ error SYN-111
    for (int i = 0; i < n; i++) f(i, 1);
#pragma omp tile sizes(n) //~ error CEV-001
    for (int i = 0; i < n; i++) f(i, 1);
#pragma omp tile sizes(2) sizes(2) //~ error SYN-111
    for (int i = 0; i < n; i++) f(i, 1);
#pragma omp tile sizes() //~ error SYN-111
    for (int i = 0; i < n; i++) f(i, 1);
#pragma omp tile sizes(2,) //~ error SYN-111
    for (int i = 0; i < n; i++) f(i, 1);
#pragma omp unroll partial(-1) //~ error SYN-111
    for (int i = 0; i < n; i++) f(i, 1);
#pragma omp unroll partial full //~ error SYN-111
    for (int i = 0; i < n; i++) f(i, 1);
#pragma omp unroll foo //~ error SYN-111
    for (int i = 0; i < n; i++) f(i, 1);
#pragma omp unroll
    f(1, 1); //~ error SYN-112
#pragma omp tile sizes(2)
    f(1, 1); //~ error SYN-112
#pragma omp tile sizes(2)
    for (int i = 0; i < n; i++) { f(i, 1); break; } //~ error SYN-115
}
int after;
