/* `gcc -fopenmp own_copy.c` with GCC 15.2 makes a program that prints 1. Each thread has a `k` of its own, and the function stands in the region, so it's that one it
   means: 10, as npkcee's program has it. GCC's reads the `k` outside. See FINDINGS.md. */
int printf(const char *, ...);
int main(void) {
    int k = 1, out = 0;
    #pragma omp parallel num_threads(1) private(k) shared(out)
    {
        k = 10;
        int same(void) { return k; }
        out = same();
    }
    printf("%d\n", out);
}
