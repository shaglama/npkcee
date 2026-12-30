// AVX-512's instructions that find equal elements, so that a loop can be done many turns at a time although some write to the same place.
// scripts/avx512.py writes this file: change that, and not this.
#ifndef __NPKCEE_AVX512CDINTRIN_H
#define __NPKCEE_AVX512CDINTRIN_H
#pragma npkcee later

#include <avx512fintrin.h>

#define __NPKCEE_CD __NPKCEE_TARGET("avx512cd")
#define __NPKCEE_CDVL __NPKCEE_TARGET("avx512cd,avx512vl")
__NPKCEE_CD __m512i _mm512_conflict_epi32(__m512i __a) { __NPKCEE_1(__m512i, "vpconflictd ") }
__NPKCEE_CD __m512i _mm512_mask_conflict_epi32(__m512i __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vpconflictd ") }
__NPKCEE_CD __m512i _mm512_maskz_conflict_epi32(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpconflictd ") }
__NPKCEE_CDVL __m256i _mm256_conflict_epi32(__m256i __a) { __NPKCEE_1(__m256i, "vpconflictd ") }
__NPKCEE_CDVL __m256i _mm256_mask_conflict_epi32(__m256i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpconflictd ") }
__NPKCEE_CDVL __m256i _mm256_maskz_conflict_epi32(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpconflictd ") }
__NPKCEE_CDVL __m128i _mm_conflict_epi32(__m128i __a) { __NPKCEE_1(__m128i, "vpconflictd ") }
__NPKCEE_CDVL __m128i _mm_mask_conflict_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpconflictd ") }
__NPKCEE_CDVL __m128i _mm_maskz_conflict_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpconflictd ") }
__NPKCEE_CD __m512i _mm512_lzcnt_epi32(__m512i __a) { __NPKCEE_1(__m512i, "vplzcntd ") }
__NPKCEE_CD __m512i _mm512_mask_lzcnt_epi32(__m512i __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vplzcntd ") }
__NPKCEE_CD __m512i _mm512_maskz_lzcnt_epi32(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vplzcntd ") }
__NPKCEE_CDVL __m256i _mm256_lzcnt_epi32(__m256i __a) { __NPKCEE_1(__m256i, "vplzcntd ") }
__NPKCEE_CDVL __m256i _mm256_mask_lzcnt_epi32(__m256i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vplzcntd ") }
__NPKCEE_CDVL __m256i _mm256_maskz_lzcnt_epi32(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vplzcntd ") }
__NPKCEE_CDVL __m128i _mm_lzcnt_epi32(__m128i __a) { __NPKCEE_1(__m128i, "vplzcntd ") }
__NPKCEE_CDVL __m128i _mm_mask_lzcnt_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vplzcntd ") }
__NPKCEE_CDVL __m128i _mm_maskz_lzcnt_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vplzcntd ") }
__NPKCEE_CD __m512i _mm512_conflict_epi64(__m512i __a) { __NPKCEE_1(__m512i, "vpconflictq ") }
__NPKCEE_CD __m512i _mm512_mask_conflict_epi64(__m512i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpconflictq ") }
__NPKCEE_CD __m512i _mm512_maskz_conflict_epi64(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpconflictq ") }
__NPKCEE_CDVL __m256i _mm256_conflict_epi64(__m256i __a) { __NPKCEE_1(__m256i, "vpconflictq ") }
__NPKCEE_CDVL __m256i _mm256_mask_conflict_epi64(__m256i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpconflictq ") }
__NPKCEE_CDVL __m256i _mm256_maskz_conflict_epi64(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpconflictq ") }
__NPKCEE_CDVL __m128i _mm_conflict_epi64(__m128i __a) { __NPKCEE_1(__m128i, "vpconflictq ") }
__NPKCEE_CDVL __m128i _mm_mask_conflict_epi64(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpconflictq ") }
__NPKCEE_CDVL __m128i _mm_maskz_conflict_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpconflictq ") }
__NPKCEE_CD __m512i _mm512_lzcnt_epi64(__m512i __a) { __NPKCEE_1(__m512i, "vplzcntq ") }
__NPKCEE_CD __m512i _mm512_mask_lzcnt_epi64(__m512i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vplzcntq ") }
__NPKCEE_CD __m512i _mm512_maskz_lzcnt_epi64(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vplzcntq ") }
__NPKCEE_CDVL __m256i _mm256_lzcnt_epi64(__m256i __a) { __NPKCEE_1(__m256i, "vplzcntq ") }
__NPKCEE_CDVL __m256i _mm256_mask_lzcnt_epi64(__m256i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vplzcntq ") }
__NPKCEE_CDVL __m256i _mm256_maskz_lzcnt_epi64(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vplzcntq ") }
__NPKCEE_CDVL __m128i _mm_lzcnt_epi64(__m128i __a) { __NPKCEE_1(__m128i, "vplzcntq ") }
__NPKCEE_CDVL __m128i _mm_mask_lzcnt_epi64(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vplzcntq ") }
__NPKCEE_CDVL __m128i _mm_maskz_lzcnt_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vplzcntq ") }
__NPKCEE_CD __m512i _mm512_broadcastmb_epi64(__mmask8 __a) { __m512i __r; __asm__("vpbroadcastmb2q %1, %0" : "=v"(__r) : "k"(__a)); return __r; }
__NPKCEE_CD __m512i _mm512_broadcastmw_epi32(__mmask16 __a) { __m512i __r; __asm__("vpbroadcastmw2d %1, %0" : "=v"(__r) : "k"(__a)); return __r; }
__NPKCEE_CDVL __m256i _mm256_broadcastmb_epi64(__mmask8 __a) { __m256i __r; __asm__("vpbroadcastmb2q %1, %0" : "=v"(__r) : "k"(__a)); return __r; }
__NPKCEE_CDVL __m256i _mm256_broadcastmw_epi32(__mmask16 __a) { __m256i __r; __asm__("vpbroadcastmw2d %1, %0" : "=v"(__r) : "k"(__a)); return __r; }
__NPKCEE_CDVL __m128i _mm_broadcastmb_epi64(__mmask8 __a) { __m128i __r; __asm__("vpbroadcastmb2q %1, %0" : "=v"(__r) : "k"(__a)); return __r; }
__NPKCEE_CDVL __m128i _mm_broadcastmw_epi32(__mmask16 __a) { __m128i __r; __asm__("vpbroadcastmw2d %1, %0" : "=v"(__r) : "k"(__a)); return __r; }

#endif
