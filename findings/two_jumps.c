/* `gcc -O2 -c two_jumps.c` stops GCC 15.2 with "internal compiler error: Bus error", in its pass `ealias`. There are two `goto *` in one expression, each with labels
   of its own in a `({ })`, and a call between them that's put in place. At -O0 the program is built, and prints 25 and 21. See FINDINGS.md. */
int printf(const char *, ...);
static int add(int a, int b) { return a + b; }
#define JUMP(n) ({ __label__ x, y; static void *const t[] = { &&x, &&y }; int k = 1; goto *t[(n) & 1]; x: k = 5; y: k; })
int f(int n, int m) { return add(n * 3, JUMP(m)) + JUMP(n); }
int main(void) {
    printf("%d %d\n", f(5, 2) + 4, f(5, 1) + 4);
}
