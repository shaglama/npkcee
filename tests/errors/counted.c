/* npkcee: -std=gnu17 -Wall -Wextra */
// counted_by goes with an array at the end of a struct, or a pointer, and with a member that's a whole number.
struct S { int n; char a[] __attribute__((counted_by(n))); };
struct T { unsigned char n; int x; int v[] __attribute__((__counted_by__(n))); };
struct U { int n; char b[4] __attribute__((counted_by(n))); }; //~ error TYP-330
struct V { int n; char a[] __attribute__((counted_by(m))); }; //~ error TYP-330
struct W { char *p __attribute__((counted_by(n))); int n; void (*q)(void) __attribute__((counted_by(n))); }; //~ error TYP-330
struct X { float n; char a[] __attribute__((counted_by(n))); }; //~ error TYP-330
struct Y { struct { int n; }; int k; char a[] __attribute__((counted_by(n))); };
struct Z { struct { int n; } s; int k; char a[] __attribute__((counted_by(n))); }; //~ error TYP-330
struct Q { int n; char a[] __attribute__((counted_by())); }; //~ error SYN-002
struct R { int n; char a[] __attribute__((counted_by(3))); }; //~ error SYN-002
struct O { int n; int m __attribute__((counted_by(n))); }; //~ error TYP-330
int last = ; //~ error SYN-032
