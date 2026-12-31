/* `goto *` in values, more than one of them in an expression, each with labels of its own. And arrays of variable length whose place on the stack
   is another's right after: what's read from the first is read before that (LLVM's code generator moves it, if it isn't told: see STAYS). */
#include <stdio.h>
typedef unsigned long long U;
#define J(n) ({ __label__ x, y, z; static void *const t[] = { &&x, &&y }; U k = 1; goto *t[(n) & 1]; x: k = 5; goto z; y: k += 7; z: k; })

static U add(U a, U b, U c) { return a + b * 10 + c * 100; }
__attribute__((noinline)) static U twice(U n, U m) { return add(n * 3, J(n), J(m)) + n * J(n + 1); }
__attribute__((noinline)) static U around(U n) {        // out of a value too, with one of the labels outside
    void *t[] = { &&a, &&b, &&out };
    U s = 0;
again:
    goto *t[n & 1];
a:  s += J(s) * n + ({ if (n > 20) goto *t[2]; J(n) * s; });
b:  s++;
    if (n++ < 50) goto again;
out:
    return s;
}
__attribute__((noinline)) static U by_distance(int n) {
    static const int t[] = { &&a - &&a, &&b - &&a, &&c - &&a };
    U r = 0;
    for (int i = 0; i < n; i++) {
        goto *(&&a + t[i % 3]);
        a: r += J(i); continue;
        b: r = r * 3 + ({ if (i == 7) break; J(r); }); continue;
        c: r ^= i;
    }
    return r;
}

__attribute__((noinline)) static U rows(U a, U b) {
    __int128 x = ({
        int n = 2 + a % 5, v[n][n + 1];
        for (int i = 0; i < n; i++) for (int j = 0; j < n + 1; j++) v[i][j] = 1;
        int (*p)[n + 1] = v;
        p++;
        (U) (*p)[1 % n] + 1 + sizeof *p;
    });
    x = ({
        int m = 2 + b % 5, w[m];
        for (int i = 0; i < m; i++) w[i] = (int) ((U) i * 7);
        (U) w[(U) x % m] + sizeof w + 1;
    });
    return x;
}
static inline int from_stack(int n) {                   // its place is given back when it's put in place of the call
    int *v = __builtin_alloca(n * sizeof *v);
    for (int i = 0; i < n; i++) v[i] = i + 40;
    return v[n - 1];
}

int main(void) {
    printf("%llu %llu %llu\n", twice(1, 2), twice(2, 3), around(1));
    printf("%llu %llu\n", by_distance(5), by_distance(40));
    printf("%llu %llu %llu\n", rows(14, 15), rows(1027478717159, 116073688024), rows(4, 1));
    int sum = 0;
    for (int i = 1; i < 9; i++) sum = sum * 3 + from_stack(i) + from_stack(10 - i);
    printf("%d\n", sum);
}
