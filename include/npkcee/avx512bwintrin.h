// AVX-512's bytes and shorts.
// scripts/avx512.py writes this file: change that, and not this.
#ifndef __NPKCEE_AVX512BWINTRIN_H
#define __NPKCEE_AVX512BWINTRIN_H
#pragma npkcee later

#include <avx512fintrin.h>

#define __NPKCEE_BW __NPKCEE_TARGET("avx512bw")
#define __NPKCEE_BWVL __NPKCEE_TARGET("avx512bw,avx512vl")

// --- from memory and to it ----------------------------------------------------------------------------------------
__NPKCEE_BW __m512i _mm512_loadu_epi8(const void *__p) { return *(const __m512i_u *)__p; }
__NPKCEE_BW __m512i _mm512_mask_loadu_epi8(__m512i __w, __mmask64 __u, const void *__p) { __NPKCEE_LM(__m512i_u, "vmovdqu8 ") }
__NPKCEE_BW __m512i _mm512_maskz_loadu_epi8(__mmask64 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vmovdqu8 ", __m512i_u) }
__NPKCEE_BW void _mm512_storeu_epi8(void *__p, __m512i __a) { *(__m512i_u *)__p = __a; }
__NPKCEE_BW void _mm512_mask_storeu_epi8(void *__p, __mmask64 __u, __m512i __a) { __NPKCEE_SM(__m512i_u, "vmovdqu8 ") }
__NPKCEE_BWVL __m256i _mm256_loadu_epi8(const void *__p) { return *(const __m256i_u *)__p; }
__NPKCEE_BWVL __m256i _mm256_mask_loadu_epi8(__m256i __w, __mmask32 __u, const void *__p) { __NPKCEE_LM(__m256i_u, "vmovdqu8 ") }
__NPKCEE_BWVL __m256i _mm256_maskz_loadu_epi8(__mmask32 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vmovdqu8 ", __m256i_u) }
__NPKCEE_BWVL void _mm256_storeu_epi8(void *__p, __m256i __a) { *(__m256i_u *)__p = __a; }
__NPKCEE_BWVL void _mm256_mask_storeu_epi8(void *__p, __mmask32 __u, __m256i __a) { __NPKCEE_SM(__m256i_u, "vmovdqu8 ") }
__NPKCEE_BWVL __m128i _mm_loadu_epi8(const void *__p) { return *(const __m128i_u *)__p; }
__NPKCEE_BWVL __m128i _mm_mask_loadu_epi8(__m128i __w, __mmask16 __u, const void *__p) { __NPKCEE_LM(__m128i_u, "vmovdqu8 ") }
__NPKCEE_BWVL __m128i _mm_maskz_loadu_epi8(__mmask16 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vmovdqu8 ", __m128i_u) }
__NPKCEE_BWVL void _mm_storeu_epi8(void *__p, __m128i __a) { *(__m128i_u *)__p = __a; }
__NPKCEE_BWVL void _mm_mask_storeu_epi8(void *__p, __mmask16 __u, __m128i __a) { __NPKCEE_SM(__m128i_u, "vmovdqu8 ") }
__NPKCEE_BW __m512i _mm512_loadu_epi16(const void *__p) { return *(const __m512i_u *)__p; }
__NPKCEE_BW __m512i _mm512_mask_loadu_epi16(__m512i __w, __mmask32 __u, const void *__p) { __NPKCEE_LM(__m512i_u, "vmovdqu16 ") }
__NPKCEE_BW __m512i _mm512_maskz_loadu_epi16(__mmask32 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vmovdqu16 ", __m512i_u) }
__NPKCEE_BW void _mm512_storeu_epi16(void *__p, __m512i __a) { *(__m512i_u *)__p = __a; }
__NPKCEE_BW void _mm512_mask_storeu_epi16(void *__p, __mmask32 __u, __m512i __a) { __NPKCEE_SM(__m512i_u, "vmovdqu16 ") }
__NPKCEE_BWVL __m256i _mm256_loadu_epi16(const void *__p) { return *(const __m256i_u *)__p; }
__NPKCEE_BWVL __m256i _mm256_mask_loadu_epi16(__m256i __w, __mmask16 __u, const void *__p) { __NPKCEE_LM(__m256i_u, "vmovdqu16 ") }
__NPKCEE_BWVL __m256i _mm256_maskz_loadu_epi16(__mmask16 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vmovdqu16 ", __m256i_u) }
__NPKCEE_BWVL void _mm256_storeu_epi16(void *__p, __m256i __a) { *(__m256i_u *)__p = __a; }
__NPKCEE_BWVL void _mm256_mask_storeu_epi16(void *__p, __mmask16 __u, __m256i __a) { __NPKCEE_SM(__m256i_u, "vmovdqu16 ") }
__NPKCEE_BWVL __m128i _mm_loadu_epi16(const void *__p) { return *(const __m128i_u *)__p; }
__NPKCEE_BWVL __m128i _mm_mask_loadu_epi16(__m128i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128i_u, "vmovdqu16 ") }
__NPKCEE_BWVL __m128i _mm_maskz_loadu_epi16(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vmovdqu16 ", __m128i_u) }
__NPKCEE_BWVL void _mm_storeu_epi16(void *__p, __m128i __a) { *(__m128i_u *)__p = __a; }
__NPKCEE_BWVL void _mm_mask_storeu_epi16(void *__p, __mmask8 __u, __m128i __a) { __NPKCEE_SM(__m128i_u, "vmovdqu16 ") }

// --- what a mask picks --------------------------------------------------------------------------------------------
__NPKCEE_BW __m512i _mm512_mask_mov_epi8(__m512i __w, __mmask64 __u, __m512i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)__a, (__v64qi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_mov_epi8(__mmask64 __u, __m512i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)__a, (__v64qi){ 0 }); }
__NPKCEE_BW __m512i _mm512_mask_blend_epi8(__mmask64 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)__b, (__v64qi)__a); }
__NPKCEE_BWVL __m256i _mm256_mask_mov_epi8(__m256i __w, __mmask32 __u, __m256i __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)__a, (__v32qi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_mov_epi8(__mmask32 __u, __m256i __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)__a, (__v32qi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_blend_epi8(__mmask32 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)__b, (__v32qi)__a); }
__NPKCEE_BWVL __m128i _mm_mask_mov_epi8(__m128i __w, __mmask16 __u, __m128i __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)__a, (__v16qi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_mov_epi8(__mmask16 __u, __m128i __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)__a, (__v16qi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_blend_epi8(__mmask16 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)__b, (__v16qi)__a); }
__NPKCEE_BW __m512i _mm512_mask_mov_epi16(__m512i __w, __mmask32 __u, __m512i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)__a, (__v32hi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_mov_epi16(__mmask32 __u, __m512i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)__a, (__v32hi){ 0 }); }
__NPKCEE_BW __m512i _mm512_mask_blend_epi16(__mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)__b, (__v32hi)__a); }
__NPKCEE_BWVL __m256i _mm256_mask_mov_epi16(__m256i __w, __mmask16 __u, __m256i __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)__a, (__v16hi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_mov_epi16(__mmask16 __u, __m256i __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)__a, (__v16hi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_blend_epi16(__mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)__b, (__v16hi)__a); }
__NPKCEE_BWVL __m128i _mm_mask_mov_epi16(__m128i __w, __mmask8 __u, __m128i __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)__a, (__v8hi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_mov_epi16(__mmask8 __u, __m128i __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)__a, (__v8hi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_blend_epi16(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)__b, (__v8hi)__a); }
__NPKCEE_BW __m512i _mm512_mask_set1_epi8(__m512i __w, __mmask64 __u, char __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_set1_epi8(__a), (__v64qi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_set1_epi8(__mmask64 __u, char __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_set1_epi8(__a), (__v64qi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_set1_epi8(__m256i __w, __mmask32 __u, char __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_set1_epi8(__a), (__v32qi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_set1_epi8(__mmask32 __u, char __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_set1_epi8(__a), (__v32qi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_set1_epi8(__m128i __w, __mmask16 __u, char __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_set1_epi8(__a), (__v16qi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_set1_epi8(__mmask16 __u, char __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_set1_epi8(__a), (__v16qi){ 0 }); }
__NPKCEE_BW __m512i _mm512_mask_set1_epi16(__m512i __w, __mmask32 __u, short __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_set1_epi16(__a), (__v32hi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_set1_epi16(__mmask32 __u, short __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_set1_epi16(__a), (__v32hi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_set1_epi16(__m256i __w, __mmask16 __u, short __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_set1_epi16(__a), (__v16hi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_set1_epi16(__mmask16 __u, short __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_set1_epi16(__a), (__v16hi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_set1_epi16(__m128i __w, __mmask8 __u, short __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_set1_epi16(__a), (__v8hi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_set1_epi16(__mmask8 __u, short __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_set1_epi16(__a), (__v8hi){ 0 }); }

// --- arithmetic ---------------------------------------------------------------------------------------------------
__NPKCEE_BW __m512i _mm512_add_epi8(__m512i __a, __m512i __b) { return (__m512i)((__v64qu)__a + (__v64qu)__b); }
__NPKCEE_BW __m512i _mm512_mask_add_epi8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_add_epi8(__a, __b), (__v64qi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_add_epi8(__mmask64 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_add_epi8(__a, __b), (__v64qi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_add_epi8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_add_epi8(__a, __b), (__v32qi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_add_epi8(__mmask32 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_add_epi8(__a, __b), (__v32qi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_add_epi8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_add_epi8(__a, __b), (__v16qi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_add_epi8(__mmask16 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_add_epi8(__a, __b), (__v16qi){ 0 }); }
__NPKCEE_BW __m512i _mm512_sub_epi8(__m512i __a, __m512i __b) { return (__m512i)((__v64qu)__a - (__v64qu)__b); }
__NPKCEE_BW __m512i _mm512_mask_sub_epi8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_sub_epi8(__a, __b), (__v64qi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_sub_epi8(__mmask64 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_sub_epi8(__a, __b), (__v64qi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_sub_epi8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_sub_epi8(__a, __b), (__v32qi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_sub_epi8(__mmask32 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_sub_epi8(__a, __b), (__v32qi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_sub_epi8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_sub_epi8(__a, __b), (__v16qi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_sub_epi8(__mmask16 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_sub_epi8(__a, __b), (__v16qi){ 0 }); }
__NPKCEE_BW __m512i _mm512_abs_epi8(__m512i __a) { __NPKCEE_1(__m512i, "vpabsb ") }
__NPKCEE_BW __m512i _mm512_mask_abs_epi8(__m512i __w, __mmask64 __u, __m512i __a) { __NPKCEE_1M("vpabsb ") }
__NPKCEE_BW __m512i _mm512_maskz_abs_epi8(__mmask64 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpabsb ") }
__NPKCEE_BWVL __m256i _mm256_mask_abs_epi8(__m256i __w, __mmask32 __u, __m256i __a) { __NPKCEE_1M("vpabsb ") }
__NPKCEE_BWVL __m256i _mm256_maskz_abs_epi8(__mmask32 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpabsb ") }
__NPKCEE_BWVL __m128i _mm_mask_abs_epi8(__m128i __w, __mmask16 __u, __m128i __a) { __NPKCEE_1M("vpabsb ") }
__NPKCEE_BWVL __m128i _mm_maskz_abs_epi8(__mmask16 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpabsb ") }
__NPKCEE_BW __m512i _mm512_adds_epi8(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpaddsb ") }
__NPKCEE_BW __m512i _mm512_mask_adds_epi8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpaddsb ") }
__NPKCEE_BW __m512i _mm512_maskz_adds_epi8(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpaddsb ") }
__NPKCEE_BWVL __m256i _mm256_mask_adds_epi8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpaddsb ") }
__NPKCEE_BWVL __m256i _mm256_maskz_adds_epi8(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpaddsb ") }
__NPKCEE_BWVL __m128i _mm_mask_adds_epi8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpaddsb ") }
__NPKCEE_BWVL __m128i _mm_maskz_adds_epi8(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpaddsb ") }
__NPKCEE_BW __m512i _mm512_adds_epu8(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpaddusb ") }
__NPKCEE_BW __m512i _mm512_mask_adds_epu8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpaddusb ") }
__NPKCEE_BW __m512i _mm512_maskz_adds_epu8(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpaddusb ") }
__NPKCEE_BWVL __m256i _mm256_mask_adds_epu8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpaddusb ") }
__NPKCEE_BWVL __m256i _mm256_maskz_adds_epu8(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpaddusb ") }
__NPKCEE_BWVL __m128i _mm_mask_adds_epu8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpaddusb ") }
__NPKCEE_BWVL __m128i _mm_maskz_adds_epu8(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpaddusb ") }
__NPKCEE_BW __m512i _mm512_subs_epi8(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsubsb ") }
__NPKCEE_BW __m512i _mm512_mask_subs_epi8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpsubsb ") }
__NPKCEE_BW __m512i _mm512_maskz_subs_epi8(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpsubsb ") }
__NPKCEE_BWVL __m256i _mm256_mask_subs_epi8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpsubsb ") }
__NPKCEE_BWVL __m256i _mm256_maskz_subs_epi8(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpsubsb ") }
__NPKCEE_BWVL __m128i _mm_mask_subs_epi8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsubsb ") }
__NPKCEE_BWVL __m128i _mm_maskz_subs_epi8(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsubsb ") }
__NPKCEE_BW __m512i _mm512_subs_epu8(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsubusb ") }
__NPKCEE_BW __m512i _mm512_mask_subs_epu8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpsubusb ") }
__NPKCEE_BW __m512i _mm512_maskz_subs_epu8(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpsubusb ") }
__NPKCEE_BWVL __m256i _mm256_mask_subs_epu8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpsubusb ") }
__NPKCEE_BWVL __m256i _mm256_maskz_subs_epu8(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpsubusb ") }
__NPKCEE_BWVL __m128i _mm_mask_subs_epu8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsubusb ") }
__NPKCEE_BWVL __m128i _mm_maskz_subs_epu8(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsubusb ") }
__NPKCEE_BW __m512i _mm512_avg_epu8(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpavgb ") }
__NPKCEE_BW __m512i _mm512_mask_avg_epu8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpavgb ") }
__NPKCEE_BW __m512i _mm512_maskz_avg_epu8(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpavgb ") }
__NPKCEE_BWVL __m256i _mm256_mask_avg_epu8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpavgb ") }
__NPKCEE_BWVL __m256i _mm256_maskz_avg_epu8(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpavgb ") }
__NPKCEE_BWVL __m128i _mm_mask_avg_epu8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpavgb ") }
__NPKCEE_BWVL __m128i _mm_maskz_avg_epu8(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpavgb ") }
__NPKCEE_BW __m512i _mm512_max_epi8(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v64qs)__a > (__v64qs)__b), (__v64qs)__a, (__v64qs)__b); }
__NPKCEE_BW __m512i _mm512_mask_max_epi8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_max_epi8(__a, __b), (__v64qi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_max_epi8(__mmask64 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_max_epi8(__a, __b), (__v64qi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_max_epi8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_max_epi8(__a, __b), (__v32qi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_max_epi8(__mmask32 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_max_epi8(__a, __b), (__v32qi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_max_epi8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_max_epi8(__a, __b), (__v16qi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_max_epi8(__mmask16 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_max_epi8(__a, __b), (__v16qi){ 0 }); }
__NPKCEE_BW __m512i _mm512_min_epi8(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v64qs)__a < (__v64qs)__b), (__v64qs)__a, (__v64qs)__b); }
__NPKCEE_BW __m512i _mm512_mask_min_epi8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_min_epi8(__a, __b), (__v64qi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_min_epi8(__mmask64 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_min_epi8(__a, __b), (__v64qi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_min_epi8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_min_epi8(__a, __b), (__v32qi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_min_epi8(__mmask32 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_min_epi8(__a, __b), (__v32qi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_min_epi8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_min_epi8(__a, __b), (__v16qi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_min_epi8(__mmask16 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_min_epi8(__a, __b), (__v16qi){ 0 }); }
__NPKCEE_BW __m512i _mm512_max_epu8(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v64qu)__a > (__v64qu)__b), (__v64qu)__a, (__v64qu)__b); }
__NPKCEE_BW __m512i _mm512_mask_max_epu8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_max_epu8(__a, __b), (__v64qi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_max_epu8(__mmask64 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_max_epu8(__a, __b), (__v64qi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_max_epu8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_max_epu8(__a, __b), (__v32qi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_max_epu8(__mmask32 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_max_epu8(__a, __b), (__v32qi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_max_epu8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_max_epu8(__a, __b), (__v16qi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_max_epu8(__mmask16 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_max_epu8(__a, __b), (__v16qi){ 0 }); }
__NPKCEE_BW __m512i _mm512_min_epu8(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v64qu)__a < (__v64qu)__b), (__v64qu)__a, (__v64qu)__b); }
__NPKCEE_BW __m512i _mm512_mask_min_epu8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_min_epu8(__a, __b), (__v64qi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_min_epu8(__mmask64 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v64qi)_mm512_min_epu8(__a, __b), (__v64qi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_min_epu8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_min_epu8(__a, __b), (__v32qi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_min_epu8(__mmask32 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v32qi)_mm256_min_epu8(__a, __b), (__v32qi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_min_epu8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_min_epu8(__a, __b), (__v16qi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_min_epu8(__mmask16 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v16qi)_mm_min_epu8(__a, __b), (__v16qi){ 0 }); }
__NPKCEE_BW __m512i _mm512_add_epi16(__m512i __a, __m512i __b) { return (__m512i)((__v32hu)__a + (__v32hu)__b); }
__NPKCEE_BW __m512i _mm512_mask_add_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_add_epi16(__a, __b), (__v32hi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_add_epi16(__mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_add_epi16(__a, __b), (__v32hi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_add_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_add_epi16(__a, __b), (__v16hi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_add_epi16(__mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_add_epi16(__a, __b), (__v16hi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_add_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_add_epi16(__a, __b), (__v8hi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_add_epi16(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_add_epi16(__a, __b), (__v8hi){ 0 }); }
__NPKCEE_BW __m512i _mm512_sub_epi16(__m512i __a, __m512i __b) { return (__m512i)((__v32hu)__a - (__v32hu)__b); }
__NPKCEE_BW __m512i _mm512_mask_sub_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_sub_epi16(__a, __b), (__v32hi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_sub_epi16(__mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_sub_epi16(__a, __b), (__v32hi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_sub_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_sub_epi16(__a, __b), (__v16hi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_sub_epi16(__mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_sub_epi16(__a, __b), (__v16hi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_sub_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_sub_epi16(__a, __b), (__v8hi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_sub_epi16(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_sub_epi16(__a, __b), (__v8hi){ 0 }); }
__NPKCEE_BW __m512i _mm512_abs_epi16(__m512i __a) { __NPKCEE_1(__m512i, "vpabsw ") }
__NPKCEE_BW __m512i _mm512_mask_abs_epi16(__m512i __w, __mmask32 __u, __m512i __a) { __NPKCEE_1M("vpabsw ") }
__NPKCEE_BW __m512i _mm512_maskz_abs_epi16(__mmask32 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpabsw ") }
__NPKCEE_BWVL __m256i _mm256_mask_abs_epi16(__m256i __w, __mmask16 __u, __m256i __a) { __NPKCEE_1M("vpabsw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_abs_epi16(__mmask16 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpabsw ") }
__NPKCEE_BWVL __m128i _mm_mask_abs_epi16(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpabsw ") }
__NPKCEE_BWVL __m128i _mm_maskz_abs_epi16(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpabsw ") }
__NPKCEE_BW __m512i _mm512_adds_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpaddsw ") }
__NPKCEE_BW __m512i _mm512_mask_adds_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpaddsw ") }
__NPKCEE_BW __m512i _mm512_maskz_adds_epi16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpaddsw ") }
__NPKCEE_BWVL __m256i _mm256_mask_adds_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpaddsw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_adds_epi16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpaddsw ") }
__NPKCEE_BWVL __m128i _mm_mask_adds_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpaddsw ") }
__NPKCEE_BWVL __m128i _mm_maskz_adds_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpaddsw ") }
__NPKCEE_BW __m512i _mm512_adds_epu16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpaddusw ") }
__NPKCEE_BW __m512i _mm512_mask_adds_epu16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpaddusw ") }
__NPKCEE_BW __m512i _mm512_maskz_adds_epu16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpaddusw ") }
__NPKCEE_BWVL __m256i _mm256_mask_adds_epu16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpaddusw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_adds_epu16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpaddusw ") }
__NPKCEE_BWVL __m128i _mm_mask_adds_epu16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpaddusw ") }
__NPKCEE_BWVL __m128i _mm_maskz_adds_epu16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpaddusw ") }
__NPKCEE_BW __m512i _mm512_subs_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsubsw ") }
__NPKCEE_BW __m512i _mm512_mask_subs_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpsubsw ") }
__NPKCEE_BW __m512i _mm512_maskz_subs_epi16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpsubsw ") }
__NPKCEE_BWVL __m256i _mm256_mask_subs_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpsubsw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_subs_epi16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpsubsw ") }
__NPKCEE_BWVL __m128i _mm_mask_subs_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsubsw ") }
__NPKCEE_BWVL __m128i _mm_maskz_subs_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsubsw ") }
__NPKCEE_BW __m512i _mm512_subs_epu16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsubusw ") }
__NPKCEE_BW __m512i _mm512_mask_subs_epu16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpsubusw ") }
__NPKCEE_BW __m512i _mm512_maskz_subs_epu16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpsubusw ") }
__NPKCEE_BWVL __m256i _mm256_mask_subs_epu16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpsubusw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_subs_epu16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpsubusw ") }
__NPKCEE_BWVL __m128i _mm_mask_subs_epu16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsubusw ") }
__NPKCEE_BWVL __m128i _mm_maskz_subs_epu16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsubusw ") }
__NPKCEE_BW __m512i _mm512_avg_epu16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpavgw ") }
__NPKCEE_BW __m512i _mm512_mask_avg_epu16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpavgw ") }
__NPKCEE_BW __m512i _mm512_maskz_avg_epu16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpavgw ") }
__NPKCEE_BWVL __m256i _mm256_mask_avg_epu16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpavgw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_avg_epu16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpavgw ") }
__NPKCEE_BWVL __m128i _mm_mask_avg_epu16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpavgw ") }
__NPKCEE_BWVL __m128i _mm_maskz_avg_epu16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpavgw ") }
__NPKCEE_BW __m512i _mm512_max_epi16(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v32hi)__a > (__v32hi)__b), (__v32hi)__a, (__v32hi)__b); }
__NPKCEE_BW __m512i _mm512_mask_max_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_max_epi16(__a, __b), (__v32hi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_max_epi16(__mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_max_epi16(__a, __b), (__v32hi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_max_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_max_epi16(__a, __b), (__v16hi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_max_epi16(__mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_max_epi16(__a, __b), (__v16hi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_max_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_max_epi16(__a, __b), (__v8hi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_max_epi16(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_max_epi16(__a, __b), (__v8hi){ 0 }); }
__NPKCEE_BW __m512i _mm512_min_epi16(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v32hi)__a < (__v32hi)__b), (__v32hi)__a, (__v32hi)__b); }
__NPKCEE_BW __m512i _mm512_mask_min_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_min_epi16(__a, __b), (__v32hi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_min_epi16(__mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_min_epi16(__a, __b), (__v32hi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_min_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_min_epi16(__a, __b), (__v16hi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_min_epi16(__mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_min_epi16(__a, __b), (__v16hi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_min_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_min_epi16(__a, __b), (__v8hi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_min_epi16(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_min_epi16(__a, __b), (__v8hi){ 0 }); }
__NPKCEE_BW __m512i _mm512_max_epu16(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v32hu)__a > (__v32hu)__b), (__v32hu)__a, (__v32hu)__b); }
__NPKCEE_BW __m512i _mm512_mask_max_epu16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_max_epu16(__a, __b), (__v32hi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_max_epu16(__mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_max_epu16(__a, __b), (__v32hi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_max_epu16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_max_epu16(__a, __b), (__v16hi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_max_epu16(__mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_max_epu16(__a, __b), (__v16hi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_max_epu16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_max_epu16(__a, __b), (__v8hi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_max_epu16(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_max_epu16(__a, __b), (__v8hi){ 0 }); }
__NPKCEE_BW __m512i _mm512_min_epu16(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v32hu)__a < (__v32hu)__b), (__v32hu)__a, (__v32hu)__b); }
__NPKCEE_BW __m512i _mm512_mask_min_epu16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_min_epu16(__a, __b), (__v32hi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_min_epu16(__mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_min_epu16(__a, __b), (__v32hi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_min_epu16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_min_epu16(__a, __b), (__v16hi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_min_epu16(__mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_min_epu16(__a, __b), (__v16hi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_min_epu16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_min_epu16(__a, __b), (__v8hi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_min_epu16(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_min_epu16(__a, __b), (__v8hi){ 0 }); }
__NPKCEE_BW __m512i _mm512_mullo_epi16(__m512i __a, __m512i __b) { return (__m512i)((__v32hu)__a * (__v32hu)__b); }
__NPKCEE_BW __m512i _mm512_mask_mullo_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_mullo_epi16(__a, __b), (__v32hi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_mullo_epi16(__mmask32 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_mullo_epi16(__a, __b), (__v32hi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_mullo_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_mullo_epi16(__a, __b), (__v16hi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_mullo_epi16(__mmask16 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_mullo_epi16(__a, __b), (__v16hi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_mullo_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_mullo_epi16(__a, __b), (__v8hi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_mullo_epi16(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_mullo_epi16(__a, __b), (__v8hi){ 0 }); }
__NPKCEE_BW __m512i _mm512_mulhi_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpmulhw ") }
__NPKCEE_BW __m512i _mm512_mask_mulhi_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpmulhw ") }
__NPKCEE_BW __m512i _mm512_maskz_mulhi_epi16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpmulhw ") }
__NPKCEE_BWVL __m256i _mm256_mask_mulhi_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpmulhw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_mulhi_epi16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpmulhw ") }
__NPKCEE_BWVL __m128i _mm_mask_mulhi_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpmulhw ") }
__NPKCEE_BWVL __m128i _mm_maskz_mulhi_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpmulhw ") }
__NPKCEE_BW __m512i _mm512_mulhi_epu16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpmulhuw ") }
__NPKCEE_BW __m512i _mm512_mask_mulhi_epu16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpmulhuw ") }
__NPKCEE_BW __m512i _mm512_maskz_mulhi_epu16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpmulhuw ") }
__NPKCEE_BWVL __m256i _mm256_mask_mulhi_epu16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpmulhuw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_mulhi_epu16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpmulhuw ") }
__NPKCEE_BWVL __m128i _mm_mask_mulhi_epu16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpmulhuw ") }
__NPKCEE_BWVL __m128i _mm_maskz_mulhi_epu16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpmulhuw ") }
__NPKCEE_BW __m512i _mm512_mulhrs_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpmulhrsw ") }
__NPKCEE_BW __m512i _mm512_mask_mulhrs_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpmulhrsw ") }
__NPKCEE_BW __m512i _mm512_maskz_mulhrs_epi16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpmulhrsw ") }
__NPKCEE_BWVL __m256i _mm256_mask_mulhrs_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpmulhrsw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_mulhrs_epi16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpmulhrsw ") }
__NPKCEE_BWVL __m128i _mm_mask_mulhrs_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpmulhrsw ") }
__NPKCEE_BWVL __m128i _mm_maskz_mulhrs_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpmulhrsw ") }
__NPKCEE_BW __m512i _mm512_maddubs_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpmaddubsw ") }
__NPKCEE_BW __m512i _mm512_mask_maddubs_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpmaddubsw ") }
__NPKCEE_BW __m512i _mm512_maskz_maddubs_epi16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpmaddubsw ") }
__NPKCEE_BWVL __m256i _mm256_mask_maddubs_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpmaddubsw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_maddubs_epi16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpmaddubsw ") }
__NPKCEE_BWVL __m128i _mm_mask_maddubs_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpmaddubsw ") }
__NPKCEE_BWVL __m128i _mm_maskz_maddubs_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpmaddubsw ") }
__NPKCEE_BW __m512i _mm512_madd_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpmaddwd ") }
__NPKCEE_BW __m512i _mm512_mask_madd_epi16(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpmaddwd ") }
__NPKCEE_BW __m512i _mm512_maskz_madd_epi16(__mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpmaddwd ") }
__NPKCEE_BWVL __m256i _mm256_mask_madd_epi16(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpmaddwd ") }
__NPKCEE_BWVL __m256i _mm256_maskz_madd_epi16(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpmaddwd ") }
__NPKCEE_BWVL __m128i _mm_mask_madd_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpmaddwd ") }
__NPKCEE_BWVL __m128i _mm_maskz_madd_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpmaddwd ") }
__NPKCEE_BW __m512i _mm512_sad_epu8(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsadbw ") }
#define _mm512_dbsad_epu8(__a, __b, __n) __NPKCEE_2N(__m512i, "vdbpsadbw %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_dbsad_epu8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vdbpsadbw %[n], ", (__m512i)(__w), (__mmask32)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_dbsad_epu8(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vdbpsadbw %[n], ", (__mmask32)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm256_dbsad_epu8(__a, __b, __n) __NPKCEE_2N(__m256i, "vdbpsadbw %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_dbsad_epu8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vdbpsadbw %[n], ", (__m256i)(__w), (__mmask16)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_dbsad_epu8(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vdbpsadbw %[n], ", (__mmask16)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm_dbsad_epu8(__a, __b, __n) __NPKCEE_2N(__m128i, "vdbpsadbw %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_dbsad_epu8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128i, "vdbpsadbw %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_maskz_dbsad_epu8(__u, __a, __b, __n) __NPKCEE_2NZ(__m128i, "vdbpsadbw %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_BW __m512i _mm512_sllv_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsllvw ") }
__NPKCEE_BW __m512i _mm512_mask_sllv_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpsllvw ") }
__NPKCEE_BW __m512i _mm512_maskz_sllv_epi16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpsllvw ") }
__NPKCEE_BWVL __m256i _mm256_sllv_epi16(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vpsllvw ") }
__NPKCEE_BWVL __m256i _mm256_mask_sllv_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpsllvw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_sllv_epi16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpsllvw ") }
__NPKCEE_BWVL __m128i _mm_sllv_epi16(__m128i __a, __m128i __b) { __NPKCEE_2(__m128i, "vpsllvw ") }
__NPKCEE_BWVL __m128i _mm_mask_sllv_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsllvw ") }
__NPKCEE_BWVL __m128i _mm_maskz_sllv_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsllvw ") }
__NPKCEE_BW __m512i _mm512_srlv_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsrlvw ") }
__NPKCEE_BW __m512i _mm512_mask_srlv_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpsrlvw ") }
__NPKCEE_BW __m512i _mm512_maskz_srlv_epi16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpsrlvw ") }
__NPKCEE_BWVL __m256i _mm256_srlv_epi16(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vpsrlvw ") }
__NPKCEE_BWVL __m256i _mm256_mask_srlv_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpsrlvw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_srlv_epi16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpsrlvw ") }
__NPKCEE_BWVL __m128i _mm_srlv_epi16(__m128i __a, __m128i __b) { __NPKCEE_2(__m128i, "vpsrlvw ") }
__NPKCEE_BWVL __m128i _mm_mask_srlv_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsrlvw ") }
__NPKCEE_BWVL __m128i _mm_maskz_srlv_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsrlvw ") }
__NPKCEE_BW __m512i _mm512_srav_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsravw ") }
__NPKCEE_BW __m512i _mm512_mask_srav_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpsravw ") }
__NPKCEE_BW __m512i _mm512_maskz_srav_epi16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpsravw ") }
__NPKCEE_BWVL __m256i _mm256_srav_epi16(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vpsravw ") }
__NPKCEE_BWVL __m256i _mm256_mask_srav_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpsravw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_srav_epi16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpsravw ") }
__NPKCEE_BWVL __m128i _mm_srav_epi16(__m128i __a, __m128i __b) { __NPKCEE_2(__m128i, "vpsravw ") }
__NPKCEE_BWVL __m128i _mm_mask_srav_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsravw ") }
__NPKCEE_BWVL __m128i _mm_maskz_srav_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsravw ") }
__NPKCEE_BW __m512i _mm512_sll_epi16(__m512i __a, __m128i __b) { __NPKCEE_2(__m512i, "vpsllw ") }
__NPKCEE_BW __m512i _mm512_mask_sll_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m128i __b) { __NPKCEE_2M("vpsllw ") }
__NPKCEE_BW __m512i _mm512_maskz_sll_epi16(__mmask32 __u, __m512i __a, __m128i __b) { __NPKCEE_2Z(__m512i, "vpsllw ") }
__NPKCEE_BWVL __m256i _mm256_mask_sll_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m128i __b) { __NPKCEE_2M("vpsllw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_sll_epi16(__mmask16 __u, __m256i __a, __m128i __b) { __NPKCEE_2Z(__m256i, "vpsllw ") }
__NPKCEE_BWVL __m128i _mm_mask_sll_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsllw ") }
__NPKCEE_BWVL __m128i _mm_maskz_sll_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsllw ") }
__NPKCEE_BW __m512i _mm512_slli_epi16(__m512i __a, unsigned int __n) { return __n > 15 ? (__m512i){ 0 } : (__m512i)((__v32hu)__a << __n); }
__NPKCEE_BW __m512i _mm512_mask_slli_epi16(__m512i __w, __mmask32 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_slli_epi16(__a, __b), (__v32hi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_slli_epi16(__mmask32 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_slli_epi16(__a, __b), (__v32hi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_slli_epi16(__m256i __w, __mmask16 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_slli_epi16(__a, __b), (__v16hi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_slli_epi16(__mmask16 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_slli_epi16(__a, __b), (__v16hi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_slli_epi16(__m128i __w, __mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_slli_epi16(__a, __b), (__v8hi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_slli_epi16(__mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_slli_epi16(__a, __b), (__v8hi){ 0 }); }
__NPKCEE_BW __m512i _mm512_srl_epi16(__m512i __a, __m128i __b) { __NPKCEE_2(__m512i, "vpsrlw ") }
__NPKCEE_BW __m512i _mm512_mask_srl_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m128i __b) { __NPKCEE_2M("vpsrlw ") }
__NPKCEE_BW __m512i _mm512_maskz_srl_epi16(__mmask32 __u, __m512i __a, __m128i __b) { __NPKCEE_2Z(__m512i, "vpsrlw ") }
__NPKCEE_BWVL __m256i _mm256_mask_srl_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m128i __b) { __NPKCEE_2M("vpsrlw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_srl_epi16(__mmask16 __u, __m256i __a, __m128i __b) { __NPKCEE_2Z(__m256i, "vpsrlw ") }
__NPKCEE_BWVL __m128i _mm_mask_srl_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsrlw ") }
__NPKCEE_BWVL __m128i _mm_maskz_srl_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsrlw ") }
__NPKCEE_BW __m512i _mm512_srli_epi16(__m512i __a, unsigned int __n) { return __n > 15 ? (__m512i){ 0 } : (__m512i)((__v32hu)__a >> __n); }
__NPKCEE_BW __m512i _mm512_mask_srli_epi16(__m512i __w, __mmask32 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_srli_epi16(__a, __b), (__v32hi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_srli_epi16(__mmask32 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_srli_epi16(__a, __b), (__v32hi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_srli_epi16(__m256i __w, __mmask16 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_srli_epi16(__a, __b), (__v16hi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_srli_epi16(__mmask16 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_srli_epi16(__a, __b), (__v16hi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_srli_epi16(__m128i __w, __mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_srli_epi16(__a, __b), (__v8hi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_srli_epi16(__mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_srli_epi16(__a, __b), (__v8hi){ 0 }); }
__NPKCEE_BW __m512i _mm512_sra_epi16(__m512i __a, __m128i __b) { __NPKCEE_2(__m512i, "vpsraw ") }
__NPKCEE_BW __m512i _mm512_mask_sra_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m128i __b) { __NPKCEE_2M("vpsraw ") }
__NPKCEE_BW __m512i _mm512_maskz_sra_epi16(__mmask32 __u, __m512i __a, __m128i __b) { __NPKCEE_2Z(__m512i, "vpsraw ") }
__NPKCEE_BWVL __m256i _mm256_mask_sra_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m128i __b) { __NPKCEE_2M("vpsraw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_sra_epi16(__mmask16 __u, __m256i __a, __m128i __b) { __NPKCEE_2Z(__m256i, "vpsraw ") }
__NPKCEE_BWVL __m128i _mm_mask_sra_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsraw ") }
__NPKCEE_BWVL __m128i _mm_maskz_sra_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsraw ") }
__NPKCEE_BW __m512i _mm512_srai_epi16(__m512i __a, unsigned int __n) { return (__m512i)((__v32hi)__a >> (__n > 15 ? 15 : __n)); }
__NPKCEE_BW __m512i _mm512_mask_srai_epi16(__m512i __w, __mmask32 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_srai_epi16(__a, __b), (__v32hi)__w); }
__NPKCEE_BW __m512i _mm512_maskz_srai_epi16(__mmask32 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v32hi)_mm512_srai_epi16(__a, __b), (__v32hi){ 0 }); }
__NPKCEE_BWVL __m256i _mm256_mask_srai_epi16(__m256i __w, __mmask16 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_srai_epi16(__a, __b), (__v16hi)__w); }
__NPKCEE_BWVL __m256i _mm256_maskz_srai_epi16(__mmask16 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v16hi)_mm256_srai_epi16(__a, __b), (__v16hi){ 0 }); }
__NPKCEE_BWVL __m128i _mm_mask_srai_epi16(__m128i __w, __mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_srai_epi16(__a, __b), (__v8hi)__w); }
__NPKCEE_BWVL __m128i _mm_maskz_srai_epi16(__mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v8hi)_mm_srai_epi16(__a, __b), (__v8hi){ 0 }); }
#define _mm512_bslli_epi128(__a, __n) __NPKCEE_1N(__m512i, "vpslldq %[n], ", (__m512i)(__a), (__n))
#define _mm512_bsrli_epi128(__a, __n) __NPKCEE_1N(__m512i, "vpsrldq %[n], ", (__m512i)(__a), (__n))

// --- elements in other places -------------------------------------------------------------------------------------
__NPKCEE_BW __m512i _mm512_packs_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpacksswb ") }
__NPKCEE_BW __m512i _mm512_mask_packs_epi16(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpacksswb ") }
__NPKCEE_BW __m512i _mm512_maskz_packs_epi16(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpacksswb ") }
__NPKCEE_BWVL __m256i _mm256_mask_packs_epi16(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpacksswb ") }
__NPKCEE_BWVL __m256i _mm256_maskz_packs_epi16(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpacksswb ") }
__NPKCEE_BWVL __m128i _mm_mask_packs_epi16(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpacksswb ") }
__NPKCEE_BWVL __m128i _mm_maskz_packs_epi16(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpacksswb ") }
__NPKCEE_BW __m512i _mm512_packs_epi32(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpackssdw ") }
__NPKCEE_BW __m512i _mm512_mask_packs_epi32(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpackssdw ") }
__NPKCEE_BW __m512i _mm512_maskz_packs_epi32(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpackssdw ") }
__NPKCEE_BWVL __m256i _mm256_mask_packs_epi32(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpackssdw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_packs_epi32(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpackssdw ") }
__NPKCEE_BWVL __m128i _mm_mask_packs_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpackssdw ") }
__NPKCEE_BWVL __m128i _mm_maskz_packs_epi32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpackssdw ") }
__NPKCEE_BW __m512i _mm512_packus_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpackuswb ") }
__NPKCEE_BW __m512i _mm512_mask_packus_epi16(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpackuswb ") }
__NPKCEE_BW __m512i _mm512_maskz_packus_epi16(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpackuswb ") }
__NPKCEE_BWVL __m256i _mm256_mask_packus_epi16(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpackuswb ") }
__NPKCEE_BWVL __m256i _mm256_maskz_packus_epi16(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpackuswb ") }
__NPKCEE_BWVL __m128i _mm_mask_packus_epi16(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpackuswb ") }
__NPKCEE_BWVL __m128i _mm_maskz_packus_epi16(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpackuswb ") }
__NPKCEE_BW __m512i _mm512_packus_epi32(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpackusdw ") }
__NPKCEE_BW __m512i _mm512_mask_packus_epi32(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpackusdw ") }
__NPKCEE_BW __m512i _mm512_maskz_packus_epi32(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpackusdw ") }
__NPKCEE_BWVL __m256i _mm256_mask_packus_epi32(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpackusdw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_packus_epi32(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpackusdw ") }
__NPKCEE_BWVL __m128i _mm_mask_packus_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpackusdw ") }
__NPKCEE_BWVL __m128i _mm_maskz_packus_epi32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpackusdw ") }
__NPKCEE_BW __m512i _mm512_unpacklo_epi8(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpunpcklbw ") }
__NPKCEE_BW __m512i _mm512_mask_unpacklo_epi8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpunpcklbw ") }
__NPKCEE_BW __m512i _mm512_maskz_unpacklo_epi8(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpunpcklbw ") }
__NPKCEE_BWVL __m256i _mm256_mask_unpacklo_epi8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpunpcklbw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_unpacklo_epi8(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpunpcklbw ") }
__NPKCEE_BWVL __m128i _mm_mask_unpacklo_epi8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpunpcklbw ") }
__NPKCEE_BWVL __m128i _mm_maskz_unpacklo_epi8(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpunpcklbw ") }
__NPKCEE_BW __m512i _mm512_unpackhi_epi8(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpunpckhbw ") }
__NPKCEE_BW __m512i _mm512_mask_unpackhi_epi8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpunpckhbw ") }
__NPKCEE_BW __m512i _mm512_maskz_unpackhi_epi8(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpunpckhbw ") }
__NPKCEE_BWVL __m256i _mm256_mask_unpackhi_epi8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpunpckhbw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_unpackhi_epi8(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpunpckhbw ") }
__NPKCEE_BWVL __m128i _mm_mask_unpackhi_epi8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpunpckhbw ") }
__NPKCEE_BWVL __m128i _mm_maskz_unpackhi_epi8(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpunpckhbw ") }
__NPKCEE_BW __m512i _mm512_unpacklo_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpunpcklwd ") }
__NPKCEE_BW __m512i _mm512_mask_unpacklo_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpunpcklwd ") }
__NPKCEE_BW __m512i _mm512_maskz_unpacklo_epi16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpunpcklwd ") }
__NPKCEE_BWVL __m256i _mm256_mask_unpacklo_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpunpcklwd ") }
__NPKCEE_BWVL __m256i _mm256_maskz_unpacklo_epi16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpunpcklwd ") }
__NPKCEE_BWVL __m128i _mm_mask_unpacklo_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpunpcklwd ") }
__NPKCEE_BWVL __m128i _mm_maskz_unpacklo_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpunpcklwd ") }
__NPKCEE_BW __m512i _mm512_unpackhi_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpunpckhwd ") }
__NPKCEE_BW __m512i _mm512_mask_unpackhi_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpunpckhwd ") }
__NPKCEE_BW __m512i _mm512_maskz_unpackhi_epi16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpunpckhwd ") }
__NPKCEE_BWVL __m256i _mm256_mask_unpackhi_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpunpckhwd ") }
__NPKCEE_BWVL __m256i _mm256_maskz_unpackhi_epi16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpunpckhwd ") }
__NPKCEE_BWVL __m128i _mm_mask_unpackhi_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpunpckhwd ") }
__NPKCEE_BWVL __m128i _mm_maskz_unpackhi_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpunpckhwd ") }
__NPKCEE_BW __m512i _mm512_shuffle_epi8(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpshufb ") }
__NPKCEE_BW __m512i _mm512_mask_shuffle_epi8(__m512i __w, __mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpshufb ") }
__NPKCEE_BW __m512i _mm512_maskz_shuffle_epi8(__mmask64 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpshufb ") }
__NPKCEE_BWVL __m256i _mm256_mask_shuffle_epi8(__m256i __w, __mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpshufb ") }
__NPKCEE_BWVL __m256i _mm256_maskz_shuffle_epi8(__mmask32 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpshufb ") }
__NPKCEE_BWVL __m128i _mm_mask_shuffle_epi8(__m128i __w, __mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpshufb ") }
__NPKCEE_BWVL __m128i _mm_maskz_shuffle_epi8(__mmask16 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpshufb ") }
#define _mm512_alignr_epi8(__a, __b, __n) __NPKCEE_2N(__m512i, "vpalignr %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_alignr_epi8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vpalignr %[n], ", (__m512i)(__w), (__mmask64)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_alignr_epi8(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vpalignr %[n], ", (__mmask64)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm256_mask_alignr_epi8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vpalignr %[n], ", (__m256i)(__w), (__mmask32)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_alignr_epi8(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vpalignr %[n], ", (__mmask32)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm_mask_alignr_epi8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128i, "vpalignr %[n], ", (__m128i)(__w), (__mmask16)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_maskz_alignr_epi8(__u, __a, __b, __n) __NPKCEE_2NZ(__m128i, "vpalignr %[n], ", (__mmask16)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm512_shufflehi_epi16(__a, __n) __NPKCEE_1N(__m512i, "vpshufhw %[n], ", (__m512i)(__a), (__n))
#define _mm512_mask_shufflehi_epi16(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vpshufhw %[n], ", (__m512i)(__w), (__mmask32)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_shufflehi_epi16(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vpshufhw %[n], ", (__mmask32)(__u), (__m512i)(__a), (__n))
#define _mm256_mask_shufflehi_epi16(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vpshufhw %[n], ", (__m256i)(__w), (__mmask16)(__u), (__m256i)(__a), (__n))
#define _mm256_maskz_shufflehi_epi16(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vpshufhw %[n], ", (__mmask16)(__u), (__m256i)(__a), (__n))
#define _mm_mask_shufflehi_epi16(__w, __u, __a, __n) __NPKCEE_1NM(__m128i, "vpshufhw %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__n))
#define _mm_maskz_shufflehi_epi16(__u, __a, __n) __NPKCEE_1NZ(__m128i, "vpshufhw %[n], ", (__mmask8)(__u), (__m128i)(__a), (__n))
#define _mm512_shufflelo_epi16(__a, __n) __NPKCEE_1N(__m512i, "vpshuflw %[n], ", (__m512i)(__a), (__n))
#define _mm512_mask_shufflelo_epi16(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vpshuflw %[n], ", (__m512i)(__w), (__mmask32)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_shufflelo_epi16(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vpshuflw %[n], ", (__mmask32)(__u), (__m512i)(__a), (__n))
#define _mm256_mask_shufflelo_epi16(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vpshuflw %[n], ", (__m256i)(__w), (__mmask16)(__u), (__m256i)(__a), (__n))
#define _mm256_maskz_shufflelo_epi16(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vpshuflw %[n], ", (__mmask16)(__u), (__m256i)(__a), (__n))
#define _mm_mask_shufflelo_epi16(__w, __u, __a, __n) __NPKCEE_1NM(__m128i, "vpshuflw %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__n))
#define _mm_maskz_shufflelo_epi16(__u, __a, __n) __NPKCEE_1NZ(__m128i, "vpshuflw %[n], ", (__mmask8)(__u), (__m128i)(__a), (__n))
__NPKCEE_BW __m512i _mm512_permutexvar_epi16(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpermw ") }
__NPKCEE_BW __m512i _mm512_mask_permutexvar_epi16(__m512i __w, __mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpermw ") }
__NPKCEE_BW __m512i _mm512_maskz_permutexvar_epi16(__mmask32 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpermw ") }
__NPKCEE_BWVL __m256i _mm256_permutexvar_epi16(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vpermw ") }
__NPKCEE_BWVL __m256i _mm256_mask_permutexvar_epi16(__m256i __w, __mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpermw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_permutexvar_epi16(__mmask16 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpermw ") }
__NPKCEE_BWVL __m128i _mm_permutexvar_epi16(__m128i __a, __m128i __b) { __NPKCEE_2(__m128i, "vpermw ") }
__NPKCEE_BWVL __m128i _mm_mask_permutexvar_epi16(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpermw ") }
__NPKCEE_BWVL __m128i _mm_maskz_permutexvar_epi16(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpermw ") }
__NPKCEE_BW __m512i _mm512_permutex2var_epi16(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpermt2w ") }
__NPKCEE_BW __m512i _mm512_mask_permutex2var_epi16(__m512i __a, __mmask32 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpermt2w ") }
__NPKCEE_BW __m512i _mm512_maskz_permutex2var_epi16(__mmask32 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpermt2w ") }
__NPKCEE_BW __m512i _mm512_mask2_permutex2var_epi16(__m512i __a, __m512i __b, __mmask32 __u, __m512i __c) { __asm__("vpermi2w %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return __b; }
__NPKCEE_BWVL __m256i _mm256_permutex2var_epi16(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpermt2w ") }
__NPKCEE_BWVL __m256i _mm256_mask_permutex2var_epi16(__m256i __a, __mmask16 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpermt2w ") }
__NPKCEE_BWVL __m256i _mm256_maskz_permutex2var_epi16(__mmask16 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpermt2w ") }
__NPKCEE_BWVL __m256i _mm256_mask2_permutex2var_epi16(__m256i __a, __m256i __b, __mmask16 __u, __m256i __c) { __asm__("vpermi2w %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return __b; }
__NPKCEE_BWVL __m128i _mm_permutex2var_epi16(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpermt2w ") }
__NPKCEE_BWVL __m128i _mm_mask_permutex2var_epi16(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpermt2w ") }
__NPKCEE_BWVL __m128i _mm_maskz_permutex2var_epi16(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpermt2w ") }
__NPKCEE_BWVL __m128i _mm_mask2_permutex2var_epi16(__m128i __a, __m128i __b, __mmask8 __u, __m128i __c) { __asm__("vpermi2w %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return __b; }
__NPKCEE_BW __m512i _mm512_broadcastb_epi8(__m128i __a) { __NPKCEE_1(__m512i, "vpbroadcastb ") }
__NPKCEE_BW __m512i _mm512_mask_broadcastb_epi8(__m512i __w, __mmask64 __u, __m128i __a) { __NPKCEE_1M("vpbroadcastb ") }
__NPKCEE_BW __m512i _mm512_maskz_broadcastb_epi8(__mmask64 __u, __m128i __a) { __NPKCEE_1Z(__m512i, "vpbroadcastb ") }
__NPKCEE_BWVL __m256i _mm256_mask_broadcastb_epi8(__m256i __w, __mmask32 __u, __m128i __a) { __NPKCEE_1M("vpbroadcastb ") }
__NPKCEE_BWVL __m256i _mm256_maskz_broadcastb_epi8(__mmask32 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpbroadcastb ") }
__NPKCEE_BWVL __m128i _mm_mask_broadcastb_epi8(__m128i __w, __mmask16 __u, __m128i __a) { __NPKCEE_1M("vpbroadcastb ") }
__NPKCEE_BWVL __m128i _mm_maskz_broadcastb_epi8(__mmask16 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpbroadcastb ") }
__NPKCEE_BW __m512i _mm512_broadcastw_epi16(__m128i __a) { __NPKCEE_1(__m512i, "vpbroadcastw ") }
__NPKCEE_BW __m512i _mm512_mask_broadcastw_epi16(__m512i __w, __mmask32 __u, __m128i __a) { __NPKCEE_1M("vpbroadcastw ") }
__NPKCEE_BW __m512i _mm512_maskz_broadcastw_epi16(__mmask32 __u, __m128i __a) { __NPKCEE_1Z(__m512i, "vpbroadcastw ") }
__NPKCEE_BWVL __m256i _mm256_mask_broadcastw_epi16(__m256i __w, __mmask16 __u, __m128i __a) { __NPKCEE_1M("vpbroadcastw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_broadcastw_epi16(__mmask16 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpbroadcastw ") }
__NPKCEE_BWVL __m128i _mm_mask_broadcastw_epi16(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpbroadcastw ") }
__NPKCEE_BWVL __m128i _mm_maskz_broadcastw_epi16(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpbroadcastw ") }

// --- other kinds of numbers ---------------------------------------------------------------------------------------
__NPKCEE_BW __m512i _mm512_cvtepi8_epi16(__m256i __a) { __NPKCEE_1(__m512i, "vpmovsxbw ") }
__NPKCEE_BW __m512i _mm512_mask_cvtepi8_epi16(__m512i __w, __mmask32 __u, __m256i __a) { __NPKCEE_1M("vpmovsxbw ") }
__NPKCEE_BW __m512i _mm512_maskz_cvtepi8_epi16(__mmask32 __u, __m256i __a) { __NPKCEE_1Z(__m512i, "vpmovsxbw ") }
__NPKCEE_BWVL __m256i _mm256_mask_cvtepi8_epi16(__m256i __w, __mmask16 __u, __m128i __a) { __NPKCEE_1M("vpmovsxbw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_cvtepi8_epi16(__mmask16 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpmovsxbw ") }
__NPKCEE_BWVL __m128i _mm_mask_cvtepi8_epi16(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsxbw ") }
__NPKCEE_BWVL __m128i _mm_maskz_cvtepi8_epi16(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovsxbw ") }
__NPKCEE_BW __m512i _mm512_cvtepu8_epi16(__m256i __a) { __NPKCEE_1(__m512i, "vpmovzxbw ") }
__NPKCEE_BW __m512i _mm512_mask_cvtepu8_epi16(__m512i __w, __mmask32 __u, __m256i __a) { __NPKCEE_1M("vpmovzxbw ") }
__NPKCEE_BW __m512i _mm512_maskz_cvtepu8_epi16(__mmask32 __u, __m256i __a) { __NPKCEE_1Z(__m512i, "vpmovzxbw ") }
__NPKCEE_BWVL __m256i _mm256_mask_cvtepu8_epi16(__m256i __w, __mmask16 __u, __m128i __a) { __NPKCEE_1M("vpmovzxbw ") }
__NPKCEE_BWVL __m256i _mm256_maskz_cvtepu8_epi16(__mmask16 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpmovzxbw ") }
__NPKCEE_BWVL __m128i _mm_mask_cvtepu8_epi16(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovzxbw ") }
__NPKCEE_BWVL __m128i _mm_maskz_cvtepu8_epi16(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovzxbw ") }
__NPKCEE_BW __m256i _mm512_cvtepi16_epi8(__m512i __a) { __NPKCEE_1(__m256i, "vpmovwb ") }
__NPKCEE_BW __m256i _mm512_mask_cvtepi16_epi8(__m256i __w, __mmask32 __u, __m512i __a) { __NPKCEE_1M("vpmovwb ") }
__NPKCEE_BW __m256i _mm512_maskz_cvtepi16_epi8(__mmask32 __u, __m512i __a) { __NPKCEE_1Z(__m256i, "vpmovwb ") }
__NPKCEE_BWVL __m128i _mm256_cvtepi16_epi8(__m256i __a) { __NPKCEE_1(__m128i, "vpmovwb ") }
__NPKCEE_BWVL __m128i _mm256_mask_cvtepi16_epi8(__m128i __w, __mmask16 __u, __m256i __a) { __NPKCEE_1M("vpmovwb ") }
__NPKCEE_BWVL __m128i _mm256_maskz_cvtepi16_epi8(__mmask16 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovwb ") }
__NPKCEE_BWVL __m128i _mm_cvtepi16_epi8(__m128i __a) { __NPKCEE_1(__m128i, "vpmovwb ") }
__NPKCEE_BWVL __m128i _mm_mask_cvtepi16_epi8(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovwb ") }
__NPKCEE_BWVL __m128i _mm_maskz_cvtepi16_epi8(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovwb ") }
__NPKCEE_BW void _mm512_mask_cvtepi16_storeu_epi8(void *__p, __mmask32 __u, __m512i __a) { typedef __m256i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovwb ") }
__NPKCEE_BWVL void _mm256_mask_cvtepi16_storeu_epi8(void *__p, __mmask16 __u, __m256i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovwb ") }
__NPKCEE_BWVL void _mm_mask_cvtepi16_storeu_epi8(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovwb ") }
__NPKCEE_BW __m256i _mm512_cvtsepi16_epi8(__m512i __a) { __NPKCEE_1(__m256i, "vpmovswb ") }
__NPKCEE_BW __m256i _mm512_mask_cvtsepi16_epi8(__m256i __w, __mmask32 __u, __m512i __a) { __NPKCEE_1M("vpmovswb ") }
__NPKCEE_BW __m256i _mm512_maskz_cvtsepi16_epi8(__mmask32 __u, __m512i __a) { __NPKCEE_1Z(__m256i, "vpmovswb ") }
__NPKCEE_BWVL __m128i _mm256_cvtsepi16_epi8(__m256i __a) { __NPKCEE_1(__m128i, "vpmovswb ") }
__NPKCEE_BWVL __m128i _mm256_mask_cvtsepi16_epi8(__m128i __w, __mmask16 __u, __m256i __a) { __NPKCEE_1M("vpmovswb ") }
__NPKCEE_BWVL __m128i _mm256_maskz_cvtsepi16_epi8(__mmask16 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovswb ") }
__NPKCEE_BWVL __m128i _mm_cvtsepi16_epi8(__m128i __a) { __NPKCEE_1(__m128i, "vpmovswb ") }
__NPKCEE_BWVL __m128i _mm_mask_cvtsepi16_epi8(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovswb ") }
__NPKCEE_BWVL __m128i _mm_maskz_cvtsepi16_epi8(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovswb ") }
__NPKCEE_BW void _mm512_mask_cvtsepi16_storeu_epi8(void *__p, __mmask32 __u, __m512i __a) { typedef __m256i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovswb ") }
__NPKCEE_BWVL void _mm256_mask_cvtsepi16_storeu_epi8(void *__p, __mmask16 __u, __m256i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovswb ") }
__NPKCEE_BWVL void _mm_mask_cvtsepi16_storeu_epi8(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovswb ") }
__NPKCEE_BW __m256i _mm512_cvtusepi16_epi8(__m512i __a) { __NPKCEE_1(__m256i, "vpmovuswb ") }
__NPKCEE_BW __m256i _mm512_mask_cvtusepi16_epi8(__m256i __w, __mmask32 __u, __m512i __a) { __NPKCEE_1M("vpmovuswb ") }
__NPKCEE_BW __m256i _mm512_maskz_cvtusepi16_epi8(__mmask32 __u, __m512i __a) { __NPKCEE_1Z(__m256i, "vpmovuswb ") }
__NPKCEE_BWVL __m128i _mm256_cvtusepi16_epi8(__m256i __a) { __NPKCEE_1(__m128i, "vpmovuswb ") }
__NPKCEE_BWVL __m128i _mm256_mask_cvtusepi16_epi8(__m128i __w, __mmask16 __u, __m256i __a) { __NPKCEE_1M("vpmovuswb ") }
__NPKCEE_BWVL __m128i _mm256_maskz_cvtusepi16_epi8(__mmask16 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovuswb ") }
__NPKCEE_BWVL __m128i _mm_cvtusepi16_epi8(__m128i __a) { __NPKCEE_1(__m128i, "vpmovuswb ") }
__NPKCEE_BWVL __m128i _mm_mask_cvtusepi16_epi8(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovuswb ") }
__NPKCEE_BWVL __m128i _mm_maskz_cvtusepi16_epi8(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovuswb ") }
__NPKCEE_BW void _mm512_mask_cvtusepi16_storeu_epi8(void *__p, __mmask32 __u, __m512i __a) { typedef __m256i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovuswb ") }
__NPKCEE_BWVL void _mm256_mask_cvtusepi16_storeu_epi8(void *__p, __mmask16 __u, __m256i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovuswb ") }
__NPKCEE_BWVL void _mm_mask_cvtusepi16_storeu_epi8(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovuswb ") }

// --- comparisons, which give a mask -------------------------------------------------------------------------------
#define _mm512_cmp_epi8_mask(__a, __b, __n) __NPKCEE_K2N(__mmask64, "vpcmpb %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_cmp_epi8_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask64, "vpcmpb %[n], ", (__mmask64)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
__NPKCEE_BW __mmask64 _mm512_cmpeq_epi8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qs)__a == (__v64qs)__b); }
__NPKCEE_BW __mmask64 _mm512_mask_cmpeq_epi8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpeq_epi8_mask(__a, __b); }
__NPKCEE_BW __mmask64 _mm512_cmplt_epi8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qs)__a < (__v64qs)__b); }
__NPKCEE_BW __mmask64 _mm512_mask_cmplt_epi8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmplt_epi8_mask(__a, __b); }
__NPKCEE_BW __mmask64 _mm512_cmple_epi8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qs)__a <= (__v64qs)__b); }
__NPKCEE_BW __mmask64 _mm512_mask_cmple_epi8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmple_epi8_mask(__a, __b); }
__NPKCEE_BW __mmask64 _mm512_cmpneq_epi8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qs)__a != (__v64qs)__b); }
__NPKCEE_BW __mmask64 _mm512_mask_cmpneq_epi8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpneq_epi8_mask(__a, __b); }
__NPKCEE_BW __mmask64 _mm512_cmpge_epi8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qs)__a >= (__v64qs)__b); }
__NPKCEE_BW __mmask64 _mm512_mask_cmpge_epi8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpge_epi8_mask(__a, __b); }
__NPKCEE_BW __mmask64 _mm512_cmpgt_epi8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qs)__a > (__v64qs)__b); }
__NPKCEE_BW __mmask64 _mm512_mask_cmpgt_epi8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpgt_epi8_mask(__a, __b); }
#define _mm256_cmp_epi8_mask(__a, __b, __n) __NPKCEE_K2N(__mmask32, "vpcmpb %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_cmp_epi8_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask32, "vpcmpb %[n], ", (__mmask32)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
__NPKCEE_BWVL __mmask32 _mm256_cmpeq_epi8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qs)__a == (__v32qs)__b); }
__NPKCEE_BWVL __mmask32 _mm256_mask_cmpeq_epi8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpeq_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask32 _mm256_cmplt_epi8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qs)__a < (__v32qs)__b); }
__NPKCEE_BWVL __mmask32 _mm256_mask_cmplt_epi8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmplt_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask32 _mm256_cmple_epi8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qs)__a <= (__v32qs)__b); }
__NPKCEE_BWVL __mmask32 _mm256_mask_cmple_epi8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmple_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask32 _mm256_cmpneq_epi8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qs)__a != (__v32qs)__b); }
__NPKCEE_BWVL __mmask32 _mm256_mask_cmpneq_epi8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpneq_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask32 _mm256_cmpge_epi8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qs)__a >= (__v32qs)__b); }
__NPKCEE_BWVL __mmask32 _mm256_mask_cmpge_epi8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpge_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask32 _mm256_cmpgt_epi8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qs)__a > (__v32qs)__b); }
__NPKCEE_BWVL __mmask32 _mm256_mask_cmpgt_epi8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpgt_epi8_mask(__a, __b); }
#define _mm_cmp_epi8_mask(__a, __b, __n) __NPKCEE_K2N(__mmask16, "vpcmpb %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_cmp_epi8_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask16, "vpcmpb %[n], ", (__mmask16)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_BWVL __mmask16 _mm_cmpeq_epi8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qs)__a == (__v16qs)__b); }
__NPKCEE_BWVL __mmask16 _mm_mask_cmpeq_epi8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpeq_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm_cmplt_epi8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qs)__a < (__v16qs)__b); }
__NPKCEE_BWVL __mmask16 _mm_mask_cmplt_epi8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_cmplt_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm_cmple_epi8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qs)__a <= (__v16qs)__b); }
__NPKCEE_BWVL __mmask16 _mm_mask_cmple_epi8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_cmple_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm_cmpneq_epi8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qs)__a != (__v16qs)__b); }
__NPKCEE_BWVL __mmask16 _mm_mask_cmpneq_epi8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpneq_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm_cmpge_epi8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qs)__a >= (__v16qs)__b); }
__NPKCEE_BWVL __mmask16 _mm_mask_cmpge_epi8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpge_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm_cmpgt_epi8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qs)__a > (__v16qs)__b); }
__NPKCEE_BWVL __mmask16 _mm_mask_cmpgt_epi8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpgt_epi8_mask(__a, __b); }
#define _mm512_cmp_epu8_mask(__a, __b, __n) __NPKCEE_K2N(__mmask64, "vpcmpub %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_cmp_epu8_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask64, "vpcmpub %[n], ", (__mmask64)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
__NPKCEE_BW __mmask64 _mm512_cmpeq_epu8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qu)__a == (__v64qu)__b); }
__NPKCEE_BW __mmask64 _mm512_mask_cmpeq_epu8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpeq_epu8_mask(__a, __b); }
__NPKCEE_BW __mmask64 _mm512_cmplt_epu8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qu)__a < (__v64qu)__b); }
__NPKCEE_BW __mmask64 _mm512_mask_cmplt_epu8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmplt_epu8_mask(__a, __b); }
__NPKCEE_BW __mmask64 _mm512_cmple_epu8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qu)__a <= (__v64qu)__b); }
__NPKCEE_BW __mmask64 _mm512_mask_cmple_epu8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmple_epu8_mask(__a, __b); }
__NPKCEE_BW __mmask64 _mm512_cmpneq_epu8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qu)__a != (__v64qu)__b); }
__NPKCEE_BW __mmask64 _mm512_mask_cmpneq_epu8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpneq_epu8_mask(__a, __b); }
__NPKCEE_BW __mmask64 _mm512_cmpge_epu8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qu)__a >= (__v64qu)__b); }
__NPKCEE_BW __mmask64 _mm512_mask_cmpge_epu8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpge_epu8_mask(__a, __b); }
__NPKCEE_BW __mmask64 _mm512_cmpgt_epu8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qu)__a > (__v64qu)__b); }
__NPKCEE_BW __mmask64 _mm512_mask_cmpgt_epu8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpgt_epu8_mask(__a, __b); }
#define _mm256_cmp_epu8_mask(__a, __b, __n) __NPKCEE_K2N(__mmask32, "vpcmpub %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_cmp_epu8_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask32, "vpcmpub %[n], ", (__mmask32)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
__NPKCEE_BWVL __mmask32 _mm256_cmpeq_epu8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qu)__a == (__v32qu)__b); }
__NPKCEE_BWVL __mmask32 _mm256_mask_cmpeq_epu8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpeq_epu8_mask(__a, __b); }
__NPKCEE_BWVL __mmask32 _mm256_cmplt_epu8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qu)__a < (__v32qu)__b); }
__NPKCEE_BWVL __mmask32 _mm256_mask_cmplt_epu8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmplt_epu8_mask(__a, __b); }
__NPKCEE_BWVL __mmask32 _mm256_cmple_epu8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qu)__a <= (__v32qu)__b); }
__NPKCEE_BWVL __mmask32 _mm256_mask_cmple_epu8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmple_epu8_mask(__a, __b); }
__NPKCEE_BWVL __mmask32 _mm256_cmpneq_epu8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qu)__a != (__v32qu)__b); }
__NPKCEE_BWVL __mmask32 _mm256_mask_cmpneq_epu8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpneq_epu8_mask(__a, __b); }
__NPKCEE_BWVL __mmask32 _mm256_cmpge_epu8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qu)__a >= (__v32qu)__b); }
__NPKCEE_BWVL __mmask32 _mm256_mask_cmpge_epu8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpge_epu8_mask(__a, __b); }
__NPKCEE_BWVL __mmask32 _mm256_cmpgt_epu8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qu)__a > (__v32qu)__b); }
__NPKCEE_BWVL __mmask32 _mm256_mask_cmpgt_epu8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpgt_epu8_mask(__a, __b); }
#define _mm_cmp_epu8_mask(__a, __b, __n) __NPKCEE_K2N(__mmask16, "vpcmpub %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_cmp_epu8_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask16, "vpcmpub %[n], ", (__mmask16)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_BWVL __mmask16 _mm_cmpeq_epu8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qu)__a == (__v16qu)__b); }
__NPKCEE_BWVL __mmask16 _mm_mask_cmpeq_epu8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpeq_epu8_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm_cmplt_epu8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qu)__a < (__v16qu)__b); }
__NPKCEE_BWVL __mmask16 _mm_mask_cmplt_epu8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_cmplt_epu8_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm_cmple_epu8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qu)__a <= (__v16qu)__b); }
__NPKCEE_BWVL __mmask16 _mm_mask_cmple_epu8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_cmple_epu8_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm_cmpneq_epu8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qu)__a != (__v16qu)__b); }
__NPKCEE_BWVL __mmask16 _mm_mask_cmpneq_epu8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpneq_epu8_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm_cmpge_epu8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qu)__a >= (__v16qu)__b); }
__NPKCEE_BWVL __mmask16 _mm_mask_cmpge_epu8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpge_epu8_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm_cmpgt_epu8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qu)__a > (__v16qu)__b); }
__NPKCEE_BWVL __mmask16 _mm_mask_cmpgt_epu8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpgt_epu8_mask(__a, __b); }
#define _mm512_cmp_epi16_mask(__a, __b, __n) __NPKCEE_K2N(__mmask32, "vpcmpw %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_cmp_epi16_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask32, "vpcmpw %[n], ", (__mmask32)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
__NPKCEE_BW __mmask32 _mm512_cmpeq_epi16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hi)__a == (__v32hi)__b); }
__NPKCEE_BW __mmask32 _mm512_mask_cmpeq_epi16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpeq_epi16_mask(__a, __b); }
__NPKCEE_BW __mmask32 _mm512_cmplt_epi16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hi)__a < (__v32hi)__b); }
__NPKCEE_BW __mmask32 _mm512_mask_cmplt_epi16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmplt_epi16_mask(__a, __b); }
__NPKCEE_BW __mmask32 _mm512_cmple_epi16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hi)__a <= (__v32hi)__b); }
__NPKCEE_BW __mmask32 _mm512_mask_cmple_epi16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmple_epi16_mask(__a, __b); }
__NPKCEE_BW __mmask32 _mm512_cmpneq_epi16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hi)__a != (__v32hi)__b); }
__NPKCEE_BW __mmask32 _mm512_mask_cmpneq_epi16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpneq_epi16_mask(__a, __b); }
__NPKCEE_BW __mmask32 _mm512_cmpge_epi16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hi)__a >= (__v32hi)__b); }
__NPKCEE_BW __mmask32 _mm512_mask_cmpge_epi16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpge_epi16_mask(__a, __b); }
__NPKCEE_BW __mmask32 _mm512_cmpgt_epi16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hi)__a > (__v32hi)__b); }
__NPKCEE_BW __mmask32 _mm512_mask_cmpgt_epi16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpgt_epi16_mask(__a, __b); }
#define _mm256_cmp_epi16_mask(__a, __b, __n) __NPKCEE_K2N(__mmask16, "vpcmpw %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_cmp_epi16_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask16, "vpcmpw %[n], ", (__mmask16)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
__NPKCEE_BWVL __mmask16 _mm256_cmpeq_epi16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hi)__a == (__v16hi)__b); }
__NPKCEE_BWVL __mmask16 _mm256_mask_cmpeq_epi16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpeq_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm256_cmplt_epi16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hi)__a < (__v16hi)__b); }
__NPKCEE_BWVL __mmask16 _mm256_mask_cmplt_epi16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmplt_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm256_cmple_epi16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hi)__a <= (__v16hi)__b); }
__NPKCEE_BWVL __mmask16 _mm256_mask_cmple_epi16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmple_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm256_cmpneq_epi16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hi)__a != (__v16hi)__b); }
__NPKCEE_BWVL __mmask16 _mm256_mask_cmpneq_epi16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpneq_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm256_cmpge_epi16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hi)__a >= (__v16hi)__b); }
__NPKCEE_BWVL __mmask16 _mm256_mask_cmpge_epi16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpge_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm256_cmpgt_epi16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hi)__a > (__v16hi)__b); }
__NPKCEE_BWVL __mmask16 _mm256_mask_cmpgt_epi16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpgt_epi16_mask(__a, __b); }
#define _mm_cmp_epi16_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vpcmpw %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_cmp_epi16_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vpcmpw %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_BWVL __mmask8 _mm_cmpeq_epi16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hi)__a == (__v8hi)__b); }
__NPKCEE_BWVL __mmask8 _mm_mask_cmpeq_epi16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpeq_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask8 _mm_cmplt_epi16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hi)__a < (__v8hi)__b); }
__NPKCEE_BWVL __mmask8 _mm_mask_cmplt_epi16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmplt_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask8 _mm_cmple_epi16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hi)__a <= (__v8hi)__b); }
__NPKCEE_BWVL __mmask8 _mm_mask_cmple_epi16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmple_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask8 _mm_cmpneq_epi16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hi)__a != (__v8hi)__b); }
__NPKCEE_BWVL __mmask8 _mm_mask_cmpneq_epi16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpneq_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask8 _mm_cmpge_epi16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hi)__a >= (__v8hi)__b); }
__NPKCEE_BWVL __mmask8 _mm_mask_cmpge_epi16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpge_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask8 _mm_cmpgt_epi16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hi)__a > (__v8hi)__b); }
__NPKCEE_BWVL __mmask8 _mm_mask_cmpgt_epi16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpgt_epi16_mask(__a, __b); }
#define _mm512_cmp_epu16_mask(__a, __b, __n) __NPKCEE_K2N(__mmask32, "vpcmpuw %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_cmp_epu16_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask32, "vpcmpuw %[n], ", (__mmask32)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
__NPKCEE_BW __mmask32 _mm512_cmpeq_epu16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hu)__a == (__v32hu)__b); }
__NPKCEE_BW __mmask32 _mm512_mask_cmpeq_epu16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpeq_epu16_mask(__a, __b); }
__NPKCEE_BW __mmask32 _mm512_cmplt_epu16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hu)__a < (__v32hu)__b); }
__NPKCEE_BW __mmask32 _mm512_mask_cmplt_epu16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmplt_epu16_mask(__a, __b); }
__NPKCEE_BW __mmask32 _mm512_cmple_epu16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hu)__a <= (__v32hu)__b); }
__NPKCEE_BW __mmask32 _mm512_mask_cmple_epu16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmple_epu16_mask(__a, __b); }
__NPKCEE_BW __mmask32 _mm512_cmpneq_epu16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hu)__a != (__v32hu)__b); }
__NPKCEE_BW __mmask32 _mm512_mask_cmpneq_epu16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpneq_epu16_mask(__a, __b); }
__NPKCEE_BW __mmask32 _mm512_cmpge_epu16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hu)__a >= (__v32hu)__b); }
__NPKCEE_BW __mmask32 _mm512_mask_cmpge_epu16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpge_epu16_mask(__a, __b); }
__NPKCEE_BW __mmask32 _mm512_cmpgt_epu16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hu)__a > (__v32hu)__b); }
__NPKCEE_BW __mmask32 _mm512_mask_cmpgt_epu16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpgt_epu16_mask(__a, __b); }
#define _mm256_cmp_epu16_mask(__a, __b, __n) __NPKCEE_K2N(__mmask16, "vpcmpuw %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_cmp_epu16_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask16, "vpcmpuw %[n], ", (__mmask16)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
__NPKCEE_BWVL __mmask16 _mm256_cmpeq_epu16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hu)__a == (__v16hu)__b); }
__NPKCEE_BWVL __mmask16 _mm256_mask_cmpeq_epu16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpeq_epu16_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm256_cmplt_epu16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hu)__a < (__v16hu)__b); }
__NPKCEE_BWVL __mmask16 _mm256_mask_cmplt_epu16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmplt_epu16_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm256_cmple_epu16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hu)__a <= (__v16hu)__b); }
__NPKCEE_BWVL __mmask16 _mm256_mask_cmple_epu16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmple_epu16_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm256_cmpneq_epu16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hu)__a != (__v16hu)__b); }
__NPKCEE_BWVL __mmask16 _mm256_mask_cmpneq_epu16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpneq_epu16_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm256_cmpge_epu16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hu)__a >= (__v16hu)__b); }
__NPKCEE_BWVL __mmask16 _mm256_mask_cmpge_epu16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpge_epu16_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm256_cmpgt_epu16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hu)__a > (__v16hu)__b); }
__NPKCEE_BWVL __mmask16 _mm256_mask_cmpgt_epu16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpgt_epu16_mask(__a, __b); }
#define _mm_cmp_epu16_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vpcmpuw %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_cmp_epu16_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vpcmpuw %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_BWVL __mmask8 _mm_cmpeq_epu16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hu)__a == (__v8hu)__b); }
__NPKCEE_BWVL __mmask8 _mm_mask_cmpeq_epu16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpeq_epu16_mask(__a, __b); }
__NPKCEE_BWVL __mmask8 _mm_cmplt_epu16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hu)__a < (__v8hu)__b); }
__NPKCEE_BWVL __mmask8 _mm_mask_cmplt_epu16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmplt_epu16_mask(__a, __b); }
__NPKCEE_BWVL __mmask8 _mm_cmple_epu16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hu)__a <= (__v8hu)__b); }
__NPKCEE_BWVL __mmask8 _mm_mask_cmple_epu16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmple_epu16_mask(__a, __b); }
__NPKCEE_BWVL __mmask8 _mm_cmpneq_epu16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hu)__a != (__v8hu)__b); }
__NPKCEE_BWVL __mmask8 _mm_mask_cmpneq_epu16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpneq_epu16_mask(__a, __b); }
__NPKCEE_BWVL __mmask8 _mm_cmpge_epu16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hu)__a >= (__v8hu)__b); }
__NPKCEE_BWVL __mmask8 _mm_mask_cmpge_epu16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpge_epu16_mask(__a, __b); }
__NPKCEE_BWVL __mmask8 _mm_cmpgt_epu16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hu)__a > (__v8hu)__b); }
__NPKCEE_BWVL __mmask8 _mm_mask_cmpgt_epu16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpgt_epu16_mask(__a, __b); }
__NPKCEE_BW __mmask64 _mm512_test_epi8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qs)(__a & __b) != 0); }
__NPKCEE_BW __mmask64 _mm512_mask_test_epi8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_test_epi8_mask(__a, __b); }
__NPKCEE_BW __mmask64 _mm512_testn_epi8_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v64qs)(__a & __b) == 0); }
__NPKCEE_BW __mmask64 _mm512_mask_testn_epi8_mask(__mmask64 __u, __m512i __a, __m512i __b) { return __u & _mm512_testn_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask32 _mm256_test_epi8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qs)(__a & __b) != 0); }
__NPKCEE_BWVL __mmask32 _mm256_mask_test_epi8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_test_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask32 _mm256_testn_epi8_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v32qs)(__a & __b) == 0); }
__NPKCEE_BWVL __mmask32 _mm256_mask_testn_epi8_mask(__mmask32 __u, __m256i __a, __m256i __b) { return __u & _mm256_testn_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm_test_epi8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qs)(__a & __b) != 0); }
__NPKCEE_BWVL __mmask16 _mm_mask_test_epi8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_test_epi8_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm_testn_epi8_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v16qs)(__a & __b) == 0); }
__NPKCEE_BWVL __mmask16 _mm_mask_testn_epi8_mask(__mmask16 __u, __m128i __a, __m128i __b) { return __u & _mm_testn_epi8_mask(__a, __b); }
__NPKCEE_BW __mmask32 _mm512_test_epi16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hi)(__a & __b) != 0); }
__NPKCEE_BW __mmask32 _mm512_mask_test_epi16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_test_epi16_mask(__a, __b); }
__NPKCEE_BW __mmask32 _mm512_testn_epi16_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v32hi)(__a & __b) == 0); }
__NPKCEE_BW __mmask32 _mm512_mask_testn_epi16_mask(__mmask32 __u, __m512i __a, __m512i __b) { return __u & _mm512_testn_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm256_test_epi16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hi)(__a & __b) != 0); }
__NPKCEE_BWVL __mmask16 _mm256_mask_test_epi16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_test_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask16 _mm256_testn_epi16_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v16hi)(__a & __b) == 0); }
__NPKCEE_BWVL __mmask16 _mm256_mask_testn_epi16_mask(__mmask16 __u, __m256i __a, __m256i __b) { return __u & _mm256_testn_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask8 _mm_test_epi16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hi)(__a & __b) != 0); }
__NPKCEE_BWVL __mmask8 _mm_mask_test_epi16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_test_epi16_mask(__a, __b); }
__NPKCEE_BWVL __mmask8 _mm_testn_epi16_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v8hi)(__a & __b) == 0); }
__NPKCEE_BWVL __mmask8 _mm_mask_testn_epi16_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_testn_epi16_mask(__a, __b); }

// --- masks themselves ---------------------------------------------------------------------------------------------
__NPKCEE_BW __mmask64 _mm512_movepi8_mask(__m512i __a) { return __builtin_npkcee_mask((__v64qs)__a); }
__NPKCEE_BW __m512i _mm512_movm_epi8(__mmask64 __a) { return (__m512i)__builtin_npkcee_pick(__a, ~(__v64qs){ 0 }, (__v64qs){ 0 }); }
__NPKCEE_BWVL __mmask32 _mm256_movepi8_mask(__m256i __a) { return __builtin_npkcee_mask((__v32qs)__a); }
__NPKCEE_BWVL __m256i _mm256_movm_epi8(__mmask32 __a) { return (__m256i)__builtin_npkcee_pick(__a, ~(__v32qs){ 0 }, (__v32qs){ 0 }); }
__NPKCEE_BWVL __mmask16 _mm_movepi8_mask(__m128i __a) { return __builtin_npkcee_mask((__v16qs)__a); }
__NPKCEE_BWVL __m128i _mm_movm_epi8(__mmask16 __a) { return (__m128i)__builtin_npkcee_pick(__a, ~(__v16qs){ 0 }, (__v16qs){ 0 }); }
__NPKCEE_BW __mmask32 _mm512_movepi16_mask(__m512i __a) { return __builtin_npkcee_mask((__v32hi)__a); }
__NPKCEE_BW __m512i _mm512_movm_epi16(__mmask32 __a) { return (__m512i)__builtin_npkcee_pick(__a, ~(__v32hi){ 0 }, (__v32hi){ 0 }); }
__NPKCEE_BWVL __mmask16 _mm256_movepi16_mask(__m256i __a) { return __builtin_npkcee_mask((__v16hi)__a); }
__NPKCEE_BWVL __m256i _mm256_movm_epi16(__mmask16 __a) { return (__m256i)__builtin_npkcee_pick(__a, ~(__v16hi){ 0 }, (__v16hi){ 0 }); }
__NPKCEE_BWVL __mmask8 _mm_movepi16_mask(__m128i __a) { return __builtin_npkcee_mask((__v8hi)__a); }
__NPKCEE_BWVL __m128i _mm_movm_epi16(__mmask8 __a) { return (__m128i)__builtin_npkcee_pick(__a, ~(__v8hi){ 0 }, (__v8hi){ 0 }); }
__NPKCEE_BW __mmask32 _kand_mask32(__mmask32 __a, __mmask32 __b) { return (__mmask32)(__a & __b); }
__NPKCEE_BW __mmask32 _kandn_mask32(__mmask32 __a, __mmask32 __b) { return (__mmask32)(~__a & __b); }
__NPKCEE_BW __mmask32 _kor_mask32(__mmask32 __a, __mmask32 __b) { return (__mmask32)(__a | __b); }
__NPKCEE_BW __mmask32 _kxnor_mask32(__mmask32 __a, __mmask32 __b) { return (__mmask32)(~(__a ^ __b)); }
__NPKCEE_BW __mmask32 _kxor_mask32(__mmask32 __a, __mmask32 __b) { return (__mmask32)(__a ^ __b); }
__NPKCEE_BW __mmask32 _knot_mask32(__mmask32 __a) { return (__mmask32)~__a; }
__NPKCEE_BW unsigned char _kortestz_mask32_u8(__mmask32 __a, __mmask32 __b) { return (__a | __b) == 0; }
__NPKCEE_BW unsigned char _kortestc_mask32_u8(__mmask32 __a, __mmask32 __b) { return (__a | __b) == 0xffffffffu; }
__NPKCEE_BW unsigned char _kortest_mask32_u8(__mmask32 __a, __mmask32 __b, unsigned char *__c) { *__c = (__a | __b) == 0xffffffffu; return (__a | __b) == 0; }
__NPKCEE_BW unsigned int _cvtmask32_u32(__mmask32 __a) { return __a; }
__NPKCEE_BW __mmask32 _cvtu32_mask32(unsigned int __a) { return (__mmask32)__a; }
__NPKCEE_BW __mmask32 _load_mask32(__mmask32 *__p) { return *__p; }
__NPKCEE_BW void _store_mask32(__mmask32 *__p, __mmask32 __a) { *__p = __a; }
__NPKCEE_BW __mmask32 _kshiftli_mask32(__mmask32 __a, unsigned int __n) { return __n > 31 ? 0 : (__mmask32)(__a << __n); }
__NPKCEE_BW __mmask32 _kshiftri_mask32(__mmask32 __a, unsigned int __n) { return __n > 31 ? 0 : (__mmask32)(__a >> __n); }
__NPKCEE_BW __mmask32 _kadd_mask32(__mmask32 __a, __mmask32 __b) { return (__mmask32)(__a + __b); }
__NPKCEE_BW unsigned char _ktestz_mask32_u8(__mmask32 __a, __mmask32 __b) { return (__a & __b) == 0; }
__NPKCEE_BW unsigned char _ktestc_mask32_u8(__mmask32 __a, __mmask32 __b) { return (~__a & __b) == 0; }
__NPKCEE_BW unsigned char _ktest_mask32_u8(__mmask32 __a, __mmask32 __b, unsigned char *__c) { *__c = (~__a & __b) == 0; return (__a & __b) == 0; }
__NPKCEE_BW __mmask64 _kand_mask64(__mmask64 __a, __mmask64 __b) { return (__mmask64)(__a & __b); }
__NPKCEE_BW __mmask64 _kandn_mask64(__mmask64 __a, __mmask64 __b) { return (__mmask64)(~__a & __b); }
__NPKCEE_BW __mmask64 _kor_mask64(__mmask64 __a, __mmask64 __b) { return (__mmask64)(__a | __b); }
__NPKCEE_BW __mmask64 _kxnor_mask64(__mmask64 __a, __mmask64 __b) { return (__mmask64)(~(__a ^ __b)); }
__NPKCEE_BW __mmask64 _kxor_mask64(__mmask64 __a, __mmask64 __b) { return (__mmask64)(__a ^ __b); }
__NPKCEE_BW __mmask64 _knot_mask64(__mmask64 __a) { return (__mmask64)~__a; }
__NPKCEE_BW unsigned char _kortestz_mask64_u8(__mmask64 __a, __mmask64 __b) { return (__a | __b) == 0; }
__NPKCEE_BW unsigned char _kortestc_mask64_u8(__mmask64 __a, __mmask64 __b) { return (__a | __b) == ~0ull; }
__NPKCEE_BW unsigned char _kortest_mask64_u8(__mmask64 __a, __mmask64 __b, unsigned char *__c) { *__c = (__a | __b) == ~0ull; return (__a | __b) == 0; }
__NPKCEE_BW unsigned long long _cvtmask64_u64(__mmask64 __a) { return __a; }
__NPKCEE_BW __mmask64 _cvtu64_mask64(unsigned long long __a) { return (__mmask64)__a; }
__NPKCEE_BW __mmask64 _load_mask64(__mmask64 *__p) { return *__p; }
__NPKCEE_BW void _store_mask64(__mmask64 *__p, __mmask64 __a) { *__p = __a; }
__NPKCEE_BW __mmask64 _kshiftli_mask64(__mmask64 __a, unsigned int __n) { return __n > 63 ? 0 : (__mmask64)(__a << __n); }
__NPKCEE_BW __mmask64 _kshiftri_mask64(__mmask64 __a, unsigned int __n) { return __n > 63 ? 0 : (__mmask64)(__a >> __n); }
__NPKCEE_BW __mmask64 _kadd_mask64(__mmask64 __a, __mmask64 __b) { return (__mmask64)(__a + __b); }
__NPKCEE_BW unsigned char _ktestz_mask64_u8(__mmask64 __a, __mmask64 __b) { return (__a & __b) == 0; }
__NPKCEE_BW unsigned char _ktestc_mask64_u8(__mmask64 __a, __mmask64 __b) { return (~__a & __b) == 0; }
__NPKCEE_BW unsigned char _ktest_mask64_u8(__mmask64 __a, __mmask64 __b, unsigned char *__c) { *__c = (~__a & __b) == 0; return (__a & __b) == 0; }
__NPKCEE_BW __mmask32 _mm512_kunpackw(__mmask32 __a, __mmask32 __b) { return (__mmask32)__a << 16 | (__b & 65535); }
__NPKCEE_BW __mmask32 _kunpackw_mask32(__mmask16 __a, __mmask16 __b) { return (__mmask32)__a << 16 | (__b & 65535); }
__NPKCEE_BW __mmask64 _mm512_kunpackd(__mmask64 __a, __mmask64 __b) { return (__mmask64)__a << 32 | (__b & 0xffffffffull); }
__NPKCEE_BW __mmask64 _kunpackd_mask64(__mmask32 __a, __mmask32 __b) { return (__mmask64)__a << 32 | (__b & 0xffffffffull); }

// --- all elements as one ------------------------------------------------------------------------------------------
__NPKCEE_BWVL char _mm256_reduce_add_epi8(__m256i __a) { typedef char __e; __NPKCEE_REDUCE_ADD(__a) }
__NPKCEE_BWVL char _mm256_mask_reduce_add_epi8(__mmask32 __u, __m256i __a) { return _mm256_reduce_add_epi8((__m256i)__builtin_npkcee_pick(__u, (__v32qs)__a, (__v32qs){ 0 } + (char)(0))); }
__NPKCEE_BWVL char _mm_reduce_add_epi8(__m128i __a) { typedef char __e; __NPKCEE_REDUCE_ADD(__a) }
__NPKCEE_BWVL char _mm_mask_reduce_add_epi8(__mmask16 __u, __m128i __a) { return _mm_reduce_add_epi8((__m128i)__builtin_npkcee_pick(__u, (__v16qs)__a, (__v16qs){ 0 } + (char)(0))); }
__NPKCEE_BWVL char _mm256_reduce_mul_epi8(__m256i __a) { typedef char __e; __NPKCEE_REDUCE_MUL(__a) }
__NPKCEE_BWVL char _mm256_mask_reduce_mul_epi8(__mmask32 __u, __m256i __a) { return _mm256_reduce_mul_epi8((__m256i)__builtin_npkcee_pick(__u, (__v32qs)__a, (__v32qs){ 0 } + (char)(1))); }
__NPKCEE_BWVL char _mm_reduce_mul_epi8(__m128i __a) { typedef char __e; __NPKCEE_REDUCE_MUL(__a) }
__NPKCEE_BWVL char _mm_mask_reduce_mul_epi8(__mmask16 __u, __m128i __a) { return _mm_reduce_mul_epi8((__m128i)__builtin_npkcee_pick(__u, (__v16qs)__a, (__v16qs){ 0 } + (char)(1))); }
__NPKCEE_BWVL char _mm256_reduce_max_epi8(__m256i __a) { typedef char __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_BWVL char _mm256_mask_reduce_max_epi8(__mmask32 __u, __m256i __a) { return _mm256_reduce_max_epi8((__m256i)__builtin_npkcee_pick(__u, (__v32qs)__a, (__v32qs){ 0 } + (char)(-0x7f - 1))); }
__NPKCEE_BWVL char _mm_reduce_max_epi8(__m128i __a) { typedef char __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_BWVL char _mm_mask_reduce_max_epi8(__mmask16 __u, __m128i __a) { return _mm_reduce_max_epi8((__m128i)__builtin_npkcee_pick(__u, (__v16qs)__a, (__v16qs){ 0 } + (char)(-0x7f - 1))); }
__NPKCEE_BWVL unsigned char _mm256_reduce_max_epu8(__m256i __a) { typedef unsigned char __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_BWVL unsigned char _mm256_mask_reduce_max_epu8(__mmask32 __u, __m256i __a) { return _mm256_reduce_max_epu8((__m256i)__builtin_npkcee_pick(__u, (__v32qu)__a, (__v32qu){ 0 } + (unsigned char)(0))); }
__NPKCEE_BWVL unsigned char _mm_reduce_max_epu8(__m128i __a) { typedef unsigned char __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_BWVL unsigned char _mm_mask_reduce_max_epu8(__mmask16 __u, __m128i __a) { return _mm_reduce_max_epu8((__m128i)__builtin_npkcee_pick(__u, (__v16qu)__a, (__v16qu){ 0 } + (unsigned char)(0))); }
__NPKCEE_BWVL char _mm256_reduce_min_epi8(__m256i __a) { typedef char __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_BWVL char _mm256_mask_reduce_min_epi8(__mmask32 __u, __m256i __a) { return _mm256_reduce_min_epi8((__m256i)__builtin_npkcee_pick(__u, (__v32qs)__a, (__v32qs){ 0 } + (char)(0x7f))); }
__NPKCEE_BWVL char _mm_reduce_min_epi8(__m128i __a) { typedef char __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_BWVL char _mm_mask_reduce_min_epi8(__mmask16 __u, __m128i __a) { return _mm_reduce_min_epi8((__m128i)__builtin_npkcee_pick(__u, (__v16qs)__a, (__v16qs){ 0 } + (char)(0x7f))); }
__NPKCEE_BWVL unsigned char _mm256_reduce_min_epu8(__m256i __a) { typedef unsigned char __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_BWVL unsigned char _mm256_mask_reduce_min_epu8(__mmask32 __u, __m256i __a) { return _mm256_reduce_min_epu8((__m256i)__builtin_npkcee_pick(__u, (__v32qu)__a, (__v32qu){ 0 } + (unsigned char)(-1))); }
__NPKCEE_BWVL unsigned char _mm_reduce_min_epu8(__m128i __a) { typedef unsigned char __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_BWVL unsigned char _mm_mask_reduce_min_epu8(__mmask16 __u, __m128i __a) { return _mm_reduce_min_epu8((__m128i)__builtin_npkcee_pick(__u, (__v16qu)__a, (__v16qu){ 0 } + (unsigned char)(-1))); }
__NPKCEE_BWVL char _mm256_reduce_and_epi8(__m256i __a) { typedef char __e; __NPKCEE_REDUCE_AND(__a) }
__NPKCEE_BWVL char _mm256_mask_reduce_and_epi8(__mmask32 __u, __m256i __a) { return _mm256_reduce_and_epi8((__m256i)__builtin_npkcee_pick(__u, (__v32qs)__a, (__v32qs){ 0 } + (char)(-1))); }
__NPKCEE_BWVL char _mm_reduce_and_epi8(__m128i __a) { typedef char __e; __NPKCEE_REDUCE_AND(__a) }
__NPKCEE_BWVL char _mm_mask_reduce_and_epi8(__mmask16 __u, __m128i __a) { return _mm_reduce_and_epi8((__m128i)__builtin_npkcee_pick(__u, (__v16qs)__a, (__v16qs){ 0 } + (char)(-1))); }
__NPKCEE_BWVL char _mm256_reduce_or_epi8(__m256i __a) { typedef char __e; __NPKCEE_REDUCE_OR(__a) }
__NPKCEE_BWVL char _mm256_mask_reduce_or_epi8(__mmask32 __u, __m256i __a) { return _mm256_reduce_or_epi8((__m256i)__builtin_npkcee_pick(__u, (__v32qs)__a, (__v32qs){ 0 } + (char)(0))); }
__NPKCEE_BWVL char _mm_reduce_or_epi8(__m128i __a) { typedef char __e; __NPKCEE_REDUCE_OR(__a) }
__NPKCEE_BWVL char _mm_mask_reduce_or_epi8(__mmask16 __u, __m128i __a) { return _mm_reduce_or_epi8((__m128i)__builtin_npkcee_pick(__u, (__v16qs)__a, (__v16qs){ 0 } + (char)(0))); }
__NPKCEE_BWVL short _mm256_reduce_add_epi16(__m256i __a) { typedef short __e; __NPKCEE_REDUCE_ADD(__a) }
__NPKCEE_BWVL short _mm256_mask_reduce_add_epi16(__mmask16 __u, __m256i __a) { return _mm256_reduce_add_epi16((__m256i)__builtin_npkcee_pick(__u, (__v16hi)__a, (__v16hi){ 0 } + (short)(0))); }
__NPKCEE_BWVL short _mm_reduce_add_epi16(__m128i __a) { typedef short __e; __NPKCEE_REDUCE_ADD(__a) }
__NPKCEE_BWVL short _mm_mask_reduce_add_epi16(__mmask8 __u, __m128i __a) { return _mm_reduce_add_epi16((__m128i)__builtin_npkcee_pick(__u, (__v8hi)__a, (__v8hi){ 0 } + (short)(0))); }
__NPKCEE_BWVL short _mm256_reduce_mul_epi16(__m256i __a) { typedef short __e; __NPKCEE_REDUCE_MUL(__a) }
__NPKCEE_BWVL short _mm256_mask_reduce_mul_epi16(__mmask16 __u, __m256i __a) { return _mm256_reduce_mul_epi16((__m256i)__builtin_npkcee_pick(__u, (__v16hi)__a, (__v16hi){ 0 } + (short)(1))); }
__NPKCEE_BWVL short _mm_reduce_mul_epi16(__m128i __a) { typedef short __e; __NPKCEE_REDUCE_MUL(__a) }
__NPKCEE_BWVL short _mm_mask_reduce_mul_epi16(__mmask8 __u, __m128i __a) { return _mm_reduce_mul_epi16((__m128i)__builtin_npkcee_pick(__u, (__v8hi)__a, (__v8hi){ 0 } + (short)(1))); }
__NPKCEE_BWVL short _mm256_reduce_max_epi16(__m256i __a) { typedef short __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_BWVL short _mm256_mask_reduce_max_epi16(__mmask16 __u, __m256i __a) { return _mm256_reduce_max_epi16((__m256i)__builtin_npkcee_pick(__u, (__v16hi)__a, (__v16hi){ 0 } + (short)(-0x7fff - 1))); }
__NPKCEE_BWVL short _mm_reduce_max_epi16(__m128i __a) { typedef short __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_BWVL short _mm_mask_reduce_max_epi16(__mmask8 __u, __m128i __a) { return _mm_reduce_max_epi16((__m128i)__builtin_npkcee_pick(__u, (__v8hi)__a, (__v8hi){ 0 } + (short)(-0x7fff - 1))); }
__NPKCEE_BWVL unsigned short _mm256_reduce_max_epu16(__m256i __a) { typedef unsigned short __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_BWVL unsigned short _mm256_mask_reduce_max_epu16(__mmask16 __u, __m256i __a) { return _mm256_reduce_max_epu16((__m256i)__builtin_npkcee_pick(__u, (__v16hu)__a, (__v16hu){ 0 } + (unsigned short)(0))); }
__NPKCEE_BWVL unsigned short _mm_reduce_max_epu16(__m128i __a) { typedef unsigned short __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_BWVL unsigned short _mm_mask_reduce_max_epu16(__mmask8 __u, __m128i __a) { return _mm_reduce_max_epu16((__m128i)__builtin_npkcee_pick(__u, (__v8hu)__a, (__v8hu){ 0 } + (unsigned short)(0))); }
__NPKCEE_BWVL short _mm256_reduce_min_epi16(__m256i __a) { typedef short __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_BWVL short _mm256_mask_reduce_min_epi16(__mmask16 __u, __m256i __a) { return _mm256_reduce_min_epi16((__m256i)__builtin_npkcee_pick(__u, (__v16hi)__a, (__v16hi){ 0 } + (short)(0x7fff))); }
__NPKCEE_BWVL short _mm_reduce_min_epi16(__m128i __a) { typedef short __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_BWVL short _mm_mask_reduce_min_epi16(__mmask8 __u, __m128i __a) { return _mm_reduce_min_epi16((__m128i)__builtin_npkcee_pick(__u, (__v8hi)__a, (__v8hi){ 0 } + (short)(0x7fff))); }
__NPKCEE_BWVL unsigned short _mm256_reduce_min_epu16(__m256i __a) { typedef unsigned short __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_BWVL unsigned short _mm256_mask_reduce_min_epu16(__mmask16 __u, __m256i __a) { return _mm256_reduce_min_epu16((__m256i)__builtin_npkcee_pick(__u, (__v16hu)__a, (__v16hu){ 0 } + (unsigned short)(-1))); }
__NPKCEE_BWVL unsigned short _mm_reduce_min_epu16(__m128i __a) { typedef unsigned short __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_BWVL unsigned short _mm_mask_reduce_min_epu16(__mmask8 __u, __m128i __a) { return _mm_reduce_min_epu16((__m128i)__builtin_npkcee_pick(__u, (__v8hu)__a, (__v8hu){ 0 } + (unsigned short)(-1))); }
__NPKCEE_BWVL short _mm256_reduce_and_epi16(__m256i __a) { typedef short __e; __NPKCEE_REDUCE_AND(__a) }
__NPKCEE_BWVL short _mm256_mask_reduce_and_epi16(__mmask16 __u, __m256i __a) { return _mm256_reduce_and_epi16((__m256i)__builtin_npkcee_pick(__u, (__v16hi)__a, (__v16hi){ 0 } + (short)(-1))); }
__NPKCEE_BWVL short _mm_reduce_and_epi16(__m128i __a) { typedef short __e; __NPKCEE_REDUCE_AND(__a) }
__NPKCEE_BWVL short _mm_mask_reduce_and_epi16(__mmask8 __u, __m128i __a) { return _mm_reduce_and_epi16((__m128i)__builtin_npkcee_pick(__u, (__v8hi)__a, (__v8hi){ 0 } + (short)(-1))); }
__NPKCEE_BWVL short _mm256_reduce_or_epi16(__m256i __a) { typedef short __e; __NPKCEE_REDUCE_OR(__a) }
__NPKCEE_BWVL short _mm256_mask_reduce_or_epi16(__mmask16 __u, __m256i __a) { return _mm256_reduce_or_epi16((__m256i)__builtin_npkcee_pick(__u, (__v16hi)__a, (__v16hi){ 0 } + (short)(0))); }
__NPKCEE_BWVL short _mm_reduce_or_epi16(__m128i __a) { typedef short __e; __NPKCEE_REDUCE_OR(__a) }
__NPKCEE_BWVL short _mm_mask_reduce_or_epi16(__mmask8 __u, __m128i __a) { return _mm_reduce_or_epi16((__m128i)__builtin_npkcee_pick(__u, (__v8hi)__a, (__v8hi){ 0 } + (short)(0))); }

#endif
