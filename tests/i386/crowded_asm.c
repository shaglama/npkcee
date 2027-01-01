// An asm with more operands than there are registers, where some may be in memory: FLINT adds numbers of many words this way.
#include <stdio.h>
typedef unsigned word;

#define ADD4(s3, s2, s1, s0, a3, a2, a1, a0, b3, b2, b1, b0) \
  __asm__("addl %11,%k3\n\tadcl %9,%k2\n\tadcl %7,%k1\n\tadcl %5,%k0" \
          : "=r"(s3), "=&r"(s2), "=&r"(s1), "=&r"(s0) \
          : "0"((word)(a3)), "g"((word)(b3)), "1"((word)(a2)), "g"((word)(b2)), "2"((word)(a1)), "g"((word)(b1)), "3"((word)(a0)), "g"((word)(b0)))

__attribute__((noinline)) void four(word *r, const word *a, const word *b) {
    ADD4(r[3], r[2], r[1], r[0], a[3], a[2], a[1], a[0], b[3], b[2], b[1], b[0]);
}
// Both halves come from what's worked out and has no place of its own, and a few are constants.
__attribute__((noinline)) word worked_out(word *r, word x, word y) {
    word s3, s2, s1, s0;
    ADD4(s3, s2, s1, s0, x * 3, x ^ y, x + y, ~x, y * 5, 7, x - y, y | 1);
    r[0] = s0, r[1] = s1, r[2] = s2, r[3] = s3;
    return s0 ^ s3;
}

int main(void) {
    word a[4], b[4], r[4];
    for (int i = 0; i < 4; i++) a[i] = 0xfffffff0 + i * 3, b[i] = 0x89abcdefu * (i + 1);
    four(r, a, b);
    for (int i = 0; i < 4; i++) printf("%x ", r[i]);
    printf("%x\n", worked_out(r, a[1], b[2]));
    for (int i = 0; i < 4; i++) printf("%x ", r[i]);
    puts("");
}
