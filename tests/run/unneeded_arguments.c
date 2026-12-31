// Arguments that a built-in function has no use for still do what they do. tests/effects.py asks this of all of them.
#include <stdio.h>

static int calls;
static unsigned long offset(void) { calls++; return 0; }
static void *same(void *p) { calls += 100; return p; }

int main(void) {
    static _Alignas(64) int room[16];
    int i = 0;
    int *p = __builtin_assume_aligned(same(room), 16, offset());
    int *q = __builtin_assume_aligned(room, 16, i++);
    int *r = __builtin_assume_aligned(room + 1, 16, (i += 10, 4));
    printf("%d %d %d %d %d\n", calls, i, p == room, q == room, r == room + 1);

    int n = 5;
    // What this is about, beyond the first two, is only named.
    int was = __sync_fetch_and_add(&n, 1, &i);
    printf("%d %d\n", was, n);

    // A pointer to anything goes where one to a long does, and floating point where a long does.
    long sum;
    void *to = &sum;
    printf("%d", __builtin_saddl_overflow(3000000000l, 4, to));
    printf(" %ld", sum);
    printf(" %d", __builtin_smull_overflow(2.9, 4, &sum));
    printf(" %ld\n", sum);
    return 0;
}
