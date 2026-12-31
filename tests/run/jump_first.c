// A `goto *` in the first block of a function, with an array of its own there. LLVM would need for ever for it: findings/no_end.c.
#include <stdio.h>
__attribute__((noinline)) static void fill(long *a) { for (int i = 0; i < 8; i++) a[i] = a[i] % 1000 + i * 11 + 1; }
long f(int n, long *q) {
    long a[8] = { 1, 2, 3 };
    static void *const t[] = { &&x, &&y };
    fill(a);
    long *p = &a[4];
    goto *t[n];
x:  fill(q);
    p = q;
y:  return *p + a[2];
}
int main(void) { long q[8] = { 7 }; printf("%ld ", f(0, q)); printf("%ld %ld\n", f(1, q), q[0]); }
