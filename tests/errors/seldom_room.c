/* npkcee: -std=gnu17 -Wall -Walloca -Walloca-larger-than=100 -Wvla-larger-than=1kB -Wfree-labels -Wextra -O1 */
// Room on the stack, alignment that a packed struct doesn't have, and other seldom warnings.
#include <alloca.h>
#include <stddef.h>
void use(void *);
void room(size_t n, size_t m) {
  use(alloca(100)); //~ warning TYP-419
  use(alloca(101)); //~ warning TYP-419 warning TYP-418
  use(__builtin_alloca(n)); //~ warning TYP-419 warning TYP-418
  if (m < 50) use(alloca(m)); //~ warning TYP-419
  while (n--) use(alloca(8)); //~ warning TYP-419 warning TYP-418
  const int k = 1000, l = 1024;
  char a[k], b[l + 1]; //~ warning TYP-418
  use(a); use(b);
}
struct __attribute__((aligned(8))) S8 { char a[8]; };
struct plain { char c; int i; long l; };
typedef int wide __attribute__((aligned(16)));
struct __attribute__((packed)) P1 { struct S8 s8; }; //~ warning TYP-420
struct __attribute__((packed, aligned(8))) P2 { struct S8 s8; };
struct __attribute__((packed, aligned(8))) P3 { char c; struct S8 s8[2]; }; //~ warning TYP-420
struct __attribute__((packed)) P4 { char c; struct plain p; int i; };
struct __attribute__((packed)) P5 { wide w; }; //~ warning TYP-420
int labels(int n) {
  register volatile int r asm("r12"); //~ warning TYP-422
  r = 1; use((void *) (size_t) r);
  switch (n) { case 1: use(0); default: } //~ warning SYN-102
  switch (n) { case 1: use(0); default: use(&n); } //~ warning TYP-232
  goto out;
out: int k = 2; //~ warning SYN-102
  return k;
}
__attribute__((nothrow, malloc)) void *target(size_t n);
void *target(size_t n) { return (void *) n; }
void *same(size_t) __attribute__((alias("target"), nothrow, malloc));
void *less(size_t) __attribute__((alias("target"))); //~ warning TYP-421
