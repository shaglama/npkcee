/* npkcee: -Wall -Wextra -Wpedantic -Wno-unused */
// Attributes for the optimizer and the processor, and asm outside of functions.
struct frame;
__attribute__((interrupt)) void i3(struct frame *f, unsigned long code) { }
struct __attribute__((designated_init)) named { int a, b; } n1 = { 1, 2 }, n2 = { .a = 1, .b = 2 }, n3 = { .b = 1 }, n4 = { 5 }; //~ warning TYP-345 TYP-345 TYP-345 TYP-271
struct named n5[2] = { { 1 }, { .a = 2 } }; //~ warning TYP-345 TYP-271
enum __attribute__((flag_enum)) flags { A = 1, B = 2 };
void f2(enum flags f) { switch (f) { case A: case B: break; case A | B: break; case 4: break; } } //~ warning TYP-241
void *m1(void) __attribute__((assume_aligned(3))); //~ warning TYP-052
void *m2(void) __attribute__((assume_aligned(16, 4)));
void f3(void) { for (int i = 0, g(void); i < 3; i++) ; } //~ warning SYN-056
void f4(...); //~ warning SYN-044
int v[4], x;
__asm__ volatile("nop"); //~ error SYN-054
void f5(void) { __asm__("" :: "m"(({ int k = x; k; }))); } //~ warning SYN-051 warning SYN-103
__attribute__((interrupt)) int i1(struct frame *f) { return 1; } //~ error TYP-344
__attribute__((interrupt)) void i2(int f) { } //~ error TYP-344
void f1(void) { i3(0, 1); } //~ error TYP-343
__thread int t1 __attribute__((tls_model("fast"))); //~ error TYP-052
__asm__("# %0 %1" :: "i"(5), "i"(v));
__asm__("# %0" :: "i"(x)); //~ error SYN-096
__asm__("# %2" :: "i"(5), "i"(v)); //~ error SYN-096
__asm__("# %0" :: "i"(5) : "memory"); //~ error SYN-096
void f6(int n) { __attribute__((assume(n > 5))); __attribute__((assume(n++))); __builtin_assume(n); __attribute__((assume())); } //~ error SYN-032
int last = ; //~ error SYN-032
