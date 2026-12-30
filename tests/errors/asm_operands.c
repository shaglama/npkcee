/* npkcee: -std=gnu17 */
// GNU's asm with mistakes in it, which LLVM wouldn't tell of.
int i, ar[2]; void f1(int x); struct s { int a[10]; } g;
void f1(int x) { asm("" : [a] "=r"(i) : [a] "r"(x)); } //~ error SYN-107
void f2(int x) { asm goto("" : : : : l, l); l:; } //~ error SYN-107
void f3(int x) { asm goto("" : : [l] "r"(x) : : l); l:; } //~ error SYN-107
void f4(int x) { asm goto("" : : : "memory"); } //~ error SYN-054
void f5(int x) { asm goto("" : : :); } //~ error SYN-054
void f6(int x) { asm("" : : ::); } //~ error SYN-001
void f7(int x) { asm(L"nop"); } //~ error SYN-004
void f8(int x) { asm("" : "=r"(i) : L"r"(x)); } //~ error SYN-004
void f9(int x) { asm("" : : "r"(x) : L"memory"); } //~ error SYN-004 SYN-108
int f10 asm(L"bar"); //~ error SYN-004
asm volatile("nop"); //~ error SYN-054
asm goto("" : : : : l); //~ error SYN-054 SYN-096
asm inline("nop"); //~ error SYN-054
void f11(void) { asm("" : : : "nosuch"); } //~ error SYN-108
void f12(void) { asm("" : : : "123456789"); } //~ error SYN-108
void f13(void) { register int x asm("nosuch") = 1; asm("" : : "r"(x)); } //~ error TYP-351
void f14(void) { asm volatile volatile(""); } //~ error SYN-054
void f15(void) { asm const(""); } //~ error SYN-001
void f16(void) { asm("" : "r"(i)); } //~ error SYN-106
void f17(void) { asm("" : : "=r"(i)); } //~ error SYN-106
void f18(void) { asm("" : "=r"(1)); } //~ error SYN-051
void f19(void) { asm("" : "=r"(i) : "1"(i)); }
void f20(void) { asm("" : "=r"(i) : "5"(i)); }
void f21(void) { asm("%5"); }
void f22(void) { asm("%5" : : "r"(1)); }
void f23(void) { asm("%[x]" : : "r"(1)); }
void f24(void *p) { asm("" : "=r"(*p)); } //~ warning TYP-362 error SYN-106
void f25(void *p) { asm("" : : "r"(*p)); } //~ warning TYP-362 error SYN-106
void f26(void *p) { asm("" : : "m"(1)); } //~ error SYN-051
void f27(void) { asm("" : : "r"(g)); }
void f28(void) { asm("" : "=r"(g)); }
void f29(void) { asm("" : : "i"(i)); }
void f30(int x) { asm("" : : "i"(x)); }
void f31(int x) { asm("" : : "0"(x)); }
void f32(int x) { asm("" : "+r"(x), "+r"(i) : "0"(x)); }
void f33(int x) { asm("" : "=r,m"(x) : "r"(i)); } //~ error SYN-106
void f34(int x) { asm("" : "=&r"(x) : "&r"(i)); } //~ error SYN-106
void f35(int x) { asm("" : "=Z"(x)); }
void f36(int x) { asm("" : [a] "=r"(x), [a] "=r"(i)); } //~ error SYN-107
void f37(int x) { asm("" : "=r"(x) : : "ax", "ax"); }
void f38(int x) { asm("" : "=a"(x) : : "ax"); } //~ error SYN-106
void f39(int x) { asm("" : "=a"(x), "=a"(i)); } //~ error SYN-106
void f40(int x) { asm("" : : "a"(x), "a"(i)); } //~ error SYN-106
void f41(int x) { asm("" : ""(x)); } //~ error SYN-106
void f42(int x) { asm("" : : ""(x)); }
void f43(const int x) { asm("" : "=r"(x)); } //~ error SYN-051
void f44(int x) { asm("" : "=r"(x + 1)); } //~ error SYN-051
void f45(int x) { asm("" : : "r"(f1)); }
void f46(int x) { asm("%l0" : : "i"(x)); }
void f47(int x) { asm("%z0" : : "r"(x)); }
void f48(int x) { asm("%Q0" : : "r"(x)); }
void f49(int x) { asm("%"); }
void f50(int x) { asm("%" : : "r"(x)); }
void f51(int x) { asm("%[a" : : [a] "r"(x)); }
void f52(void) { asm("" : : : "cc", "memory", "redzone"); }
void f53(void) { asm("" : : : "rbx", "rsp"); }
int f54 asm("x" "y");
void f55(void) { struct { int b : 3; } z; asm("" : "=m"(z.b)); } //~ error SYN-051
void f56(void) { struct { int b : 3; } z; asm("" : "=r"(z.b)); }
void f57(void) { register int z; asm("" : "=m"(z)); } //~ error SYN-051
void f58(void) { asm("" : : "r"(ar)); }
void f59(void) { asm("" : "=r"(ar)); }
void f60(void) { asm("" : "=m"(ar)); }
int last = ; //~ error SYN-032
