/* npkcee: -mregparm=3 -ffreestanding */
// With -mregparm=3 what a compiler calls of its own accord gets its arguments in registers too: copies of structs, and division of long long.
#include <stdio.h>

struct big { int a[5]; };
struct bigger { char b[1000]; };
static int divides;

void *memcpy(void *to, const void *from, unsigned long n)
{
    for (unsigned long i = 0; i < n; i++) ((volatile char *)to)[i] = ((const char *)from)[i];
    return to;
}

void *memset(void *to, int c, unsigned long n)
{
    for (unsigned long i = 0; i < n; i++) ((volatile char *)to)[i] = c;
    return to;
}

unsigned long long __udivdi3(unsigned long long a, unsigned long long b)
{
    unsigned long long q = 0, rest = 0;
    divides++;
    for (int i = 63; i >= 0; i--) {
        rest = rest << 1 | (a >> i & 1);
        if (rest >= b) { rest -= b; q |= 1ull << i; }
    }
    return q;
}

__attribute__((noipa)) void copy(struct big *to, struct big *from) { *to = *from; }
__attribute__((noipa)) void copy_more(struct bigger *to, struct bigger *from) { *to = *from; }
__attribute__((noipa)) void empty(struct bigger *to) { *to = (struct bigger){ }; }
__attribute__((noipa)) unsigned long long over(unsigned long long a, unsigned long long b) { return a / b; }
__attribute__((noipa)) int sum(int a, int b, int c, int d) { return a + 10 * b + 100 * c + 1000 * d; }

int main(void)
{
    static struct bigger one, other;
    struct big a = { { 1, 2, 3, 4, 5 } }, b;
    copy(&b, &a);
    printf("%d %d %d %d %d\n", b.a[0], b.a[1], b.a[2], b.a[3], b.a[4]);
    for (int i = 0; i < 1000; i++) one.b[i] = i % 100;
    copy_more(&other, &one);
    printf("%d %d %d\n", other.b[0], other.b[555], other.b[999]);
    empty(&other);
    printf("%d %d %d\n", other.b[0], other.b[555], other.b[999]);
    printf("%llu %llu\n", over(1000000000000ull, 7), over(~0ull, 3));
    printf("%d\n", sum(1, 2, 3, 4));
    printf("%d\n", divides);
    return 0;
}
