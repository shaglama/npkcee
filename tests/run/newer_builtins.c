// Built-in functions that Clang has from 21 and 22 on.
#include <stdio.h>
typedef float v4 __attribute__((vector_size(16))); typedef unsigned u4 __attribute__((vector_size(16)));
_Static_assert(__builtin_bswapg(0x12345678u) == 0x78563412u); _Static_assert(__builtin_bswapg((unsigned short)0x1234) == 0x3412); _Static_assert(__builtin_bitreverseg(1u) == 0x80000000u);
_Static_assert(__builtin_bswapg((unsigned char)7) == 7);
_Static_assert(__has_builtin(__builtin_bswapg) && __has_builtin(__builtin_elementwise_fshl));
int main(int c, char **v) {
    unsigned a = 0x12345678u * c; unsigned short b = 0x1234 * c; unsigned long long d = 0x0102030405060708ull * c; unsigned __int128 q = ((unsigned __int128)d << 64) | a; unsigned _BitInt(48) w = 0x010203040506uwb * (unsigned)c;
    printf("%x %x %llx %llx %llx %llx\n", __builtin_bswapg(a), __builtin_bswapg(b), __builtin_bswapg(d), (unsigned long long)__builtin_bswapg(q), (unsigned long long)(__builtin_bswapg(q) >> 64), (unsigned long long)__builtin_bswapg(w));
    printf("%x %x %llx\n", __builtin_bitreverseg(a), __builtin_bitreverseg(b), __builtin_bitreverseg(d));
    v4 x = { 1, __builtin_nanf(""), 3, -0.0f }, y = { 2, 2, __builtin_nanf(""), 0.0f };
    v4 m = __builtin_elementwise_maximumnum(x, y), n = __builtin_elementwise_minimumnum(x, y);
    printf("%g %g %g %g  %g %g %g %g\n", m[0], m[1], m[2], m[3], n[0], n[1], n[2], n[3]);
    u4 e = { a, 1, 2, 3 }, f = { 4, 5, 6, 7 }; u4 g = __builtin_elementwise_fshl(e, f, (u4){ 1, 31, 4, 8 });
    printf("%x %x %x %x %x\n", g[0], g[1], g[2], g[3], __builtin_elementwise_fshr(a, 5u, 4u));
    printf("%g %g\n", __builtin_elementwise_maxnum(1.5 * c, 2.0), __builtin_elementwise_minnum(1.5f * c, 2.0f));
}
