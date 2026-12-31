/* npkcee: -O2 */
// A program can have its own version of what's in <immintrin.h>, for compilers that lack it: it takes the place of the header's from there on.
#include <immintrin.h>
#include <stdio.h>
#define AVX __attribute__((target("avx")))
AVX int before(void) { int a[4] = {1, 2, 3, 4}, b[4] = {5, 6, 7, 8}; __m256i v = _mm256_loadu2_m128i((__m128i *) a, (__m128i *) b); return ((int *) &v)[0]; }
static inline AVX __attribute__((__always_inline__)) __m256i _mm256_loadu2_m128i(const __m128i *const a, const __m128i *const b) {
    return _mm256_insertf128_si256(_mm256_castsi128_si256(_mm_loadu_si128(a)), _mm_loadu_si128(b), 1);
}
int _mm_popcnt_u32(unsigned x) { return 100 + x; }
int before2(void) { return _mm_cvtsi128_si32(_mm_set1_epi32(7)); }
static inline int _mm_cvtsi128_si32(__m128i a) { return ((int *) &a)[0] * 2; }
AVX int after(void) { int a[4] = {1, 2, 3, 4}, b[4] = {5, 6, 7, 8}; __m256i v = _mm256_loadu2_m128i((__m128i *) a, (__m128i *) b); return ((int *) &v)[0]; }
int main(void) {
    if (__builtin_cpu_supports("avx")) printf("%d %d\n", before(), after()); else puts("5 1");
    printf("%d %d %d\n", _mm_popcnt_u32(3), before2(), _mm_cvtsi128_si32(_mm_set1_epi32(7)));
}
