/* `16+%1` in an asm: LLVM leaves out the number of a place at the very top of the stack, and its assembler wants one. */
#include <stdio.h>
struct s { long a, b, c; };
static struct s all = { 7, 8, 9 };
__attribute__((noinline)) void use(struct s *p) { p->c += 1; }
__attribute__((noinline)) long top(void) { struct s x = { 1, 2, 3 }; use(&x); long y; __asm__("movq 16+%1, %0" : "=r"(y) : "m"(x)); return y; }
__attribute__((noinline)) long both(void) {
    struct s x = { 1, 2, 3 }, y = { 4, 5, 6 };
    use(&x); use(&y);
    __asm__("movups %1, %%xmm0; movups %%xmm0, %0; movq 16 + %1, %%rax; movq %%rax, 8+8+%0" : "=m"(x) : "g"(y) : "xmm0", "rax");
    return x.a * 100 + x.b * 10 + x.c;
}
__attribute__((noinline)) long through(struct s *p) { long y; __asm__("movq 4+4+%1, %0; addq 0x10+%[one], %0" : "=&r"(y) : "m"(*p), [one] "m"(*p)); return y; }
__attribute__((noinline)) long far(void) { long y; __asm__("movq 8+%1, %0" : "=r"(y) : "m"(all)); return y; }
__attribute__((noinline)) int number(int k) { __asm__("addl $1+%c1, %0" : "+r"(k) : "i"(4)); return k; }
__attribute__((noinline)) long last(void) { volatile char b[4000]; struct s x = { 1, 2, 3 }; b[1] = 1; use(&x); __asm__("addq $5, 16+%0" : "+m"(x)); return x.c + b[1]; }
__attribute__((noinline)) long pointed(struct s *p) { long y; __asm__("movq 16+(%1), %0; addq 8 + (%1), %0" : "=&r"(y) : "r"(p)); return y; }
int main(void) {
    struct s x = { 10, 20, 30 };
    printf("%ld %ld %ld %ld %d %ld %ld\n", top(), both(), through(&x), far(), number(3), last(), pointed(&x));
}
