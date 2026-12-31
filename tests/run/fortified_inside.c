/* npkcee: -D_FORTIFY_SOURCE=2 -fopenmp -w */
// The C library's inline functions that pass on what they got, called where one function is read inside another: in a nested one, and in a region of OpenMP's.
#include <stdio.h>
#include <string.h>

static int called(int n)
{
    char text[40];
    int inner(int k) { return snprintf(text, sizeof text, "%d and %d", n, k); }
    int length = inner(n + 1);
    printf("%s: %d\n", text, length);
    return length;
}

int main(void)
{
    int all = 0;
    #pragma omp parallel num_threads(1)
    {
        char line[30];
        int deeper(void) { return sprintf(line, "%s %d", "deeper", all); }
        #pragma omp critical
        { printf("in a region: %d\n", deeper()); all += deeper(); }
        #pragma omp single
        printf("%s, %d\n", line, all);
    }
    #pragma omp parallel for reduction(+: all) num_threads(3)
    for (int i = 0; i < 10; i++) {
        char t[20];
        all += snprintf(t, sizeof t, "%0*d", i, 7);
    }
    printf("%d %d\n", all, called(100));
    return 0;
}
