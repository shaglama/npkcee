/* npkcee: -std=gnu23 -Wpedantic */
// `_Defer`, and where it can't lead.
int g(void);
int f1(void) { _Defer return 1; return 2; } //~ warning SYN-103 error SYN-109
void f2(void) { _Defer { goto out; } out:; } //~ warning SYN-103 error SYN-064
void f3(void) { __label__ out; _Defer { goto out; } out:; } //~ warning SYN-103 SYN-103 error SYN-109
void f4(int c) { while (c) { _Defer break; } } //~ warning SYN-103 error SYN-052
void f5(int c) { while (c) { _Defer { continue; } } } //~ warning SYN-103 error SYN-052
void f6(int c) { switch (c) { case 1: _Defer g(); case 2: g(); } } //~ warning SYN-103 error SYN-055
void f7(int c) { goto in; { _Defer g(); in: g(); } } //~ warning SYN-103 error SYN-055
void f8(int c) { goto in; _Defer g(); in: g(); } //~ warning SYN-103 error SYN-055
void f9(int c) { back: _Defer g(); if (c) goto back; } //~ warning SYN-103
void f10(int c) { _Defer { int i = 0; back: if (i++ < 3) goto back; } } //~ warning SYN-103
void f11(int c) { _Defer; } //~ warning SYN-103
void f12(int c) { _Defer int x = 1; } //~ warning SYN-103 error SYN-032
int f13(void) { _Defer { _Defer { return 1; } } return 2; } //~ warning SYN-103 error SYN-109
void f14(int c) { switch (c) { case 1: { _Defer g(); break; } case 2: g(); } } //~ warning SYN-103
_Defer g(); //~ error SYN-015 SYN-002
int last = ; //~ error SYN-032
