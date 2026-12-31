/* A reduction of an array whose length is only known when the program runs. It should be "11 12 14".

       gcc -fopenmp simd_length.c && ./a.out          GCC 15.2: 1 2 4
       with `int a[3]`                                GCC 15.2: 11 12 14
       clang -fopenmp simd_length.c && ./a.out        11 12 14 */
#include <stdio.h>

int three = 3;

int main(void)
{
    int a[three];
    for (int i = 0; i < 3; i++) a[i] = 1 << i;
#pragma omp simd reduction(+: a)
    for (int i = 0; i < 3; i++) a[i] += 10;
    printf("%d %d %d\n", a[0], a[1], a[2]);
    return 0;
}
