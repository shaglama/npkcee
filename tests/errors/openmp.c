/* npkcee: -fopenmp -Wall */
// OpenMP: directives that aren't right, or that would wait forever.
#include <omp.h>
void g(int);
int t, u;
#pragma omp threadprivate(t)
#pragma omp declare reduction(foo : int : omp_out += omp_in)
#pragma omp barrier //~ error SYN-110
#pragma omp declare reduction(+ : int : omp_out += omp_in) //~ error SYN-111
#pragma omp threadprivate(nothing) //~ error TYP-101
#pragma omp somthing //~ warning SYN-117
void directives(int n) {
  int i, j, x = 0; float f = 0;
#pragma omp parallel fro //~ error SYN-111
  g(1);
#pragma omp for parallel //~ error SYN-110
  for (i = 0; i < n; i++) g(i);
#pragma omp parallel for nowait //~ error SYN-111
  for (i = 0; i < n; i++) g(i);
#pragma omp parallel copyprivate(x) //~ error SYN-111
  g(1);
#pragma omp parallel private(x) shared(x) //~ error SYN-111
  g(1);
#pragma omp parallel num_threads(2) num_threads(3) //~ error SYN-111
  g(1);
#pragma omp parallel private(g) //~ error SYN-111
  g(1);
#pragma omp parallel private //~ error SYN-111
  g(1);
#pragma omp parallel copyin(x) //~ error TYP-393
  g(1);
#pragma omp parallel default(nobody) //~ error SYN-111
  g(1);
#pragma omp parallel reduction(% : x) //~ error SYN-111
  g(1);
#pragma omp parallel reduction(bar : x) //~ error TYP-393
  g(1);
#pragma omp parallel reduction(& : f) //~ error TYP-393
  g(1);
#pragma omp section //~ error SYN-110
  g(1);
#pragma omp cancel for //~ error SYN-112
#pragma omp somthing //~ warning SYN-117
  g(1);
  (void) j;
}
void loops(int n) {
  int i, j, *p = 0; double d;
#pragma omp parallel for
  g(1); //~ error SYN-112
#pragma omp parallel for
  for (i = 0; i < n; i *= 2) g(i); //~ error SYN-112
#pragma omp parallel for
  for (d = 0; d < n; d++) g(1); //~ error SYN-112
#pragma omp parallel for
  for (i = 0; i < i + n; i++) g(i); //~ error SYN-112
#pragma omp parallel for
  for (i = 0; i != n; i += 2) g(i); //~ error SYN-112
#pragma omp parallel for
  for (i = 0; i < n; i++) if (i == 5) break; //~ error SYN-115
#pragma omp parallel for
  for (i = 0; i < n; i++) if (i == 5) return; //~ error SYN-115
#pragma omp parallel for
  for (i = 0; i < n; i++) if (i == 5) goto out; //~ error SYN-115
#pragma omp parallel for collapse(2)
  for (i = 0; i < n; i++) g(i); //~ error SYN-112
#pragma omp parallel for collapse(0) //~ error SYN-111
  for (i = 0; i < n; i++) g(i);
#pragma omp parallel for collapse(2) schedule(dynamic) //~ error SYN-111
  for (i = 0; i < n; i++) for (j = i; j < n; j++) g(i);
#pragma omp parallel for schedule(quickly) //~ error SYN-111
  for (i = 0; i < n; i++) g(i);
#pragma omp parallel for firstprivate(i) // the loop says what it begins with
  for (i = 0; i < n; i++) g(i); //~ error SYN-112
#pragma omp parallel for reduction(+ : p) //~ error TYP-393
  for (i = 0; i < n; i++) g(i);
out:
  g(0);
}
void waits(int n) {
#pragma omp parallel for
  for (int i = 0; i < n; i++) {
#pragma omp barrier //~ error SYN-116
#pragma omp single //~ error SYN-116
    g(i);
#pragma omp critical(one)
    {
#pragma omp critical(one) //~ error SYN-116
      g(i);
    }
  }
#pragma omp parallel
#pragma omp task
  {
#pragma omp for //~ error SYN-116
    for (int i = 0; i < n; i++) g(i);
  }
#pragma omp simd
  for (int i = 0; i < n; i++) {
#pragma omp critical //~ error SYN-116
    g(i);
  }
}
void whose(int n) {
  int sum = 0;
#pragma omp parallel default(none) shared(n)
  {
    g(n);
    g(u); //~ error TYP-392
    g(t);
    int own = 0;
#pragma omp for reduction(+ : own) //~ error SYN-111
    for (int i = 0; i < n; i++) own += i;
#pragma omp single copyprivate(own) nowait //~ error SYN-111
    own = 1;
  }
#pragma omp parallel default(firstprivate)
  g(sum + u); //~ error TYP-392
#pragma omp for lastprivate(sum) //~ error SYN-111
  for (int i = 0; i < n; i++) sum = i;
}
void steps(int x, int v, long double *w) {
#pragma omp atomic //~ error SYN-112
  x = v + 1;
#pragma omp atomic capture //~ error SYN-112
  x += 1;
#pragma omp atomic read
  v = x;
#pragma omp atomic write
  *w = v;
#pragma omp atomic somehow //~ error SYN-111
  x++;
}
