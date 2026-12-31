/* A variable that a task shares, and a copy of it that threads inside of others share later. The three turns are done by one thread, so it's 103.

       gcc -fopenmp shared_task.c && ./a.out          GCC 15.2: 100
       without the first directive                    GCC 15.2: 103
       clang -fopenmp shared_task.c && ./a.out        103 */
#include <stdio.h>

int main(void)
{
    int n = 0;
#pragma omp task shared(n)
    n = 100;
#pragma omp parallel firstprivate(n) num_threads(1)
    {
#pragma omp parallel for num_threads(1)
        for (int i = 0; i < 3; i++) n += 1;
        printf("%d\n", n);
    }
    return 0;
}
