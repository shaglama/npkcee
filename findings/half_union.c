/* A union of a __float128 and of a struct with a double and an int goes in one register for floating-point numbers and one for whole numbers: the ABI looks at
   each eight bytes by themselves, and the first eight are floating-point whichever member it is. GCC does that. Clang 20.1.8 has both in registers for whole
   numbers, so a function from one gets something else from the other.

       gcc -O2 -c findings/half_union.c -o one.o && clang-20 -O2 -DOTHER findings/half_union.c one.o && ./a.out          prints 0 or anything, and should print 2.5 */
#include <stdio.h>
union half { __float128 all; struct { double a; int b; } parts; };
double first(union half u);
#ifdef OTHER
int main(void) { union half u; u.parts.a = 2.5; u.parts.b = 7; printf("%g\n", first(u)); return 0; }
#else
double first(union half u) { return u.parts.a; }
#endif
