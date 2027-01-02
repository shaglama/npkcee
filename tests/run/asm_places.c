// Operands of an asm that are places in memory: "m", and "o" and "V", which are that too. An array there is all of it.
int printf(const char *, ...);

struct pair { long a, b; };

__attribute__((noinline)) long with_o(long k) {
    long t[4] = { k, k + 1, k + 2, k + 3 }, r;
    __asm__ __volatile__("movq 24+%1, %0" : "=r"(r) : "o"(t));
    return r;
}

__attribute__((noinline)) long with_m(long k) {
    long t[4] = { k, k + 1, k + 2, k + 3 }, r;
    __asm__ __volatile__("movq 24+%1, %0" : "=r"(r) : "m"(t));
    return r;
}

__attribute__((noinline)) long of_table(long k) {
    long t[] = { 0, 0, 1, 1, 2, 2, 3, 3, 0, 1, 0, 1, 2, 3, 2, 3 }, r;
    __asm__ __volatile__("movq 64+%1, %0; addq 72+%1, %0; addq 120+%1, %0; addq %2, %0" : "=&r"(r) : "o"(t), "r"(k));
    return r;
}

__attribute__((noinline)) long of_struct(long k) {
    struct pair p = { k, 2 * k };
    long r;
    __asm__ __volatile__("movq 8+%1, %0" : "=r"(r) : "o"(p));
    return r;
}

__attribute__((noinline)) long by_pointer(long *p) {
    long r;
    __asm__ __volatile__("movq 16+%1, %0" : "=r"(r) : "o"(*(long (*)[3])p));
    return r;
}

__attribute__((noinline)) long written(long k) {
    long t[3] = { 1, 2, 3 };
    __asm__ __volatile__("movq %1, 8+%0; addq $5, 16+%0" : "+o"(t) : "r"(k));
    return t[0] + t[1] * 10 + t[2] * 100;
}

int main(void) {
    long row[3] = { 7, 8, 9 };
    printf("%ld %ld %ld %ld %ld %ld\n", with_o(5), with_m(5), of_table(1000), of_struct(21), by_pointer(row), written(4));
    return 0;
}
