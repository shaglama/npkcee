// What's declared inside the length of an array is no part of the array's own type.
#include <stdio.h>

int plain(void *q) {
    char a[sizeof(({ const int *p = q; int z[3] = { 1 }; *p + z[0]; })) + 1];
    char *b[2][sizeof(typeof(({ char **p = 0; (long)p; })))];
    char c[({ int *k = q; *k; })];
    return sizeof a + sizeof b + sizeof c + sizeof(*b) * 1000;
}

int in_a_type(void *q) {
    int n = sizeof(char[sizeof(({ int *p = q; int **pp = &p; **pp; }))]);
    char (*(*f)[sizeof(({ int (*g)(int *) = 0; !g; }))])[sizeof(({ struct { char *s[3]; } x; x; }))] = 0;
    return n + sizeof *f * 10 + sizeof **f[0] * 1000;
}

int chosen(int n, int m, int x) {
    int a[n][x ? ({ int b[m]; b[0] = 1; (int)sizeof b; }) : 4];
    a[n - 1][0] = 3;
    return sizeof a + sizeof a[0] * 1000;
}

int once(int n, int m, int x) { return sizeof(char[n++][x ? ({ char b[m][m + 1]; b[0][0] = 1; (int)sizeof b; }) : 4]) + n * 10000; }

int named(int n, int m, int x) {
    typedef char T[n][x ? ({ char b[m][m + 1]; typedef int U[m]; b[0][0] = 1; (int)sizeof b + (int)sizeof(U); }) : 4];
    T *p = 0;
    return sizeof *p + sizeof p[0][0] * 1000;
}

int given(int n) {
    int sum(int k, int a[k][({ int *z = &k; *z + 1; })]) { return sizeof a[0] + a[1][0]; }
    int all[3][4] = { { 1 }, { 2 }, { 3 } };
    return sum(n, all);
}

int main(void) {
    int seven = 7;
    printf("%d %d\n", plain(&seven), in_a_type(&seven));
    printf("%d %d\n", chosen(3, 5, 1), chosen(3, 5, 0));
    printf("%d %d\n", once(3, 5, 1), once(3, 5, 0));
    printf("%d %d\n", named(3, 5, 1), named(3, 5, 0));
    printf("%d\n", given(3));
    return 0;
}
