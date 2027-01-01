/* npkcee: -std=gnu17 -Wall -Wextra */
// Two ways to call functions, pointers into segments, and __builtin_tgmath.
#define M __attribute__((ms_abi))
M int f(int); int g(int);
int (*p)(int) = f; int (M *q)(int) = f; M int (*r)(int) = f; //~ error TYP-004
M int k(int); int k(int x) { return x; } //~ error TYP-043
void take(int (M *cb)(int)); void pass(void) { take(f); take(g); } //~ error TYP-004
M __attribute__((sysv_abi)) int both(int); //~ error TYP-352
#define N __attribute__((preserve_none))
#define K __attribute__((preserve_most))
#pragma GCC diagnostic ignored "-Wpedantic"
N int none(int); K int most(int); int plain(int); int (N *to_none)(int) = none; int (*to_plain)(int) = none; //~ error TYP-004
int (K *to_most)(int) = most; int (K *mixed)(int) = none; //~ error TYP-004
N K int all_of_it(int); //~ error TYP-352
N M int windows(int); //~ error TYP-352
N int any(int n, ...); //~ error TYP-352
K int some(int n, ...); N int tail(int a) { __attribute__((musttail)) return none(a); }
N int no_tail(int a) { __attribute__((musttail)) return plain(a); } //~ error TYP-332
N int not_a_function; //~ warning TYP-052
M int number; //~ warning TYP-052
M int va(int n, ...) { __builtin_va_list ap; __builtin_va_start(ap, n); return n; } //~ error TYP-353
int vb(int n, ...) { __builtin_ms_va_list ap; __builtin_ms_va_start(ap, n); return n; } //~ error TYP-353
M int vc(int n, ...) { int ap; __builtin_ms_va_start(ap, n); return n; } //~ error TYP-161
struct s { int a; };
int *far_away(int __seg_gs *x) { return x; } //~ error TYP-354
int __seg_gs *into(int *x) { return x; } //~ error TYP-354
int *cast(int __seg_gs *x) { return (int *)x; } //~ warning TYP-354
int *either(int __seg_gs *x, int *y, int c) { return c ? x : y; } //~ error TYP-354
void local(void) { int __seg_fs there; static __seg_gs int here; here = 1; } //~ error TYP-355
void param(int __seg_gs x); //~ error TYP-355
struct m { __seg_fs int member; }; //~ error TYP-355
int shared(int __seg_gs *x) { return __atomic_load_n(x, 5) + __sync_fetch_and_add(x, 1); } //~ error TYP-354 TYP-354
struct s copy(struct s __seg_gs *x) { return *x; }
double real(double); _Complex double cplx(_Complex double); double two(double, double);
double t1(void) { return __builtin_tgmath(real, cplx, 1.0) + __builtin_tgmath(real); } //~ error TYP-356
double t2(int x) { return __builtin_tgmath(real, two, 1.0) + __builtin_tgmath(x, 1.0) + __builtin_tgmath(two, 1.0); } //~ error TYP-356 TYP-356 TYP-356
int last = ; //~ error SYN-032
