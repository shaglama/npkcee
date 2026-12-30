/* Vectors of narrow numbers that are shifted by as much as each of them has, or more: C has no answer, and Clang none that stays. This is GCC's, for which
   each of them is shifted as an int. */
#include <stdio.h>
typedef unsigned char u8x16 __attribute__((vector_size(16)));
typedef signed char s8x16 __attribute__((vector_size(16)));
typedef unsigned short u16x8 __attribute__((vector_size(16)));
typedef short s16x8 __attribute__((vector_size(16)));
#define SHOW(v) do { __typeof__(v) show = (v); for (unsigned i = 0; i < sizeof show / sizeof show[0]; i++) printf("%d ", show[i]); puts(""); } while (0)
int main(void) {
    volatile int by = 9;
    u8x16 a = { 200, 100, 50, 255 }; s8x16 b = { -100, 100, -1, 127 }; u16x8 c = { 60000, 1, 2, 65535 }; s16x8 d = { -30000, 30000, -1, 1 };
    SHOW(a << (unsigned char)by); SHOW(a >> (unsigned char)by); SHOW(b >> (signed char)by);
    by = 20;
    SHOW(c << (unsigned short)by); SHOW(c >> (unsigned short)by); SHOW(d >> (short)by);
    return 0;
}
