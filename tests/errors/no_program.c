/* npkcee: -std=gnu17 */
// A hundred ways to write what isn't C, or what can't be so.
int fa0(_Atomic int); int fa0(int); //~ error TYP-043
int fb0(int x) { return x; } int fb0(_Atomic int); //~ error TYP-043
int fc0(const int); int fc0(int);
int fd0(x) _Atomic int x; { return x; }
void fd1(int); void fd1(x) _Atomic int x; { } //~ error TYP-043
_Atomic char s0[] = ""; //~ error TYP-125
const char s1[] = "a"; volatile char s2[] = "b";
_Atomic int *ap; int fe0(int *); void fe1(void) { fe0(ap); } //~ warning TYP-004
extern int ex1; extern const int ex1; //~ error TYP-043
extern int *ex2; extern const int *ex2; //~ error TYP-043
const int ff(void); int ff(void);
_Atomic int fg(void); int fg(void); //~ error TYP-043
int fh(void); const int fh(void) { return 0; }
typeof(fh) fh; volatile int fi(void); int fi(void);
static int nd1(void); int nd2(void) { return nd1(); } //~ warning TYP-363
static int nd3(void); int nd4(void) { return sizeof(nd3()); }
static int nd5(void);
extern int va1[1 + ((long)(void *)0)]; //~ warning TYP-427
int va2[(int)1.5]; int va3 = sizeof(int[(int)(double)2.0]); //~ warning TYP-427
static int va4[(long)&va3]; //~ error TYP-084
struct m1 { struct { int a; }; int a; }; //~ error TYP-068
struct m2 { int a; union { int b; struct { char a; }; }; }; //~ error TYP-066
struct m3 { int a; int b; int a; }; //~ error TYP-068
union m4 { int a; float a; }; //~ error TYP-068
struct str { int len; char s[]; }; void fs1(void) { struct str h = { 0, {} }; }
void fs2(void) { struct str h = { 0, "abc" }; } //~ error TYP-128
void fs3(void) { static struct str h = { 0, "abc" }; }
struct str fs4[2] = { { 1, "a" }, { 2, "b" } }; //~ error TYP-127
void fl1(void) { (void)&&nolabel; } //~ error SYN-064
void fl2(void) { __label__ d; __extension__ (void)&&d; } //~ error SYN-064
void fl3(void) { __label__ d; }
int fm1(void) { return __builtin_isgreater(0, 0); } //~ error TYP-162
int fm2(void) { return __builtin_isunordered(1, 2.0); }
int fm3(int x) { return __builtin_isnan(x); } //~ error TYP-162
int fm4(int x) { return __builtin_isinf(x); } //~ error TYP-162
int fm5(void *p) { return __builtin_isless(p, 1.0); } //~ error TYP-162
_Bool bo; void fn1(void) { __atomic_fetch_add(&bo, 1, 5); } //~ error TYP-165
void fn2(void) { __sync_fetch_and_add(&bo, 1); } //~ error TYP-165
void fn3(void) { __atomic_fetch_or(&bo, 1, 5); } //~ error TYP-165
void fn4(void) { __atomic_store_n(&bo, 1, 5); }
void fn5(void) { __sync_bool_compare_and_swap(&bo, 1, 0); }
_Atomic int at; void fo1(int a) { __builtin_add_overflow(a, 1, &at); } //~ error TYP-163
enum en { EN } ev; void fo2(int a) { __builtin_add_overflow(a, 1, &ev); } //~ error TYP-163
void fo3(int a) { __builtin_add_overflow(a, 1, &bo); } //~ error TYP-163
const int ci; void fo4(int a) { __builtin_add_overflow(a, 1, &ci); } //~ error TYP-163
void fo5(int a) { __builtin_add_overflow(a, 1.0, &a); } //~ error TYP-163
void fo6(int a) { __builtin_add_overflow(a, 1, a); } //~ error TYP-163
void fo7(int a) { float f; __builtin_add_overflow(a, 1, &f); } //~ error TYP-163
struct in; void fp1(void) { struct in x; } //~ error TYP-142
void fp2(void) { extern struct in x; }
void fq1(int n) { int a[n]; goto l; { int b[n]; l:; } } //~ error SYN-055
int fr1(int n, int a[*]) { return 0; } //~ error SYN-023
int fr2(int n, int a[*]);
int fr3(int a[*][*]);
int fr4[*]; //~ error SYN-023
int (*fr5)[*]; //~ error SYN-023
int fr6(int (*)[*]);
int ft1(void) { typedef int T; T: return 0; }
int ft2(void) { int x = { }; return x; }
void fu1(void) { int a[] = { [0 ... 2] = 1, [-1] = 2 }; } //~ error TYP-123
void fu2(void) { int a[2] = { [2] = 1 }; } //~ error TYP-123
void fu3(void) { int a[2] = { [1.0] = 1 }; } //~ error CEV-001
void fu4(int n) { int a[2] = { [n] = 1 }; } //~ error CEV-001
void fu5(void) { int a[4] = { [3 ... 1] = 1 }; } //~ error TYP-123
void fu6(void) { struct { int x; } a = { .y = 1 }; } //~ error TYP-030
void fu7(void) { int a = { .y = 1 }; } //~ error SYN-032
void fu8(void) { int a = { [0] = 1 }; } //~ error SYN-032
int fv1(void) { return 08; } //~ error LEX-040
int fv2(void) { return 0x; } //~ error LEX-040
int fv3(void) { return 1.0ll; } //~ error LEX-040
int fv4(void) { return 1lul; } //~ error LEX-040
int fv5(void) { return 1Ll; } //~ error LEX-040
int fv6(void) { return 0b12; } //~ error LEX-040
int fv7(void) { return 1.0e; } //~ error LEX-040
int fv8(void) { return 0x1.0; } //~ error LEX-040
int fv9(void) { return ''; } //~ error LEX-019
int fw1(void) { return 'abcde'; } //~ warning LEX-020
int fw2(void) { return L''; } //~ error LEX-019
int fw3(void) { return u'ab'; } //~ warning LEX-020
int fw4(void) { return '\q'; } //~ warning LEX-018
int fw5(void) { return "\xz"[0]; } //~ error LEX-015
void fx1(void) { int x; x(); } //~ error TYP-107
void fx2(void) { int x; *x; } //~ error TYP-016
void fx3(void) { int x; x[1]; } //~ error TYP-016
void fx4(void) { struct in *p; p->x; } //~ error TYP-001
void fx5(void) { struct in *p; *p; } //~ error TYP-001
void fx6(void) { struct in *p; p + 1; } //~ error TYP-013
void fx7(void) { void *p; p[1]; } //~ warning TYP-362
void fx8(void) { int a[2]; a = 0; } //~ error TYP-026
void fx9(void) { fx8 = 0; } //~ error TYP-025
void fy1(void) { fx8++; } //~ error TYP-025
void fy2(void) { int a[2]; a++; } //~ error TYP-026
void fy3(void) { (int)1 = 2; } //~ error TYP-025
void fy4(void) { 1++; } //~ error TYP-025
void fy5(void) { int a, b; a + b = 1; } //~ error TYP-025
void fy6(void) { int a, b; (a ? a : b) = 1; } //~ error TYP-025
void fy7(void) { int a, b; (a, b) = 1; } //~ error TYP-025
void fy8(void) { sizeof(void()); }
int fz1(void) { return sizeof(struct in); } //~ error TYP-112
int last = ; //~ error SYN-032
