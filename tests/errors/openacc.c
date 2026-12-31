/* npkcee: -fopenacc -Wall -std=gnu23 */
// OpenACC: which clauses go together, which directives can be in which, and what a list can have in it.
void g(int);
int a[10], b[4][5], *p, n, m, k; float f; struct { int n, *p; } s;
void clauses(void) {
#pragma acc parallel if(n) if(m) //~ error SYN-120
  g(1);
#pragma acc parallel num_gangs(2) num_gangs(3) //~ error SYN-120
  g(1);
#pragma acc parallel num_gangs(2) device_type(nvidia) num_gangs(3) device_type(*) num_gangs(4)
  g(1);
#pragma acc parallel num_gangs //~ error SYN-120
  g(1);
#pragma acc parallel num_gangs() //~ error SYN-120
  g(1);
#pragma acc parallel num_workers(1, 2) //~ error SYN-120
  g(1);
#pragma acc parallel num_gangs(1, 2)
  g(1);
#pragma acc parallel num_workers(1.5) //~ error TYP-417
  g(1);
#pragma acc parallel async(p) //~ error TYP-417
  g(1);
#pragma acc parallel async wait
  g(1);
#pragma acc parallel wait(1, f) //~ error TYP-417
  g(1);
#pragma acc parallel default(shared) //~ error SYN-120
  g(1);
#pragma acc kernels private(n) //~ error SYN-120
  g(1);
#pragma acc parallel shared(n) //~ error SYN-120
  g(1);
#pragma acc parallel copy //~ error SYN-120
  g(1);
#pragma acc parallel copy(n) copyin(n) //~ error SYN-120
  g(n);
#pragma acc parallel private(n) firstprivate(n) //~ error SYN-120
  n = 1;
#pragma acc parallel reduction(+: n) firstprivate(n) //~ error SYN-120
  n = 1;
#pragma acc parallel loop private(n) firstprivate(n)
  for (int i = 0; i < 4; i++) n = 1;
#pragma acc parallel reduction(n) //~ error SYN-120
  n = 1;
#pragma acc parallel copy(s.n) copyin(s.p)
  g(s.n);
#pragma acc nothing //~ warning SYN-117
#pragma acc //~ error SYN-120
}
void lists(int *q) {
#pragma acc parallel copy(a[2:4], q[0:n], b[1:2][0:5])
  g(1);
#pragma acc parallel copy(a[-1:4]) //~ error SYN-120
  g(1);
#pragma acc parallel copy(a[1:-4]) //~ error SYN-120
  g(1);
#pragma acc parallel copy(a[11:]) //~ error SYN-120
  g(1);
#pragma acc parallel copy(a[6:5]) //~ error SYN-120
  g(1);
#pragma acc parallel copy(b[1:2][0:6]) //~ error SYN-120
  g(1);
#pragma acc parallel copy(q[:]) //~ error SYN-120
  g(1);
#pragma acc parallel copy(n[0:1]) //~ error SYN-120
  g(1);
#pragma acc parallel copy(a[0:1] n) //~ error SYN-120
  g(1);
#pragma acc parallel copy(g) //~ error SYN-111
  g(1);
#pragma acc parallel copy(nobody) //~ error TYP-101
  g(1);
#pragma acc parallel deviceptr(n) //~ error SYN-120
  g(1);
#pragma acc parallel deviceptr(q[0:4]) //~ error SYN-120
  g(1);
#pragma acc host_data use_device(n) //~ error SYN-120
  g(1);
#pragma acc host_data //~ error SYN-120
  g(1);
#pragma acc enter data attach(q)
#pragma acc enter data attach(n) //~ error SYN-120
#pragma acc enter data //~ error SYN-120
#pragma acc enter copyin(a) //~ error SYN-120
#pragma acc exit data copyin(a) //~ error SYN-120
#pragma acc update async //~ error SYN-120
#pragma acc update self(a[0:2], a[4:2]) device(n)
#pragma acc declare //~ error SYN-120
#pragma acc cache(a[0:4])
#pragma acc cache(a) //~ error SYN-120
#pragma acc cache a[0:4] //~ error SYN-120
#pragma acc cache(a[0:4]) n //~ error SYN-120
#pragma acc atomic read write //~ error SYN-120
  n = m;
#pragma acc atomic seq_cst //~ error SYN-120
  n++;
#pragma acc atomic //~ error SYN-112
  n = m;
}
#pragma acc routine worker
void for_workers(void);
#pragma acc routine
void for_one(void);
void places(void) {
  for (int i = 0; i < 4; i++) {
#pragma acc loop //~ error SYN-121
    for (int j = 0; j < 4; j++) g(j);
  }
#pragma acc parallel
  {
#pragma acc kernels //~ error SYN-121
    g(1);
#pragma acc data copy(n) //~ error SYN-121
    g(1);
#pragma acc update self(n) //~ error SYN-121
#pragma acc loop gang
    for (int i = 0; i < 4; i++) {
#pragma acc loop gang //~ error SYN-121
      for (int j = 0; j < 4; j++) g(j);
#pragma acc loop worker
      for (int j = 0; j < 4; j++) {
#pragma acc loop gang //~ error SYN-121
        for (int k = 0; k < 4; k++) g(k);
#pragma acc loop vector
        for (int k = 0; k < 4; k++) g(k);
        for_workers(); //~ error SYN-121
        for_one();
      }
      for_workers();
    }
#pragma acc loop vector
    for (int i = 0; i < 4; i++) {
#pragma acc loop worker //~ error SYN-121
      for (int j = 0; j < 4; j++) g(j);
    }
#pragma acc loop seq gang //~ error SYN-120
    for (int i = 0; i < 4; i++) g(i);
#pragma acc loop auto vector //~ error SYN-120
    for (int i = 0; i < 4; i++) g(i);
#pragma acc loop gang(num: 5) //~ error SYN-120
    for (int i = 0; i < 4; i++) g(i);
#pragma acc loop gang(static: 5)
    for (int i = 0; i < 4; i++) g(i);
#pragma acc loop collapse(2)
    for (int i = 0; i < 4; i++) g(i); //~ error SYN-112
#pragma acc loop collapse(0) //~ error SYN-120
    for (int i = 0; i < 4; i++) g(i);
#pragma acc loop tile(0) //~ error SYN-120
    for (int i = 0; i < 4; i++) g(i);
#pragma acc loop
    for (int i = 0; i < 4; i++) if (i == n) break; //~ error SYN-115
#pragma acc loop
    for (;;) g(1); //~ error SYN-112
#pragma acc loop
    g(1); //~ error SYN-112
    if (n) return; //~ error SYN-115
  }
#pragma acc kernels
  {
#pragma acc loop gang(num: 5, static: *)
    for (int i = 0; i < 4; i++) g(i);
#pragma acc loop gang(5, 6) //~ error SYN-120
    for (int i = 0; i < 4; i++) g(i);
#pragma acc loop vector(num: 5) //~ error SYN-120
    for (int i = 0; i < 4; i++) g(i);
#pragma acc loop vector(length: 5)
    for (int i = 0; i < 4; i++) g(i);
#pragma acc loop worker(f) //~ error TYP-417
    for (int i = 0; i < 4; i++) g(i);
  }
  if (n)
#pragma acc update self(n) //~ error SYN-110
    g(1);
#pragma acc parallel default(none)
  g(n); //~ error TYP-392
#pragma acc data default(none)
#pragma acc parallel copyin(m)
  g(m + n); //~ error TYP-392
#pragma acc data default(none)
#pragma acc data default(present)
#pragma acc parallel
  g(m + n);
}
int here, there, everywhere[4];
#pragma acc declare create(there) copyin(everywhere)
#pragma acc declare create(there) //~ error SYN-121
#pragma acc declare copy(here) //~ error SYN-120
#pragma acc declare create(everywhere[0:2]) //~ error SYN-120
#pragma acc parallel //~ error SYN-120
#pragma acc routine gang
int shared_out(int *q) {
  int all = 0;
#pragma acc loop gang reduction(+: all) //~ error SYN-121
  for (int i = 0; i < 4; i++) all += q[i];
#pragma acc loop reduction(+: all) //~ error SYN-121
  for (int i = 0; i < 4; i++) all += q[i];
#pragma acc loop gang
  for (int i = 0; i < 4; i++) {
#pragma acc loop vector reduction(+: all)
    for (int j = 0; j < 4; j++) all += q[j];
  }
#pragma acc parallel //~ error SYN-121
  all++;
  return all + there + everywhere[1] + here; //~ error SYN-121
}
#pragma acc routine vector
void in_vectors(int *q) {
#pragma acc loop vector
  for (int i = 0; i < 4; i++) q[i]++;
#pragma acc loop worker //~ error SYN-121
  for (int i = 0; i < 4; i++) q[i]++;
  for_workers(); //~ error SYN-121
#pragma acc routine //~ error SYN-120
}
#pragma acc routine gang worker //~ error SYN-120
void two_ways(void);
#pragma acc routine worker(5) //~ error SYN-120
void five_ways(void);
#pragma acc routine vector
void in_vectors(int *q);
#pragma acc routine seq //~ error SYN-121
void in_vectors(int *q);
#pragma acc routine(nobody) //~ error SYN-120
#pragma acc routine(here) //~ error SYN-120
#pragma acc routine(lists) //~ error SYN-120
#pragma acc routine(g, places) //~ error SYN-120
#pragma acc routine //~ error SYN-120
int no_function;
