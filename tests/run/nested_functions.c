// GNU's functions inside others: their variables, themselves, their addresses, and jumps out of them.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
struct big { long a[5]; };
static int apply(int (*f)(int), int n) { int r = 0; for (int i = 0; i < n; i++) r += f(i); return r; }
int sum(int a) {
    int total = 0;
    int add(int b) { total += b * a; return total; }
    for (int i = 0; i < 4; i++) add(i);
    int more = apply(add, 3);
    return total * 100 + more;
}
int fact(int n) { int go(int k) { return k < 2 ? 1 : k * go(k - 1); } return go(n) + n; }
int deep(int a) {
    int b = a + 1;
    int one(int c) {
        int d = b * c;
        int two(int e) {
            int three(void) { b++; return a + b + c + d + e; }
            return three() + three();
        }
        return two(d) + apply(two, 2);
    }
    return one(3) + b;
}
int parity(int n) {
    auto int odd(int);
    int even(int k) { return k == 0 ? 1 : odd(k - 1); }
    int odd(int k) { return k == 0 ? 0 : even(k - 1); }
    return even(n) * 10 + (n > 3 ? apply(odd, 4) : 0);
}
struct big make(int n) {
    struct big r;
    struct big other(int k) { struct big q; for (int i = 0; i < 5; i++) q.a[i] = n * k + i; return q; }
    r = other(3);
    return r;
}
int rows(int n, int m) {
    int t[n][m];
    void fill(int from) { for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) t[i][j] = from + i * m + j; }
    int trace(int k, int x[k][m]) { int r = 0; for (int i = 0; i < k && i < m; i++) r += x[i][i]; return r + sizeof x[0] + sizeof t; }
    fill(5);
    return trace(n, t);
}
int many(int first, ...) {
    int count = 0;
    int all(const char *what, ...) { va_list ap; va_start(ap, what); int r = 0; for (int i = 0; i < first; i++) { r += va_arg(ap, int); count++; } va_end(ap); return r; }
    return all("x", 1, 2, 3, 4) * 100 + count;
}
int cleaned(void) {
    int n = 0;
    void done(int *p) { n += *p; }
    { __attribute__((cleanup(done))) int k = 7; n = 1; }
    return n;
}
int cmpby(int key) {
    int v[] = { 5, 3, 9, 1, 7 };
    int order(const void *a, const void *b) { int x = *(int *)a ^ key, y = *(int *)b ^ key; return (x > y) - (x < y); }
    qsort(v, 5, sizeof *v, order);
    int r = 0; for (int i = 0; i < 5; i++) r = r * 10 + v[i];
    return r;
}
int jumps(int n) {
    __label__ out, again;
    volatile int seen = 0;
    int k = 0;
    void go(int i) { if (i == 3) goto out; if (i == 100) goto again; seen++; }
    int far(int i) { go(i); return i; }
    for (int i = 0; i < 10; i++) { k += i; far(i); }
    return -1;
out:
    k += 1000;
    if (n) { n = 0; far(100); }
    return k + seen;
again:
    k += 10000;
    goto out;
}
int vla(int n) {
    __label__ out;
    int r = 0;
    { char a[n * 100]; memset(a, 1, n * 100);
      void go(int i) { r += a[i]; if (i > 3) goto out; }
      for (int i = 0; i < 100; i++) { char b[i * 50 + 1]; b[i] = 1; r += b[i]; go(i); } }
    r = -1;
out:;
    char c[200]; memset(c, 2, 200);
    return r + c[7];
}
int old(a) int a; { int g(b, c) int b; char c; { return a * b + c; } return g(3, 4); }
int main(void) {
    printf("%d %d %d %d\n", sum(3), fact(5), deep(2), parity(4));
    struct big b = make(7); printf("%ld %ld\n", b.a[0], b.a[4]);
    printf("%d %d %d %d\n", rows(3, 4), many(4), cleaned(), cmpby(6));
    printf("%d %d %d %d\n", jumps(0), jumps(1), vla(3), old(5));
}
