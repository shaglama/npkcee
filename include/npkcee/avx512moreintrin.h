// The sets of instructions that came after the first of AVX-512: VBMI, VBMI2, VNNI, IFMA, BITALG, VPOPCNTDQ, BF16 and VP2INTERSECT, and GFNI's with masks.
// scripts/avx512.py writes this file: change that, and not this.
#ifndef __NPKCEE_AVX512MOREINTRIN_H
#define __NPKCEE_AVX512MOREINTRIN_H
#pragma npkcee later

#include <avx512fintrin.h>

#define __NPKCEE_VBMI __NPKCEE_TARGET("avx512vbmi")
#define __NPKCEE_VBMIVL __NPKCEE_TARGET("avx512vbmi,avx512vl")
#define __NPKCEE_VBMI2 __NPKCEE_TARGET("avx512vbmi2")
#define __NPKCEE_VBMI2VL __NPKCEE_TARGET("avx512vbmi2,avx512vl")
#define __NPKCEE_VNNI __NPKCEE_TARGET("avx512vnni")
#define __NPKCEE_VNNIVL __NPKCEE_TARGET("avx512vnni,avx512vl")
#define __NPKCEE_IFMA __NPKCEE_TARGET("avx512ifma")
#define __NPKCEE_IFMAVL __NPKCEE_TARGET("avx512ifma,avx512vl")
#define __NPKCEE_BITALG __NPKCEE_TARGET("avx512bitalg")
#define __NPKCEE_BITALGVL __NPKCEE_TARGET("avx512bitalg,avx512vl")
#define __NPKCEE_POPCNT __NPKCEE_TARGET("avx512vpopcntdq")
#define __NPKCEE_POPCNTVL __NPKCEE_TARGET("avx512vpopcntdq,avx512vl")
#define __NPKCEE_BF16 __NPKCEE_TARGET("avx512bf16")
#define __NPKCEE_BF16VL __NPKCEE_TARGET("avx512bf16,avx512vl")
#define __NPKCEE_INTERSECT __NPKCEE_TARGET("avx512vp2intersect")
#define __NPKCEE_INTERSECTVL __NPKCEE_TARGET("avx512vp2intersect,avx512vl")
#define __NPKCEE_GFNI __NPKCEE_TARGET("gfni,avx512bw")
#define __NPKCEE_GFNIVL __NPKCEE_TARGET("gfni,avx512bw,avx512vl")

// --- VBMI and VBMI2: bytes in other places ------------------------------------------------------------------------
__NPKCEE_VBMI __m512i _mm512_permutexvar_epi8(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpermb ") }
__NPKCEE_VBMI __m512i _mm512_mask_permutexvar_epi8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpermb ") }
__NPKCEE_VBMI __m512i _mm512_maskz_permutexvar_epi8(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpermb ") }
__NPKCEE_VBMIVL __m256i _mm256_permutexvar_epi8(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vpermb ") }
__NPKCEE_VBMIVL __m256i _mm256_mask_permutexvar_epi8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpermb ") }
__NPKCEE_VBMIVL __m256i _mm256_maskz_permutexvar_epi8(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpermb ") }
__NPKCEE_VBMIVL __m128i _mm_permutexvar_epi8(__m128i __a, __m128i __b) { __NPKCEE_2(__m128i, "vpermb ") }
__NPKCEE_VBMIVL __m128i _mm_mask_permutexvar_epi8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpermb ") }
__NPKCEE_VBMIVL __m128i _mm_maskz_permutexvar_epi8(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpermb ") }
__NPKCEE_VBMI __m512i _mm512_multishift_epi64_epi8(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpmultishiftqb ") }
__NPKCEE_VBMI __m512i _mm512_mask_multishift_epi64_epi8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpmultishiftqb ") }
__NPKCEE_VBMI __m512i _mm512_maskz_multishift_epi64_epi8(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpmultishiftqb ") }
__NPKCEE_VBMIVL __m256i _mm256_multishift_epi64_epi8(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vpmultishiftqb ") }
__NPKCEE_VBMIVL __m256i _mm256_mask_multishift_epi64_epi8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpmultishiftqb ") }
__NPKCEE_VBMIVL __m256i _mm256_maskz_multishift_epi64_epi8(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpmultishiftqb ") }
__NPKCEE_VBMIVL __m128i _mm_multishift_epi64_epi8(__m128i __a, __m128i __b) { __NPKCEE_2(__m128i, "vpmultishiftqb ") }
__NPKCEE_VBMIVL __m128i _mm_mask_multishift_epi64_epi8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpmultishiftqb ") }
__NPKCEE_VBMIVL __m128i _mm_maskz_multishift_epi64_epi8(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpmultishiftqb ") }
__NPKCEE_VBMI __m512i _mm512_permutex2var_epi8(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpermt2b ") }
__NPKCEE_VBMI __m512i _mm512_mask_permutex2var_epi8(__m512i __a, __mmask64 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpermt2b ") }
__NPKCEE_VBMI __m512i _mm512_maskz_permutex2var_epi8(__mmask64 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpermt2b ") }
__NPKCEE_VBMI __m512i _mm512_mask2_permutex2var_epi8(__m512i __a, __m512i __b, __mmask64 __u, __m512i __c) { __asm__("vpermi2b %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return __b; }
__NPKCEE_VBMIVL __m256i _mm256_permutex2var_epi8(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpermt2b ") }
__NPKCEE_VBMIVL __m256i _mm256_mask_permutex2var_epi8(__m256i __a, __mmask32 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpermt2b ") }
__NPKCEE_VBMIVL __m256i _mm256_maskz_permutex2var_epi8(__mmask32 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpermt2b ") }
__NPKCEE_VBMIVL __m256i _mm256_mask2_permutex2var_epi8(__m256i __a, __m256i __b, __mmask32 __u, __m256i __c) { __asm__("vpermi2b %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return __b; }
__NPKCEE_VBMIVL __m128i _mm_permutex2var_epi8(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpermt2b ") }
__NPKCEE_VBMIVL __m128i _mm_mask_permutex2var_epi8(__m128i __a, __mmask16 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpermt2b ") }
__NPKCEE_VBMIVL __m128i _mm_maskz_permutex2var_epi8(__mmask16 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpermt2b ") }
__NPKCEE_VBMIVL __m128i _mm_mask2_permutex2var_epi8(__m128i __a, __m128i __b, __mmask16 __u, __m128i __c) { __asm__("vpermi2b %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return __b; }
__NPKCEE_VBMI2 __m512i _mm512_mask_compress_epi8(__m512i __w, __mmask64 __u, __m512i __a) { __NPKCEE_1M("vpcompressb ") }
__NPKCEE_VBMI2 __m512i _mm512_maskz_compress_epi8(__mmask64 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpcompressb ") }
__NPKCEE_VBMI2 __m512i _mm512_mask_expand_epi8(__m512i __w, __mmask64 __u, __m512i __a) { __NPKCEE_1M("vpexpandb ") }
__NPKCEE_VBMI2 __m512i _mm512_maskz_expand_epi8(__mmask64 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpexpandb ") }
__NPKCEE_VBMI2 void _mm512_mask_compressstoreu_epi8(void *__p, __mmask64 __u, __m512i __a) { __NPKCEE_SM(__m512i_u, "vpcompressb ") }
__NPKCEE_VBMI2 __m512i _mm512_mask_expandloadu_epi8(__m512i __w, __mmask64 __u, const void *__p) { __NPKCEE_LM(__m512i_u, "vpexpandb ") }
__NPKCEE_VBMI2 __m512i _mm512_maskz_expandloadu_epi8(__mmask64 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vpexpandb ", __m512i_u) }
__NPKCEE_VBMI2VL __m256i _mm256_mask_compress_epi8(__m256i __w, __mmask32 __u, __m256i __a) { __NPKCEE_1M("vpcompressb ") }
__NPKCEE_VBMI2VL __m256i _mm256_maskz_compress_epi8(__mmask32 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpcompressb ") }
__NPKCEE_VBMI2VL __m256i _mm256_mask_expand_epi8(__m256i __w, __mmask32 __u, __m256i __a) { __NPKCEE_1M("vpexpandb ") }
__NPKCEE_VBMI2VL __m256i _mm256_maskz_expand_epi8(__mmask32 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpexpandb ") }
__NPKCEE_VBMI2VL void _mm256_mask_compressstoreu_epi8(void *__p, __mmask32 __u, __m256i __a) { __NPKCEE_SM(__m256i_u, "vpcompressb ") }
__NPKCEE_VBMI2VL __m256i _mm256_mask_expandloadu_epi8(__m256i __w, __mmask32 __u, const void *__p) { __NPKCEE_LM(__m256i_u, "vpexpandb ") }
__NPKCEE_VBMI2VL __m256i _mm256_maskz_expandloadu_epi8(__mmask32 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vpexpandb ", __m256i_u) }
__NPKCEE_VBMI2VL __m128i _mm_mask_compress_epi8(__m128i __w, __mmask16 __u, __m128i __a) { __NPKCEE_1M("vpcompressb ") }
__NPKCEE_VBMI2VL __m128i _mm_maskz_compress_epi8(__mmask16 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpcompressb ") }
__NPKCEE_VBMI2VL __m128i _mm_mask_expand_epi8(__m128i __w, __mmask16 __u, __m128i __a) { __NPKCEE_1M("vpexpandb ") }
__NPKCEE_VBMI2VL __m128i _mm_maskz_expand_epi8(__mmask16 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpexpandb ") }
__NPKCEE_VBMI2VL void _mm_mask_compressstoreu_epi8(void *__p, __mmask16 __u, __m128i __a) { __NPKCEE_SM(__m128i_u, "vpcompressb ") }
__NPKCEE_VBMI2VL __m128i _mm_mask_expandloadu_epi8(__m128i __w, __mmask16 __u, const void *__p) { __NPKCEE_LM(__m128i_u, "vpexpandb ") }
__NPKCEE_VBMI2VL __m128i _mm_maskz_expandloadu_epi8(__mmask16 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vpexpandb ", __m128i_u) }
__NPKCEE_VBMI2 __m512i _mm512_mask_compress_epi16(__m512i __w, __mmask32 __u, __m512i __a) { __NPKCEE_1M("vpcompressw ") }
__NPKCEE_VBMI2 __m512i _mm512_maskz_compress_epi16(__mmask32 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpcompressw ") }
__NPKCEE_VBMI2 __m512i _mm512_mask_expand_epi16(__m512i __w, __mmask32 __u, __m512i __a) { __NPKCEE_1M("vpexpandw ") }
__NPKCEE_VBMI2 __m512i _mm512_maskz_expand_epi16(__mmask32 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpexpandw ") }
__NPKCEE_VBMI2 void _mm512_mask_compressstoreu_epi16(void *__p, __mmask32 __u, __m512i __a) { __NPKCEE_SM(__m512i_u, "vpcompressw ") }
__NPKCEE_VBMI2 __m512i _mm512_mask_expandloadu_epi16(__m512i __w, __mmask32 __u, const void *__p) { __NPKCEE_LM(__m512i_u, "vpexpandw ") }
__NPKCEE_VBMI2 __m512i _mm512_maskz_expandloadu_epi16(__mmask32 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vpexpandw ", __m512i_u) }
__NPKCEE_VBMI2VL __m256i _mm256_mask_compress_epi16(__m256i __w, __mmask16 __u, __m256i __a) { __NPKCEE_1M("vpcompressw ") }
__NPKCEE_VBMI2VL __m256i _mm256_maskz_compress_epi16(__mmask16 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpcompressw ") }
__NPKCEE_VBMI2VL __m256i _mm256_mask_expand_epi16(__m256i __w, __mmask16 __u, __m256i __a) { __NPKCEE_1M("vpexpandw ") }
__NPKCEE_VBMI2VL __m256i _mm256_maskz_expand_epi16(__mmask16 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpexpandw ") }
__NPKCEE_VBMI2VL void _mm256_mask_compressstoreu_epi16(void *__p, __mmask16 __u, __m256i __a) { __NPKCEE_SM(__m256i_u, "vpcompressw ") }
__NPKCEE_VBMI2VL __m256i _mm256_mask_expandloadu_epi16(__m256i __w, __mmask16 __u, const void *__p) { __NPKCEE_LM(__m256i_u, "vpexpandw ") }
__NPKCEE_VBMI2VL __m256i _mm256_maskz_expandloadu_epi16(__mmask16 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vpexpandw ", __m256i_u) }
__NPKCEE_VBMI2VL __m128i _mm_mask_compress_epi16(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpcompressw ") }
__NPKCEE_VBMI2VL __m128i _mm_maskz_compress_epi16(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpcompressw ") }
__NPKCEE_VBMI2VL __m128i _mm_mask_expand_epi16(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpexpandw ") }
__NPKCEE_VBMI2VL __m128i _mm_maskz_expand_epi16(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpexpandw ") }
__NPKCEE_VBMI2VL void _mm_mask_compressstoreu_epi16(void *__p, __mmask8 __u, __m128i __a) { __NPKCEE_SM(__m128i_u, "vpcompressw ") }
__NPKCEE_VBMI2VL __m128i _mm_mask_expandloadu_epi16(__m128i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128i_u, "vpexpandw ") }
__NPKCEE_VBMI2VL __m128i _mm_maskz_expandloadu_epi16(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vpexpandw ", __m128i_u) }
#define _mm512_shldi_epi16(__a, __b, __n) __NPKCEE_2N(__m512i, "vpshldw %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_shldi_epi16(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vpshldw %[n], ", (__m512i)(__w), (__mmask32)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_shldi_epi16(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vpshldw %[n], ", (__mmask32)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm256_shldi_epi16(__a, __b, __n) __NPKCEE_2N(__m256i, "vpshldw %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_shldi_epi16(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vpshldw %[n], ", (__m256i)(__w), (__mmask16)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_shldi_epi16(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vpshldw %[n], ", (__mmask16)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm_shldi_epi16(__a, __b, __n) __NPKCEE_2N(__m128i, "vpshldw %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_shldi_epi16(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128i, "vpshldw %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_maskz_shldi_epi16(__u, __a, __b, __n) __NPKCEE_2NZ(__m128i, "vpshldw %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_VBMI2 __m512i _mm512_shldv_epi16(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpshldvw ") }
__NPKCEE_VBMI2 __m512i _mm512_mask_shldv_epi16(__m512i __a, __mmask32 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpshldvw ") }
__NPKCEE_VBMI2 __m512i _mm512_maskz_shldv_epi16(__mmask32 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpshldvw ") }
__NPKCEE_VBMI2VL __m256i _mm256_shldv_epi16(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpshldvw ") }
__NPKCEE_VBMI2VL __m256i _mm256_mask_shldv_epi16(__m256i __a, __mmask16 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpshldvw ") }
__NPKCEE_VBMI2VL __m256i _mm256_maskz_shldv_epi16(__mmask16 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpshldvw ") }
__NPKCEE_VBMI2VL __m128i _mm_shldv_epi16(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpshldvw ") }
__NPKCEE_VBMI2VL __m128i _mm_mask_shldv_epi16(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpshldvw ") }
__NPKCEE_VBMI2VL __m128i _mm_maskz_shldv_epi16(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpshldvw ") }
#define _mm512_shrdi_epi16(__a, __b, __n) __NPKCEE_2N(__m512i, "vpshrdw %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_shrdi_epi16(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vpshrdw %[n], ", (__m512i)(__w), (__mmask32)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_shrdi_epi16(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vpshrdw %[n], ", (__mmask32)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm256_shrdi_epi16(__a, __b, __n) __NPKCEE_2N(__m256i, "vpshrdw %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_shrdi_epi16(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vpshrdw %[n], ", (__m256i)(__w), (__mmask16)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_shrdi_epi16(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vpshrdw %[n], ", (__mmask16)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm_shrdi_epi16(__a, __b, __n) __NPKCEE_2N(__m128i, "vpshrdw %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_shrdi_epi16(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128i, "vpshrdw %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_maskz_shrdi_epi16(__u, __a, __b, __n) __NPKCEE_2NZ(__m128i, "vpshrdw %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_VBMI2 __m512i _mm512_shrdv_epi16(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpshrdvw ") }
__NPKCEE_VBMI2 __m512i _mm512_mask_shrdv_epi16(__m512i __a, __mmask32 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpshrdvw ") }
__NPKCEE_VBMI2 __m512i _mm512_maskz_shrdv_epi16(__mmask32 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpshrdvw ") }
__NPKCEE_VBMI2VL __m256i _mm256_shrdv_epi16(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpshrdvw ") }
__NPKCEE_VBMI2VL __m256i _mm256_mask_shrdv_epi16(__m256i __a, __mmask16 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpshrdvw ") }
__NPKCEE_VBMI2VL __m256i _mm256_maskz_shrdv_epi16(__mmask16 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpshrdvw ") }
__NPKCEE_VBMI2VL __m128i _mm_shrdv_epi16(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpshrdvw ") }
__NPKCEE_VBMI2VL __m128i _mm_mask_shrdv_epi16(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpshrdvw ") }
__NPKCEE_VBMI2VL __m128i _mm_maskz_shrdv_epi16(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpshrdvw ") }
#define _mm512_shldi_epi32(__a, __b, __n) __NPKCEE_2N(__m512i, "vpshldd %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_shldi_epi32(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vpshldd %[n], ", (__m512i)(__w), (__mmask16)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_shldi_epi32(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vpshldd %[n], ", (__mmask16)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm256_shldi_epi32(__a, __b, __n) __NPKCEE_2N(__m256i, "vpshldd %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_shldi_epi32(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vpshldd %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_shldi_epi32(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vpshldd %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm_shldi_epi32(__a, __b, __n) __NPKCEE_2N(__m128i, "vpshldd %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_shldi_epi32(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128i, "vpshldd %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_maskz_shldi_epi32(__u, __a, __b, __n) __NPKCEE_2NZ(__m128i, "vpshldd %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_VBMI2 __m512i _mm512_shldv_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpshldvd ") }
__NPKCEE_VBMI2 __m512i _mm512_mask_shldv_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpshldvd ") }
__NPKCEE_VBMI2 __m512i _mm512_maskz_shldv_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpshldvd ") }
__NPKCEE_VBMI2VL __m256i _mm256_shldv_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpshldvd ") }
__NPKCEE_VBMI2VL __m256i _mm256_mask_shldv_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpshldvd ") }
__NPKCEE_VBMI2VL __m256i _mm256_maskz_shldv_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpshldvd ") }
__NPKCEE_VBMI2VL __m128i _mm_shldv_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpshldvd ") }
__NPKCEE_VBMI2VL __m128i _mm_mask_shldv_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpshldvd ") }
__NPKCEE_VBMI2VL __m128i _mm_maskz_shldv_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpshldvd ") }
#define _mm512_shrdi_epi32(__a, __b, __n) __NPKCEE_2N(__m512i, "vpshrdd %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_shrdi_epi32(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vpshrdd %[n], ", (__m512i)(__w), (__mmask16)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_shrdi_epi32(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vpshrdd %[n], ", (__mmask16)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm256_shrdi_epi32(__a, __b, __n) __NPKCEE_2N(__m256i, "vpshrdd %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_shrdi_epi32(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vpshrdd %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_shrdi_epi32(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vpshrdd %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm_shrdi_epi32(__a, __b, __n) __NPKCEE_2N(__m128i, "vpshrdd %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_shrdi_epi32(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128i, "vpshrdd %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_maskz_shrdi_epi32(__u, __a, __b, __n) __NPKCEE_2NZ(__m128i, "vpshrdd %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_VBMI2 __m512i _mm512_shrdv_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpshrdvd ") }
__NPKCEE_VBMI2 __m512i _mm512_mask_shrdv_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpshrdvd ") }
__NPKCEE_VBMI2 __m512i _mm512_maskz_shrdv_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpshrdvd ") }
__NPKCEE_VBMI2VL __m256i _mm256_shrdv_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpshrdvd ") }
__NPKCEE_VBMI2VL __m256i _mm256_mask_shrdv_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpshrdvd ") }
__NPKCEE_VBMI2VL __m256i _mm256_maskz_shrdv_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpshrdvd ") }
__NPKCEE_VBMI2VL __m128i _mm_shrdv_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpshrdvd ") }
__NPKCEE_VBMI2VL __m128i _mm_mask_shrdv_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpshrdvd ") }
__NPKCEE_VBMI2VL __m128i _mm_maskz_shrdv_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpshrdvd ") }
#define _mm512_shldi_epi64(__a, __b, __n) __NPKCEE_2N(__m512i, "vpshldq %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_shldi_epi64(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vpshldq %[n], ", (__m512i)(__w), (__mmask8)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_shldi_epi64(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vpshldq %[n], ", (__mmask8)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm256_shldi_epi64(__a, __b, __n) __NPKCEE_2N(__m256i, "vpshldq %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_shldi_epi64(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vpshldq %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_shldi_epi64(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vpshldq %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm_shldi_epi64(__a, __b, __n) __NPKCEE_2N(__m128i, "vpshldq %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_shldi_epi64(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128i, "vpshldq %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_maskz_shldi_epi64(__u, __a, __b, __n) __NPKCEE_2NZ(__m128i, "vpshldq %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_VBMI2 __m512i _mm512_shldv_epi64(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpshldvq ") }
__NPKCEE_VBMI2 __m512i _mm512_mask_shldv_epi64(__m512i __a, __mmask8 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpshldvq ") }
__NPKCEE_VBMI2 __m512i _mm512_maskz_shldv_epi64(__mmask8 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpshldvq ") }
__NPKCEE_VBMI2VL __m256i _mm256_shldv_epi64(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpshldvq ") }
__NPKCEE_VBMI2VL __m256i _mm256_mask_shldv_epi64(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpshldvq ") }
__NPKCEE_VBMI2VL __m256i _mm256_maskz_shldv_epi64(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpshldvq ") }
__NPKCEE_VBMI2VL __m128i _mm_shldv_epi64(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpshldvq ") }
__NPKCEE_VBMI2VL __m128i _mm_mask_shldv_epi64(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpshldvq ") }
__NPKCEE_VBMI2VL __m128i _mm_maskz_shldv_epi64(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpshldvq ") }
#define _mm512_shrdi_epi64(__a, __b, __n) __NPKCEE_2N(__m512i, "vpshrdq %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_shrdi_epi64(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vpshrdq %[n], ", (__m512i)(__w), (__mmask8)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_shrdi_epi64(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vpshrdq %[n], ", (__mmask8)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm256_shrdi_epi64(__a, __b, __n) __NPKCEE_2N(__m256i, "vpshrdq %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_shrdi_epi64(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vpshrdq %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_shrdi_epi64(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vpshrdq %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm_shrdi_epi64(__a, __b, __n) __NPKCEE_2N(__m128i, "vpshrdq %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_shrdi_epi64(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128i, "vpshrdq %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_maskz_shrdi_epi64(__u, __a, __b, __n) __NPKCEE_2NZ(__m128i, "vpshrdq %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_VBMI2 __m512i _mm512_shrdv_epi64(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpshrdvq ") }
__NPKCEE_VBMI2 __m512i _mm512_mask_shrdv_epi64(__m512i __a, __mmask8 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpshrdvq ") }
__NPKCEE_VBMI2 __m512i _mm512_maskz_shrdv_epi64(__mmask8 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpshrdvq ") }
__NPKCEE_VBMI2VL __m256i _mm256_shrdv_epi64(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpshrdvq ") }
__NPKCEE_VBMI2VL __m256i _mm256_mask_shrdv_epi64(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpshrdvq ") }
__NPKCEE_VBMI2VL __m256i _mm256_maskz_shrdv_epi64(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpshrdvq ") }
__NPKCEE_VBMI2VL __m128i _mm_shrdv_epi64(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpshrdvq ") }
__NPKCEE_VBMI2VL __m128i _mm_mask_shrdv_epi64(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpshrdvq ") }
__NPKCEE_VBMI2VL __m128i _mm_maskz_shrdv_epi64(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpshrdvq ") }

// --- VNNI and IFMA: products that are added to a sum --------------------------------------------------------------
__NPKCEE_VNNI __m512i _mm512_dpbusd_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpbusd ") }
__NPKCEE_VNNI __m512i _mm512_mask_dpbusd_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpbusd ") }
__NPKCEE_VNNI __m512i _mm512_maskz_dpbusd_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpbusd ") }
__NPKCEE_VNNIVL __m256i _mm256_dpbusd_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpdpbusd ") }
__NPKCEE_VNNIVL __m256i _mm256_mask_dpbusd_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpbusd ") }
__NPKCEE_VNNIVL __m256i _mm256_maskz_dpbusd_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpbusd ") }
__NPKCEE_VNNIVL __m128i _mm_dpbusd_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpdpbusd ") }
__NPKCEE_VNNIVL __m128i _mm_mask_dpbusd_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpbusd ") }
__NPKCEE_VNNIVL __m128i _mm_maskz_dpbusd_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpbusd ") }
__NPKCEE_VNNI __m512i _mm512_dpbusds_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpbusds ") }
__NPKCEE_VNNI __m512i _mm512_mask_dpbusds_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpbusds ") }
__NPKCEE_VNNI __m512i _mm512_maskz_dpbusds_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpbusds ") }
__NPKCEE_VNNIVL __m256i _mm256_dpbusds_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpdpbusds ") }
__NPKCEE_VNNIVL __m256i _mm256_mask_dpbusds_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpbusds ") }
__NPKCEE_VNNIVL __m256i _mm256_maskz_dpbusds_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpbusds ") }
__NPKCEE_VNNIVL __m128i _mm_dpbusds_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpdpbusds ") }
__NPKCEE_VNNIVL __m128i _mm_mask_dpbusds_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpbusds ") }
__NPKCEE_VNNIVL __m128i _mm_maskz_dpbusds_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpbusds ") }
__NPKCEE_VNNI __m512i _mm512_dpwssd_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpwssd ") }
__NPKCEE_VNNI __m512i _mm512_mask_dpwssd_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpwssd ") }
__NPKCEE_VNNI __m512i _mm512_maskz_dpwssd_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpwssd ") }
__NPKCEE_VNNIVL __m256i _mm256_dpwssd_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpdpwssd ") }
__NPKCEE_VNNIVL __m256i _mm256_mask_dpwssd_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpwssd ") }
__NPKCEE_VNNIVL __m256i _mm256_maskz_dpwssd_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpwssd ") }
__NPKCEE_VNNIVL __m128i _mm_dpwssd_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpdpwssd ") }
__NPKCEE_VNNIVL __m128i _mm_mask_dpwssd_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpwssd ") }
__NPKCEE_VNNIVL __m128i _mm_maskz_dpwssd_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpwssd ") }
__NPKCEE_VNNI __m512i _mm512_dpwssds_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpwssds ") }
__NPKCEE_VNNI __m512i _mm512_mask_dpwssds_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpwssds ") }
__NPKCEE_VNNI __m512i _mm512_maskz_dpwssds_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpwssds ") }
__NPKCEE_VNNIVL __m256i _mm256_dpwssds_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpdpwssds ") }
__NPKCEE_VNNIVL __m256i _mm256_mask_dpwssds_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpwssds ") }
__NPKCEE_VNNIVL __m256i _mm256_maskz_dpwssds_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpwssds ") }
__NPKCEE_VNNIVL __m128i _mm_dpwssds_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpdpwssds ") }
__NPKCEE_VNNIVL __m128i _mm_mask_dpwssds_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpwssds ") }
__NPKCEE_VNNIVL __m128i _mm_maskz_dpwssds_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpwssds ") }
__NPKCEE_IFMA __m512i _mm512_madd52lo_epu64(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpmadd52luq ") }
__NPKCEE_IFMA __m512i _mm512_mask_madd52lo_epu64(__m512i __a, __mmask8 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpmadd52luq ") }
__NPKCEE_IFMA __m512i _mm512_maskz_madd52lo_epu64(__mmask8 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpmadd52luq ") }
__NPKCEE_IFMAVL __m256i _mm256_madd52lo_epu64(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpmadd52luq ") }
__NPKCEE_IFMAVL __m256i _mm256_mask_madd52lo_epu64(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpmadd52luq ") }
__NPKCEE_IFMAVL __m256i _mm256_maskz_madd52lo_epu64(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpmadd52luq ") }
__NPKCEE_IFMAVL __m128i _mm_madd52lo_epu64(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpmadd52luq ") }
__NPKCEE_IFMAVL __m128i _mm_mask_madd52lo_epu64(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpmadd52luq ") }
__NPKCEE_IFMAVL __m128i _mm_maskz_madd52lo_epu64(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpmadd52luq ") }
__NPKCEE_IFMA __m512i _mm512_madd52hi_epu64(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpmadd52huq ") }
__NPKCEE_IFMA __m512i _mm512_mask_madd52hi_epu64(__m512i __a, __mmask8 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpmadd52huq ") }
__NPKCEE_IFMA __m512i _mm512_maskz_madd52hi_epu64(__mmask8 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpmadd52huq ") }
__NPKCEE_IFMAVL __m256i _mm256_madd52hi_epu64(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpmadd52huq ") }
__NPKCEE_IFMAVL __m256i _mm256_mask_madd52hi_epu64(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpmadd52huq ") }
__NPKCEE_IFMAVL __m256i _mm256_maskz_madd52hi_epu64(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpmadd52huq ") }
__NPKCEE_IFMAVL __m128i _mm_madd52hi_epu64(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpmadd52huq ") }
__NPKCEE_IFMAVL __m128i _mm_mask_madd52hi_epu64(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpmadd52huq ") }
__NPKCEE_IFMAVL __m128i _mm_maskz_madd52hi_epu64(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpmadd52huq ") }

// --- BITALG and VPOPCNTDQ: counting bits --------------------------------------------------------------------------
__NPKCEE_BITALG __m512i _mm512_popcnt_epi8(__m512i __a) { __NPKCEE_1(__m512i, "vpopcntb ") }
__NPKCEE_BITALG __m512i _mm512_mask_popcnt_epi8(__m512i __w, __mmask64 __u, __m512i __a) { __NPKCEE_1M("vpopcntb ") }
__NPKCEE_BITALG __m512i _mm512_maskz_popcnt_epi8(__mmask64 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpopcntb ") }
__NPKCEE_BITALGVL __m256i _mm256_popcnt_epi8(__m256i __a) { __NPKCEE_1(__m256i, "vpopcntb ") }
__NPKCEE_BITALGVL __m256i _mm256_mask_popcnt_epi8(__m256i __w, __mmask32 __u, __m256i __a) { __NPKCEE_1M("vpopcntb ") }
__NPKCEE_BITALGVL __m256i _mm256_maskz_popcnt_epi8(__mmask32 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpopcntb ") }
__NPKCEE_BITALGVL __m128i _mm_popcnt_epi8(__m128i __a) { __NPKCEE_1(__m128i, "vpopcntb ") }
__NPKCEE_BITALGVL __m128i _mm_mask_popcnt_epi8(__m128i __w, __mmask16 __u, __m128i __a) { __NPKCEE_1M("vpopcntb ") }
__NPKCEE_BITALGVL __m128i _mm_maskz_popcnt_epi8(__mmask16 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpopcntb ") }
__NPKCEE_BITALG __m512i _mm512_popcnt_epi16(__m512i __a) { __NPKCEE_1(__m512i, "vpopcntw ") }
__NPKCEE_BITALG __m512i _mm512_mask_popcnt_epi16(__m512i __w, __mmask32 __u, __m512i __a) { __NPKCEE_1M("vpopcntw ") }
__NPKCEE_BITALG __m512i _mm512_maskz_popcnt_epi16(__mmask32 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpopcntw ") }
__NPKCEE_BITALGVL __m256i _mm256_popcnt_epi16(__m256i __a) { __NPKCEE_1(__m256i, "vpopcntw ") }
__NPKCEE_BITALGVL __m256i _mm256_mask_popcnt_epi16(__m256i __w, __mmask16 __u, __m256i __a) { __NPKCEE_1M("vpopcntw ") }
__NPKCEE_BITALGVL __m256i _mm256_maskz_popcnt_epi16(__mmask16 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpopcntw ") }
__NPKCEE_BITALGVL __m128i _mm_popcnt_epi16(__m128i __a) { __NPKCEE_1(__m128i, "vpopcntw ") }
__NPKCEE_BITALGVL __m128i _mm_mask_popcnt_epi16(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpopcntw ") }
__NPKCEE_BITALGVL __m128i _mm_maskz_popcnt_epi16(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpopcntw ") }
__NPKCEE_POPCNT __m512i _mm512_popcnt_epi32(__m512i __a) { __NPKCEE_1(__m512i, "vpopcntd ") }
__NPKCEE_POPCNT __m512i _mm512_mask_popcnt_epi32(__m512i __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vpopcntd ") }
__NPKCEE_POPCNT __m512i _mm512_maskz_popcnt_epi32(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpopcntd ") }
__NPKCEE_POPCNTVL __m256i _mm256_popcnt_epi32(__m256i __a) { __NPKCEE_1(__m256i, "vpopcntd ") }
__NPKCEE_POPCNTVL __m256i _mm256_mask_popcnt_epi32(__m256i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpopcntd ") }
__NPKCEE_POPCNTVL __m256i _mm256_maskz_popcnt_epi32(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpopcntd ") }
__NPKCEE_POPCNTVL __m128i _mm_popcnt_epi32(__m128i __a) { __NPKCEE_1(__m128i, "vpopcntd ") }
__NPKCEE_POPCNTVL __m128i _mm_mask_popcnt_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpopcntd ") }
__NPKCEE_POPCNTVL __m128i _mm_maskz_popcnt_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpopcntd ") }
__NPKCEE_POPCNT __m512i _mm512_popcnt_epi64(__m512i __a) { __NPKCEE_1(__m512i, "vpopcntq ") }
__NPKCEE_POPCNT __m512i _mm512_mask_popcnt_epi64(__m512i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpopcntq ") }
__NPKCEE_POPCNT __m512i _mm512_maskz_popcnt_epi64(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpopcntq ") }
__NPKCEE_POPCNTVL __m256i _mm256_popcnt_epi64(__m256i __a) { __NPKCEE_1(__m256i, "vpopcntq ") }
__NPKCEE_POPCNTVL __m256i _mm256_mask_popcnt_epi64(__m256i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpopcntq ") }
__NPKCEE_POPCNTVL __m256i _mm256_maskz_popcnt_epi64(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpopcntq ") }
__NPKCEE_POPCNTVL __m128i _mm_popcnt_epi64(__m128i __a) { __NPKCEE_1(__m128i, "vpopcntq ") }
__NPKCEE_POPCNTVL __m128i _mm_mask_popcnt_epi64(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpopcntq ") }
__NPKCEE_POPCNTVL __m128i _mm_maskz_popcnt_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpopcntq ") }
__NPKCEE_BITALG __mmask64 _mm512_bitshuffle_epi64_mask(__m512i __a, __m512i __b) { __NPKCEE_K2(__mmask64, "vpshufbitqmb ") }
__NPKCEE_BITALG __mmask64 _mm512_mask_bitshuffle_epi64_mask(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_K2M(__mmask64, "vpshufbitqmb ") }
__NPKCEE_BITALGVL __mmask32 _mm256_bitshuffle_epi64_mask(__m256i __a, __m256i __b) { __NPKCEE_K2(__mmask32, "vpshufbitqmb ") }
__NPKCEE_BITALGVL __mmask32 _mm256_mask_bitshuffle_epi64_mask(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_K2M(__mmask32, "vpshufbitqmb ") }
__NPKCEE_BITALGVL __mmask16 _mm_bitshuffle_epi64_mask(__m128i __a, __m128i __b) { __NPKCEE_K2(__mmask16, "vpshufbitqmb ") }
__NPKCEE_BITALGVL __mmask16 _mm_mask_bitshuffle_epi64_mask(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_K2M(__mmask16, "vpshufbitqmb ") }

// --- BF16: floats with the upper half of their bits ---------------------------------------------------------------
typedef __bf16 __bfloat16;
typedef __bf16 __m128bh __attribute__((__vector_size__(16), __may_alias__));
typedef __bf16 __m256bh __attribute__((__vector_size__(32), __may_alias__));
typedef __bf16 __m512bh __attribute__((__vector_size__(64), __may_alias__));
__NPKCEE_BF16 __m512bh _mm512_cvtne2ps_pbh(__m512 __a, __m512 __b) { __NPKCEE_2(__m512bh, "vcvtne2ps2bf16 ") }
__NPKCEE_BF16 __m512bh _mm512_mask_cvtne2ps_pbh(__m512bh __w, __mmask32 __u, __m512 __a, __m512 __b) { __NPKCEE_2M("vcvtne2ps2bf16 ") }
__NPKCEE_BF16 __m512bh _mm512_maskz_cvtne2ps_pbh(__mmask32 __u, __m512 __a, __m512 __b) { __NPKCEE_2Z(__m512bh, "vcvtne2ps2bf16 ") }
__NPKCEE_BF16VL __m256bh _mm256_cvtne2ps_pbh(__m256 __a, __m256 __b) { __NPKCEE_2(__m256bh, "vcvtne2ps2bf16 ") }
__NPKCEE_BF16VL __m256bh _mm256_mask_cvtne2ps_pbh(__m256bh __w, __mmask16 __u, __m256 __a, __m256 __b) { __NPKCEE_2M("vcvtne2ps2bf16 ") }
__NPKCEE_BF16VL __m256bh _mm256_maskz_cvtne2ps_pbh(__mmask16 __u, __m256 __a, __m256 __b) { __NPKCEE_2Z(__m256bh, "vcvtne2ps2bf16 ") }
__NPKCEE_BF16VL __m128bh _mm_cvtne2ps_pbh(__m128 __a, __m128 __b) { __NPKCEE_2(__m128bh, "vcvtne2ps2bf16 ") }
__NPKCEE_BF16VL __m128bh _mm_mask_cvtne2ps_pbh(__m128bh __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vcvtne2ps2bf16 ") }
__NPKCEE_BF16VL __m128bh _mm_maskz_cvtne2ps_pbh(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128bh, "vcvtne2ps2bf16 ") }
__NPKCEE_BF16 __m256bh _mm512_cvtneps_pbh(__m512 __a) { __NPKCEE_1(__m256bh, "vcvtneps2bf16 ") }
__NPKCEE_BF16 __m256bh _mm512_mask_cvtneps_pbh(__m256bh __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vcvtneps2bf16 ") }
__NPKCEE_BF16 __m256bh _mm512_maskz_cvtneps_pbh(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m256bh, "vcvtneps2bf16 ") }
__NPKCEE_BF16 __m512 _mm512_dpbf16_ps(__m512 __a, __m512bh __b, __m512bh __c) { __NPKCEE_D("vdpbf16ps ") }
__NPKCEE_BF16 __m512 _mm512_mask_dpbf16_ps(__m512 __a, __mmask16 __u, __m512bh __b, __m512bh __c) { __NPKCEE_DM("vdpbf16ps ") }
__NPKCEE_BF16 __m512 _mm512_maskz_dpbf16_ps(__mmask16 __u, __m512 __a, __m512bh __b, __m512bh __c) { __NPKCEE_DZ("vdpbf16ps ") }
__NPKCEE_BF16 __m512 _mm512_cvtpbh_ps(__m256bh __a) { return (__m512)_mm512_slli_epi32(_mm512_cvtepi16_epi32((__m256i)__a), 16); }
__NPKCEE_BF16 __m512 _mm512_mask_cvtpbh_ps(__m512 __w, __mmask16 __u, __m256bh __a) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_cvtpbh_ps(__a), (__v16sf)__w); }
__NPKCEE_BF16 __m512 _mm512_maskz_cvtpbh_ps(__mmask16 __u, __m256bh __a) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_cvtpbh_ps(__a), (__v16sf){ 0 }); }
__NPKCEE_BF16VL __m128bh _mm256_cvtneps_pbh(__m256 __a) { __NPKCEE_1(__m128bh, "vcvtneps2bf16 ") }
__NPKCEE_BF16VL __m128bh _mm256_mask_cvtneps_pbh(__m128bh __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvtneps2bf16 ") }
__NPKCEE_BF16VL __m128bh _mm256_maskz_cvtneps_pbh(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m128bh, "vcvtneps2bf16 ") }
__NPKCEE_BF16VL __m256 _mm256_dpbf16_ps(__m256 __a, __m256bh __b, __m256bh __c) { __NPKCEE_D("vdpbf16ps ") }
__NPKCEE_BF16VL __m256 _mm256_mask_dpbf16_ps(__m256 __a, __mmask8 __u, __m256bh __b, __m256bh __c) { __NPKCEE_DM("vdpbf16ps ") }
__NPKCEE_BF16VL __m256 _mm256_maskz_dpbf16_ps(__mmask8 __u, __m256 __a, __m256bh __b, __m256bh __c) { __NPKCEE_DZ("vdpbf16ps ") }
__NPKCEE_BF16VL __m256 _mm256_cvtpbh_ps(__m128bh __a) { return (__m256)_mm256_slli_epi32(_mm256_cvtepi16_epi32((__m128i)__a), 16); }
__NPKCEE_BF16VL __m256 _mm256_mask_cvtpbh_ps(__m256 __w, __mmask8 __u, __m128bh __a) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_cvtpbh_ps(__a), (__v8sf)__w); }
__NPKCEE_BF16VL __m256 _mm256_maskz_cvtpbh_ps(__mmask8 __u, __m128bh __a) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_cvtpbh_ps(__a), (__v8sf){ 0 }); }
__NPKCEE_BF16VL __m128bh _mm_cvtneps_pbh(__m128 __a) { __NPKCEE_1(__m128bh, "vcvtneps2bf16 ") }
__NPKCEE_BF16VL __m128bh _mm_mask_cvtneps_pbh(__m128bh __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvtneps2bf16 ") }
__NPKCEE_BF16VL __m128bh _mm_maskz_cvtneps_pbh(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128bh, "vcvtneps2bf16 ") }
__NPKCEE_BF16VL __m128 _mm_dpbf16_ps(__m128 __a, __m128bh __b, __m128bh __c) { __NPKCEE_D("vdpbf16ps ") }
__NPKCEE_BF16VL __m128 _mm_mask_dpbf16_ps(__m128 __a, __mmask8 __u, __m128bh __b, __m128bh __c) { __NPKCEE_DM("vdpbf16ps ") }
__NPKCEE_BF16VL __m128 _mm_maskz_dpbf16_ps(__mmask8 __u, __m128 __a, __m128bh __b, __m128bh __c) { __NPKCEE_DZ("vdpbf16ps ") }
__NPKCEE_BF16VL __m128 _mm_cvtpbh_ps(__m128bh __a) { return (__m128)_mm_slli_epi32(_mm_cvtepi16_epi32((__m128i)__a), 16); }
__NPKCEE_BF16VL __m128 _mm_mask_cvtpbh_ps(__m128 __w, __mmask8 __u, __m128bh __a) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_cvtpbh_ps(__a), (__v4sf)__w); }
__NPKCEE_BF16VL __m128 _mm_maskz_cvtpbh_ps(__mmask8 __u, __m128bh __a) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_cvtpbh_ps(__a), (__v4sf){ 0 }); }
__NPKCEE_BF16 float _mm_cvtsbh_ss(__bf16 __a) { return (float)__a; }
__NPKCEE_BF16VL __bf16 _mm_cvtness_sbh(float __a) { __m128bh __r; __asm__("vcvtneps2bf16 %1, %0" : "=v"(__r) : "v"((__m128){ __a })); return __r[0]; }

// --- VP2INTERSECT: which elements are among the other's, both ways ------------------------------------------------
__NPKCEE_INTERSECT void _mm512_2intersect_epi32(__m512i __a, __m512i __b, __mmask16 *__p, __mmask16 *__q) { __asm__("vp2intersectd %3, %2, %%k2; kmovw %%k2, %k0; kmovw %%k3, %k1" : "=r"(*__p), "=r"(*__q) : "v"(__a), "v"(__b) : "k2", "k3"); }
__NPKCEE_INTERSECTVL void _mm256_2intersect_epi32(__m256i __a, __m256i __b, __mmask8 *__p, __mmask8 *__q) { __asm__("vp2intersectd %3, %2, %%k2; kmovw %%k2, %k0; kmovw %%k3, %k1" : "=r"(*__p), "=r"(*__q) : "v"(__a), "v"(__b) : "k2", "k3"); }
__NPKCEE_INTERSECTVL void _mm_2intersect_epi32(__m128i __a, __m128i __b, __mmask8 *__p, __mmask8 *__q) { __asm__("vp2intersectd %3, %2, %%k2; kmovw %%k2, %k0; kmovw %%k3, %k1" : "=r"(*__p), "=r"(*__q) : "v"(__a), "v"(__b) : "k2", "k3"); }
__NPKCEE_INTERSECT void _mm512_2intersect_epi64(__m512i __a, __m512i __b, __mmask8 *__p, __mmask8 *__q) { __asm__("vp2intersectq %3, %2, %%k2; kmovw %%k2, %k0; kmovw %%k3, %k1" : "=r"(*__p), "=r"(*__q) : "v"(__a), "v"(__b) : "k2", "k3"); }
__NPKCEE_INTERSECTVL void _mm256_2intersect_epi64(__m256i __a, __m256i __b, __mmask8 *__p, __mmask8 *__q) { __asm__("vp2intersectq %3, %2, %%k2; kmovw %%k2, %k0; kmovw %%k3, %k1" : "=r"(*__p), "=r"(*__q) : "v"(__a), "v"(__b) : "k2", "k3"); }
__NPKCEE_INTERSECTVL void _mm_2intersect_epi64(__m128i __a, __m128i __b, __mmask8 *__p, __mmask8 *__q) { __asm__("vp2intersectq %3, %2, %%k2; kmovw %%k2, %k0; kmovw %%k3, %k1" : "=r"(*__p), "=r"(*__q) : "v"(__a), "v"(__b) : "k2", "k3"); }

// --- GFNI with 64 bytes, and with masks ---------------------------------------------------------------------------
__NPKCEE_GFNI __m512i _mm512_mask_gf2p8mul_epi8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vgf2p8mulb ") }
__NPKCEE_GFNI __m512i _mm512_maskz_gf2p8mul_epi8(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vgf2p8mulb ") }
#define _mm512_mask_gf2p8affineinv_epi64_epi8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vgf2p8affineinvqb %[n], ", (__m512i)(__w), (__mmask64)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_gf2p8affineinv_epi64_epi8(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vgf2p8affineinvqb %[n], ", (__mmask64)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_gf2p8affine_epi64_epi8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vgf2p8affineqb %[n], ", (__m512i)(__w), (__mmask64)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_gf2p8affine_epi64_epi8(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vgf2p8affineqb %[n], ", (__mmask64)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
__NPKCEE_GFNIVL __m256i _mm256_mask_gf2p8mul_epi8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vgf2p8mulb ") }
__NPKCEE_GFNIVL __m256i _mm256_maskz_gf2p8mul_epi8(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vgf2p8mulb ") }
#define _mm256_mask_gf2p8affineinv_epi64_epi8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vgf2p8affineinvqb %[n], ", (__m256i)(__w), (__mmask32)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_gf2p8affineinv_epi64_epi8(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vgf2p8affineinvqb %[n], ", (__mmask32)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_gf2p8affine_epi64_epi8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vgf2p8affineqb %[n], ", (__m256i)(__w), (__mmask32)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_gf2p8affine_epi64_epi8(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vgf2p8affineqb %[n], ", (__mmask32)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
__NPKCEE_GFNIVL __m128i _mm_mask_gf2p8mul_epi8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vgf2p8mulb ") }
__NPKCEE_GFNIVL __m128i _mm_maskz_gf2p8mul_epi8(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vgf2p8mulb ") }
#define _mm_mask_gf2p8affineinv_epi64_epi8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128i, "vgf2p8affineinvqb %[n], ", (__m128i)(__w), (__mmask16)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_maskz_gf2p8affineinv_epi64_epi8(__u, __a, __b, __n) __NPKCEE_2NZ(__m128i, "vgf2p8affineinvqb %[n], ", (__mmask16)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_gf2p8affine_epi64_epi8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128i, "vgf2p8affineqb %[n], ", (__m128i)(__w), (__mmask16)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_maskz_gf2p8affine_epi64_epi8(__u, __a, __b, __n) __NPKCEE_2NZ(__m128i, "vgf2p8affineqb %[n], ", (__mmask16)(__u), (__m128i)(__a), (__m128i)(__b), (__n))

#endif
