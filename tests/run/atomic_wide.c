/* npkcee: -std=gnu23 -latomic */
/* _Atomic things that the processor has no single step for: a _BitInt with bits to spare or with more than 128, complex numbers and vectors.
   What several threads do to them has to add up. */
#include <complex.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>

typedef int four __attribute__((vector_size(16)));
typedef int eight __attribute__((vector_size(32)));

static _Atomic _BitInt(200) wide = 5wb;
static _Atomic unsigned _BitInt(13) small = 8190;
static _Atomic _BitInt(100) middle;
static _Atomic double _Complex number;
static _Atomic float _Complex shorter = 1;
static _Atomic long double _Complex longer;
static _Atomic four lanes;
static _Atomic eight more;

static void *work(void *unused)
{
    for (int i = 0; i < 2000; i++) {
        wide += ((_BitInt(200))1 << 150) + 1;
        small++;
        middle -= 3;
        number += 1 + 2 * I;
        shorter += I;
        longer += 0.5L;
        lanes += (four){ 1, 2, 3, 4 };
        more -= 1;
        __atomic_fetch_add(&wide, 7wb, __ATOMIC_RELAXED);
        __atomic_xor_fetch(&middle, 0wb, __ATOMIC_SEQ_CST);
    }
    return unused;
}

int main(void)
{
    pthread_t t[4];
    for (int i = 0; i < 4; i++) pthread_create(&t[i], 0, work, 0);
    for (int i = 0; i < 4; i++) pthread_join(t[i], 0);
    _BitInt(200) w = wide;
    printf("%llx %llx %llx\n", (long long)(w >> 128), (long long)(w >> 64), (long long)w);
    printf("%d %lld\n", (int)small, (long long)middle);
    double _Complex n = number;
    float _Complex s = shorter;
    long double _Complex l = longer;
    printf("%g %g, %g %g, %Lg %Lg\n", creal(n), cimag(n), crealf(s), cimagf(s), creall(l), cimagl(l));
    four a = lanes;
    eight b = more;
    printf("%d %d %d %d, %d %d\n", a[0], a[1], a[2], a[3], b[0], b[7]);

    // what each of them gives
    printf("%lld", (long long)(wide = 9));
    printf(" %lld", (long long)wide++);
    printf(" %lld\n", (long long)--wide);
    printf("%d", (int)__atomic_fetch_add(&small, 8191, __ATOMIC_SEQ_CST));
    printf(" %d\n", (int)__atomic_nand_fetch(&small, 5, __ATOMIC_SEQ_CST));
    n = number *= 2;
    printf("%g %g\n", creal(n), cimag(n));
    _BitInt(200) seen = 8, other = 77;
    printf("%d", atomic_compare_exchange_strong(&wide, &seen, other));
    printf(" %lld", (long long)seen);
    printf(" %d", atomic_compare_exchange_strong(&wide, &seen, other));
    printf(" %lld", (long long)atomic_exchange(&wide, -1));
    printf(" %lld\n", (long long)atomic_load(&wide));
    return 0;
}
