/* npkcee: -mspeculative-load-hardening */
// Jumps by a table and to a label's address at -O0 with -mspeculative-load-hardening: LLVM 20 loses count there of whether the way was the right one, and the
// program crashes, Clang's too.
#include <stdio.h>
__attribute__((noinline)) static unsigned long long shifted(unsigned long long x, int i) {
    switch (i) {
        case 0: x = x >> 0; break; case 1: x = x >> 1; break; case 2: x = x >> 2; break; case 3: x = x >> 3; break;
        case 4: x = x >> 4; break; case 5: x = x >> 5; break; case 6: x = x >> 6; break; case 7: x = x >> 7; break;
        case 8: x = x >> 8; break; case 9: x = x >> 9; break; case 10: x = x >> 10; break; case 11: x = x >> 11; break;
        default: x = 1;
    }
    return x;
}
__attribute__((noinline)) static int steps(const char *t) {
    static void *const ways[] = { &&add, &&twice, &&less, &&stop };
    int n = 1;
    goto *ways[*t++ - '0'];
add: n += 3; goto *ways[*t++ - '0'];
twice: n *= 2; goto *ways[*t++ - '0'];
less: n--; goto *ways[*t++ - '0'];
stop: return n;
}
int main(void) {
    printf("%d %d\n", steps("0112013"), steps("3"));
    for (int i = 0; i < 13; i++) { printf("%llx\n", shifted(0x87654321fedcba98ull, i)); }
    return 0;
}
