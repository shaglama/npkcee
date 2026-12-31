/* npkcee: -Wall -Wno-unused */
// Attributes that came with GCC 15, where they don't fit.
struct a { int n; int a[1] __attribute__((strict_flex_array(4))); }; //~ error TYP-052
struct b { int n __attribute__((strict_flex_array(1))); }; //~ error TYP-052
struct c { int n; int a[1] __attribute__((strict_flex_array(3))); };
int some(const int *p, unsigned n) __attribute__((nonnull_if_nonzero(1, 2)));
int f1(void) { return some(0, 0); }
int f2(void) { return some(0, 3); } //~ warning TYP-267
int f3(unsigned n) { return some(0, n); }
int f4(int *p) { return some(p, 3); }
int number(int p, unsigned n) __attribute__((nonnull_if_nonzero(1, 2))); //~ warning TYP-*
int real(int *p, double n) __attribute__((nonnull_if_nonzero(1, 2))); //~ warning TYP-*
int few(int *p) __attribute__((nonnull_if_nonzero(1, 2))); //~ warning TYP-*
