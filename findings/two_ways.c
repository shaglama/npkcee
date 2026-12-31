/* `gcc -O2 two_ways.c` with GCC 15.2 makes a program that prints "3 4"; with -O0 and -O1, and with npkcee, it prints "103 4". The function has two `goto *`,
   each in a `({ })` with labels of its own, and from -O2 on GCC loses the `n * 100` that's worked out before the second. See FINDINGS.md. */
int printf(const char *, ...);
int sum;
__attribute__((noinline, noclone)) int f(int n, long m) {
    sum = ({ static void *const t[] = { &&a, &&b }; int k = 2; goto *t[n]; b: k += 1; a: k += 1; k; });
    return n * 100 + ({ int k = 0; static void *const t[] = { &&c }; goto *t[0]; c: k += m; k; });
}
int main(void) {
    printf("%d ", f(1, 3));
    printf("%d\n", sum);
}
