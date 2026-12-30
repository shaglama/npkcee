/* Correct C that Clang 20.1.8 gets wrong from -O1 on, on a processor with AVX-512: it should print 4 4, for the root of 16 beside the first vector's 4s.
   It prints 2 16. See FINDINGS.md. */
#include <immintrin.h>
#include <stdio.h>
__attribute__((noinline, target("avx512f"))) __m128 root(__m128 w, __mmask8 k, __m128 a, __m128 b) { return _mm_mask_sqrt_ss(w, k, a, b); }
int main(void) {
    if (!__builtin_cpu_supports("avx512f")) return 0;
    __m128 r = root(_mm_set1_ps(9), 1, _mm_set1_ps(4), _mm_set1_ps(16));
    printf("%g %g\n", r[0], r[1]);
}
