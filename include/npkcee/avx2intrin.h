// AVX2: whole numbers in 32 bytes. See avxintrin.h.
#ifndef __NPKCEE_AVX2INTRIN_H
#define __NPKCEE_AVX2INTRIN_H
#pragma npkcee later

#include <avxintrin.h>

#define __NPKCEE_AVX2 static __inline__ __attribute__((__always_inline__, __unused__, __target__("avx2")))

// --- arithmetic ----------------------------------------------------------------------------------------------
__NPKCEE_AVX2 __m256i _mm256_add_epi8(__m256i __a, __m256i __b) { return (__m256i)((__v32qu)__a + (__v32qu)__b); }
__NPKCEE_AVX2 __m256i _mm256_sub_epi8(__m256i __a, __m256i __b) { return (__m256i)((__v32qu)__a - (__v32qu)__b); }
__NPKCEE_AVX2 __m256i _mm256_cmpeq_epi8(__m256i __a, __m256i __b) { return (__m256i)((__v32qs)__a == (__v32qs)__b); }
__NPKCEE_AVX2 __m256i _mm256_cmpgt_epi8(__m256i __a, __m256i __b) { return (__m256i)((__v32qs)__a > (__v32qs)__b); }
__NPKCEE_AVX2 __m256i _mm256_add_epi16(__m256i __a, __m256i __b) { return (__m256i)((__v16hu)__a + (__v16hu)__b); }
__NPKCEE_AVX2 __m256i _mm256_sub_epi16(__m256i __a, __m256i __b) { return (__m256i)((__v16hu)__a - (__v16hu)__b); }
__NPKCEE_AVX2 __m256i _mm256_cmpeq_epi16(__m256i __a, __m256i __b) { return (__m256i)((__v16hi)__a == (__v16hi)__b); }
__NPKCEE_AVX2 __m256i _mm256_cmpgt_epi16(__m256i __a, __m256i __b) { return (__m256i)((__v16hi)__a > (__v16hi)__b); }
__NPKCEE_AVX2 __m256i _mm256_add_epi32(__m256i __a, __m256i __b) { return (__m256i)((__v8su)__a + (__v8su)__b); }
__NPKCEE_AVX2 __m256i _mm256_sub_epi32(__m256i __a, __m256i __b) { return (__m256i)((__v8su)__a - (__v8su)__b); }
__NPKCEE_AVX2 __m256i _mm256_cmpeq_epi32(__m256i __a, __m256i __b) { return (__m256i)((__v8si)__a == (__v8si)__b); }
__NPKCEE_AVX2 __m256i _mm256_cmpgt_epi32(__m256i __a, __m256i __b) { return (__m256i)((__v8si)__a > (__v8si)__b); }
__NPKCEE_AVX2 __m256i _mm256_add_epi64(__m256i __a, __m256i __b) { return (__m256i)((__v4du)__a + (__v4du)__b); }
__NPKCEE_AVX2 __m256i _mm256_sub_epi64(__m256i __a, __m256i __b) { return (__m256i)((__v4du)__a - (__v4du)__b); }
__NPKCEE_AVX2 __m256i _mm256_cmpeq_epi64(__m256i __a, __m256i __b) { return (__m256i)((__v4di)__a == (__v4di)__b); }
__NPKCEE_AVX2 __m256i _mm256_cmpgt_epi64(__m256i __a, __m256i __b) { return (__m256i)((__v4di)__a > (__v4di)__b); }
__NPKCEE_AVX2 __m256i _mm256_mullo_epi16(__m256i __a, __m256i __b) { return (__m256i)((__v16hu)__a * (__v16hu)__b); }
__NPKCEE_AVX2 __m256i _mm256_mullo_epi32(__m256i __a, __m256i __b) { return (__m256i)((__v8su)__a * (__v8su)__b); }
__NPKCEE_AVX2 __m256i _mm256_and_si256(__m256i __a, __m256i __b) { return __a & __b; }
__NPKCEE_AVX2 __m256i _mm256_andnot_si256(__m256i __a, __m256i __b) { return ~__a & __b; }
__NPKCEE_AVX2 __m256i _mm256_or_si256(__m256i __a, __m256i __b) { return __a | __b; }
__NPKCEE_AVX2 __m256i _mm256_xor_si256(__m256i __a, __m256i __b) { return __a ^ __b; }
__NPKCEE_AVX2 __m256i _mm256_adds_epi8(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpaddsb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_adds_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpaddsw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_adds_epu8(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpaddusb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_adds_epu16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpaddusw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_subs_epi8(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpsubsb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_subs_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpsubsw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_subs_epu8(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpsubusb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_subs_epu16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpsubusw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_avg_epu8(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpavgb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_avg_epu16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpavgw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_hadd_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vphaddw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_hadd_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vphaddd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_hadds_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vphaddsw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_hsub_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vphsubw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_hsub_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vphsubd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_hsubs_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vphsubsw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_maddubs_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpmaddubsw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_madd_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpmaddwd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_max_epi8(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpmaxsb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_max_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpmaxsw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_max_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpmaxsd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_max_epu8(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpmaxub %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_max_epu16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpmaxuw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_max_epu32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpmaxud %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_min_epi8(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpminsb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_min_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpminsw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_min_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpminsd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_min_epu8(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpminub %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_min_epu16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpminuw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_min_epu32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpminud %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_mul_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpmuldq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_mul_epu32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpmuludq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_mulhrs_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpmulhrsw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_mulhi_epu16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpmulhuw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_mulhi_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpmulhw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_sad_epu8(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpsadbw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_sign_epi8(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpsignb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_sign_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpsignw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_sign_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpsignd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_packs_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpacksswb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_packs_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpackssdw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_packus_epi16(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpackuswb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_packus_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpackusdw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_shuffle_epi8(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpshufb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_sllv_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpsllvd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_sllv_epi64(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpsllvq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_srlv_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpsrlvd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_srlv_epi64(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpsrlvq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_srav_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpsravd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m128i _mm_sllv_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpsllvd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m128i _mm_sllv_epi64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpsllvq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m128i _mm_srlv_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpsrlvd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m128i _mm_srlv_epi64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpsrlvq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m128i _mm_srav_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpsravd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_abs_epi8(__m256i __a) { __m256i __r; __asm__("vpabsb %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_abs_epi16(__m256i __a) { __m256i __r; __asm__("vpabsw %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_abs_epi32(__m256i __a) { __m256i __r; __asm__("vpabsd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_sll_epi16(__m256i __a, __m128i __n) { __m256i __r; __asm__("vpsllw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__n)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_slli_epi16(__m256i __a, int __n) { return (unsigned)__n > 15 ? (__m256i){ 0 } : (__m256i)((__v16hu)__a << __n); }
__NPKCEE_AVX2 __m256i _mm256_sll_epi32(__m256i __a, __m128i __n) { __m256i __r; __asm__("vpslld %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__n)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_slli_epi32(__m256i __a, int __n) { return (unsigned)__n > 31 ? (__m256i){ 0 } : (__m256i)((__v8su)__a << __n); }
__NPKCEE_AVX2 __m256i _mm256_sll_epi64(__m256i __a, __m128i __n) { __m256i __r; __asm__("vpsllq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__n)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_slli_epi64(__m256i __a, int __n) { return (unsigned)__n > 63 ? (__m256i){ 0 } : (__m256i)((__v4du)__a << __n); }
__NPKCEE_AVX2 __m256i _mm256_srl_epi16(__m256i __a, __m128i __n) { __m256i __r; __asm__("vpsrlw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__n)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_srli_epi16(__m256i __a, int __n) { return (unsigned)__n > 15 ? (__m256i){ 0 } : (__m256i)((__v16hu)__a >> __n); }
__NPKCEE_AVX2 __m256i _mm256_srl_epi32(__m256i __a, __m128i __n) { __m256i __r; __asm__("vpsrld %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__n)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_srli_epi32(__m256i __a, int __n) { return (unsigned)__n > 31 ? (__m256i){ 0 } : (__m256i)((__v8su)__a >> __n); }
__NPKCEE_AVX2 __m256i _mm256_srl_epi64(__m256i __a, __m128i __n) { __m256i __r; __asm__("vpsrlq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__n)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_srli_epi64(__m256i __a, int __n) { return (unsigned)__n > 63 ? (__m256i){ 0 } : (__m256i)((__v4du)__a >> __n); }
__NPKCEE_AVX2 __m256i _mm256_sra_epi16(__m256i __a, __m128i __n) { __m256i __r; __asm__("vpsraw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__n)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_srai_epi16(__m256i __a, int __n) { return (__m256i)((__v16hi)__a >> ((unsigned)__n > 15 ? 15 : __n)); }
__NPKCEE_AVX2 __m256i _mm256_sra_epi32(__m256i __a, __m128i __n) { __m256i __r; __asm__("vpsrad %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__n)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_srai_epi32(__m256i __a, int __n) { return (__m256i)((__v8si)__a >> ((unsigned)__n > 31 ? 31 : __n)); }

// --- choosing, moving and joining -----------------------------------------------------------------------------
__NPKCEE_AVX2 __m256i _mm256_blendv_epi8(__m256i __a, __m256i __b, __m256i __m) { __m = (__m256i)((__v32qs)__m < 0); return __a & ~__m | __b & __m; }
#define _mm256_blend_epi16(__a, __b, __n) (__extension__({ __m256i __r; __asm__("vpblendw %3, %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "x"((__m256i)(__b)), "i"(__n)); __r; }))
#define _mm256_blend_epi32(__a, __b, __n) (__extension__({ __m256i __r; __asm__("vpblendd %3, %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "x"((__m256i)(__b)), "i"(__n)); __r; }))
#define _mm256_alignr_epi8(__a, __b, __n) (__extension__({ __m256i __r; __asm__("vpalignr %3, %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "x"((__m256i)(__b)), "i"(__n)); __r; }))
#define _mm256_mpsadbw_epu8(__a, __b, __n) (__extension__({ __m256i __r; __asm__("vmpsadbw %3, %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "x"((__m256i)(__b)), "i"(__n)); __r; }))
#define _mm256_permute2x128_si256(__a, __b, __n) (__extension__({ __m256i __r; __asm__("vperm2i128 %3, %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "x"((__m256i)(__b)), "i"(__n)); __r; }))
#define _mm_blend_epi32(__a, __b, __n) (__extension__({ __m128i __r; __asm__("vpblendd %3, %2, %1, %0" : "=x"(__r) : "x"((__m128i)(__a)), "x"((__m128i)(__b)), "i"(__n)); __r; }))
#define _mm256_shuffle_epi32(__a, __n) (__extension__({ __m256i __r; __asm__("vpshufd %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "i"(__n)); __r; }))
#define _mm256_shufflehi_epi16(__a, __n) (__extension__({ __m256i __r; __asm__("vpshufhw %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "i"(__n)); __r; }))
#define _mm256_shufflelo_epi16(__a, __n) (__extension__({ __m256i __r; __asm__("vpshuflw %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "i"(__n)); __r; }))
#define _mm256_permute4x64_epi64(__a, __n) (__extension__({ __m256i __r; __asm__("vpermq %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "i"(__n)); __r; }))
#define _mm256_permute4x64_pd(__a, __n) (__extension__({ __m256d __r; __asm__("vpermpd %2, %1, %0" : "=x"(__r) : "x"((__m256d)(__a)), "i"(__n)); __r; }))
#define _mm256_slli_si256(__a, __n) (__extension__({ __m256i __r; __asm__("vpslldq %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "i"((__n) & 255)); __r; }))
#define _mm256_bslli_epi128(__a, __n) (__extension__({ __m256i __r; __asm__("vpslldq %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "i"((__n) & 255)); __r; }))
#define _mm256_srli_si256(__a, __n) (__extension__({ __m256i __r; __asm__("vpsrldq %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "i"((__n) & 255)); __r; }))
#define _mm256_bsrli_epi128(__a, __n) (__extension__({ __m256i __r; __asm__("vpsrldq %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "i"((__n) & 255)); __r; }))
#define _mm256_extracti128_si256(__a, __n) (__extension__({ __m128i __r; __asm__("vextracti128 %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "i"((__n) & 1)); __r; }))
#define _mm256_inserti128_si256(__a, __b, __n) (__extension__({ __m256i __r; __asm__("vinserti128 %3, %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "x"((__m128i)(__b)), "i"((__n) & 1)); __r; }))
__NPKCEE_AVX2 __m256i _mm256_permutevar8x32_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpermd %1, %2, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256 _mm256_permutevar8x32_ps(__m256 __a, __m256i __b) { __m256 __r; __asm__("vpermps %1, %2, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_unpackhi_epi8(__m256i __a, __m256i __b) { return (__m256i)__builtin_shufflevector((__v32qi)__a, (__v32qi)__b, 8, 40, 9, 41, 10, 42, 11, 43, 12, 44, 13, 45, 14, 46, 15, 47, 24, 56, 25, 57, 26, 58, 27, 59, 28, 60, 29, 61, 30, 62, 31, 63); }
__NPKCEE_AVX2 __m256i _mm256_unpacklo_epi8(__m256i __a, __m256i __b) { return (__m256i)__builtin_shufflevector((__v32qi)__a, (__v32qi)__b, 0, 32, 1, 33, 2, 34, 3, 35, 4, 36, 5, 37, 6, 38, 7, 39, 16, 48, 17, 49, 18, 50, 19, 51, 20, 52, 21, 53, 22, 54, 23, 55); }
__NPKCEE_AVX2 __m256i _mm256_unpackhi_epi16(__m256i __a, __m256i __b) { return (__m256i)__builtin_shufflevector((__v16hi)__a, (__v16hi)__b, 4, 20, 5, 21, 6, 22, 7, 23, 12, 28, 13, 29, 14, 30, 15, 31); }
__NPKCEE_AVX2 __m256i _mm256_unpacklo_epi16(__m256i __a, __m256i __b) { return (__m256i)__builtin_shufflevector((__v16hi)__a, (__v16hi)__b, 0, 16, 1, 17, 2, 18, 3, 19, 8, 24, 9, 25, 10, 26, 11, 27); }
__NPKCEE_AVX2 __m256i _mm256_unpackhi_epi32(__m256i __a, __m256i __b) { return (__m256i)__builtin_shufflevector((__v8si)__a, (__v8si)__b, 2, 10, 3, 11, 6, 14, 7, 15); }
__NPKCEE_AVX2 __m256i _mm256_unpacklo_epi32(__m256i __a, __m256i __b) { return (__m256i)__builtin_shufflevector((__v8si)__a, (__v8si)__b, 0, 8, 1, 9, 4, 12, 5, 13); }
__NPKCEE_AVX2 __m256i _mm256_unpackhi_epi64(__m256i __a, __m256i __b) { return (__m256i)__builtin_shufflevector((__v4di)__a, (__v4di)__b, 1, 5, 3, 7); }
__NPKCEE_AVX2 __m256i _mm256_unpacklo_epi64(__m256i __a, __m256i __b) { return (__m256i)__builtin_shufflevector((__v4di)__a, (__v4di)__b, 0, 4, 2, 6); }
__NPKCEE_AVX2 __m256i _mm256_broadcastb_epi8(__m128i __a) { __m256i __r; __asm__("vpbroadcastb %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m128i _mm_broadcastb_epi8(__m128i __a) { __m128i __r; __asm__("vpbroadcastb %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_broadcastw_epi16(__m128i __a) { __m256i __r; __asm__("vpbroadcastw %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m128i _mm_broadcastw_epi16(__m128i __a) { __m128i __r; __asm__("vpbroadcastw %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_broadcastd_epi32(__m128i __a) { __m256i __r; __asm__("vpbroadcastd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m128i _mm_broadcastd_epi32(__m128i __a) { __m128i __r; __asm__("vpbroadcastd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_broadcastq_epi64(__m128i __a) { __m256i __r; __asm__("vpbroadcastq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m128i _mm_broadcastq_epi64(__m128i __a) { __m128i __r; __asm__("vpbroadcastq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256 _mm256_broadcastss_ps(__m128 __a) { return __builtin_shufflevector(__a, __a, 0, 0, 0, 0, 0, 0, 0, 0); }
__NPKCEE_AVX2 __m128 _mm_broadcastss_ps(__m128 __a) { return __builtin_shufflevector(__a, __a, 0, 0, 0, 0); }
__NPKCEE_AVX2 __m256d _mm256_broadcastsd_pd(__m128d __a) { return __builtin_shufflevector(__a, __a, 0, 0, 0, 0); }
__NPKCEE_AVX2 __m128d _mm_broadcastsd_pd(__m128d __a) { return __builtin_shufflevector(__a, __a, 0, 0); }
__NPKCEE_AVX2 __m256i _mm256_broadcastsi128_si256(__m128i __a) { return __builtin_shufflevector(__a, __a, 0, 1, 0, 1); }
__NPKCEE_AVX2 __m256i _mm_broadcastsi128_si256(__m128i __a) { return __builtin_shufflevector(__a, __a, 0, 1, 0, 1); }
__NPKCEE_AVX2 __m256i _mm256_cvtepi8_epi16(__m128i __a) { __m256i __r; __asm__("vpmovsxbw %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_cvtepi8_epi32(__m128i __a) { __m256i __r; __asm__("vpmovsxbd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_cvtepi8_epi64(__m128i __a) { __m256i __r; __asm__("vpmovsxbq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_cvtepi16_epi32(__m128i __a) { __m256i __r; __asm__("vpmovsxwd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_cvtepi16_epi64(__m128i __a) { __m256i __r; __asm__("vpmovsxwq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_cvtepi32_epi64(__m128i __a) { __m256i __r; __asm__("vpmovsxdq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_cvtepu8_epi16(__m128i __a) { __m256i __r; __asm__("vpmovzxbw %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_cvtepu8_epi32(__m128i __a) { __m256i __r; __asm__("vpmovzxbd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_cvtepu8_epi64(__m128i __a) { __m256i __r; __asm__("vpmovzxbq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_cvtepu16_epi32(__m128i __a) { __m256i __r; __asm__("vpmovzxwd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_cvtepu16_epi64(__m128i __a) { __m256i __r; __asm__("vpmovzxwq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_cvtepu32_epi64(__m128i __a) { __m256i __r; __asm__("vpmovzxdq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX2 int _mm256_movemask_epi8(__m256i __a) { int __r; __asm__("vpmovmskb %1, %0" : "=r"(__r) : "x"(__a)); return __r; }

// --- memory ------------------------------------------------------------------------------------------------
__NPKCEE_AVX2 __m256i _mm256_stream_load_si256(const __m256i *__p) { __m256i __r; __asm__("vmovntdqa %1, %0" : "=x"(__r) : "m"(*__p)); return __r; }
__NPKCEE_AVX2 __m256i _mm256_maskload_epi32(const int *__p, __m256i __m) { __m256i __r; __asm__("vpmaskmovd %1, %2, %0" : "=x"(__r) : "m"(*(__m256i *)__p), "x"(__m)); return __r; }
__NPKCEE_AVX2 void _mm256_maskstore_epi32(int *__p, __m256i __m, __m256i __a) { __asm__("vpmaskmovd %2, %1, %0" : "+m"(*(__m256i *)__p) : "x"(__m), "x"(__a)); }
__NPKCEE_AVX2 __m128i _mm_maskload_epi32(const int *__p, __m128i __m) { __m128i __r; __asm__("vpmaskmovd %1, %2, %0" : "=x"(__r) : "m"(*(__m128i *)__p), "x"(__m)); return __r; }
__NPKCEE_AVX2 void _mm_maskstore_epi32(int *__p, __m128i __m, __m128i __a) { __asm__("vpmaskmovd %2, %1, %0" : "+m"(*(__m128i *)__p) : "x"(__m), "x"(__a)); }
__NPKCEE_AVX2 __m256i _mm256_maskload_epi64(const long long *__p, __m256i __m) { __m256i __r; __asm__("vpmaskmovq %1, %2, %0" : "=x"(__r) : "m"(*(__m256i *)__p), "x"(__m)); return __r; }
__NPKCEE_AVX2 void _mm256_maskstore_epi64(long long *__p, __m256i __m, __m256i __a) { __asm__("vpmaskmovq %2, %1, %0" : "+m"(*(__m256i *)__p) : "x"(__m), "x"(__a)); }
__NPKCEE_AVX2 __m128i _mm_maskload_epi64(const long long *__p, __m128i __m) { __m128i __r; __asm__("vpmaskmovq %1, %2, %0" : "=x"(__r) : "m"(*(__m128i *)__p), "x"(__m)); return __r; }
__NPKCEE_AVX2 void _mm_maskstore_epi64(long long *__p, __m128i __m, __m128i __a) { __asm__("vpmaskmovq %2, %1, %0" : "+m"(*(__m128i *)__p) : "x"(__m), "x"(__a)); }
// From more than one place: the pointer, and how far from it each is, as an element of a vector, times 1, 2, 4 or 8. With a mask only those whose highest bit
// it has are read.
#define __NPKCEE_GATHER(__type, __index, __what, __a, __p, __i, __m, __n) (__extension__({ __type __r = (__a); __type __w = (__type)(__m); \
    __asm__ __volatile__(__what " %1, (%2,%3,%c4), %0" : "+&x"(__r), "+&x"(__w) : "r"(__p), "x"((__index)(__i)), "i"(__n) : "memory"); __r; }))
#define _mm_i32gather_ps(__p, __i, __n) __NPKCEE_GATHER(__m128, __m128i, "vgatherdps", _mm_setzero_ps(), (__p), (__i), _mm_set1_epi32(-1), (__n))
#define _mm_mask_i32gather_ps(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m128, __m128i, "vgatherdps", (__m128)(__a), (__p), (__i), (__m), (__n))
#define _mm256_i32gather_ps(__p, __i, __n) __NPKCEE_GATHER(__m256, __m256i, "vgatherdps", _mm256_setzero_ps(), (__p), (__i), _mm256_set1_epi32(-1), (__n))
#define _mm256_mask_i32gather_ps(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m256, __m256i, "vgatherdps", (__m256)(__a), (__p), (__i), (__m), (__n))
#define _mm_i32gather_pd(__p, __i, __n) __NPKCEE_GATHER(__m128d, __m128i, "vgatherdpd", _mm_setzero_pd(), (__p), (__i), _mm_set1_epi32(-1), (__n))
#define _mm_mask_i32gather_pd(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m128d, __m128i, "vgatherdpd", (__m128d)(__a), (__p), (__i), (__m), (__n))
#define _mm256_i32gather_pd(__p, __i, __n) __NPKCEE_GATHER(__m256d, __m128i, "vgatherdpd", _mm256_setzero_pd(), (__p), (__i), _mm256_set1_epi32(-1), (__n))
#define _mm256_mask_i32gather_pd(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m256d, __m128i, "vgatherdpd", (__m256d)(__a), (__p), (__i), (__m), (__n))
#define _mm_i32gather_epi32(__p, __i, __n) __NPKCEE_GATHER(__m128i, __m128i, "vpgatherdd", _mm_setzero_si128(), (__p), (__i), _mm_set1_epi32(-1), (__n))
#define _mm_mask_i32gather_epi32(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m128i, __m128i, "vpgatherdd", (__m128i)(__a), (__p), (__i), (__m), (__n))
#define _mm256_i32gather_epi32(__p, __i, __n) __NPKCEE_GATHER(__m256i, __m256i, "vpgatherdd", _mm256_setzero_si256(), (__p), (__i), _mm256_set1_epi32(-1), (__n))
#define _mm256_mask_i32gather_epi32(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m256i, __m256i, "vpgatherdd", (__m256i)(__a), (__p), (__i), (__m), (__n))
#define _mm_i32gather_epi64(__p, __i, __n) __NPKCEE_GATHER(__m128i, __m128i, "vpgatherdq", _mm_setzero_si128(), (__p), (__i), _mm_set1_epi32(-1), (__n))
#define _mm_mask_i32gather_epi64(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m128i, __m128i, "vpgatherdq", (__m128i)(__a), (__p), (__i), (__m), (__n))
#define _mm256_i32gather_epi64(__p, __i, __n) __NPKCEE_GATHER(__m256i, __m128i, "vpgatherdq", _mm256_setzero_si256(), (__p), (__i), _mm256_set1_epi32(-1), (__n))
#define _mm256_mask_i32gather_epi64(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m256i, __m128i, "vpgatherdq", (__m256i)(__a), (__p), (__i), (__m), (__n))
#define _mm_i64gather_ps(__p, __i, __n) __NPKCEE_GATHER(__m128, __m128i, "vgatherqps", _mm_setzero_ps(), (__p), (__i), _mm_set1_epi32(-1), (__n))
#define _mm_mask_i64gather_ps(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m128, __m128i, "vgatherqps", (__m128)(__a), (__p), (__i), (__m), (__n))
#define _mm256_i64gather_ps(__p, __i, __n) __NPKCEE_GATHER(__m128, __m256i, "vgatherqps", _mm_setzero_ps(), (__p), (__i), _mm_set1_epi32(-1), (__n))
#define _mm256_mask_i64gather_ps(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m128, __m256i, "vgatherqps", (__m128)(__a), (__p), (__i), (__m), (__n))
#define _mm_i64gather_pd(__p, __i, __n) __NPKCEE_GATHER(__m128d, __m128i, "vgatherqpd", _mm_setzero_pd(), (__p), (__i), _mm_set1_epi32(-1), (__n))
#define _mm_mask_i64gather_pd(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m128d, __m128i, "vgatherqpd", (__m128d)(__a), (__p), (__i), (__m), (__n))
#define _mm256_i64gather_pd(__p, __i, __n) __NPKCEE_GATHER(__m256d, __m256i, "vgatherqpd", _mm256_setzero_pd(), (__p), (__i), _mm256_set1_epi32(-1), (__n))
#define _mm256_mask_i64gather_pd(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m256d, __m256i, "vgatherqpd", (__m256d)(__a), (__p), (__i), (__m), (__n))
#define _mm_i64gather_epi32(__p, __i, __n) __NPKCEE_GATHER(__m128i, __m128i, "vpgatherqd", _mm_setzero_si128(), (__p), (__i), _mm_set1_epi32(-1), (__n))
#define _mm_mask_i64gather_epi32(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m128i, __m128i, "vpgatherqd", (__m128i)(__a), (__p), (__i), (__m), (__n))
#define _mm256_i64gather_epi32(__p, __i, __n) __NPKCEE_GATHER(__m128i, __m256i, "vpgatherqd", _mm_setzero_si128(), (__p), (__i), _mm_set1_epi32(-1), (__n))
#define _mm256_mask_i64gather_epi32(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m128i, __m256i, "vpgatherqd", (__m128i)(__a), (__p), (__i), (__m), (__n))
#define _mm_i64gather_epi64(__p, __i, __n) __NPKCEE_GATHER(__m128i, __m128i, "vpgatherqq", _mm_setzero_si128(), (__p), (__i), _mm_set1_epi32(-1), (__n))
#define _mm_mask_i64gather_epi64(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m128i, __m128i, "vpgatherqq", (__m128i)(__a), (__p), (__i), (__m), (__n))
#define _mm256_i64gather_epi64(__p, __i, __n) __NPKCEE_GATHER(__m256i, __m256i, "vpgatherqq", _mm256_setzero_si256(), (__p), (__i), _mm256_set1_epi32(-1), (__n))
#define _mm256_mask_i64gather_epi64(__a, __p, __i, __m, __n) __NPKCEE_GATHER(__m256i, __m256i, "vpgatherqq", (__m256i)(__a), (__p), (__i), (__m), (__n))

#endif
