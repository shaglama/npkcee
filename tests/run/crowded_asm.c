// An asm with more operands than there are registers, where some may be in memory: FLINT adds numbers of many words this way.
#include <stdio.h>
#include <alloca.h>
typedef unsigned long word;

#define ADD4(s3, s2, s1, s0, a3, a2, a1, a0, b3, b2, b1, b0) \
  __asm__("addq %11,%q3\n\tadcq %9,%q2\n\tadcq %7,%q1\n\tadcq %5,%q0" \
          : "=r"(s3), "=&r"(s2), "=&r"(s1), "=&r"(s0) \
          : "0"((word)(a3)), "rme"((word)(b3)), "1"((word)(a2)), "rme"((word)(b2)), "2"((word)(a1)), "rme"((word)(b1)), "3"((word)(a0)), "rme"((word)(b0)))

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

#define ADD8(s, a, b) \
  __asm__("addq %23,%q7\n\tadcq %21,%q6\n\tadcq %19,%q5\n\tadcq %17,%q4\n\tadcq %15,%q3\n\tadcq %13,%q2\n\tadcq %11,%q1\n\tadcq %9,%q0" \
          : "=r"((s)[7]), "=&r"((s)[6]), "=&r"((s)[5]), "=&r"((s)[4]), "=&r"((s)[3]), "=&r"((s)[2]), "=&r"((s)[1]), "=&r"((s)[0]) \
          : "0"((a)[7]), "rme"((b)[7]), "1"((a)[6]), "rme"((b)[6]), "2"((a)[5]), "rme"((b)[5]), "3"((a)[4]), "rme"((b)[4]), \
            "4"((a)[3]), "rme"((b)[3]), "5"((a)[2]), "rme"((b)[2]), "6"((a)[1]), "rme"((b)[1]), "7"((a)[0]), "rme"((b)[0]))
__attribute__((noinline)) void eight(word *r, const word *a, const word *b) { ADD8(r, a, b); }

struct bits { unsigned long low : 20, high : 44; };
// A bit-field has no address, and a volatile variable is read once. The frame has a pointer of its own.
__attribute__((noinline)) word fields(struct bits *p, volatile word *v, int n) {
    word *room = alloca(n * sizeof *room), r[8];
    _Alignas(64) word a[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    __asm__("addq %23,%q7\n\tadcq %21,%q6\n\tadcq %19,%q5\n\tadcq %17,%q4\n\tadcq %15,%q3\n\tadcq %13,%q2\n\tadcq %11,%q1\n\tadcq %9,%q0"
            : "=r"(r[7]), "=&r"(r[6]), "=&r"(r[5]), "=&r"(r[4]), "=&r"(r[3]), "=&r"(r[2]), "=&r"(r[1]), "=&r"(r[0])
            : "0"(a[7]), "rm"((word)p->low), "1"(a[6]), "rm"((word)p->high), "2"(a[5]), "rm"(*v), "3"(a[4]), "rm"(*v), "4"(a[3]), "rm"(a[7]), "5"(a[2]), "rm"(a[6]),
              "6"(a[1]), "rm"(a[5]), "7"(a[0]), "rm"(-1L));
    for (int i = 0; i < n; i++) room[i] = r[i & 7] + i;
    word sum = 0;
    for (int i = 0; i < n; i++) sum = sum * 31 + room[i];
    return sum;
}

int main(void) {
    word a[8], b[8], r[8];
    for (int i = 0; i < 8; i++) a[i] = (word)0xfffffffffffffff0 + i * 3, b[i] = (word)0x0123456789abcdef * (i + 1);
    four(r, a, b);
    for (int i = 0; i < 4; i++) printf("%lx ", r[i]);
    printf("%lx\n", worked_out(r, a[1], b[2]));
    for (int i = 0; i < 4; i++) printf("%lx ", r[i]);
    puts("");
    eight(r, a, b);
    for (int i = 0; i < 8; i++) printf("%lx ", r[i]);
    struct bits f = { 12345, 678901 };
    volatile word v = 99;
    printf("%lx\n", fields(&f, &v, 13));
}
