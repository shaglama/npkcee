/* `gcc -fopenmp one_for_all.c` with GCC 15.2 makes a program that prints another number each time: how often a thread saw what another one had put in `mine`. Each turn of
   the loop has a `mine` of its own, so the number is 0, as npkcee's program has it. Without the function inside, GCC's is right too. See FINDINGS.md. */
int printf(const char *, ...);
int main(void) {
    int wrong = 0;
    #pragma omp parallel for num_threads(4) reduction(+: wrong)
    for (int i = 0; i < 100000; i++) {
        int mine = i;
        int same(void) { return mine; }
        wrong += same() != i;
    }
    printf("%d\n", wrong);
}
