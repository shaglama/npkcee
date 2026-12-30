// The functions of <immintrin.h> are only read when a program names them, wherever that is: src/pp/later.npk.
#include <immintrin.h>
#include <stdio.h>
#define static
#define inline
#define __a 7
int size = sizeof(_mm_add_epi32(_mm_setzero_si128(), _mm_setzero_si128()));
extern __typeof__(_mm_mul_ps) _mm_mul_ps;
__m128 (*divided)(__m128, __m128) = _mm_div_ps;
_Static_assert(_Generic(_mm_sub_ps, __m128 (*)(__m128, __m128): 1, default: 0), "");
int in_the_middle(int n) {
    int __b = 3, _mm_set1_epi32 = 4;            // a name of the program's own hides one of the header's
    __m128i v = ({ __m128i t = _mm_set_epi32(n, n + 1, n + 2, __b); _mm_add_epi32(t, _mm_srli_si128(t, 4)); });
    for (int i = 0; i < 4; i++) { v = _mm_add_epi32(v, _mm_cvtsi32_si128(i)); if (i == 2) break; }
    switch (n) { case 1: return _mm_cvtsi128_si32(v); default: { v = _mm_xor_si128(v, v); break; } }
    return _mm_set1_epi32 + _mm_cvtsi128_si32(v);
}
#undef static
#undef inline
#undef __a
// One in another in another: _mm_loadu_si64 is read while _mm_maskload_epi32's reader is, if that names it.
static __attribute__((target("avx2"))) long wide(int n) {
    __m256i x = _mm256_sllv_epi32(_mm256_set1_epi32(n), _mm256_setr_epi32(0, 1, 2, 3, 4, 5, 6, 7));
    __m128i half = _mm_add_epi32(_mm256_castsi256_si128(x), _mm256_extracti128_si256(x, 1));
    return _mm_extract_epi32(half, 3);
}
// An asm in an operand of another has operands of its own.
static int nested(int x) {
    int r;
    __asm__("leal 1(%k1), %0" : "=r"(r) : "r"((long)({ int q; __asm__("leal 5(%k1), %0" : "=r"(q) : "r"((long)x)); q; })), "i"(9) : "cc");
    return r;
}
int main(void) {
    __m128 r = divided(_mm_set1_ps(3), _mm_set1_ps(2));
    printf("%d %d %d %g\n", in_the_middle(1), in_the_middle(2), size, _mm_cvtss_f32(r));
    printf("%d\n", nested(10));
    printf("%ld\n", __builtin_cpu_supports("avx2") ? wide(3) : 3 * 8 + 3 * 128L);
    return 0;
}
