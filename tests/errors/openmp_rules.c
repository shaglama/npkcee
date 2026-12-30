/* npkcee: -fopenmp -Wall -std=gnu23 */
// OpenMP: what the clauses can't say, and where directives can't be.
#include <omp.h>
void g(int); int h(int, int);
int a[10], *p, n, m, x, y; _Atomic int at;
void clauses(int k) {
  int b[4] = {}, c = 0;
#pragma omp parallel if(parallel: k) if(k) //~ error SYN-111
  g(1);
#pragma omp parallel if(parallel: k) if(parallel: n) //~ error SYN-111
  g(1);
#pragma omp parallel if(task: k) //~ error SYN-111
  g(1);
#pragma omp parallel reduction(+: b[-1:2]) //~ error SYN-111
  b[0]++;
#pragma omp parallel reduction(+: b[1:0]) //~ error SYN-111
  b[0]++;
#pragma omp parallel reduction(+: b[2:3]) //~ error SYN-111
  b[0]++;
#pragma omp parallel reduction(+: b[1:-2]) //~ error SYN-111
  b[0]++;
#pragma omp parallel reduction(+: b[1:3])
  b[1]++;
#pragma omp task depend(in: a[0:11]) //~ error SYN-111
  g(1);
#pragma omp parallel allocate(omp_default_mem_alloc: c) //~ error SYN-111
  c++;
#pragma omp parallel private(c) allocate(omp_default_mem_alloc: c)
  c = 1;
#pragma omp simd aligned(c) //~ error SYN-111
  for (int i = 0; i < 4; i++) g(i);
#pragma omp simd aligned(p, p) //~ error SYN-111
  for (int i = 0; i < 4; i++) g(i);
#pragma omp simd nontemporal(a) nontemporal(a) //~ error SYN-111
  for (int i = 0; i < 4; i++) g(i);
#pragma omp target map(tofrom: c) private(c) //~ error SYN-111
  c = 1;
#pragma omp target data if(k) //~ error SYN-111
  g(1);
#pragma omp target enter data map(from: a) //~ error SYN-111
#pragma omp target exit data map(to: a) //~ error SYN-111
#pragma omp target exit data map(from: a)
#pragma omp target defaultmap(tofrom: scalar) defaultmap(none: scalar) //~ error SYN-111
  g(1);
#pragma omp target defaultmap(sometimes) //~ error SYN-111
  g(1);
#pragma omp target defaultmap(none)
  c++; //~ error TYP-392
#pragma omp for ordered schedule(nonmonotonic: dynamic) //~ error SYN-111
  for (int i = 0; i < 4; i++) g(i);
#pragma omp taskwait depend(mutexinoutset: c) //~ error SYN-111
#pragma omp flush relaxed //~ error SYN-111
#pragma omp flush(c, 3) //~ error SYN-111
#pragma omp flush acquire
#pragma omp flush (c)
}
void places(int k) {
  if (k)
#pragma omp barrier //~ error SYN-110
    g(1);
  if (k)
#pragma omp taskwait //~ error SYN-110
  ;
#pragma omp parallel
#pragma omp flush //~ error SYN-110
#pragma omp teams
  g(1);
#pragma omp teams
#pragma omp single //~ error SYN-116
  g(1);
#pragma omp teams
#pragma omp parallel
  g(1);
#pragma omp parallel
#pragma omp teams //~ error SYN-116
  g(1);
#pragma omp loop bind(thread)
  for (int i = 0; i < 4; i++) {
#pragma omp critical //~ error SYN-116
    g(omp_get_thread_num()); //~ error SYN-112
#pragma omp parallel
    g(omp_get_thread_num());
  }
#pragma omp for order(concurrent)
  for (int i = 0; i < 4; i++) {
#pragma omp task //~ error SYN-116
    g(i);
#pragma omp simd
    for (int j = 0; j < 4; j++) g(j);
  }
#pragma omp parallel
#pragma omp for
  for (int i = 0; i < 4; i++) {
#pragma omp cancel parallel //~ error SYN-112
#pragma omp cancel for
  }
}
#pragma omp assumes no_openmp
void promises(int k) {
#pragma omp assumes no_openmp //~ error SYN-110
#pragma omp assume
  g(1);
#pragma omp assume no_openmp no_openmp //~ error SYN-111
  g(1);
#pragma omp assume absent(parallel, target, parallel) //~ error SYN-111
  g(1);
#pragma omp assume contains(parallel for) //~ error SYN-111
  g(1);
#pragma omp assume absent(threadprivate) holds(k > 0) //~ error SYN-111
  g(1);
#pragma omp assume holds(k > 0) contains(target enter data, simd) no_parallelism
  g(1);
#pragma omp assume sometimes //~ error SYN-111
  g(1);
}
#pragma omp declare reduction(bad: int: omp_out += omp_in) initializer(omp_priv = 0)
void reductions(void) {
  int other = 3;
#pragma omp declare reduction(worse: int: omp_out += other) //~ error SYN-111
#pragma omp declare reduction(fine: int: omp_out += h(omp_in, 1)) initializer(omp_priv = other)
}
#pragma omp declare simd uniform(z) linear(q: 1) simdlen(4) notinbranch
int vec(int z, int q);
#pragma omp declare simd inbranch notinbranch //~ error SYN-111
int vec2(int z);
#pragma omp declare simd something(3) //~ error SYN-111
int vec3(int z);
#pragma omp declare simd //~ error SYN-110
int novec;
#pragma omp requires //~ error SYN-111
#pragma omp requires atomic_default_mem_order(seq_cst) atomic_default_mem_order(relaxed) //~ error SYN-111
#pragma omp requires atomic_default_mem_order(consume) //~ error SYN-111
#pragma omp requires luck //~ error SYN-111
#pragma omp declare variant(h) match(device={kind(score(3): host)}) //~ error SYN-111
int base1(int, int);
#pragma omp declare variant(h) match(user={condition(1)}) adjust_args(need_device_ptr: a) //~ error SYN-111
int base2(int, int);
#pragma omp declare variant(h) match(construct={dispatch}) append_args(interop(target), 3) //~ error SYN-111
int base3(int, int);
#pragma omp declare variant(h) match(construct={dispatch}) append_args(interop(target))
int base4(int);
#pragma omp declare variant(h) match(construct={dispatch}) append_args(interop(target))
int base5(int, int);
void calls(int k) {
  omp_interop_t o1 = omp_interop_none, o2; int no;
#pragma omp dispatch
  g(k) ;
#pragma omp dispatch interop(o1, o1) //~ error SYN-111
  k = base4(k);
#pragma omp dispatch //~ error TYP-394
  k = base5(k, k);
#pragma omp dispatch
  k++; //~ error SYN-112
#pragma omp dispatch novariants(1) novariants(0) //~ error SYN-111
  g(k);
#pragma omp interop //~ error SYN-110
#pragma omp interop init(target: no) //~ error TYP-393
#pragma omp interop init(o1) //~ error SYN-111
#pragma omp interop init(target, target: o1) //~ error SYN-111
#pragma omp interop init(prefer_type("x"): o1) //~ error SYN-111
#pragma omp interop init(target, targetsync, prefer_type("x", 4): o1, o2) use(o1) destroy(o2) nowait
#pragma omp metadirective when(user={condition(k)}: parallel) otherwise(single) otherwise(for) //~ error SYN-111
  g(1);
#pragma omp metadirective when(user={condition(k)}: metadirective when(device={kind(host)}: single)) //~ error SYN-111
  g(1);
}
int t1 [[omp::decl(threadprivate)]];
[[omp::directive(parallel)]] int t2; //~ error SYN-110
void ways(int k) {
  [[omp::directive(barrier)]] g(1); //~ error SYN-110
  [[omp::directive]]; //~ error SYN-110
  [[omp::sequence(directive(parallel), decl(threadprivate))]] g(1); //~ error SYN-110
  [[omp::directive(paralel for)]] for (int i = 0; i < k; i++) g(i); //~ warning SYN-117
}
#pragma omp end declare target //~ error SYN-110
#pragma omp begin assumes no_openmp //~ error SYN-110
#pragma omp begin declare target //~ error SYN-110
#pragma omp end assumes //~ error SYN-110
#pragma omp declare simd //~ error SYN-110
