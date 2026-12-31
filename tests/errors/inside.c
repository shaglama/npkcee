/* npkcee: -std=gnu17 -Wall -Wextra -Wpedantic -Wtrampolines */
// Functions inside others, structs of variable size, parameters that are told of first, and variables in registers.
int f12(int n) { int unused(void) { return 1; } return n; } //~ warning SYN-061 TYP-230
int apply(int (*f)(int));
int f13(int n) { int g(int x) { return x + n; } return apply(g); } //~ warning SYN-061 TYP-348
int f1(void) { __label__ l; int g(void) { l: goto l; } l: return g(); } //~ warning SYN-103 SYN-061 error SYN-053
int f2(void) { int g(int x) { return x; } int g(int y) { return y; } return g(1); } //~ warning SYN-061 SYN-061 error TYP-150
int f3(void) { auto int g(int); return 1; } //~ warning SYN-060 error TYP-346
int f4(void) { auto int g(int); long g(int x) { return x; } return g(1); } //~ warning SYN-060 SYN-061 error TYP-043
int f5(void) { static int g(int x) { return x; } return g(1); } //~ warning SYN-061 error SYN-060
int f6(void) { extern int g(int x) { return x; } return g(1); } //~ warning SYN-061 error SYN-060
int f7(void) { int g(int x) { return x; } static int (*p)(int) = g; return p(1); } //~ warning SYN-061 error CEV-003
int f8(int n) { while (n) { int g(void) { break; return 1; } n -= g(); } return 0; } //~ warning SYN-061 error SYN-052
int f9(int n) { switch (n) { case 1:; int g(void) { case 2: return 1; } return g(); } return 0; } //~ warning SYN-061 error SYN-050
int f10(int n) { goto l; int a[n]; int g(void) { return a[0]; } l: return g(); } //~ warning SYN-061 error SYN-055
int f11(int n) { { int g(void) { return 1; } n += g(); } return g(); } //~ warning SYN-061 error TYP-100
int f14(int n) { struct s { int a; char b[n]; } x = { 1 }; return x.a; } //~ warning TYP-061 error TYP-147
int f15(int n) { struct s { int (*p)[n]; int k; }; struct s x = { 0, 1 }; return x.k; } //~ warning TYP-061
int f16(int n) { static struct { char b[n]; } x; return x.b[0]; } //~ warning TYP-061 error TYP-144
struct { char b[]; int c; } f17; //~ error TYP-069 warning TYP-358
int f18(int n; int v[n], int n) { return v[0]; } //~ warning SYN-100
int f19(int n; int v[n]) { return v[0]; } //~ warning SYN-100 error TYP-350
int f20(int n; long n) { return n; } //~ warning SYN-100 error TYP-043
void f21(struct { int x; } *p); //~ warning TYP-325
void f22(union { int x; } *p);
register unsigned long sp asm("rsp"); //~ warning SYN-062
register void *keep asm("rbx"); //~ error TYP-351 warning SYN-062
register int plain; //~ error SYN-062 warning SYN-062
register long three asm("rsp") = 3; //~ warning SYN-062 error TYP-351
void *f23(void) { return &sp; } //~ error TYP-019
int f24(int n) { do n++; while (n < ({ if (n) break; 3; })); return n; } //~ error SYN-052 warning SYN-103
int printf(const char *, ...);
int f25(int n) { struct { char b[n]; } x; return printf("", x); } //~ warning TYP-061 error TYP-349 warning TYP-259 TYP-262
int f26(int n, ...) { struct s { char b[n]; }; __builtin_va_list l; __builtin_va_start(l, n); return __builtin_va_arg(l, struct s).b[0]; } //~ warning TYP-061 error TYP-349
int last = ; //~ error SYN-032
