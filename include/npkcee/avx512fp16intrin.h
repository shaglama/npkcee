// AVX-512's _Float16.
// scripts/avx512.py writes this file: change that, and not this.
#ifndef __NPKCEE_AVX512FP16INTRIN_H
#define __NPKCEE_AVX512FP16INTRIN_H
#pragma npkcee later

#include <avx512fintrin.h>

#define __NPKCEE_FP16 __NPKCEE_TARGET("avx512fp16")
#define __NPKCEE_FP16VL __NPKCEE_TARGET("avx512fp16,avx512vl")
typedef _Float16 __m128h __attribute__((__vector_size__(16), __may_alias__));
typedef __m128h __m128h_u __attribute__((__aligned__(1)));
typedef _Float16 __m256h __attribute__((__vector_size__(32), __may_alias__));
typedef __m256h __m256h_u __attribute__((__aligned__(1)));
typedef _Float16 __m512h __attribute__((__vector_size__(64), __may_alias__));
typedef __m512h __m512h_u __attribute__((__aligned__(1)));
typedef _Float16 __v8hf __attribute__((__vector_size__(16)));
typedef __bf16 __v8bf __attribute__((__vector_size__(16)));
typedef _Float16 __v16hf __attribute__((__vector_size__(32)));
typedef __bf16 __v16bf __attribute__((__vector_size__(32)));
typedef _Float16 __v32hf __attribute__((__vector_size__(64)));
typedef __bf16 __v32bf __attribute__((__vector_size__(64)));

// --- numbers put together -----------------------------------------------------------------------------------------
__NPKCEE_FP16 __m512h _mm512_set_ph(_Float16 __e31, _Float16 __e30, _Float16 __e29, _Float16 __e28, _Float16 __e27, _Float16 __e26, _Float16 __e25, _Float16 __e24, _Float16 __e23, _Float16 __e22, _Float16 __e21, _Float16 __e20, _Float16 __e19, _Float16 __e18, _Float16 __e17, _Float16 __e16, _Float16 __e15, _Float16 __e14, _Float16 __e13, _Float16 __e12, _Float16 __e11, _Float16 __e10, _Float16 __e9, _Float16 __e8, _Float16 __e7, _Float16 __e6, _Float16 __e5, _Float16 __e4, _Float16 __e3, _Float16 __e2, _Float16 __e1, _Float16 __e0) { return (__m512h){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7, __e8, __e9, __e10, __e11, __e12, __e13, __e14, __e15, __e16, __e17, __e18, __e19, __e20, __e21, __e22, __e23, __e24, __e25, __e26, __e27, __e28, __e29, __e30, __e31 }; }
__NPKCEE_FP16 __m512h _mm512_setr_ph(_Float16 __e0, _Float16 __e1, _Float16 __e2, _Float16 __e3, _Float16 __e4, _Float16 __e5, _Float16 __e6, _Float16 __e7, _Float16 __e8, _Float16 __e9, _Float16 __e10, _Float16 __e11, _Float16 __e12, _Float16 __e13, _Float16 __e14, _Float16 __e15, _Float16 __e16, _Float16 __e17, _Float16 __e18, _Float16 __e19, _Float16 __e20, _Float16 __e21, _Float16 __e22, _Float16 __e23, _Float16 __e24, _Float16 __e25, _Float16 __e26, _Float16 __e27, _Float16 __e28, _Float16 __e29, _Float16 __e30, _Float16 __e31) { return (__m512h){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7, __e8, __e9, __e10, __e11, __e12, __e13, __e14, __e15, __e16, __e17, __e18, __e19, __e20, __e21, __e22, __e23, __e24, __e25, __e26, __e27, __e28, __e29, __e30, __e31 }; }
__NPKCEE_FP16 __m512h _mm512_set1_ph(_Float16 __a) { return (__m512h){ __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a }; }
__NPKCEE_FP16 __m512h _mm512_set1_pch(_Float16 _Complex __a) { _Float16 __r = __real__ __a, __i = __imag__ __a; return (__m512h){ __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i }; }
__NPKCEE_FP16 __m512h _mm512_setzero_ph(void) { return (__m512h){ 0 }; }
__NPKCEE_FP16 __m512h _mm512_undefined_ph(void) { return (__m512h){ 0 }; }
__NPKCEE_FP16 _Float16 _mm512_cvtsh_h(__m512h __a) { return __a[0]; }
__NPKCEE_FP16 __m512h _mm512_load_ph(const void *__p) { return *(const __m512h *)__p; }
__NPKCEE_FP16 __m512h _mm512_loadu_ph(const void *__p) { return *(const __m512h_u *)__p; }
__NPKCEE_FP16 void _mm512_store_ph(void *__p, __m512h __a) { *(__m512h *)__p = __a; }
__NPKCEE_FP16 void _mm512_storeu_ph(void *__p, __m512h __a) { *(__m512h_u *)__p = __a; }
__NPKCEE_FP16 __m512 _mm512_castph_ps(__m512h __a) { return (__m512)__a; }
__NPKCEE_FP16 __m512h _mm512_castps_ph(__m512 __a) { return (__m512h)__a; }
__NPKCEE_FP16 __m512d _mm512_castph_pd(__m512h __a) { return (__m512d)__a; }
__NPKCEE_FP16 __m512h _mm512_castpd_ph(__m512d __a) { return (__m512h)__a; }
__NPKCEE_FP16 __m512i _mm512_castph_si512(__m512h __a) { return (__m512i)__a; }
__NPKCEE_FP16 __m512h _mm512_castsi512_ph(__m512i __a) { return (__m512h)__a; }
__NPKCEE_FP16 __m512h _mm512_zextph128_ph512(__m128h __a) { return __builtin_shufflevector(__a, (__m128h){ 0 }, 0, 1, 2, 3, 4, 5, 6, 7, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8); }
__NPKCEE_FP16 __m512h _mm512_castph128_ph512(__m128h __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 4, 5, 6, 7, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1); }
__NPKCEE_FP16 __m128h _mm512_castph512_ph128(__m512h __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 4, 5, 6, 7); }
__NPKCEE_FP16 __m512h _mm512_zextph256_ph512(__m256h __a) { return __builtin_shufflevector(__a, (__m256h){ 0 }, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16); }
__NPKCEE_FP16 __m512h _mm512_castph256_ph512(__m256h __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1); }
__NPKCEE_FP16 __m256h _mm512_castph512_ph256(__m512h __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15); }
__NPKCEE_FP16 __m512h _mm512_mask_blend_ph(__mmask32 __u, __m512h __a, __m512h __b) { return __builtin_npkcee_pick(__u, __b, __a); }
__NPKCEE_FP16 __m512h _mm512_permutexvar_ph(__m512i __a, __m512h __b) { __NPKCEE_2(__m512h, "vpermw ") }
__NPKCEE_FP16 __m512h _mm512_conj_pch(__m512h __a) { return (__m512h)((__m512i)__a ^ (long long)0x8000000080000000); }
__NPKCEE_FP16 __m512h _mm512_mask_conj_pch(__m512h __w, __mmask16 __u, __m512h __a) { return (__m512h)__builtin_npkcee_pick(__u, (__v16sf)_mm512_conj_pch(__a), (__v16sf)__w); }
__NPKCEE_FP16 __m512h _mm512_maskz_conj_pch(__mmask16 __u, __m512h __a) { return (__m512h)__builtin_npkcee_pick(__u, (__v16sf)_mm512_conj_pch(__a), (__v16sf){ 0 }); }
__NPKCEE_FP16 __m256h _mm256_set_ph(_Float16 __e15, _Float16 __e14, _Float16 __e13, _Float16 __e12, _Float16 __e11, _Float16 __e10, _Float16 __e9, _Float16 __e8, _Float16 __e7, _Float16 __e6, _Float16 __e5, _Float16 __e4, _Float16 __e3, _Float16 __e2, _Float16 __e1, _Float16 __e0) { return (__m256h){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7, __e8, __e9, __e10, __e11, __e12, __e13, __e14, __e15 }; }
__NPKCEE_FP16 __m256h _mm256_setr_ph(_Float16 __e0, _Float16 __e1, _Float16 __e2, _Float16 __e3, _Float16 __e4, _Float16 __e5, _Float16 __e6, _Float16 __e7, _Float16 __e8, _Float16 __e9, _Float16 __e10, _Float16 __e11, _Float16 __e12, _Float16 __e13, _Float16 __e14, _Float16 __e15) { return (__m256h){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7, __e8, __e9, __e10, __e11, __e12, __e13, __e14, __e15 }; }
__NPKCEE_FP16 __m256h _mm256_set1_ph(_Float16 __a) { return (__m256h){ __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a }; }
__NPKCEE_FP16VL __m256h _mm256_set1_pch(_Float16 _Complex __a) { _Float16 __r = __real__ __a, __i = __imag__ __a; return (__m256h){ __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i, __r, __i }; }
__NPKCEE_FP16 __m256h _mm256_setzero_ph(void) { return (__m256h){ 0 }; }
__NPKCEE_FP16 __m256h _mm256_undefined_ph(void) { return (__m256h){ 0 }; }
__NPKCEE_FP16 _Float16 _mm256_cvtsh_h(__m256h __a) { return __a[0]; }
__NPKCEE_FP16 __m256h _mm256_load_ph(const void *__p) { return *(const __m256h *)__p; }
__NPKCEE_FP16 __m256h _mm256_loadu_ph(const void *__p) { return *(const __m256h_u *)__p; }
__NPKCEE_FP16 void _mm256_store_ph(void *__p, __m256h __a) { *(__m256h *)__p = __a; }
__NPKCEE_FP16 void _mm256_storeu_ph(void *__p, __m256h __a) { *(__m256h_u *)__p = __a; }
__NPKCEE_FP16VL __m256 _mm256_castph_ps(__m256h __a) { return (__m256)__a; }
__NPKCEE_FP16VL __m256h _mm256_castps_ph(__m256 __a) { return (__m256h)__a; }
__NPKCEE_FP16VL __m256d _mm256_castph_pd(__m256h __a) { return (__m256d)__a; }
__NPKCEE_FP16VL __m256h _mm256_castpd_ph(__m256d __a) { return (__m256h)__a; }
__NPKCEE_FP16VL __m256i _mm256_castph_si256(__m256h __a) { return (__m256i)__a; }
__NPKCEE_FP16VL __m256h _mm256_castsi256_ph(__m256i __a) { return (__m256h)__a; }
__NPKCEE_FP16VL __m256h _mm256_zextph128_ph256(__m128h __a) { return __builtin_shufflevector(__a, (__m128h){ 0 }, 0, 1, 2, 3, 4, 5, 6, 7, 8, 8, 8, 8, 8, 8, 8, 8); }
__NPKCEE_FP16VL __m256h _mm256_castph128_ph256(__m128h __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 4, 5, 6, 7, -1, -1, -1, -1, -1, -1, -1, -1); }
__NPKCEE_FP16VL __m128h _mm256_castph256_ph128(__m256h __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 4, 5, 6, 7); }
__NPKCEE_FP16VL __m256h _mm256_mask_blend_ph(__mmask16 __u, __m256h __a, __m256h __b) { return __builtin_npkcee_pick(__u, __b, __a); }
__NPKCEE_FP16VL __m256h _mm256_permutexvar_ph(__m256i __a, __m256h __b) { __NPKCEE_2(__m256h, "vpermw ") }
__NPKCEE_FP16VL __m256h _mm256_conj_pch(__m256h __a) { return (__m256h)((__m256i)__a ^ (long long)0x8000000080000000); }
__NPKCEE_FP16VL __m256h _mm256_mask_conj_pch(__m256h __w, __mmask8 __u, __m256h __a) { return (__m256h)__builtin_npkcee_pick(__u, (__v8sf)_mm256_conj_pch(__a), (__v8sf)__w); }
__NPKCEE_FP16VL __m256h _mm256_maskz_conj_pch(__mmask8 __u, __m256h __a) { return (__m256h)__builtin_npkcee_pick(__u, (__v8sf)_mm256_conj_pch(__a), (__v8sf){ 0 }); }
__NPKCEE_FP16 __m128h _mm_set_ph(_Float16 __e7, _Float16 __e6, _Float16 __e5, _Float16 __e4, _Float16 __e3, _Float16 __e2, _Float16 __e1, _Float16 __e0) { return (__m128h){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7 }; }
__NPKCEE_FP16 __m128h _mm_setr_ph(_Float16 __e0, _Float16 __e1, _Float16 __e2, _Float16 __e3, _Float16 __e4, _Float16 __e5, _Float16 __e6, _Float16 __e7) { return (__m128h){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7 }; }
__NPKCEE_FP16 __m128h _mm_set1_ph(_Float16 __a) { return (__m128h){ __a, __a, __a, __a, __a, __a, __a, __a }; }
__NPKCEE_FP16VL __m128h _mm_set1_pch(_Float16 _Complex __a) { _Float16 __r = __real__ __a, __i = __imag__ __a; return (__m128h){ __r, __i, __r, __i, __r, __i, __r, __i }; }
__NPKCEE_FP16 __m128h _mm_setzero_ph(void) { return (__m128h){ 0 }; }
__NPKCEE_FP16 __m128h _mm_undefined_ph(void) { return (__m128h){ 0 }; }
__NPKCEE_FP16 _Float16 _mm_cvtsh_h(__m128h __a) { return __a[0]; }
__NPKCEE_FP16 __m128h _mm_load_ph(const void *__p) { return *(const __m128h *)__p; }
__NPKCEE_FP16 __m128h _mm_loadu_ph(const void *__p) { return *(const __m128h_u *)__p; }
__NPKCEE_FP16 void _mm_store_ph(void *__p, __m128h __a) { *(__m128h *)__p = __a; }
__NPKCEE_FP16 void _mm_storeu_ph(void *__p, __m128h __a) { *(__m128h_u *)__p = __a; }
__NPKCEE_FP16VL __m128 _mm_castph_ps(__m128h __a) { return (__m128)__a; }
__NPKCEE_FP16VL __m128h _mm_castps_ph(__m128 __a) { return (__m128h)__a; }
__NPKCEE_FP16VL __m128d _mm_castph_pd(__m128h __a) { return (__m128d)__a; }
__NPKCEE_FP16VL __m128h _mm_castpd_ph(__m128d __a) { return (__m128h)__a; }
__NPKCEE_FP16VL __m128i _mm_castph_si128(__m128h __a) { return (__m128i)__a; }
__NPKCEE_FP16VL __m128h _mm_castsi128_ph(__m128i __a) { return (__m128h)__a; }
__NPKCEE_FP16VL __m128h _mm_mask_blend_ph(__mmask8 __u, __m128h __a, __m128h __b) { return __builtin_npkcee_pick(__u, __b, __a); }
__NPKCEE_FP16VL __m128h _mm_permutexvar_ph(__m128i __a, __m128h __b) { __NPKCEE_2(__m128h, "vpermw ") }
__NPKCEE_FP16VL __m128h _mm_conj_pch(__m128h __a) { return (__m128h)((__m128i)__a ^ (long long)0x8000000080000000); }
__NPKCEE_FP16VL __m128h _mm_mask_conj_pch(__m128h __w, __mmask8 __u, __m128h __a) { return (__m128h)__builtin_npkcee_pick(__u, (__v4sf)_mm_conj_pch(__a), (__v4sf)__w); }
__NPKCEE_FP16VL __m128h _mm_maskz_conj_pch(__mmask8 __u, __m128h __a) { return (__m128h)__builtin_npkcee_pick(__u, (__v4sf)_mm_conj_pch(__a), (__v4sf){ 0 }); }
__NPKCEE_FP16 __m128h _mm_set_sh(_Float16 __a) { return (__m128h){ __a }; }
__NPKCEE_FP16 __m128h _mm_load_sh(const void *__p) { return (__m128h){ *(const _Float16 *)__p }; }
__NPKCEE_FP16 void _mm_store_sh(void *__p, __m128h __a) { *(_Float16 *)__p = __a[0]; }
__NPKCEE_FP16 __m128h _mm_move_sh(__m128h __a, __m128h __b) { __a[0] = __b[0]; return __a; }
__NPKCEE_FP16 __m128i _mm_cvtsi16_si128(short __a) { return (__m128i)(__v8hi){ __a }; }
__NPKCEE_FP16 short _mm_cvtsi128_si16(__m128i __a) { return ((__v8hi)__a)[0]; }
__NPKCEE_FP16 __m512h _mm512_permutex2var_ph(__m512h __a, __m512i __b, __m512h __c) { __NPKCEE_D("vpermt2w ") }
__NPKCEE_FP16VL __m256h _mm256_permutex2var_ph(__m256h __a, __m256i __b, __m256h __c) { __NPKCEE_D("vpermt2w ") }
__NPKCEE_FP16VL __m128h _mm_permutex2var_ph(__m128h __a, __m128i __b, __m128h __c) { __NPKCEE_D("vpermt2w ") }

// --- arithmetic ---------------------------------------------------------------------------------------------------
__NPKCEE_FP16 __m512h _mm512_add_ph(__m512h __a, __m512h __b) { return __a + __b; }
__NPKCEE_FP16VL __m256h _mm256_add_ph(__m256h __a, __m256h __b) { return __a + __b; }
__NPKCEE_FP16VL __m128h _mm_add_ph(__m128h __a, __m128h __b) { return __a + __b; }
__NPKCEE_FP16 __m512h _mm512_mask_add_ph(__m512h __w, __mmask32 __u, __m512h __a, __m512h __b) { return (__m512h)__builtin_npkcee_pick(__u, (__m512h)_mm512_add_ph(__a, __b), (__m512h)__w); }
__NPKCEE_FP16 __m512h _mm512_maskz_add_ph(__mmask32 __u, __m512h __a, __m512h __b) { return (__m512h)__builtin_npkcee_pick(__u, (__m512h)_mm512_add_ph(__a, __b), (__m512h){ 0 }); }
__NPKCEE_FP16VL __m256h _mm256_mask_add_ph(__m256h __w, __mmask16 __u, __m256h __a, __m256h __b) { return (__m256h)__builtin_npkcee_pick(__u, (__m256h)_mm256_add_ph(__a, __b), (__m256h)__w); }
__NPKCEE_FP16VL __m256h _mm256_maskz_add_ph(__mmask16 __u, __m256h __a, __m256h __b) { return (__m256h)__builtin_npkcee_pick(__u, (__m256h)_mm256_add_ph(__a, __b), (__m256h){ 0 }); }
__NPKCEE_FP16VL __m128h _mm_mask_add_ph(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { return (__m128h)__builtin_npkcee_pick(__u, (__m128h)_mm_add_ph(__a, __b), (__m128h)__w); }
__NPKCEE_FP16VL __m128h _mm_maskz_add_ph(__mmask8 __u, __m128h __a, __m128h __b) { return (__m128h)__builtin_npkcee_pick(__u, (__m128h)_mm_add_ph(__a, __b), (__m128h){ 0 }); }
#define _mm512_add_round_ph(__a, __b, __n) __NPKCEE_2N(__m512h, "vaddph %R[n]", (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mask_add_round_ph(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512h, "vaddph %R[n]", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_maskz_add_round_ph(__u, __a, __b, __n) __NPKCEE_2NZ(__m512h, "vaddph %R[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
__NPKCEE_FP16 __m512h _mm512_sub_ph(__m512h __a, __m512h __b) { return __a - __b; }
__NPKCEE_FP16VL __m256h _mm256_sub_ph(__m256h __a, __m256h __b) { return __a - __b; }
__NPKCEE_FP16VL __m128h _mm_sub_ph(__m128h __a, __m128h __b) { return __a - __b; }
__NPKCEE_FP16 __m512h _mm512_mask_sub_ph(__m512h __w, __mmask32 __u, __m512h __a, __m512h __b) { return (__m512h)__builtin_npkcee_pick(__u, (__m512h)_mm512_sub_ph(__a, __b), (__m512h)__w); }
__NPKCEE_FP16 __m512h _mm512_maskz_sub_ph(__mmask32 __u, __m512h __a, __m512h __b) { return (__m512h)__builtin_npkcee_pick(__u, (__m512h)_mm512_sub_ph(__a, __b), (__m512h){ 0 }); }
__NPKCEE_FP16VL __m256h _mm256_mask_sub_ph(__m256h __w, __mmask16 __u, __m256h __a, __m256h __b) { return (__m256h)__builtin_npkcee_pick(__u, (__m256h)_mm256_sub_ph(__a, __b), (__m256h)__w); }
__NPKCEE_FP16VL __m256h _mm256_maskz_sub_ph(__mmask16 __u, __m256h __a, __m256h __b) { return (__m256h)__builtin_npkcee_pick(__u, (__m256h)_mm256_sub_ph(__a, __b), (__m256h){ 0 }); }
__NPKCEE_FP16VL __m128h _mm_mask_sub_ph(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { return (__m128h)__builtin_npkcee_pick(__u, (__m128h)_mm_sub_ph(__a, __b), (__m128h)__w); }
__NPKCEE_FP16VL __m128h _mm_maskz_sub_ph(__mmask8 __u, __m128h __a, __m128h __b) { return (__m128h)__builtin_npkcee_pick(__u, (__m128h)_mm_sub_ph(__a, __b), (__m128h){ 0 }); }
#define _mm512_sub_round_ph(__a, __b, __n) __NPKCEE_2N(__m512h, "vsubph %R[n]", (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mask_sub_round_ph(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512h, "vsubph %R[n]", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_maskz_sub_round_ph(__u, __a, __b, __n) __NPKCEE_2NZ(__m512h, "vsubph %R[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
__NPKCEE_FP16 __m512h _mm512_mul_ph(__m512h __a, __m512h __b) { return __a * __b; }
__NPKCEE_FP16VL __m256h _mm256_mul_ph(__m256h __a, __m256h __b) { return __a * __b; }
__NPKCEE_FP16VL __m128h _mm_mul_ph(__m128h __a, __m128h __b) { return __a * __b; }
__NPKCEE_FP16 __m512h _mm512_mask_mul_ph(__m512h __w, __mmask32 __u, __m512h __a, __m512h __b) { return (__m512h)__builtin_npkcee_pick(__u, (__m512h)_mm512_mul_ph(__a, __b), (__m512h)__w); }
__NPKCEE_FP16 __m512h _mm512_maskz_mul_ph(__mmask32 __u, __m512h __a, __m512h __b) { return (__m512h)__builtin_npkcee_pick(__u, (__m512h)_mm512_mul_ph(__a, __b), (__m512h){ 0 }); }
__NPKCEE_FP16VL __m256h _mm256_mask_mul_ph(__m256h __w, __mmask16 __u, __m256h __a, __m256h __b) { return (__m256h)__builtin_npkcee_pick(__u, (__m256h)_mm256_mul_ph(__a, __b), (__m256h)__w); }
__NPKCEE_FP16VL __m256h _mm256_maskz_mul_ph(__mmask16 __u, __m256h __a, __m256h __b) { return (__m256h)__builtin_npkcee_pick(__u, (__m256h)_mm256_mul_ph(__a, __b), (__m256h){ 0 }); }
__NPKCEE_FP16VL __m128h _mm_mask_mul_ph(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { return (__m128h)__builtin_npkcee_pick(__u, (__m128h)_mm_mul_ph(__a, __b), (__m128h)__w); }
__NPKCEE_FP16VL __m128h _mm_maskz_mul_ph(__mmask8 __u, __m128h __a, __m128h __b) { return (__m128h)__builtin_npkcee_pick(__u, (__m128h)_mm_mul_ph(__a, __b), (__m128h){ 0 }); }
#define _mm512_mul_round_ph(__a, __b, __n) __NPKCEE_2N(__m512h, "vmulph %R[n]", (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mask_mul_round_ph(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512h, "vmulph %R[n]", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_maskz_mul_round_ph(__u, __a, __b, __n) __NPKCEE_2NZ(__m512h, "vmulph %R[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
__NPKCEE_FP16 __m512h _mm512_div_ph(__m512h __a, __m512h __b) { return __a / __b; }
__NPKCEE_FP16VL __m256h _mm256_div_ph(__m256h __a, __m256h __b) { return __a / __b; }
__NPKCEE_FP16VL __m128h _mm_div_ph(__m128h __a, __m128h __b) { return __a / __b; }
__NPKCEE_FP16 __m512h _mm512_mask_div_ph(__m512h __w, __mmask32 __u, __m512h __a, __m512h __b) { return (__m512h)__builtin_npkcee_pick(__u, (__m512h)_mm512_div_ph(__a, __b), (__m512h)__w); }
__NPKCEE_FP16 __m512h _mm512_maskz_div_ph(__mmask32 __u, __m512h __a, __m512h __b) { return (__m512h)__builtin_npkcee_pick(__u, (__m512h)_mm512_div_ph(__a, __b), (__m512h){ 0 }); }
__NPKCEE_FP16VL __m256h _mm256_mask_div_ph(__m256h __w, __mmask16 __u, __m256h __a, __m256h __b) { return (__m256h)__builtin_npkcee_pick(__u, (__m256h)_mm256_div_ph(__a, __b), (__m256h)__w); }
__NPKCEE_FP16VL __m256h _mm256_maskz_div_ph(__mmask16 __u, __m256h __a, __m256h __b) { return (__m256h)__builtin_npkcee_pick(__u, (__m256h)_mm256_div_ph(__a, __b), (__m256h){ 0 }); }
__NPKCEE_FP16VL __m128h _mm_mask_div_ph(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { return (__m128h)__builtin_npkcee_pick(__u, (__m128h)_mm_div_ph(__a, __b), (__m128h)__w); }
__NPKCEE_FP16VL __m128h _mm_maskz_div_ph(__mmask8 __u, __m128h __a, __m128h __b) { return (__m128h)__builtin_npkcee_pick(__u, (__m128h)_mm_div_ph(__a, __b), (__m128h){ 0 }); }
#define _mm512_div_round_ph(__a, __b, __n) __NPKCEE_2N(__m512h, "vdivph %R[n]", (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mask_div_round_ph(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512h, "vdivph %R[n]", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_maskz_div_round_ph(__u, __a, __b, __n) __NPKCEE_2NZ(__m512h, "vdivph %R[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
__NPKCEE_FP16 __m512h _mm512_max_ph(__m512h __a, __m512h __b) { __NPKCEE_2(__m512h, "vmaxph ") }
__NPKCEE_FP16 __m512h _mm512_mask_max_ph(__m512h __w, __mmask32 __u, __m512h __a, __m512h __b) { __NPKCEE_2M("vmaxph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_max_ph(__mmask32 __u, __m512h __a, __m512h __b) { __NPKCEE_2Z(__m512h, "vmaxph ") }
__NPKCEE_FP16VL __m256h _mm256_max_ph(__m256h __a, __m256h __b) { __NPKCEE_2(__m256h, "vmaxph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_max_ph(__m256h __w, __mmask16 __u, __m256h __a, __m256h __b) { __NPKCEE_2M("vmaxph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_max_ph(__mmask16 __u, __m256h __a, __m256h __b) { __NPKCEE_2Z(__m256h, "vmaxph ") }
__NPKCEE_FP16VL __m128h _mm_max_ph(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vmaxph ") }
__NPKCEE_FP16VL __m128h _mm_mask_max_ph(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vmaxph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_max_ph(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vmaxph ") }
#define _mm512_max_round_ph(__a, __b, __n) __NPKCEE_2N(__m512h, "vmaxph %r[n]", (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mask_max_round_ph(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512h, "vmaxph %r[n]", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_maskz_max_round_ph(__u, __a, __b, __n) __NPKCEE_2NZ(__m512h, "vmaxph %r[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
__NPKCEE_FP16 __m512h _mm512_min_ph(__m512h __a, __m512h __b) { __NPKCEE_2(__m512h, "vminph ") }
__NPKCEE_FP16 __m512h _mm512_mask_min_ph(__m512h __w, __mmask32 __u, __m512h __a, __m512h __b) { __NPKCEE_2M("vminph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_min_ph(__mmask32 __u, __m512h __a, __m512h __b) { __NPKCEE_2Z(__m512h, "vminph ") }
__NPKCEE_FP16VL __m256h _mm256_min_ph(__m256h __a, __m256h __b) { __NPKCEE_2(__m256h, "vminph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_min_ph(__m256h __w, __mmask16 __u, __m256h __a, __m256h __b) { __NPKCEE_2M("vminph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_min_ph(__mmask16 __u, __m256h __a, __m256h __b) { __NPKCEE_2Z(__m256h, "vminph ") }
__NPKCEE_FP16VL __m128h _mm_min_ph(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vminph ") }
__NPKCEE_FP16VL __m128h _mm_mask_min_ph(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vminph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_min_ph(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vminph ") }
#define _mm512_min_round_ph(__a, __b, __n) __NPKCEE_2N(__m512h, "vminph %r[n]", (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mask_min_round_ph(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512h, "vminph %r[n]", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_maskz_min_round_ph(__u, __a, __b, __n) __NPKCEE_2NZ(__m512h, "vminph %r[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
__NPKCEE_FP16 __m512h _mm512_sqrt_ph(__m512h __a) { __NPKCEE_1(__m512h, "vsqrtph ") }
__NPKCEE_FP16 __m512h _mm512_mask_sqrt_ph(__m512h __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vsqrtph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_sqrt_ph(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m512h, "vsqrtph ") }
__NPKCEE_FP16VL __m256h _mm256_sqrt_ph(__m256h __a) { __NPKCEE_1(__m256h, "vsqrtph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_sqrt_ph(__m256h __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vsqrtph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_sqrt_ph(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m256h, "vsqrtph ") }
__NPKCEE_FP16VL __m128h _mm_sqrt_ph(__m128h __a) { __NPKCEE_1(__m128h, "vsqrtph ") }
__NPKCEE_FP16VL __m128h _mm_mask_sqrt_ph(__m128h __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vsqrtph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_sqrt_ph(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128h, "vsqrtph ") }
#define _mm512_sqrt_round_ph(__a, __n) __NPKCEE_1N(__m512h, "vsqrtph %R[n]", (__m512h)(__a), (__n))
#define _mm512_mask_sqrt_round_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m512h, "vsqrtph %R[n]", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm512_maskz_sqrt_round_ph(__u, __a, __n) __NPKCEE_1NZ(__m512h, "vsqrtph %R[n]", (__mmask32)(__u), (__m512h)(__a), (__n))
__NPKCEE_FP16 __m512h _mm512_scalef_ph(__m512h __a, __m512h __b) { __NPKCEE_2(__m512h, "vscalefph ") }
__NPKCEE_FP16 __m512h _mm512_mask_scalef_ph(__m512h __w, __mmask32 __u, __m512h __a, __m512h __b) { __NPKCEE_2M("vscalefph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_scalef_ph(__mmask32 __u, __m512h __a, __m512h __b) { __NPKCEE_2Z(__m512h, "vscalefph ") }
__NPKCEE_FP16VL __m256h _mm256_scalef_ph(__m256h __a, __m256h __b) { __NPKCEE_2(__m256h, "vscalefph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_scalef_ph(__m256h __w, __mmask16 __u, __m256h __a, __m256h __b) { __NPKCEE_2M("vscalefph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_scalef_ph(__mmask16 __u, __m256h __a, __m256h __b) { __NPKCEE_2Z(__m256h, "vscalefph ") }
__NPKCEE_FP16VL __m128h _mm_scalef_ph(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vscalefph ") }
__NPKCEE_FP16VL __m128h _mm_mask_scalef_ph(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vscalefph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_scalef_ph(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vscalefph ") }
#define _mm512_scalef_round_ph(__a, __b, __n) __NPKCEE_2N(__m512h, "vscalefph %R[n]", (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mask_scalef_round_ph(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512h, "vscalefph %R[n]", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_maskz_scalef_round_ph(__u, __a, __b, __n) __NPKCEE_2NZ(__m512h, "vscalefph %R[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
__NPKCEE_FP16 __m512h _mm512_getexp_ph(__m512h __a) { __NPKCEE_1(__m512h, "vgetexpph ") }
__NPKCEE_FP16 __m512h _mm512_mask_getexp_ph(__m512h __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vgetexpph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_getexp_ph(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m512h, "vgetexpph ") }
__NPKCEE_FP16VL __m256h _mm256_getexp_ph(__m256h __a) { __NPKCEE_1(__m256h, "vgetexpph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_getexp_ph(__m256h __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vgetexpph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_getexp_ph(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m256h, "vgetexpph ") }
__NPKCEE_FP16VL __m128h _mm_getexp_ph(__m128h __a) { __NPKCEE_1(__m128h, "vgetexpph ") }
__NPKCEE_FP16VL __m128h _mm_mask_getexp_ph(__m128h __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vgetexpph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_getexp_ph(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128h, "vgetexpph ") }
#define _mm512_getexp_round_ph(__a, __n) __NPKCEE_1N(__m512h, "vgetexpph %r[n]", (__m512h)(__a), (__n))
#define _mm512_mask_getexp_round_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m512h, "vgetexpph %r[n]", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm512_maskz_getexp_round_ph(__u, __a, __n) __NPKCEE_1NZ(__m512h, "vgetexpph %r[n]", (__mmask32)(__u), (__m512h)(__a), (__n))
__NPKCEE_FP16 __m512h _mm512_abs_ph(__m512h __a) { return (__m512h)((__m512i)__a & 0x7fff7fff7fff7fffLL); }
__NPKCEE_FP16VL __m256h _mm256_abs_ph(__m256h __a) { return (__m256h)((__m256i)__a & 0x7fff7fff7fff7fffLL); }
__NPKCEE_FP16VL __m128h _mm_abs_ph(__m128h __a) { return (__m128h)((__m128i)__a & 0x7fff7fff7fff7fffLL); }
__NPKCEE_FP16 __m512h _mm512_rcp_ph(__m512h __a) { __NPKCEE_1(__m512h, "vrcpph ") }
__NPKCEE_FP16 __m512h _mm512_mask_rcp_ph(__m512h __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vrcpph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_rcp_ph(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m512h, "vrcpph ") }
__NPKCEE_FP16VL __m256h _mm256_rcp_ph(__m256h __a) { __NPKCEE_1(__m256h, "vrcpph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_rcp_ph(__m256h __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vrcpph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_rcp_ph(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m256h, "vrcpph ") }
__NPKCEE_FP16VL __m128h _mm_rcp_ph(__m128h __a) { __NPKCEE_1(__m128h, "vrcpph ") }
__NPKCEE_FP16VL __m128h _mm_mask_rcp_ph(__m128h __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vrcpph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_rcp_ph(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128h, "vrcpph ") }
__NPKCEE_FP16 __m512h _mm512_rsqrt_ph(__m512h __a) { __NPKCEE_1(__m512h, "vrsqrtph ") }
__NPKCEE_FP16 __m512h _mm512_mask_rsqrt_ph(__m512h __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vrsqrtph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_rsqrt_ph(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m512h, "vrsqrtph ") }
__NPKCEE_FP16VL __m256h _mm256_rsqrt_ph(__m256h __a) { __NPKCEE_1(__m256h, "vrsqrtph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_rsqrt_ph(__m256h __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vrsqrtph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_rsqrt_ph(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m256h, "vrsqrtph ") }
__NPKCEE_FP16VL __m128h _mm_rsqrt_ph(__m128h __a) { __NPKCEE_1(__m128h, "vrsqrtph ") }
__NPKCEE_FP16VL __m128h _mm_mask_rsqrt_ph(__m128h __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vrsqrtph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_rsqrt_ph(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128h, "vrsqrtph ") }
#define _mm512_roundscale_ph(__a, __n) __NPKCEE_1N(__m512h, "vrndscaleph %[n], ", (__m512h)(__a), (__n))
#define _mm512_mask_roundscale_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m512h, "vrndscaleph %[n], ", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm512_maskz_roundscale_ph(__u, __a, __n) __NPKCEE_1NZ(__m512h, "vrndscaleph %[n], ", (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm256_roundscale_ph(__a, __n) __NPKCEE_1N(__m256h, "vrndscaleph %[n], ", (__m256h)(__a), (__n))
#define _mm256_mask_roundscale_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m256h, "vrndscaleph %[n], ", (__m256h)(__w), (__mmask16)(__u), (__m256h)(__a), (__n))
#define _mm256_maskz_roundscale_ph(__u, __a, __n) __NPKCEE_1NZ(__m256h, "vrndscaleph %[n], ", (__mmask16)(__u), (__m256h)(__a), (__n))
#define _mm_roundscale_ph(__a, __n) __NPKCEE_1N(__m128h, "vrndscaleph %[n], ", (__m128h)(__a), (__n))
#define _mm_mask_roundscale_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m128h, "vrndscaleph %[n], ", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__n))
#define _mm_maskz_roundscale_ph(__u, __a, __n) __NPKCEE_1NZ(__m128h, "vrndscaleph %[n], ", (__mmask8)(__u), (__m128h)(__a), (__n))
#define _mm512_roundscale_round_ph(__a, __m, __n) __NPKCEE_1NN(__m512h, "vrndscaleph %[i], %r[n]", (__m512h)(__a), (__m), (__n))
#define _mm512_mask_roundscale_round_ph(__w, __u, __a, __m, __n) __NPKCEE_1NNM(__m512h, "vrndscaleph %[i], %r[n]", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__m), (__n))
#define _mm512_maskz_roundscale_round_ph(__u, __a, __m, __n) __NPKCEE_1NNZ(__m512h, "vrndscaleph %[i], %r[n]", (__mmask32)(__u), (__m512h)(__a), (__m), (__n))
#define _mm512_getmant_ph(__a, __m, __s) __NPKCEE_1N(__m512h, "vgetmantph %[n], ", (__m512h)(__a), ((__s) << 2 | (__m)))
#define _mm512_mask_getmant_ph(__w, __u, __a, __m, __s) __NPKCEE_1NM(__m512h, "vgetmantph %[n], ", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), ((__s) << 2 | (__m)))
#define _mm512_maskz_getmant_ph(__u, __a, __m, __s) __NPKCEE_1NZ(__m512h, "vgetmantph %[n], ", (__mmask32)(__u), (__m512h)(__a), ((__s) << 2 | (__m)))
#define _mm512_getmant_round_ph(__a, __m, __s, __n) __NPKCEE_1NN(__m512h, "vgetmantph %[i], %r[n]", (__m512h)(__a), ((__s) << 2 | (__m)), (__n))
#define _mm512_mask_getmant_round_ph(__w, __u, __a, __m, __s, __n) __NPKCEE_1NNM(__m512h, "vgetmantph %[i], %r[n]", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), ((__s) << 2 | (__m)), (__n))
#define _mm512_maskz_getmant_round_ph(__u, __a, __m, __s, __n) __NPKCEE_1NNZ(__m512h, "vgetmantph %[i], %r[n]", (__mmask32)(__u), (__m512h)(__a), ((__s) << 2 | (__m)), (__n))
#define _mm256_getmant_ph(__a, __m, __s) __NPKCEE_1N(__m256h, "vgetmantph %[n], ", (__m256h)(__a), ((__s) << 2 | (__m)))
#define _mm256_mask_getmant_ph(__w, __u, __a, __m, __s) __NPKCEE_1NM(__m256h, "vgetmantph %[n], ", (__m256h)(__w), (__mmask16)(__u), (__m256h)(__a), ((__s) << 2 | (__m)))
#define _mm256_maskz_getmant_ph(__u, __a, __m, __s) __NPKCEE_1NZ(__m256h, "vgetmantph %[n], ", (__mmask16)(__u), (__m256h)(__a), ((__s) << 2 | (__m)))
#define _mm_getmant_ph(__a, __m, __s) __NPKCEE_1N(__m128h, "vgetmantph %[n], ", (__m128h)(__a), ((__s) << 2 | (__m)))
#define _mm_mask_getmant_ph(__w, __u, __a, __m, __s) __NPKCEE_1NM(__m128h, "vgetmantph %[n], ", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), ((__s) << 2 | (__m)))
#define _mm_maskz_getmant_ph(__u, __a, __m, __s) __NPKCEE_1NZ(__m128h, "vgetmantph %[n], ", (__mmask8)(__u), (__m128h)(__a), ((__s) << 2 | (__m)))
__NPKCEE_FP16 __m512h _mm512_fmadd_ph(__m512h __a, __m512h __b, __m512h __c) { __NPKCEE_D("vfmadd213ph ") }
__NPKCEE_FP16 __m512h _mm512_mask_fmadd_ph(__m512h __a, __mmask32 __u, __m512h __b, __m512h __c) { __NPKCEE_DM("vfmadd213ph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_fmadd_ph(__mmask32 __u, __m512h __a, __m512h __b, __m512h __c) { __NPKCEE_DZ("vfmadd213ph ") }
__NPKCEE_FP16 __m512h _mm512_mask3_fmadd_ph(__m512h __a, __m512h __b, __m512h __c, __mmask32 __u) { __NPKCEE_D3("vfmadd231ph ") }
__NPKCEE_FP16VL __m256h _mm256_fmadd_ph(__m256h __a, __m256h __b, __m256h __c) { __NPKCEE_D("vfmadd213ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_fmadd_ph(__m256h __a, __mmask16 __u, __m256h __b, __m256h __c) { __NPKCEE_DM("vfmadd213ph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_fmadd_ph(__mmask16 __u, __m256h __a, __m256h __b, __m256h __c) { __NPKCEE_DZ("vfmadd213ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask3_fmadd_ph(__m256h __a, __m256h __b, __m256h __c, __mmask16 __u) { __NPKCEE_D3("vfmadd231ph ") }
__NPKCEE_FP16VL __m128h _mm_fmadd_ph(__m128h __a, __m128h __b, __m128h __c) { __NPKCEE_D("vfmadd213ph ") }
__NPKCEE_FP16VL __m128h _mm_mask_fmadd_ph(__m128h __a, __mmask8 __u, __m128h __b, __m128h __c) { __NPKCEE_DM("vfmadd213ph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_fmadd_ph(__mmask8 __u, __m128h __a, __m128h __b, __m128h __c) { __NPKCEE_DZ("vfmadd213ph ") }
__NPKCEE_FP16VL __m128h _mm_mask3_fmadd_ph(__m128h __a, __m128h __b, __m128h __c, __mmask8 __u) { __NPKCEE_D3("vfmadd231ph ") }
#define _mm512_fmadd_round_ph(__a, __b, __c, __n) __NPKCEE_DN(__m512h, "vfmadd213ph %R[n]", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask_fmadd_round_ph(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512h, "vfmadd213ph %R[n]", (__m512h)(__a), (__mmask32)(__u), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_maskz_fmadd_round_ph(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512h, "vfmadd213ph %R[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask3_fmadd_round_ph(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512h, "vfmadd231ph %R[n]", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__mmask32)(__u), (__n))
__NPKCEE_FP16 __m512h _mm512_fmsub_ph(__m512h __a, __m512h __b, __m512h __c) { __NPKCEE_D("vfmsub213ph ") }
__NPKCEE_FP16 __m512h _mm512_mask_fmsub_ph(__m512h __a, __mmask32 __u, __m512h __b, __m512h __c) { __NPKCEE_DM("vfmsub213ph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_fmsub_ph(__mmask32 __u, __m512h __a, __m512h __b, __m512h __c) { __NPKCEE_DZ("vfmsub213ph ") }
__NPKCEE_FP16 __m512h _mm512_mask3_fmsub_ph(__m512h __a, __m512h __b, __m512h __c, __mmask32 __u) { __NPKCEE_D3("vfmsub231ph ") }
__NPKCEE_FP16VL __m256h _mm256_fmsub_ph(__m256h __a, __m256h __b, __m256h __c) { __NPKCEE_D("vfmsub213ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_fmsub_ph(__m256h __a, __mmask16 __u, __m256h __b, __m256h __c) { __NPKCEE_DM("vfmsub213ph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_fmsub_ph(__mmask16 __u, __m256h __a, __m256h __b, __m256h __c) { __NPKCEE_DZ("vfmsub213ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask3_fmsub_ph(__m256h __a, __m256h __b, __m256h __c, __mmask16 __u) { __NPKCEE_D3("vfmsub231ph ") }
__NPKCEE_FP16VL __m128h _mm_fmsub_ph(__m128h __a, __m128h __b, __m128h __c) { __NPKCEE_D("vfmsub213ph ") }
__NPKCEE_FP16VL __m128h _mm_mask_fmsub_ph(__m128h __a, __mmask8 __u, __m128h __b, __m128h __c) { __NPKCEE_DM("vfmsub213ph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_fmsub_ph(__mmask8 __u, __m128h __a, __m128h __b, __m128h __c) { __NPKCEE_DZ("vfmsub213ph ") }
__NPKCEE_FP16VL __m128h _mm_mask3_fmsub_ph(__m128h __a, __m128h __b, __m128h __c, __mmask8 __u) { __NPKCEE_D3("vfmsub231ph ") }
#define _mm512_fmsub_round_ph(__a, __b, __c, __n) __NPKCEE_DN(__m512h, "vfmsub213ph %R[n]", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask_fmsub_round_ph(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512h, "vfmsub213ph %R[n]", (__m512h)(__a), (__mmask32)(__u), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_maskz_fmsub_round_ph(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512h, "vfmsub213ph %R[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask3_fmsub_round_ph(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512h, "vfmsub231ph %R[n]", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__mmask32)(__u), (__n))
__NPKCEE_FP16 __m512h _mm512_fnmadd_ph(__m512h __a, __m512h __b, __m512h __c) { __NPKCEE_D("vfnmadd213ph ") }
__NPKCEE_FP16 __m512h _mm512_mask_fnmadd_ph(__m512h __a, __mmask32 __u, __m512h __b, __m512h __c) { __NPKCEE_DM("vfnmadd213ph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_fnmadd_ph(__mmask32 __u, __m512h __a, __m512h __b, __m512h __c) { __NPKCEE_DZ("vfnmadd213ph ") }
__NPKCEE_FP16 __m512h _mm512_mask3_fnmadd_ph(__m512h __a, __m512h __b, __m512h __c, __mmask32 __u) { __NPKCEE_D3("vfnmadd231ph ") }
__NPKCEE_FP16VL __m256h _mm256_fnmadd_ph(__m256h __a, __m256h __b, __m256h __c) { __NPKCEE_D("vfnmadd213ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_fnmadd_ph(__m256h __a, __mmask16 __u, __m256h __b, __m256h __c) { __NPKCEE_DM("vfnmadd213ph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_fnmadd_ph(__mmask16 __u, __m256h __a, __m256h __b, __m256h __c) { __NPKCEE_DZ("vfnmadd213ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask3_fnmadd_ph(__m256h __a, __m256h __b, __m256h __c, __mmask16 __u) { __NPKCEE_D3("vfnmadd231ph ") }
__NPKCEE_FP16VL __m128h _mm_fnmadd_ph(__m128h __a, __m128h __b, __m128h __c) { __NPKCEE_D("vfnmadd213ph ") }
__NPKCEE_FP16VL __m128h _mm_mask_fnmadd_ph(__m128h __a, __mmask8 __u, __m128h __b, __m128h __c) { __NPKCEE_DM("vfnmadd213ph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_fnmadd_ph(__mmask8 __u, __m128h __a, __m128h __b, __m128h __c) { __NPKCEE_DZ("vfnmadd213ph ") }
__NPKCEE_FP16VL __m128h _mm_mask3_fnmadd_ph(__m128h __a, __m128h __b, __m128h __c, __mmask8 __u) { __NPKCEE_D3("vfnmadd231ph ") }
#define _mm512_fnmadd_round_ph(__a, __b, __c, __n) __NPKCEE_DN(__m512h, "vfnmadd213ph %R[n]", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask_fnmadd_round_ph(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512h, "vfnmadd213ph %R[n]", (__m512h)(__a), (__mmask32)(__u), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_maskz_fnmadd_round_ph(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512h, "vfnmadd213ph %R[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask3_fnmadd_round_ph(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512h, "vfnmadd231ph %R[n]", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__mmask32)(__u), (__n))
__NPKCEE_FP16 __m512h _mm512_fnmsub_ph(__m512h __a, __m512h __b, __m512h __c) { __NPKCEE_D("vfnmsub213ph ") }
__NPKCEE_FP16 __m512h _mm512_mask_fnmsub_ph(__m512h __a, __mmask32 __u, __m512h __b, __m512h __c) { __NPKCEE_DM("vfnmsub213ph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_fnmsub_ph(__mmask32 __u, __m512h __a, __m512h __b, __m512h __c) { __NPKCEE_DZ("vfnmsub213ph ") }
__NPKCEE_FP16 __m512h _mm512_mask3_fnmsub_ph(__m512h __a, __m512h __b, __m512h __c, __mmask32 __u) { __NPKCEE_D3("vfnmsub231ph ") }
__NPKCEE_FP16VL __m256h _mm256_fnmsub_ph(__m256h __a, __m256h __b, __m256h __c) { __NPKCEE_D("vfnmsub213ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_fnmsub_ph(__m256h __a, __mmask16 __u, __m256h __b, __m256h __c) { __NPKCEE_DM("vfnmsub213ph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_fnmsub_ph(__mmask16 __u, __m256h __a, __m256h __b, __m256h __c) { __NPKCEE_DZ("vfnmsub213ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask3_fnmsub_ph(__m256h __a, __m256h __b, __m256h __c, __mmask16 __u) { __NPKCEE_D3("vfnmsub231ph ") }
__NPKCEE_FP16VL __m128h _mm_fnmsub_ph(__m128h __a, __m128h __b, __m128h __c) { __NPKCEE_D("vfnmsub213ph ") }
__NPKCEE_FP16VL __m128h _mm_mask_fnmsub_ph(__m128h __a, __mmask8 __u, __m128h __b, __m128h __c) { __NPKCEE_DM("vfnmsub213ph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_fnmsub_ph(__mmask8 __u, __m128h __a, __m128h __b, __m128h __c) { __NPKCEE_DZ("vfnmsub213ph ") }
__NPKCEE_FP16VL __m128h _mm_mask3_fnmsub_ph(__m128h __a, __m128h __b, __m128h __c, __mmask8 __u) { __NPKCEE_D3("vfnmsub231ph ") }
#define _mm512_fnmsub_round_ph(__a, __b, __c, __n) __NPKCEE_DN(__m512h, "vfnmsub213ph %R[n]", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask_fnmsub_round_ph(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512h, "vfnmsub213ph %R[n]", (__m512h)(__a), (__mmask32)(__u), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_maskz_fnmsub_round_ph(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512h, "vfnmsub213ph %R[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask3_fnmsub_round_ph(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512h, "vfnmsub231ph %R[n]", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__mmask32)(__u), (__n))
__NPKCEE_FP16 __m512h _mm512_fmaddsub_ph(__m512h __a, __m512h __b, __m512h __c) { __NPKCEE_D("vfmaddsub213ph ") }
__NPKCEE_FP16 __m512h _mm512_mask_fmaddsub_ph(__m512h __a, __mmask32 __u, __m512h __b, __m512h __c) { __NPKCEE_DM("vfmaddsub213ph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_fmaddsub_ph(__mmask32 __u, __m512h __a, __m512h __b, __m512h __c) { __NPKCEE_DZ("vfmaddsub213ph ") }
__NPKCEE_FP16 __m512h _mm512_mask3_fmaddsub_ph(__m512h __a, __m512h __b, __m512h __c, __mmask32 __u) { __NPKCEE_D3("vfmaddsub231ph ") }
__NPKCEE_FP16VL __m256h _mm256_fmaddsub_ph(__m256h __a, __m256h __b, __m256h __c) { __NPKCEE_D("vfmaddsub213ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_fmaddsub_ph(__m256h __a, __mmask16 __u, __m256h __b, __m256h __c) { __NPKCEE_DM("vfmaddsub213ph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_fmaddsub_ph(__mmask16 __u, __m256h __a, __m256h __b, __m256h __c) { __NPKCEE_DZ("vfmaddsub213ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask3_fmaddsub_ph(__m256h __a, __m256h __b, __m256h __c, __mmask16 __u) { __NPKCEE_D3("vfmaddsub231ph ") }
__NPKCEE_FP16VL __m128h _mm_fmaddsub_ph(__m128h __a, __m128h __b, __m128h __c) { __NPKCEE_D("vfmaddsub213ph ") }
__NPKCEE_FP16VL __m128h _mm_mask_fmaddsub_ph(__m128h __a, __mmask8 __u, __m128h __b, __m128h __c) { __NPKCEE_DM("vfmaddsub213ph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_fmaddsub_ph(__mmask8 __u, __m128h __a, __m128h __b, __m128h __c) { __NPKCEE_DZ("vfmaddsub213ph ") }
__NPKCEE_FP16VL __m128h _mm_mask3_fmaddsub_ph(__m128h __a, __m128h __b, __m128h __c, __mmask8 __u) { __NPKCEE_D3("vfmaddsub231ph ") }
#define _mm512_fmaddsub_round_ph(__a, __b, __c, __n) __NPKCEE_DN(__m512h, "vfmaddsub213ph %R[n]", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask_fmaddsub_round_ph(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512h, "vfmaddsub213ph %R[n]", (__m512h)(__a), (__mmask32)(__u), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_maskz_fmaddsub_round_ph(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512h, "vfmaddsub213ph %R[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask3_fmaddsub_round_ph(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512h, "vfmaddsub231ph %R[n]", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__mmask32)(__u), (__n))
__NPKCEE_FP16 __m512h _mm512_fmsubadd_ph(__m512h __a, __m512h __b, __m512h __c) { __NPKCEE_D("vfmsubadd213ph ") }
__NPKCEE_FP16 __m512h _mm512_mask_fmsubadd_ph(__m512h __a, __mmask32 __u, __m512h __b, __m512h __c) { __NPKCEE_DM("vfmsubadd213ph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_fmsubadd_ph(__mmask32 __u, __m512h __a, __m512h __b, __m512h __c) { __NPKCEE_DZ("vfmsubadd213ph ") }
__NPKCEE_FP16 __m512h _mm512_mask3_fmsubadd_ph(__m512h __a, __m512h __b, __m512h __c, __mmask32 __u) { __NPKCEE_D3("vfmsubadd231ph ") }
__NPKCEE_FP16VL __m256h _mm256_fmsubadd_ph(__m256h __a, __m256h __b, __m256h __c) { __NPKCEE_D("vfmsubadd213ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_fmsubadd_ph(__m256h __a, __mmask16 __u, __m256h __b, __m256h __c) { __NPKCEE_DM("vfmsubadd213ph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_fmsubadd_ph(__mmask16 __u, __m256h __a, __m256h __b, __m256h __c) { __NPKCEE_DZ("vfmsubadd213ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask3_fmsubadd_ph(__m256h __a, __m256h __b, __m256h __c, __mmask16 __u) { __NPKCEE_D3("vfmsubadd231ph ") }
__NPKCEE_FP16VL __m128h _mm_fmsubadd_ph(__m128h __a, __m128h __b, __m128h __c) { __NPKCEE_D("vfmsubadd213ph ") }
__NPKCEE_FP16VL __m128h _mm_mask_fmsubadd_ph(__m128h __a, __mmask8 __u, __m128h __b, __m128h __c) { __NPKCEE_DM("vfmsubadd213ph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_fmsubadd_ph(__mmask8 __u, __m128h __a, __m128h __b, __m128h __c) { __NPKCEE_DZ("vfmsubadd213ph ") }
__NPKCEE_FP16VL __m128h _mm_mask3_fmsubadd_ph(__m128h __a, __m128h __b, __m128h __c, __mmask8 __u) { __NPKCEE_D3("vfmsubadd231ph ") }
#define _mm512_fmsubadd_round_ph(__a, __b, __c, __n) __NPKCEE_DN(__m512h, "vfmsubadd213ph %R[n]", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask_fmsubadd_round_ph(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512h, "vfmsubadd213ph %R[n]", (__m512h)(__a), (__mmask32)(__u), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_maskz_fmsubadd_round_ph(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512h, "vfmsubadd213ph %R[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask3_fmsubadd_round_ph(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512h, "vfmsubadd231ph %R[n]", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__mmask32)(__u), (__n))
#define _mm512_reduce_ph(__a, __n) __NPKCEE_1N(__m512h, "vreduceph %[n], ", (__m512h)(__a), (__n))
#define _mm512_mask_reduce_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m512h, "vreduceph %[n], ", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm512_maskz_reduce_ph(__u, __a, __n) __NPKCEE_1NZ(__m512h, "vreduceph %[n], ", (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm256_reduce_ph(__a, __n) __NPKCEE_1N(__m256h, "vreduceph %[n], ", (__m256h)(__a), (__n))
#define _mm256_mask_reduce_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m256h, "vreduceph %[n], ", (__m256h)(__w), (__mmask16)(__u), (__m256h)(__a), (__n))
#define _mm256_maskz_reduce_ph(__u, __a, __n) __NPKCEE_1NZ(__m256h, "vreduceph %[n], ", (__mmask16)(__u), (__m256h)(__a), (__n))
#define _mm_reduce_ph(__a, __n) __NPKCEE_1N(__m128h, "vreduceph %[n], ", (__m128h)(__a), (__n))
#define _mm_mask_reduce_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m128h, "vreduceph %[n], ", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__n))
#define _mm_maskz_reduce_ph(__u, __a, __n) __NPKCEE_1NZ(__m128h, "vreduceph %[n], ", (__mmask8)(__u), (__m128h)(__a), (__n))
#define _mm512_reduce_round_ph(__a, __m, __n) __NPKCEE_1NN(__m512h, "vreduceph %[i], %r[n]", (__m512h)(__a), (__m), (__n))
#define _mm512_mask_reduce_round_ph(__w, __u, __a, __m, __n) __NPKCEE_1NNM(__m512h, "vreduceph %[i], %r[n]", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__m), (__n))
#define _mm512_maskz_reduce_round_ph(__u, __a, __m, __n) __NPKCEE_1NNZ(__m512h, "vreduceph %[i], %r[n]", (__mmask32)(__u), (__m512h)(__a), (__m), (__n))

// --- one number at a time -----------------------------------------------------------------------------------------
__NPKCEE_FP16 __m128h _mm_add_sh(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vaddsh ") }
__NPKCEE_FP16 __m128h _mm_mask_add_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vaddsh ") }
__NPKCEE_FP16 __m128h _mm_maskz_add_sh(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vaddsh ") }
#define _mm_add_round_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vaddsh %R[n]", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_add_round_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vaddsh %R[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_add_round_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vaddsh %R[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
__NPKCEE_FP16 __m128h _mm_sub_sh(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vsubsh ") }
__NPKCEE_FP16 __m128h _mm_mask_sub_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vsubsh ") }
__NPKCEE_FP16 __m128h _mm_maskz_sub_sh(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vsubsh ") }
#define _mm_sub_round_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vsubsh %R[n]", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_sub_round_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vsubsh %R[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_sub_round_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vsubsh %R[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
__NPKCEE_FP16 __m128h _mm_mul_sh(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vmulsh ") }
__NPKCEE_FP16 __m128h _mm_mask_mul_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vmulsh ") }
__NPKCEE_FP16 __m128h _mm_maskz_mul_sh(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vmulsh ") }
#define _mm_mul_round_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vmulsh %R[n]", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_mul_round_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vmulsh %R[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_mul_round_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vmulsh %R[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
__NPKCEE_FP16 __m128h _mm_div_sh(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vdivsh ") }
__NPKCEE_FP16 __m128h _mm_mask_div_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vdivsh ") }
__NPKCEE_FP16 __m128h _mm_maskz_div_sh(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vdivsh ") }
#define _mm_div_round_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vdivsh %R[n]", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_div_round_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vdivsh %R[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_div_round_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vdivsh %R[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
__NPKCEE_FP16 __m128h _mm_max_sh(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vmaxsh ") }
__NPKCEE_FP16 __m128h _mm_mask_max_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vmaxsh ") }
__NPKCEE_FP16 __m128h _mm_maskz_max_sh(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vmaxsh ") }
#define _mm_max_round_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vmaxsh %r[n]", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_max_round_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vmaxsh %r[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_max_round_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vmaxsh %r[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
__NPKCEE_FP16 __m128h _mm_min_sh(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vminsh ") }
__NPKCEE_FP16 __m128h _mm_mask_min_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vminsh ") }
__NPKCEE_FP16 __m128h _mm_maskz_min_sh(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vminsh ") }
#define _mm_min_round_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vminsh %r[n]", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_min_round_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vminsh %r[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_min_round_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vminsh %r[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
__NPKCEE_FP16 __m128h _mm_sqrt_sh(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vsqrtsh ") }
__NPKCEE_FP16 __m128h _mm_mask_sqrt_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vsqrtsh ") }
__NPKCEE_FP16 __m128h _mm_maskz_sqrt_sh(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vsqrtsh ") }
#define _mm_sqrt_round_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vsqrtsh %R[n]", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_sqrt_round_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vsqrtsh %R[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_sqrt_round_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vsqrtsh %R[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
__NPKCEE_FP16 __m128h _mm_scalef_sh(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vscalefsh ") }
__NPKCEE_FP16 __m128h _mm_mask_scalef_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vscalefsh ") }
__NPKCEE_FP16 __m128h _mm_maskz_scalef_sh(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vscalefsh ") }
#define _mm_scalef_round_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vscalefsh %R[n]", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_scalef_round_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vscalefsh %R[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_scalef_round_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vscalefsh %R[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
__NPKCEE_FP16 __m128h _mm_getexp_sh(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vgetexpsh ") }
__NPKCEE_FP16 __m128h _mm_mask_getexp_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vgetexpsh ") }
__NPKCEE_FP16 __m128h _mm_maskz_getexp_sh(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vgetexpsh ") }
#define _mm_getexp_round_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vgetexpsh %r[n]", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_getexp_round_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vgetexpsh %r[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_getexp_round_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vgetexpsh %r[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
__NPKCEE_FP16 __m128h _mm_rcp_sh(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vrcpsh ") }
__NPKCEE_FP16 __m128h _mm_mask_rcp_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vrcpsh ") }
__NPKCEE_FP16 __m128h _mm_maskz_rcp_sh(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vrcpsh ") }
__NPKCEE_FP16 __m128h _mm_rsqrt_sh(__m128h __a, __m128h __b) { __NPKCEE_2(__m128h, "vrsqrtsh ") }
__NPKCEE_FP16 __m128h _mm_mask_rsqrt_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vrsqrtsh ") }
__NPKCEE_FP16 __m128h _mm_maskz_rsqrt_sh(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vrsqrtsh ") }
#define _mm_roundscale_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vrndscalesh %[n], ", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_roundscale_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vrndscalesh %[n], ", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_roundscale_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vrndscalesh %[n], ", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_roundscale_round_sh(__a, __b, __m, __n) __NPKCEE_2NN(__m128h, "vrndscalesh %[i], %r[n]", (__m128h)(__a), (__m128h)(__b), (__m), (__n))
#define _mm_mask_roundscale_round_sh(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m128h, "vrndscalesh %[i], %r[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m), (__n))
#define _mm_maskz_roundscale_round_sh(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m128h, "vrndscalesh %[i], %r[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m), (__n))
#define _mm_getmant_sh(__a, __b, __m, __s) __NPKCEE_2NN(__m128h, "vgetmantsh %[i], %r[n]", (__m128h)(__a), (__m128h)(__b), ((__s) << 2 | (__m)), 4)
#define _mm_mask_getmant_sh(__w, __u, __a, __b, __m, __s) __NPKCEE_2NNM(__m128h, "vgetmantsh %[i], %r[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), ((__s) << 2 | (__m)), 4)
#define _mm_maskz_getmant_sh(__u, __a, __b, __m, __s) __NPKCEE_2NNZ(__m128h, "vgetmantsh %[i], %r[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), ((__s) << 2 | (__m)), 4)
#define _mm_getmant_round_sh(__a, __b, __m, __s, __n) __NPKCEE_2NN(__m128h, "vgetmantsh %[i], %r[n]", (__m128h)(__a), (__m128h)(__b), ((__s) << 2 | (__m)), (__n))
#define _mm_mask_getmant_round_sh(__w, __u, __a, __b, __m, __s, __n) __NPKCEE_2NNM(__m128h, "vgetmantsh %[i], %r[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), ((__s) << 2 | (__m)), (__n))
#define _mm_maskz_getmant_round_sh(__u, __a, __b, __m, __s, __n) __NPKCEE_2NNZ(__m128h, "vgetmantsh %[i], %r[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), ((__s) << 2 | (__m)), (__n))
__NPKCEE_FP16 __m128h _mm_fmadd_sh(__m128h __a, __m128h __b, __m128h __c) { __NPKCEE_D("vfmadd213sh ") }
__NPKCEE_FP16 __m128h _mm_mask_fmadd_sh(__m128h __a, __mmask8 __u, __m128h __b, __m128h __c) { __NPKCEE_DM("vfmadd213sh ") }
__NPKCEE_FP16 __m128h _mm_maskz_fmadd_sh(__mmask8 __u, __m128h __a, __m128h __b, __m128h __c) { __NPKCEE_DZ("vfmadd213sh ") }
__NPKCEE_FP16 __m128h _mm_mask3_fmadd_sh(__m128h __a, __m128h __b, __m128h __c, __mmask8 __u) { __NPKCEE_D3("vfmadd231sh ") }
#define _mm_fmadd_round_sh(__a, __b, __c, __n) __NPKCEE_DN(__m128h, "vfmadd213sh %R[n]", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_mask_fmadd_round_sh(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128h, "vfmadd213sh %R[n]", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_maskz_fmadd_round_sh(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128h, "vfmadd213sh %R[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_mask3_fmadd_round_sh(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m128h, "vfmadd231sh %R[n]", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__mmask8)(__u), (__n))
__NPKCEE_FP16 __m128h _mm_fmsub_sh(__m128h __a, __m128h __b, __m128h __c) { __NPKCEE_D("vfmsub213sh ") }
__NPKCEE_FP16 __m128h _mm_mask_fmsub_sh(__m128h __a, __mmask8 __u, __m128h __b, __m128h __c) { __NPKCEE_DM("vfmsub213sh ") }
__NPKCEE_FP16 __m128h _mm_maskz_fmsub_sh(__mmask8 __u, __m128h __a, __m128h __b, __m128h __c) { __NPKCEE_DZ("vfmsub213sh ") }
__NPKCEE_FP16 __m128h _mm_mask3_fmsub_sh(__m128h __a, __m128h __b, __m128h __c, __mmask8 __u) { __NPKCEE_D3("vfmsub231sh ") }
#define _mm_fmsub_round_sh(__a, __b, __c, __n) __NPKCEE_DN(__m128h, "vfmsub213sh %R[n]", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_mask_fmsub_round_sh(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128h, "vfmsub213sh %R[n]", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_maskz_fmsub_round_sh(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128h, "vfmsub213sh %R[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_mask3_fmsub_round_sh(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m128h, "vfmsub231sh %R[n]", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__mmask8)(__u), (__n))
__NPKCEE_FP16 __m128h _mm_fnmadd_sh(__m128h __a, __m128h __b, __m128h __c) { __NPKCEE_D("vfnmadd213sh ") }
__NPKCEE_FP16 __m128h _mm_mask_fnmadd_sh(__m128h __a, __mmask8 __u, __m128h __b, __m128h __c) { __NPKCEE_DM("vfnmadd213sh ") }
__NPKCEE_FP16 __m128h _mm_maskz_fnmadd_sh(__mmask8 __u, __m128h __a, __m128h __b, __m128h __c) { __NPKCEE_DZ("vfnmadd213sh ") }
__NPKCEE_FP16 __m128h _mm_mask3_fnmadd_sh(__m128h __a, __m128h __b, __m128h __c, __mmask8 __u) { __NPKCEE_D3("vfnmadd231sh ") }
#define _mm_fnmadd_round_sh(__a, __b, __c, __n) __NPKCEE_DN(__m128h, "vfnmadd213sh %R[n]", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_mask_fnmadd_round_sh(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128h, "vfnmadd213sh %R[n]", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_maskz_fnmadd_round_sh(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128h, "vfnmadd213sh %R[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_mask3_fnmadd_round_sh(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m128h, "vfnmadd231sh %R[n]", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__mmask8)(__u), (__n))
__NPKCEE_FP16 __m128h _mm_fnmsub_sh(__m128h __a, __m128h __b, __m128h __c) { __NPKCEE_D("vfnmsub213sh ") }
__NPKCEE_FP16 __m128h _mm_mask_fnmsub_sh(__m128h __a, __mmask8 __u, __m128h __b, __m128h __c) { __NPKCEE_DM("vfnmsub213sh ") }
__NPKCEE_FP16 __m128h _mm_maskz_fnmsub_sh(__mmask8 __u, __m128h __a, __m128h __b, __m128h __c) { __NPKCEE_DZ("vfnmsub213sh ") }
__NPKCEE_FP16 __m128h _mm_mask3_fnmsub_sh(__m128h __a, __m128h __b, __m128h __c, __mmask8 __u) { __NPKCEE_D3("vfnmsub231sh ") }
#define _mm_fnmsub_round_sh(__a, __b, __c, __n) __NPKCEE_DN(__m128h, "vfnmsub213sh %R[n]", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_mask_fnmsub_round_sh(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128h, "vfnmsub213sh %R[n]", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_maskz_fnmsub_round_sh(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128h, "vfnmsub213sh %R[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_mask3_fnmsub_round_sh(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m128h, "vfnmsub231sh %R[n]", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__mmask8)(__u), (__n))
#define _mm_cmp_sh_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vcmpsh %[n], ", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_cmp_sh_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vcmpsh %[n], ", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_cmp_round_sh_mask(__a, __b, __m, __n) __NPKCEE_K2NN(__mmask8, "vcmpsh %[i], %r[n]", (__m128h)(__a), (__m128h)(__b), (__m), (__n))
#define _mm_mask_cmp_round_sh_mask(__u, __a, __b, __m, __n) __NPKCEE_K2NNM(__mmask8, "vcmpsh %[i], %r[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m), (__n))
#define _mm_comi_round_sh(__a, __b, __m, __n) ((int)_mm_cmp_round_sh_mask((__a), (__b), (__m), (__n)))
__NPKCEE_FP16 __m128h _mm_mask_move_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vmovsh ") }
__NPKCEE_FP16 __m128h _mm_maskz_move_sh(__mmask8 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128h, "vmovsh ") }
__NPKCEE_FP16 __m128h _mm_mask_load_sh(__m128h __w, __mmask8 __u, const _Float16 *__p) { typedef _Float16 __t __attribute__((__aligned__(1))); __NPKCEE_LM(__t, "vmovsh ") }
__NPKCEE_FP16 __m128h _mm_maskz_load_sh(__mmask8 __u, const _Float16 *__p) { typedef _Float16 __t __attribute__((__aligned__(1))); __NPKCEE_LZ(__m128h, "vmovsh ", __t) }
__NPKCEE_FP16 void _mm_mask_store_sh(_Float16 *__p, __mmask8 __u, __m128h __a) { typedef _Float16 __t __attribute__((__aligned__(1))); __NPKCEE_SM(__t, "vmovsh ") }
__NPKCEE_FP16 int _mm_cvtsh_i32(__m128h __a) { int __r; __asm__("vcvtsh2si %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvt_roundsh_i32(__a, __n) (__extension__({ int __r; __asm__("vcvtsh2si %R2%1, %0" : "=r"(__r) : "v"((__m128h)(__a)), "i"(__n)); __r; }))
__NPKCEE_FP16 unsigned int _mm_cvtsh_u32(__m128h __a) { unsigned int __r; __asm__("vcvtsh2usi %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvt_roundsh_u32(__a, __n) (__extension__({ unsigned int __r; __asm__("vcvtsh2usi %R2%1, %0" : "=r"(__r) : "v"((__m128h)(__a)), "i"(__n)); __r; }))
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_FP16 long long _mm_cvtsh_i64(__m128h __a) { long long __r; __asm__("vcvtsh2si %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvt_roundsh_i64(__a, __n) (__extension__({ long long __r; __asm__("vcvtsh2si %R2%1, %0" : "=r"(__r) : "v"((__m128h)(__a)), "i"(__n)); __r; }))
__NPKCEE_FP16 unsigned long long _mm_cvtsh_u64(__m128h __a) { unsigned long long __r; __asm__("vcvtsh2usi %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvt_roundsh_u64(__a, __n) (__extension__({ unsigned long long __r; __asm__("vcvtsh2usi %R2%1, %0" : "=r"(__r) : "v"((__m128h)(__a)), "i"(__n)); __r; }))
#endif
__NPKCEE_FP16 int _mm_cvttsh_i32(__m128h __a) { int __r; __asm__("vcvttsh2si %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtt_roundsh_i32(__a, __n) (__extension__({ int __r; __asm__("vcvttsh2si %r2%1, %0" : "=r"(__r) : "v"((__m128h)(__a)), "i"(__n)); __r; }))
__NPKCEE_FP16 unsigned int _mm_cvttsh_u32(__m128h __a) { unsigned int __r; __asm__("vcvttsh2usi %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtt_roundsh_u32(__a, __n) (__extension__({ unsigned int __r; __asm__("vcvttsh2usi %r2%1, %0" : "=r"(__r) : "v"((__m128h)(__a)), "i"(__n)); __r; }))
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_FP16 long long _mm_cvttsh_i64(__m128h __a) { long long __r; __asm__("vcvttsh2si %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtt_roundsh_i64(__a, __n) (__extension__({ long long __r; __asm__("vcvttsh2si %r2%1, %0" : "=r"(__r) : "v"((__m128h)(__a)), "i"(__n)); __r; }))
__NPKCEE_FP16 unsigned long long _mm_cvttsh_u64(__m128h __a) { unsigned long long __r; __asm__("vcvttsh2usi %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtt_roundsh_u64(__a, __n) (__extension__({ unsigned long long __r; __asm__("vcvttsh2usi %r2%1, %0" : "=r"(__r) : "v"((__m128h)(__a)), "i"(__n)); __r; }))
#endif
__NPKCEE_FP16 __m128h _mm_cvti32_sh(__m128h __a, int __b) { __m128h __r; __asm__("vcvtsi2shl %2, %1, %0" : "=v"(__r) : "v"(__a), "r"(__b)); return __r; }
#define _mm_cvt_roundi32_sh(__a, __b, __n) (__extension__({ __m128h __r; __asm__("vcvtsi2shl %2, %R3%1, %0" : "=v"(__r) : "v"((__m128h)(__a)), "r"((int)(__b)), "i"(__n)); __r; }))
__NPKCEE_FP16 __m128h _mm_cvtu32_sh(__m128h __a, unsigned int __b) { __m128h __r; __asm__("vcvtusi2shl %2, %1, %0" : "=v"(__r) : "v"(__a), "r"(__b)); return __r; }
#define _mm_cvt_roundu32_sh(__a, __b, __n) (__extension__({ __m128h __r; __asm__("vcvtusi2shl %2, %R3%1, %0" : "=v"(__r) : "v"((__m128h)(__a)), "r"((unsigned int)(__b)), "i"(__n)); __r; }))
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_FP16 __m128h _mm_cvti64_sh(__m128h __a, long long __b) { __m128h __r; __asm__("vcvtsi2shq %2, %1, %0" : "=v"(__r) : "v"(__a), "r"(__b)); return __r; }
#define _mm_cvt_roundi64_sh(__a, __b, __n) (__extension__({ __m128h __r; __asm__("vcvtsi2shq %2, %R3%1, %0" : "=v"(__r) : "v"((__m128h)(__a)), "r"((long long)(__b)), "i"(__n)); __r; }))
__NPKCEE_FP16 __m128h _mm_cvtu64_sh(__m128h __a, unsigned long long __b) { __m128h __r; __asm__("vcvtusi2shq %2, %1, %0" : "=v"(__r) : "v"(__a), "r"(__b)); return __r; }
#define _mm_cvt_roundu64_sh(__a, __b, __n) (__extension__({ __m128h __r; __asm__("vcvtusi2shq %2, %R3%1, %0" : "=v"(__r) : "v"((__m128h)(__a)), "r"((unsigned long long)(__b)), "i"(__n)); __r; }))
#endif
#define _mm_reduce_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vreducesh %[n], ", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_reduce_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vreducesh %[n], ", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_reduce_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vreducesh %[n], ", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_reduce_round_sh(__a, __b, __m, __n) __NPKCEE_2NN(__m128h, "vreducesh %[i], %r[n]", (__m128h)(__a), (__m128h)(__b), (__m), (__n))
#define _mm_mask_reduce_round_sh(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m128h, "vreducesh %[i], %r[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m), (__n))
#define _mm_maskz_reduce_round_sh(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m128h, "vreducesh %[i], %r[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m), (__n))
__NPKCEE_FP16 int _mm_comieq_sh(__m128h __a, __m128h __b) { return _mm_cmp_sh_mask(__a, __b, _CMP_EQ_OS); }
__NPKCEE_FP16 int _mm_ucomieq_sh(__m128h __a, __m128h __b) { return _mm_cmp_sh_mask(__a, __b, _CMP_EQ_OQ); }
__NPKCEE_FP16 int _mm_comilt_sh(__m128h __a, __m128h __b) { return _mm_cmp_sh_mask(__a, __b, _CMP_LT_OS); }
__NPKCEE_FP16 int _mm_ucomilt_sh(__m128h __a, __m128h __b) { return _mm_cmp_sh_mask(__a, __b, _CMP_LT_OQ); }
__NPKCEE_FP16 int _mm_comile_sh(__m128h __a, __m128h __b) { return _mm_cmp_sh_mask(__a, __b, _CMP_LE_OS); }
__NPKCEE_FP16 int _mm_ucomile_sh(__m128h __a, __m128h __b) { return _mm_cmp_sh_mask(__a, __b, _CMP_LE_OQ); }
__NPKCEE_FP16 int _mm_comigt_sh(__m128h __a, __m128h __b) { return _mm_cmp_sh_mask(__a, __b, _CMP_GT_OS); }
__NPKCEE_FP16 int _mm_ucomigt_sh(__m128h __a, __m128h __b) { return _mm_cmp_sh_mask(__a, __b, _CMP_GT_OQ); }
__NPKCEE_FP16 int _mm_comige_sh(__m128h __a, __m128h __b) { return _mm_cmp_sh_mask(__a, __b, _CMP_GE_OS); }
__NPKCEE_FP16 int _mm_ucomige_sh(__m128h __a, __m128h __b) { return _mm_cmp_sh_mask(__a, __b, _CMP_GE_OQ); }
__NPKCEE_FP16 int _mm_comineq_sh(__m128h __a, __m128h __b) { return _mm_cmp_sh_mask(__a, __b, _CMP_NEQ_US); }
__NPKCEE_FP16 int _mm_ucomineq_sh(__m128h __a, __m128h __b) { return _mm_cmp_sh_mask(__a, __b, _CMP_NEQ_UQ); }
#define _mm_comi_sh(__a, __b, __n) ((int)_mm_cmp_sh_mask((__a), (__b), (__n)))
__NPKCEE_FP16 __m128 _mm_cvtsh_ss(__m128 __a, __m128h __b) { __NPKCEE_2(__m128, "vcvtsh2ss ") }
__NPKCEE_FP16 __m128 _mm_mask_cvtsh_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128h __b) { __NPKCEE_2M("vcvtsh2ss ") }
__NPKCEE_FP16 __m128 _mm_maskz_cvtsh_ss(__mmask8 __u, __m128 __a, __m128h __b) { __NPKCEE_2Z(__m128, "vcvtsh2ss ") }
#define _mm_cvt_roundsh_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vcvtsh2ss %r[n]", (__m128)(__a), (__m128h)(__b), (__n))
#define _mm_mask_cvt_roundsh_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vcvtsh2ss %r[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_cvt_roundsh_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vcvtsh2ss %r[n]", (__mmask8)(__u), (__m128)(__a), (__m128h)(__b), (__n))
__NPKCEE_FP16 __m128d _mm_cvtsh_sd(__m128d __a, __m128h __b) { __NPKCEE_2(__m128d, "vcvtsh2sd ") }
__NPKCEE_FP16 __m128d _mm_mask_cvtsh_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128h __b) { __NPKCEE_2M("vcvtsh2sd ") }
__NPKCEE_FP16 __m128d _mm_maskz_cvtsh_sd(__mmask8 __u, __m128d __a, __m128h __b) { __NPKCEE_2Z(__m128d, "vcvtsh2sd ") }
#define _mm_cvt_roundsh_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vcvtsh2sd %r[n]", (__m128d)(__a), (__m128h)(__b), (__n))
#define _mm_mask_cvt_roundsh_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vcvtsh2sd %r[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_cvt_roundsh_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vcvtsh2sd %r[n]", (__mmask8)(__u), (__m128d)(__a), (__m128h)(__b), (__n))
__NPKCEE_FP16 __m128h _mm_cvtss_sh(__m128h __a, __m128 __b) { __NPKCEE_2(__m128h, "vcvtss2sh ") }
__NPKCEE_FP16 __m128h _mm_mask_cvtss_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128 __b) { __NPKCEE_2M("vcvtss2sh ") }
__NPKCEE_FP16 __m128h _mm_maskz_cvtss_sh(__mmask8 __u, __m128h __a, __m128 __b) { __NPKCEE_2Z(__m128h, "vcvtss2sh ") }
#define _mm_cvt_roundss_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vcvtss2sh %R[n]", (__m128h)(__a), (__m128)(__b), (__n))
#define _mm_mask_cvt_roundss_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vcvtss2sh %R[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128)(__b), (__n))
#define _mm_maskz_cvt_roundss_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vcvtss2sh %R[n]", (__mmask8)(__u), (__m128h)(__a), (__m128)(__b), (__n))
__NPKCEE_FP16 __m128h _mm_cvtsd_sh(__m128h __a, __m128d __b) { __NPKCEE_2(__m128h, "vcvtsd2sh ") }
__NPKCEE_FP16 __m128h _mm_mask_cvtsd_sh(__m128h __w, __mmask8 __u, __m128h __a, __m128d __b) { __NPKCEE_2M("vcvtsd2sh ") }
__NPKCEE_FP16 __m128h _mm_maskz_cvtsd_sh(__mmask8 __u, __m128h __a, __m128d __b) { __NPKCEE_2Z(__m128h, "vcvtsd2sh ") }
#define _mm_cvt_roundsd_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vcvtsd2sh %R[n]", (__m128h)(__a), (__m128d)(__b), (__n))
#define _mm_mask_cvt_roundsd_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vcvtsd2sh %R[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_cvt_roundsd_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vcvtsd2sh %R[n]", (__mmask8)(__u), (__m128h)(__a), (__m128d)(__b), (__n))

// --- complex numbers: each two are one ----------------------------------------------------------------------------
#define __NPKCEE_X2(__t, __i, __a, __b, __n) (__extension__({ __t __r; __asm__(__i " %R3%2, %1, %0" : "=&v"(__r) : "v"(__a), "v"(__b), "i"(__n)); __r; }))
#define __NPKCEE_X2M(__t, __i, __w, __u, __a, __b, __n) (__extension__({ __t __r = __w; __asm__(__i " %R4%3, %2, %0%{%1%}" : "+&v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), "i"(__n)); __r; }))
#define __NPKCEE_X2Z(__t, __i, __u, __a, __b, __n) (__extension__({ __t __r; __asm__(__i " %R4%3, %2, %0%{%1%}%{z%}" : "=&v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), "i"(__n)); __r; }))
#define __NPKCEE_X3(__t, __i, __a, __b, __c, __n) (__extension__({ __t __r = __c; __asm__(__i " %R3%2, %1, %0" : "+&v"(__r) : "v"(__a), "v"(__b), "i"(__n)); __r; }))
#define __NPKCEE_X3M(__t, __i, __a, __u, __b, __c, __n) (__extension__({ __t __r = __c; __asm__(__i " %R4%3, %2, %0%{%1%}" : "+&v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), "i"(__n)); __r; }))
#define __NPKCEE_X3Z(__t, __i, __u, __a, __b, __c, __n) (__extension__({ __t __r = __c; __asm__(__i " %R4%3, %2, %0%{%1%}%{z%}" : "+&v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), "i"(__n)); __r; }))
#define __NPKCEE_KEEP(__t, __i, __w, __u, __a) (__extension__({ __t __r = __w; __asm__(__i : "+v"(__r) : "Yk"(__u), "v"(__a)); __r; }))
#define _mm512_fmul_pch(__a, __b) __NPKCEE_X2(__m512h, "vfmulcph", (__m512h)(__a), (__m512h)(__b), 4)
#define _mm512_mask_fmul_pch(__w, __u, __a, __b) __NPKCEE_X2M(__m512h, "vfmulcph", (__m512h)(__w), (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), 4)
#define _mm512_maskz_fmul_pch(__u, __a, __b) __NPKCEE_X2Z(__m512h, "vfmulcph", (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), 4)
#define _mm512_fmul_round_pch(__a, __b, __n) __NPKCEE_X2(__m512h, "vfmulcph", (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mask_fmul_round_pch(__w, __u, __a, __b, __n) __NPKCEE_X2M(__m512h, "vfmulcph", (__m512h)(__w), (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_maskz_fmul_round_pch(__u, __a, __b, __n) __NPKCEE_X2Z(__m512h, "vfmulcph", (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mul_pch(__a, __b) __NPKCEE_X2(__m512h, "vfmulcph", (__m512h)(__a), (__m512h)(__b), 4)
#define _mm512_mask_mul_pch(__w, __u, __a, __b) __NPKCEE_X2M(__m512h, "vfmulcph", (__m512h)(__w), (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), 4)
#define _mm512_maskz_mul_pch(__u, __a, __b) __NPKCEE_X2Z(__m512h, "vfmulcph", (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), 4)
#define _mm512_mul_round_pch(__a, __b, __n) __NPKCEE_X2(__m512h, "vfmulcph", (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mask_mul_round_pch(__w, __u, __a, __b, __n) __NPKCEE_X2M(__m512h, "vfmulcph", (__m512h)(__w), (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_maskz_mul_round_pch(__u, __a, __b, __n) __NPKCEE_X2Z(__m512h, "vfmulcph", (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_fmadd_pch(__a, __b, __c) __NPKCEE_X3(__m512h, "vfmaddcph", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), 4)
#define _mm512_mask_fmadd_pch(__a, __u, __b, __c) __NPKCEE_KEEP(__m512h, "vmovaps %2, %0%{%1%}", (__m512h)(__a), (__mmask16)(__u), __NPKCEE_X3M(__m512h, "vfmaddcph", (__m512h)(__a), (__mmask16)(__u), (__m512h)(__b), (__m512h)(__c), 4))
#define _mm512_mask3_fmadd_pch(__a, __b, __c, __u) __NPKCEE_X3M(__m512h, "vfmaddcph", (__m512h)(__a), (__mmask16)(__u), (__m512h)(__b), (__m512h)(__c), 4)
#define _mm512_maskz_fmadd_pch(__u, __a, __b, __c) __NPKCEE_X3Z(__m512h, "vfmaddcph", (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), 4)
#define _mm512_fmadd_round_pch(__a, __b, __c, __n) __NPKCEE_X3(__m512h, "vfmaddcph", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask_fmadd_round_pch(__a, __u, __b, __c, __n) __NPKCEE_KEEP(__m512h, "vmovaps %2, %0%{%1%}", (__m512h)(__a), (__mmask16)(__u), __NPKCEE_X3M(__m512h, "vfmaddcph", (__m512h)(__a), (__mmask16)(__u), (__m512h)(__b), (__m512h)(__c), (__n)))
#define _mm512_mask3_fmadd_round_pch(__a, __b, __c, __u, __n) __NPKCEE_X3M(__m512h, "vfmaddcph", (__m512h)(__a), (__mmask16)(__u), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_maskz_fmadd_round_pch(__u, __a, __b, __c, __n) __NPKCEE_X3Z(__m512h, "vfmaddcph", (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_fcmul_pch(__a, __b) __NPKCEE_X2(__m512h, "vfcmulcph", (__m512h)(__a), (__m512h)(__b), 4)
#define _mm512_mask_fcmul_pch(__w, __u, __a, __b) __NPKCEE_X2M(__m512h, "vfcmulcph", (__m512h)(__w), (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), 4)
#define _mm512_maskz_fcmul_pch(__u, __a, __b) __NPKCEE_X2Z(__m512h, "vfcmulcph", (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), 4)
#define _mm512_fcmul_round_pch(__a, __b, __n) __NPKCEE_X2(__m512h, "vfcmulcph", (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mask_fcmul_round_pch(__w, __u, __a, __b, __n) __NPKCEE_X2M(__m512h, "vfcmulcph", (__m512h)(__w), (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_maskz_fcmul_round_pch(__u, __a, __b, __n) __NPKCEE_X2Z(__m512h, "vfcmulcph", (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_cmul_pch(__a, __b) __NPKCEE_X2(__m512h, "vfcmulcph", (__m512h)(__a), (__m512h)(__b), 4)
#define _mm512_mask_cmul_pch(__w, __u, __a, __b) __NPKCEE_X2M(__m512h, "vfcmulcph", (__m512h)(__w), (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), 4)
#define _mm512_maskz_cmul_pch(__u, __a, __b) __NPKCEE_X2Z(__m512h, "vfcmulcph", (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), 4)
#define _mm512_cmul_round_pch(__a, __b, __n) __NPKCEE_X2(__m512h, "vfcmulcph", (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mask_cmul_round_pch(__w, __u, __a, __b, __n) __NPKCEE_X2M(__m512h, "vfcmulcph", (__m512h)(__w), (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_maskz_cmul_round_pch(__u, __a, __b, __n) __NPKCEE_X2Z(__m512h, "vfcmulcph", (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_fcmadd_pch(__a, __b, __c) __NPKCEE_X3(__m512h, "vfcmaddcph", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), 4)
#define _mm512_mask_fcmadd_pch(__a, __u, __b, __c) __NPKCEE_KEEP(__m512h, "vmovaps %2, %0%{%1%}", (__m512h)(__a), (__mmask16)(__u), __NPKCEE_X3M(__m512h, "vfcmaddcph", (__m512h)(__a), (__mmask16)(__u), (__m512h)(__b), (__m512h)(__c), 4))
#define _mm512_mask3_fcmadd_pch(__a, __b, __c, __u) __NPKCEE_X3M(__m512h, "vfcmaddcph", (__m512h)(__a), (__mmask16)(__u), (__m512h)(__b), (__m512h)(__c), 4)
#define _mm512_maskz_fcmadd_pch(__u, __a, __b, __c) __NPKCEE_X3Z(__m512h, "vfcmaddcph", (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), 4)
#define _mm512_fcmadd_round_pch(__a, __b, __c, __n) __NPKCEE_X3(__m512h, "vfcmaddcph", (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_mask_fcmadd_round_pch(__a, __u, __b, __c, __n) __NPKCEE_KEEP(__m512h, "vmovaps %2, %0%{%1%}", (__m512h)(__a), (__mmask16)(__u), __NPKCEE_X3M(__m512h, "vfcmaddcph", (__m512h)(__a), (__mmask16)(__u), (__m512h)(__b), (__m512h)(__c), (__n)))
#define _mm512_mask3_fcmadd_round_pch(__a, __b, __c, __u, __n) __NPKCEE_X3M(__m512h, "vfcmaddcph", (__m512h)(__a), (__mmask16)(__u), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm512_maskz_fcmadd_round_pch(__u, __a, __b, __c, __n) __NPKCEE_X3Z(__m512h, "vfcmaddcph", (__mmask16)(__u), (__m512h)(__a), (__m512h)(__b), (__m512h)(__c), (__n))
#define _mm256_fmul_pch(__a, __b) __NPKCEE_X2(__m256h, "vfmulcph", (__m256h)(__a), (__m256h)(__b), 4)
#define _mm256_mask_fmul_pch(__w, __u, __a, __b) __NPKCEE_X2M(__m256h, "vfmulcph", (__m256h)(__w), (__mmask8)(__u), (__m256h)(__a), (__m256h)(__b), 4)
#define _mm256_maskz_fmul_pch(__u, __a, __b) __NPKCEE_X2Z(__m256h, "vfmulcph", (__mmask8)(__u), (__m256h)(__a), (__m256h)(__b), 4)
#define _mm256_mul_pch(__a, __b) __NPKCEE_X2(__m256h, "vfmulcph", (__m256h)(__a), (__m256h)(__b), 4)
#define _mm256_mask_mul_pch(__w, __u, __a, __b) __NPKCEE_X2M(__m256h, "vfmulcph", (__m256h)(__w), (__mmask8)(__u), (__m256h)(__a), (__m256h)(__b), 4)
#define _mm256_maskz_mul_pch(__u, __a, __b) __NPKCEE_X2Z(__m256h, "vfmulcph", (__mmask8)(__u), (__m256h)(__a), (__m256h)(__b), 4)
#define _mm256_fmadd_pch(__a, __b, __c) __NPKCEE_X3(__m256h, "vfmaddcph", (__m256h)(__a), (__m256h)(__b), (__m256h)(__c), 4)
#define _mm256_mask_fmadd_pch(__a, __u, __b, __c) __NPKCEE_KEEP(__m256h, "vmovaps %2, %0%{%1%}", (__m256h)(__a), (__mmask8)(__u), __NPKCEE_X3M(__m256h, "vfmaddcph", (__m256h)(__a), (__mmask8)(__u), (__m256h)(__b), (__m256h)(__c), 4))
#define _mm256_mask3_fmadd_pch(__a, __b, __c, __u) __NPKCEE_X3M(__m256h, "vfmaddcph", (__m256h)(__a), (__mmask8)(__u), (__m256h)(__b), (__m256h)(__c), 4)
#define _mm256_maskz_fmadd_pch(__u, __a, __b, __c) __NPKCEE_X3Z(__m256h, "vfmaddcph", (__mmask8)(__u), (__m256h)(__a), (__m256h)(__b), (__m256h)(__c), 4)
#define _mm256_fcmul_pch(__a, __b) __NPKCEE_X2(__m256h, "vfcmulcph", (__m256h)(__a), (__m256h)(__b), 4)
#define _mm256_mask_fcmul_pch(__w, __u, __a, __b) __NPKCEE_X2M(__m256h, "vfcmulcph", (__m256h)(__w), (__mmask8)(__u), (__m256h)(__a), (__m256h)(__b), 4)
#define _mm256_maskz_fcmul_pch(__u, __a, __b) __NPKCEE_X2Z(__m256h, "vfcmulcph", (__mmask8)(__u), (__m256h)(__a), (__m256h)(__b), 4)
#define _mm256_cmul_pch(__a, __b) __NPKCEE_X2(__m256h, "vfcmulcph", (__m256h)(__a), (__m256h)(__b), 4)
#define _mm256_mask_cmul_pch(__w, __u, __a, __b) __NPKCEE_X2M(__m256h, "vfcmulcph", (__m256h)(__w), (__mmask8)(__u), (__m256h)(__a), (__m256h)(__b), 4)
#define _mm256_maskz_cmul_pch(__u, __a, __b) __NPKCEE_X2Z(__m256h, "vfcmulcph", (__mmask8)(__u), (__m256h)(__a), (__m256h)(__b), 4)
#define _mm256_fcmadd_pch(__a, __b, __c) __NPKCEE_X3(__m256h, "vfcmaddcph", (__m256h)(__a), (__m256h)(__b), (__m256h)(__c), 4)
#define _mm256_mask_fcmadd_pch(__a, __u, __b, __c) __NPKCEE_KEEP(__m256h, "vmovaps %2, %0%{%1%}", (__m256h)(__a), (__mmask8)(__u), __NPKCEE_X3M(__m256h, "vfcmaddcph", (__m256h)(__a), (__mmask8)(__u), (__m256h)(__b), (__m256h)(__c), 4))
#define _mm256_mask3_fcmadd_pch(__a, __b, __c, __u) __NPKCEE_X3M(__m256h, "vfcmaddcph", (__m256h)(__a), (__mmask8)(__u), (__m256h)(__b), (__m256h)(__c), 4)
#define _mm256_maskz_fcmadd_pch(__u, __a, __b, __c) __NPKCEE_X3Z(__m256h, "vfcmaddcph", (__mmask8)(__u), (__m256h)(__a), (__m256h)(__b), (__m256h)(__c), 4)
#define _mm_fmul_pch(__a, __b) __NPKCEE_X2(__m128h, "vfmulcph", (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_mask_fmul_pch(__w, __u, __a, __b) __NPKCEE_X2M(__m128h, "vfmulcph", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_maskz_fmul_pch(__u, __a, __b) __NPKCEE_X2Z(__m128h, "vfmulcph", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_mul_pch(__a, __b) __NPKCEE_X2(__m128h, "vfmulcph", (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_mask_mul_pch(__w, __u, __a, __b) __NPKCEE_X2M(__m128h, "vfmulcph", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_maskz_mul_pch(__u, __a, __b) __NPKCEE_X2Z(__m128h, "vfmulcph", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_fmadd_pch(__a, __b, __c) __NPKCEE_X3(__m128h, "vfmaddcph", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), 4)
#define _mm_mask_fmadd_pch(__a, __u, __b, __c) __NPKCEE_KEEP(__m128h, "vmovaps %2, %0%{%1%}", (__m128h)(__a), (__mmask8)(__u), __NPKCEE_X3M(__m128h, "vfmaddcph", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), 4))
#define _mm_mask3_fmadd_pch(__a, __b, __c, __u) __NPKCEE_X3M(__m128h, "vfmaddcph", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), 4)
#define _mm_maskz_fmadd_pch(__u, __a, __b, __c) __NPKCEE_X3Z(__m128h, "vfmaddcph", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), 4)
#define _mm_fcmul_pch(__a, __b) __NPKCEE_X2(__m128h, "vfcmulcph", (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_mask_fcmul_pch(__w, __u, __a, __b) __NPKCEE_X2M(__m128h, "vfcmulcph", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_maskz_fcmul_pch(__u, __a, __b) __NPKCEE_X2Z(__m128h, "vfcmulcph", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_cmul_pch(__a, __b) __NPKCEE_X2(__m128h, "vfcmulcph", (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_mask_cmul_pch(__w, __u, __a, __b) __NPKCEE_X2M(__m128h, "vfcmulcph", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_maskz_cmul_pch(__u, __a, __b) __NPKCEE_X2Z(__m128h, "vfcmulcph", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_fcmadd_pch(__a, __b, __c) __NPKCEE_X3(__m128h, "vfcmaddcph", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), 4)
#define _mm_mask_fcmadd_pch(__a, __u, __b, __c) __NPKCEE_KEEP(__m128h, "vmovaps %2, %0%{%1%}", (__m128h)(__a), (__mmask8)(__u), __NPKCEE_X3M(__m128h, "vfcmaddcph", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), 4))
#define _mm_mask3_fcmadd_pch(__a, __b, __c, __u) __NPKCEE_X3M(__m128h, "vfcmaddcph", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), 4)
#define _mm_maskz_fcmadd_pch(__u, __a, __b, __c) __NPKCEE_X3Z(__m128h, "vfcmaddcph", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), 4)
#define _mm_fmul_sch(__a, __b) __NPKCEE_X2(__m128h, "vfmulcsh", (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_mask_fmul_sch(__w, __u, __a, __b) __NPKCEE_X2M(__m128h, "vfmulcsh", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_maskz_fmul_sch(__u, __a, __b) __NPKCEE_X2Z(__m128h, "vfmulcsh", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_fmul_round_sch(__a, __b, __n) __NPKCEE_X2(__m128h, "vfmulcsh", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_fmul_round_sch(__w, __u, __a, __b, __n) __NPKCEE_X2M(__m128h, "vfmulcsh", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_fmul_round_sch(__u, __a, __b, __n) __NPKCEE_X2Z(__m128h, "vfmulcsh", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mul_sch(__a, __b) __NPKCEE_X2(__m128h, "vfmulcsh", (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_mask_mul_sch(__w, __u, __a, __b) __NPKCEE_X2M(__m128h, "vfmulcsh", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_maskz_mul_sch(__u, __a, __b) __NPKCEE_X2Z(__m128h, "vfmulcsh", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_mul_round_sch(__a, __b, __n) __NPKCEE_X2(__m128h, "vfmulcsh", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_mul_round_sch(__w, __u, __a, __b, __n) __NPKCEE_X2M(__m128h, "vfmulcsh", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_mul_round_sch(__u, __a, __b, __n) __NPKCEE_X2Z(__m128h, "vfmulcsh", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_fmadd_sch(__a, __b, __c) __NPKCEE_X3(__m128h, "vfmaddcsh", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), 4)
#define _mm_mask_fmadd_sch(__a, __u, __b, __c) __NPKCEE_KEEP(__m128h, "vmovss %2, %0, %0%{%1%}", (__m128h)(__a), (__mmask8)(__u), __NPKCEE_X3M(__m128h, "vfmaddcsh", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), 4))
#define _mm_mask3_fmadd_sch(__a, __b, __c, __u) __NPKCEE_KEEP(__m128h, "vmovss %2, %0, %0%{%1%}", (__m128h)(__c), (__mmask8)(__u), __NPKCEE_X3M(__m128h, "vfmaddcsh", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), 4))
#define _mm_maskz_fmadd_sch(__u, __a, __b, __c) __NPKCEE_X3Z(__m128h, "vfmaddcsh", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), 4)
#define _mm_fmadd_round_sch(__a, __b, __c, __n) __NPKCEE_X3(__m128h, "vfmaddcsh", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_mask_fmadd_round_sch(__a, __u, __b, __c, __n) __NPKCEE_KEEP(__m128h, "vmovss %2, %0, %0%{%1%}", (__m128h)(__a), (__mmask8)(__u), __NPKCEE_X3M(__m128h, "vfmaddcsh", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), (__n)))
#define _mm_mask3_fmadd_round_sch(__a, __b, __c, __u, __n) __NPKCEE_KEEP(__m128h, "vmovss %2, %0, %0%{%1%}", (__m128h)(__c), (__mmask8)(__u), __NPKCEE_X3M(__m128h, "vfmaddcsh", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), (__n)))
#define _mm_maskz_fmadd_round_sch(__u, __a, __b, __c, __n) __NPKCEE_X3Z(__m128h, "vfmaddcsh", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_fcmul_sch(__a, __b) __NPKCEE_X2(__m128h, "vfcmulcsh", (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_mask_fcmul_sch(__w, __u, __a, __b) __NPKCEE_X2M(__m128h, "vfcmulcsh", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_maskz_fcmul_sch(__u, __a, __b) __NPKCEE_X2Z(__m128h, "vfcmulcsh", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_fcmul_round_sch(__a, __b, __n) __NPKCEE_X2(__m128h, "vfcmulcsh", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_fcmul_round_sch(__w, __u, __a, __b, __n) __NPKCEE_X2M(__m128h, "vfcmulcsh", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_fcmul_round_sch(__u, __a, __b, __n) __NPKCEE_X2Z(__m128h, "vfcmulcsh", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_cmul_sch(__a, __b) __NPKCEE_X2(__m128h, "vfcmulcsh", (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_mask_cmul_sch(__w, __u, __a, __b) __NPKCEE_X2M(__m128h, "vfcmulcsh", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_maskz_cmul_sch(__u, __a, __b) __NPKCEE_X2Z(__m128h, "vfcmulcsh", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), 4)
#define _mm_cmul_round_sch(__a, __b, __n) __NPKCEE_X2(__m128h, "vfcmulcsh", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_cmul_round_sch(__w, __u, __a, __b, __n) __NPKCEE_X2M(__m128h, "vfcmulcsh", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_cmul_round_sch(__u, __a, __b, __n) __NPKCEE_X2Z(__m128h, "vfcmulcsh", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_fcmadd_sch(__a, __b, __c) __NPKCEE_X3(__m128h, "vfcmaddcsh", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), 4)
#define _mm_mask_fcmadd_sch(__a, __u, __b, __c) __NPKCEE_KEEP(__m128h, "vmovss %2, %0, %0%{%1%}", (__m128h)(__a), (__mmask8)(__u), __NPKCEE_X3M(__m128h, "vfcmaddcsh", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), 4))
#define _mm_mask3_fcmadd_sch(__a, __b, __c, __u) __NPKCEE_KEEP(__m128h, "vmovss %2, %0, %0%{%1%}", (__m128h)(__c), (__mmask8)(__u), __NPKCEE_X3M(__m128h, "vfcmaddcsh", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), 4))
#define _mm_maskz_fcmadd_sch(__u, __a, __b, __c) __NPKCEE_X3Z(__m128h, "vfcmaddcsh", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), 4)
#define _mm_fcmadd_round_sch(__a, __b, __c, __n) __NPKCEE_X3(__m128h, "vfcmaddcsh", (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__n))
#define _mm_mask_fcmadd_round_sch(__a, __u, __b, __c, __n) __NPKCEE_KEEP(__m128h, "vmovss %2, %0, %0%{%1%}", (__m128h)(__a), (__mmask8)(__u), __NPKCEE_X3M(__m128h, "vfcmaddcsh", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), (__n)))
#define _mm_mask3_fcmadd_round_sch(__a, __b, __c, __u, __n) __NPKCEE_KEEP(__m128h, "vmovss %2, %0, %0%{%1%}", (__m128h)(__c), (__mmask8)(__u), __NPKCEE_X3M(__m128h, "vfcmaddcsh", (__m128h)(__a), (__mmask8)(__u), (__m128h)(__b), (__m128h)(__c), (__n)))
#define _mm_maskz_fcmadd_round_sch(__u, __a, __b, __c, __n) __NPKCEE_X3Z(__m128h, "vfcmaddcsh", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m128h)(__c), (__n))

// --- other kinds of numbers ---------------------------------------------------------------------------------------
__NPKCEE_FP16 __m512i _mm512_cvtph_epi32(__m256h __a) { __NPKCEE_1(__m512i, "vcvtph2dq ") }
__NPKCEE_FP16 __m512i _mm512_mask_cvtph_epi32(__m512i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvtph2dq ") }
__NPKCEE_FP16 __m512i _mm512_maskz_cvtph_epi32(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m512i, "vcvtph2dq ") }
#define _mm512_cvt_roundph_epi32(__a, __n) __NPKCEE_1N(__m512i, "vcvtph2dq %R[n]", (__m256h)(__a), (__n))
#define _mm512_mask_cvt_roundph_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtph2dq %R[n]", (__m512i)(__w), (__mmask16)(__u), (__m256h)(__a), (__n))
#define _mm512_maskz_cvt_roundph_epi32(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtph2dq %R[n]", (__mmask16)(__u), (__m256h)(__a), (__n))
__NPKCEE_FP16VL __m256i _mm256_cvtph_epi32(__m128h __a) { __NPKCEE_1(__m256i, "vcvtph2dq ") }
__NPKCEE_FP16VL __m256i _mm256_mask_cvtph_epi32(__m256i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2dq ") }
__NPKCEE_FP16VL __m256i _mm256_maskz_cvtph_epi32(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m256i, "vcvtph2dq ") }
__NPKCEE_FP16VL __m128i _mm_cvtph_epi32(__m128h __a) { __NPKCEE_1(__m128i, "vcvtph2dq ") }
__NPKCEE_FP16VL __m128i _mm_mask_cvtph_epi32(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2dq ") }
__NPKCEE_FP16VL __m128i _mm_maskz_cvtph_epi32(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvtph2dq ") }
__NPKCEE_FP16 __m512i _mm512_cvttph_epi32(__m256h __a) { __NPKCEE_1(__m512i, "vcvttph2dq ") }
__NPKCEE_FP16 __m512i _mm512_mask_cvttph_epi32(__m512i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvttph2dq ") }
__NPKCEE_FP16 __m512i _mm512_maskz_cvttph_epi32(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m512i, "vcvttph2dq ") }
#define _mm512_cvtt_roundph_epi32(__a, __n) __NPKCEE_1N(__m512i, "vcvttph2dq %r[n]", (__m256h)(__a), (__n))
#define _mm512_mask_cvtt_roundph_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttph2dq %r[n]", (__m512i)(__w), (__mmask16)(__u), (__m256h)(__a), (__n))
#define _mm512_maskz_cvtt_roundph_epi32(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttph2dq %r[n]", (__mmask16)(__u), (__m256h)(__a), (__n))
__NPKCEE_FP16VL __m256i _mm256_cvttph_epi32(__m128h __a) { __NPKCEE_1(__m256i, "vcvttph2dq ") }
__NPKCEE_FP16VL __m256i _mm256_mask_cvttph_epi32(__m256i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2dq ") }
__NPKCEE_FP16VL __m256i _mm256_maskz_cvttph_epi32(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m256i, "vcvttph2dq ") }
__NPKCEE_FP16VL __m128i _mm_cvttph_epi32(__m128h __a) { __NPKCEE_1(__m128i, "vcvttph2dq ") }
__NPKCEE_FP16VL __m128i _mm_mask_cvttph_epi32(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2dq ") }
__NPKCEE_FP16VL __m128i _mm_maskz_cvttph_epi32(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvttph2dq ") }
__NPKCEE_FP16 __m512i _mm512_cvtph_epu32(__m256h __a) { __NPKCEE_1(__m512i, "vcvtph2udq ") }
__NPKCEE_FP16 __m512i _mm512_mask_cvtph_epu32(__m512i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvtph2udq ") }
__NPKCEE_FP16 __m512i _mm512_maskz_cvtph_epu32(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m512i, "vcvtph2udq ") }
#define _mm512_cvt_roundph_epu32(__a, __n) __NPKCEE_1N(__m512i, "vcvtph2udq %R[n]", (__m256h)(__a), (__n))
#define _mm512_mask_cvt_roundph_epu32(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtph2udq %R[n]", (__m512i)(__w), (__mmask16)(__u), (__m256h)(__a), (__n))
#define _mm512_maskz_cvt_roundph_epu32(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtph2udq %R[n]", (__mmask16)(__u), (__m256h)(__a), (__n))
__NPKCEE_FP16VL __m256i _mm256_cvtph_epu32(__m128h __a) { __NPKCEE_1(__m256i, "vcvtph2udq ") }
__NPKCEE_FP16VL __m256i _mm256_mask_cvtph_epu32(__m256i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2udq ") }
__NPKCEE_FP16VL __m256i _mm256_maskz_cvtph_epu32(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m256i, "vcvtph2udq ") }
__NPKCEE_FP16VL __m128i _mm_cvtph_epu32(__m128h __a) { __NPKCEE_1(__m128i, "vcvtph2udq ") }
__NPKCEE_FP16VL __m128i _mm_mask_cvtph_epu32(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2udq ") }
__NPKCEE_FP16VL __m128i _mm_maskz_cvtph_epu32(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvtph2udq ") }
__NPKCEE_FP16 __m512i _mm512_cvttph_epu32(__m256h __a) { __NPKCEE_1(__m512i, "vcvttph2udq ") }
__NPKCEE_FP16 __m512i _mm512_mask_cvttph_epu32(__m512i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvttph2udq ") }
__NPKCEE_FP16 __m512i _mm512_maskz_cvttph_epu32(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m512i, "vcvttph2udq ") }
#define _mm512_cvtt_roundph_epu32(__a, __n) __NPKCEE_1N(__m512i, "vcvttph2udq %r[n]", (__m256h)(__a), (__n))
#define _mm512_mask_cvtt_roundph_epu32(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttph2udq %r[n]", (__m512i)(__w), (__mmask16)(__u), (__m256h)(__a), (__n))
#define _mm512_maskz_cvtt_roundph_epu32(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttph2udq %r[n]", (__mmask16)(__u), (__m256h)(__a), (__n))
__NPKCEE_FP16VL __m256i _mm256_cvttph_epu32(__m128h __a) { __NPKCEE_1(__m256i, "vcvttph2udq ") }
__NPKCEE_FP16VL __m256i _mm256_mask_cvttph_epu32(__m256i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2udq ") }
__NPKCEE_FP16VL __m256i _mm256_maskz_cvttph_epu32(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m256i, "vcvttph2udq ") }
__NPKCEE_FP16VL __m128i _mm_cvttph_epu32(__m128h __a) { __NPKCEE_1(__m128i, "vcvttph2udq ") }
__NPKCEE_FP16VL __m128i _mm_mask_cvttph_epu32(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2udq ") }
__NPKCEE_FP16VL __m128i _mm_maskz_cvttph_epu32(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvttph2udq ") }
__NPKCEE_FP16 __m512i _mm512_cvtph_epi64(__m128h __a) { __NPKCEE_1(__m512i, "vcvtph2qq ") }
__NPKCEE_FP16 __m512i _mm512_mask_cvtph_epi64(__m512i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2qq ") }
__NPKCEE_FP16 __m512i _mm512_maskz_cvtph_epi64(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m512i, "vcvtph2qq ") }
#define _mm512_cvt_roundph_epi64(__a, __n) __NPKCEE_1N(__m512i, "vcvtph2qq %R[n]", (__m128h)(__a), (__n))
#define _mm512_mask_cvt_roundph_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtph2qq %R[n]", (__m512i)(__w), (__mmask8)(__u), (__m128h)(__a), (__n))
#define _mm512_maskz_cvt_roundph_epi64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtph2qq %R[n]", (__mmask8)(__u), (__m128h)(__a), (__n))
__NPKCEE_FP16VL __m256i _mm256_cvtph_epi64(__m128h __a) { __NPKCEE_1(__m256i, "vcvtph2qq ") }
__NPKCEE_FP16VL __m256i _mm256_mask_cvtph_epi64(__m256i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2qq ") }
__NPKCEE_FP16VL __m256i _mm256_maskz_cvtph_epi64(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m256i, "vcvtph2qq ") }
__NPKCEE_FP16VL __m128i _mm_cvtph_epi64(__m128h __a) { __NPKCEE_1(__m128i, "vcvtph2qq ") }
__NPKCEE_FP16VL __m128i _mm_mask_cvtph_epi64(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2qq ") }
__NPKCEE_FP16VL __m128i _mm_maskz_cvtph_epi64(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvtph2qq ") }
__NPKCEE_FP16 __m512i _mm512_cvttph_epi64(__m128h __a) { __NPKCEE_1(__m512i, "vcvttph2qq ") }
__NPKCEE_FP16 __m512i _mm512_mask_cvttph_epi64(__m512i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2qq ") }
__NPKCEE_FP16 __m512i _mm512_maskz_cvttph_epi64(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m512i, "vcvttph2qq ") }
#define _mm512_cvtt_roundph_epi64(__a, __n) __NPKCEE_1N(__m512i, "vcvttph2qq %r[n]", (__m128h)(__a), (__n))
#define _mm512_mask_cvtt_roundph_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttph2qq %r[n]", (__m512i)(__w), (__mmask8)(__u), (__m128h)(__a), (__n))
#define _mm512_maskz_cvtt_roundph_epi64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttph2qq %r[n]", (__mmask8)(__u), (__m128h)(__a), (__n))
__NPKCEE_FP16VL __m256i _mm256_cvttph_epi64(__m128h __a) { __NPKCEE_1(__m256i, "vcvttph2qq ") }
__NPKCEE_FP16VL __m256i _mm256_mask_cvttph_epi64(__m256i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2qq ") }
__NPKCEE_FP16VL __m256i _mm256_maskz_cvttph_epi64(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m256i, "vcvttph2qq ") }
__NPKCEE_FP16VL __m128i _mm_cvttph_epi64(__m128h __a) { __NPKCEE_1(__m128i, "vcvttph2qq ") }
__NPKCEE_FP16VL __m128i _mm_mask_cvttph_epi64(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2qq ") }
__NPKCEE_FP16VL __m128i _mm_maskz_cvttph_epi64(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvttph2qq ") }
__NPKCEE_FP16 __m512i _mm512_cvtph_epu64(__m128h __a) { __NPKCEE_1(__m512i, "vcvtph2uqq ") }
__NPKCEE_FP16 __m512i _mm512_mask_cvtph_epu64(__m512i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2uqq ") }
__NPKCEE_FP16 __m512i _mm512_maskz_cvtph_epu64(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m512i, "vcvtph2uqq ") }
#define _mm512_cvt_roundph_epu64(__a, __n) __NPKCEE_1N(__m512i, "vcvtph2uqq %R[n]", (__m128h)(__a), (__n))
#define _mm512_mask_cvt_roundph_epu64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtph2uqq %R[n]", (__m512i)(__w), (__mmask8)(__u), (__m128h)(__a), (__n))
#define _mm512_maskz_cvt_roundph_epu64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtph2uqq %R[n]", (__mmask8)(__u), (__m128h)(__a), (__n))
__NPKCEE_FP16VL __m256i _mm256_cvtph_epu64(__m128h __a) { __NPKCEE_1(__m256i, "vcvtph2uqq ") }
__NPKCEE_FP16VL __m256i _mm256_mask_cvtph_epu64(__m256i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2uqq ") }
__NPKCEE_FP16VL __m256i _mm256_maskz_cvtph_epu64(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m256i, "vcvtph2uqq ") }
__NPKCEE_FP16VL __m128i _mm_cvtph_epu64(__m128h __a) { __NPKCEE_1(__m128i, "vcvtph2uqq ") }
__NPKCEE_FP16VL __m128i _mm_mask_cvtph_epu64(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2uqq ") }
__NPKCEE_FP16VL __m128i _mm_maskz_cvtph_epu64(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvtph2uqq ") }
__NPKCEE_FP16 __m512i _mm512_cvttph_epu64(__m128h __a) { __NPKCEE_1(__m512i, "vcvttph2uqq ") }
__NPKCEE_FP16 __m512i _mm512_mask_cvttph_epu64(__m512i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2uqq ") }
__NPKCEE_FP16 __m512i _mm512_maskz_cvttph_epu64(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m512i, "vcvttph2uqq ") }
#define _mm512_cvtt_roundph_epu64(__a, __n) __NPKCEE_1N(__m512i, "vcvttph2uqq %r[n]", (__m128h)(__a), (__n))
#define _mm512_mask_cvtt_roundph_epu64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttph2uqq %r[n]", (__m512i)(__w), (__mmask8)(__u), (__m128h)(__a), (__n))
#define _mm512_maskz_cvtt_roundph_epu64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttph2uqq %r[n]", (__mmask8)(__u), (__m128h)(__a), (__n))
__NPKCEE_FP16VL __m256i _mm256_cvttph_epu64(__m128h __a) { __NPKCEE_1(__m256i, "vcvttph2uqq ") }
__NPKCEE_FP16VL __m256i _mm256_mask_cvttph_epu64(__m256i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2uqq ") }
__NPKCEE_FP16VL __m256i _mm256_maskz_cvttph_epu64(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m256i, "vcvttph2uqq ") }
__NPKCEE_FP16VL __m128i _mm_cvttph_epu64(__m128h __a) { __NPKCEE_1(__m128i, "vcvttph2uqq ") }
__NPKCEE_FP16VL __m128i _mm_mask_cvttph_epu64(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2uqq ") }
__NPKCEE_FP16VL __m128i _mm_maskz_cvttph_epu64(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvttph2uqq ") }
__NPKCEE_FP16 __m512i _mm512_cvtph_epi16(__m512h __a) { __NPKCEE_1(__m512i, "vcvtph2w ") }
__NPKCEE_FP16 __m512i _mm512_mask_cvtph_epi16(__m512i __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vcvtph2w ") }
__NPKCEE_FP16 __m512i _mm512_maskz_cvtph_epi16(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m512i, "vcvtph2w ") }
#define _mm512_cvt_roundph_epi16(__a, __n) __NPKCEE_1N(__m512i, "vcvtph2w %R[n]", (__m512h)(__a), (__n))
#define _mm512_mask_cvt_roundph_epi16(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtph2w %R[n]", (__m512i)(__w), (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm512_maskz_cvt_roundph_epi16(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtph2w %R[n]", (__mmask32)(__u), (__m512h)(__a), (__n))
__NPKCEE_FP16VL __m256i _mm256_cvtph_epi16(__m256h __a) { __NPKCEE_1(__m256i, "vcvtph2w ") }
__NPKCEE_FP16VL __m256i _mm256_mask_cvtph_epi16(__m256i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvtph2w ") }
__NPKCEE_FP16VL __m256i _mm256_maskz_cvtph_epi16(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m256i, "vcvtph2w ") }
__NPKCEE_FP16VL __m128i _mm_cvtph_epi16(__m128h __a) { __NPKCEE_1(__m128i, "vcvtph2w ") }
__NPKCEE_FP16VL __m128i _mm_mask_cvtph_epi16(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2w ") }
__NPKCEE_FP16VL __m128i _mm_maskz_cvtph_epi16(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvtph2w ") }
__NPKCEE_FP16 __m512i _mm512_cvttph_epi16(__m512h __a) { __NPKCEE_1(__m512i, "vcvttph2w ") }
__NPKCEE_FP16 __m512i _mm512_mask_cvttph_epi16(__m512i __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vcvttph2w ") }
__NPKCEE_FP16 __m512i _mm512_maskz_cvttph_epi16(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m512i, "vcvttph2w ") }
#define _mm512_cvtt_roundph_epi16(__a, __n) __NPKCEE_1N(__m512i, "vcvttph2w %r[n]", (__m512h)(__a), (__n))
#define _mm512_mask_cvtt_roundph_epi16(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttph2w %r[n]", (__m512i)(__w), (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm512_maskz_cvtt_roundph_epi16(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttph2w %r[n]", (__mmask32)(__u), (__m512h)(__a), (__n))
__NPKCEE_FP16VL __m256i _mm256_cvttph_epi16(__m256h __a) { __NPKCEE_1(__m256i, "vcvttph2w ") }
__NPKCEE_FP16VL __m256i _mm256_mask_cvttph_epi16(__m256i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvttph2w ") }
__NPKCEE_FP16VL __m256i _mm256_maskz_cvttph_epi16(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m256i, "vcvttph2w ") }
__NPKCEE_FP16VL __m128i _mm_cvttph_epi16(__m128h __a) { __NPKCEE_1(__m128i, "vcvttph2w ") }
__NPKCEE_FP16VL __m128i _mm_mask_cvttph_epi16(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2w ") }
__NPKCEE_FP16VL __m128i _mm_maskz_cvttph_epi16(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvttph2w ") }
__NPKCEE_FP16 __m512i _mm512_cvtph_epu16(__m512h __a) { __NPKCEE_1(__m512i, "vcvtph2uw ") }
__NPKCEE_FP16 __m512i _mm512_mask_cvtph_epu16(__m512i __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vcvtph2uw ") }
__NPKCEE_FP16 __m512i _mm512_maskz_cvtph_epu16(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m512i, "vcvtph2uw ") }
#define _mm512_cvt_roundph_epu16(__a, __n) __NPKCEE_1N(__m512i, "vcvtph2uw %R[n]", (__m512h)(__a), (__n))
#define _mm512_mask_cvt_roundph_epu16(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtph2uw %R[n]", (__m512i)(__w), (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm512_maskz_cvt_roundph_epu16(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtph2uw %R[n]", (__mmask32)(__u), (__m512h)(__a), (__n))
__NPKCEE_FP16VL __m256i _mm256_cvtph_epu16(__m256h __a) { __NPKCEE_1(__m256i, "vcvtph2uw ") }
__NPKCEE_FP16VL __m256i _mm256_mask_cvtph_epu16(__m256i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvtph2uw ") }
__NPKCEE_FP16VL __m256i _mm256_maskz_cvtph_epu16(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m256i, "vcvtph2uw ") }
__NPKCEE_FP16VL __m128i _mm_cvtph_epu16(__m128h __a) { __NPKCEE_1(__m128i, "vcvtph2uw ") }
__NPKCEE_FP16VL __m128i _mm_mask_cvtph_epu16(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2uw ") }
__NPKCEE_FP16VL __m128i _mm_maskz_cvtph_epu16(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvtph2uw ") }
__NPKCEE_FP16 __m512i _mm512_cvttph_epu16(__m512h __a) { __NPKCEE_1(__m512i, "vcvttph2uw ") }
__NPKCEE_FP16 __m512i _mm512_mask_cvttph_epu16(__m512i __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vcvttph2uw ") }
__NPKCEE_FP16 __m512i _mm512_maskz_cvttph_epu16(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m512i, "vcvttph2uw ") }
#define _mm512_cvtt_roundph_epu16(__a, __n) __NPKCEE_1N(__m512i, "vcvttph2uw %r[n]", (__m512h)(__a), (__n))
#define _mm512_mask_cvtt_roundph_epu16(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttph2uw %r[n]", (__m512i)(__w), (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm512_maskz_cvtt_roundph_epu16(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttph2uw %r[n]", (__mmask32)(__u), (__m512h)(__a), (__n))
__NPKCEE_FP16VL __m256i _mm256_cvttph_epu16(__m256h __a) { __NPKCEE_1(__m256i, "vcvttph2uw ") }
__NPKCEE_FP16VL __m256i _mm256_mask_cvttph_epu16(__m256i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvttph2uw ") }
__NPKCEE_FP16VL __m256i _mm256_maskz_cvttph_epu16(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m256i, "vcvttph2uw ") }
__NPKCEE_FP16VL __m128i _mm_cvttph_epu16(__m128h __a) { __NPKCEE_1(__m128i, "vcvttph2uw ") }
__NPKCEE_FP16VL __m128i _mm_mask_cvttph_epu16(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2uw ") }
__NPKCEE_FP16VL __m128i _mm_maskz_cvttph_epu16(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvttph2uw ") }
__NPKCEE_FP16 __m256h _mm512_cvtepi32_ph(__m512i __a) { __NPKCEE_1(__m256h, "vcvtdq2ph ") }
__NPKCEE_FP16 __m256h _mm512_mask_cvtepi32_ph(__m256h __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vcvtdq2ph ") }
__NPKCEE_FP16 __m256h _mm512_maskz_cvtepi32_ph(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m256h, "vcvtdq2ph ") }
#define _mm512_cvt_roundepi32_ph(__a, __n) __NPKCEE_1N(__m256h, "vcvtdq2ph %R[n]", (__m512i)(__a), (__n))
#define _mm512_mask_cvt_roundepi32_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m256h, "vcvtdq2ph %R[n]", (__m256h)(__w), (__mmask16)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_cvt_roundepi32_ph(__u, __a, __n) __NPKCEE_1NZ(__m256h, "vcvtdq2ph %R[n]", (__mmask16)(__u), (__m512i)(__a), (__n))
__NPKCEE_FP16VL __m128h _mm256_cvtepi32_ph(__m256i __a) { __NPKCEE_1(__m128h, "vcvtdq2ph ") }
__NPKCEE_FP16VL __m128h _mm256_mask_cvtepi32_ph(__m128h __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vcvtdq2ph ") }
__NPKCEE_FP16VL __m128h _mm256_maskz_cvtepi32_ph(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128h, "vcvtdq2ph ") }
__NPKCEE_FP16VL __m128h _mm_cvtepi32_ph(__m128i __a) { __NPKCEE_1(__m128h, "vcvtdq2ph ") }
__NPKCEE_FP16VL __m128h _mm_mask_cvtepi32_ph(__m128h __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtdq2ph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_cvtepi32_ph(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128h, "vcvtdq2ph ") }
__NPKCEE_FP16 __m256h _mm512_cvtepu32_ph(__m512i __a) { __NPKCEE_1(__m256h, "vcvtudq2ph ") }
__NPKCEE_FP16 __m256h _mm512_mask_cvtepu32_ph(__m256h __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vcvtudq2ph ") }
__NPKCEE_FP16 __m256h _mm512_maskz_cvtepu32_ph(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m256h, "vcvtudq2ph ") }
#define _mm512_cvt_roundepu32_ph(__a, __n) __NPKCEE_1N(__m256h, "vcvtudq2ph %R[n]", (__m512i)(__a), (__n))
#define _mm512_mask_cvt_roundepu32_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m256h, "vcvtudq2ph %R[n]", (__m256h)(__w), (__mmask16)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_cvt_roundepu32_ph(__u, __a, __n) __NPKCEE_1NZ(__m256h, "vcvtudq2ph %R[n]", (__mmask16)(__u), (__m512i)(__a), (__n))
__NPKCEE_FP16VL __m128h _mm256_cvtepu32_ph(__m256i __a) { __NPKCEE_1(__m128h, "vcvtudq2ph ") }
__NPKCEE_FP16VL __m128h _mm256_mask_cvtepu32_ph(__m128h __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vcvtudq2ph ") }
__NPKCEE_FP16VL __m128h _mm256_maskz_cvtepu32_ph(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128h, "vcvtudq2ph ") }
__NPKCEE_FP16VL __m128h _mm_cvtepu32_ph(__m128i __a) { __NPKCEE_1(__m128h, "vcvtudq2ph ") }
__NPKCEE_FP16VL __m128h _mm_mask_cvtepu32_ph(__m128h __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtudq2ph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_cvtepu32_ph(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128h, "vcvtudq2ph ") }
__NPKCEE_FP16 __m128h _mm512_cvtepi64_ph(__m512i __a) { __NPKCEE_1(__m128h, "vcvtqq2ph ") }
__NPKCEE_FP16 __m128h _mm512_mask_cvtepi64_ph(__m128h __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vcvtqq2ph ") }
__NPKCEE_FP16 __m128h _mm512_maskz_cvtepi64_ph(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m128h, "vcvtqq2ph ") }
#define _mm512_cvt_roundepi64_ph(__a, __n) __NPKCEE_1N(__m128h, "vcvtqq2ph %R[n]", (__m512i)(__a), (__n))
#define _mm512_mask_cvt_roundepi64_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m128h, "vcvtqq2ph %R[n]", (__m128h)(__w), (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_cvt_roundepi64_ph(__u, __a, __n) __NPKCEE_1NZ(__m128h, "vcvtqq2ph %R[n]", (__mmask8)(__u), (__m512i)(__a), (__n))
__NPKCEE_FP16VL __m128h _mm256_cvtepi64_ph(__m256i __a) { __NPKCEE_1(__m128h, "vcvtqq2ph ") }
__NPKCEE_FP16VL __m128h _mm256_mask_cvtepi64_ph(__m128h __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vcvtqq2ph ") }
__NPKCEE_FP16VL __m128h _mm256_maskz_cvtepi64_ph(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128h, "vcvtqq2ph ") }
__NPKCEE_FP16VL __m128h _mm_cvtepi64_ph(__m128i __a) { __NPKCEE_1(__m128h, "vcvtqq2ph ") }
__NPKCEE_FP16VL __m128h _mm_mask_cvtepi64_ph(__m128h __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtqq2ph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_cvtepi64_ph(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128h, "vcvtqq2ph ") }
__NPKCEE_FP16 __m128h _mm512_cvtepu64_ph(__m512i __a) { __NPKCEE_1(__m128h, "vcvtuqq2ph ") }
__NPKCEE_FP16 __m128h _mm512_mask_cvtepu64_ph(__m128h __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vcvtuqq2ph ") }
__NPKCEE_FP16 __m128h _mm512_maskz_cvtepu64_ph(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m128h, "vcvtuqq2ph ") }
#define _mm512_cvt_roundepu64_ph(__a, __n) __NPKCEE_1N(__m128h, "vcvtuqq2ph %R[n]", (__m512i)(__a), (__n))
#define _mm512_mask_cvt_roundepu64_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m128h, "vcvtuqq2ph %R[n]", (__m128h)(__w), (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_cvt_roundepu64_ph(__u, __a, __n) __NPKCEE_1NZ(__m128h, "vcvtuqq2ph %R[n]", (__mmask8)(__u), (__m512i)(__a), (__n))
__NPKCEE_FP16VL __m128h _mm256_cvtepu64_ph(__m256i __a) { __NPKCEE_1(__m128h, "vcvtuqq2ph ") }
__NPKCEE_FP16VL __m128h _mm256_mask_cvtepu64_ph(__m128h __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vcvtuqq2ph ") }
__NPKCEE_FP16VL __m128h _mm256_maskz_cvtepu64_ph(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128h, "vcvtuqq2ph ") }
__NPKCEE_FP16VL __m128h _mm_cvtepu64_ph(__m128i __a) { __NPKCEE_1(__m128h, "vcvtuqq2ph ") }
__NPKCEE_FP16VL __m128h _mm_mask_cvtepu64_ph(__m128h __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtuqq2ph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_cvtepu64_ph(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128h, "vcvtuqq2ph ") }
__NPKCEE_FP16 __m512h _mm512_cvtepi16_ph(__m512i __a) { __NPKCEE_1(__m512h, "vcvtw2ph ") }
__NPKCEE_FP16 __m512h _mm512_mask_cvtepi16_ph(__m512h __w, __mmask32 __u, __m512i __a) { __NPKCEE_1M("vcvtw2ph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_cvtepi16_ph(__mmask32 __u, __m512i __a) { __NPKCEE_1Z(__m512h, "vcvtw2ph ") }
#define _mm512_cvt_roundepi16_ph(__a, __n) __NPKCEE_1N(__m512h, "vcvtw2ph %R[n]", (__m512i)(__a), (__n))
#define _mm512_mask_cvt_roundepi16_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m512h, "vcvtw2ph %R[n]", (__m512h)(__w), (__mmask32)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_cvt_roundepi16_ph(__u, __a, __n) __NPKCEE_1NZ(__m512h, "vcvtw2ph %R[n]", (__mmask32)(__u), (__m512i)(__a), (__n))
__NPKCEE_FP16VL __m256h _mm256_cvtepi16_ph(__m256i __a) { __NPKCEE_1(__m256h, "vcvtw2ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_cvtepi16_ph(__m256h __w, __mmask16 __u, __m256i __a) { __NPKCEE_1M("vcvtw2ph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_cvtepi16_ph(__mmask16 __u, __m256i __a) { __NPKCEE_1Z(__m256h, "vcvtw2ph ") }
__NPKCEE_FP16VL __m128h _mm_cvtepi16_ph(__m128i __a) { __NPKCEE_1(__m128h, "vcvtw2ph ") }
__NPKCEE_FP16VL __m128h _mm_mask_cvtepi16_ph(__m128h __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtw2ph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_cvtepi16_ph(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128h, "vcvtw2ph ") }
__NPKCEE_FP16 __m512h _mm512_cvtepu16_ph(__m512i __a) { __NPKCEE_1(__m512h, "vcvtuw2ph ") }
__NPKCEE_FP16 __m512h _mm512_mask_cvtepu16_ph(__m512h __w, __mmask32 __u, __m512i __a) { __NPKCEE_1M("vcvtuw2ph ") }
__NPKCEE_FP16 __m512h _mm512_maskz_cvtepu16_ph(__mmask32 __u, __m512i __a) { __NPKCEE_1Z(__m512h, "vcvtuw2ph ") }
#define _mm512_cvt_roundepu16_ph(__a, __n) __NPKCEE_1N(__m512h, "vcvtuw2ph %R[n]", (__m512i)(__a), (__n))
#define _mm512_mask_cvt_roundepu16_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m512h, "vcvtuw2ph %R[n]", (__m512h)(__w), (__mmask32)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_cvt_roundepu16_ph(__u, __a, __n) __NPKCEE_1NZ(__m512h, "vcvtuw2ph %R[n]", (__mmask32)(__u), (__m512i)(__a), (__n))
__NPKCEE_FP16VL __m256h _mm256_cvtepu16_ph(__m256i __a) { __NPKCEE_1(__m256h, "vcvtuw2ph ") }
__NPKCEE_FP16VL __m256h _mm256_mask_cvtepu16_ph(__m256h __w, __mmask16 __u, __m256i __a) { __NPKCEE_1M("vcvtuw2ph ") }
__NPKCEE_FP16VL __m256h _mm256_maskz_cvtepu16_ph(__mmask16 __u, __m256i __a) { __NPKCEE_1Z(__m256h, "vcvtuw2ph ") }
__NPKCEE_FP16VL __m128h _mm_cvtepu16_ph(__m128i __a) { __NPKCEE_1(__m128h, "vcvtuw2ph ") }
__NPKCEE_FP16VL __m128h _mm_mask_cvtepu16_ph(__m128h __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtuw2ph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_cvtepu16_ph(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128h, "vcvtuw2ph ") }
__NPKCEE_FP16 __m512d _mm512_cvtph_pd(__m128h __a) { __NPKCEE_1(__m512d, "vcvtph2pd ") }
__NPKCEE_FP16 __m512d _mm512_mask_cvtph_pd(__m512d __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2pd ") }
__NPKCEE_FP16 __m512d _mm512_maskz_cvtph_pd(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m512d, "vcvtph2pd ") }
#define _mm512_cvt_roundph_pd(__a, __n) __NPKCEE_1N(__m512d, "vcvtph2pd %r[n]", (__m128h)(__a), (__n))
#define _mm512_mask_cvt_roundph_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m512d, "vcvtph2pd %r[n]", (__m512d)(__w), (__mmask8)(__u), (__m128h)(__a), (__n))
#define _mm512_maskz_cvt_roundph_pd(__u, __a, __n) __NPKCEE_1NZ(__m512d, "vcvtph2pd %r[n]", (__mmask8)(__u), (__m128h)(__a), (__n))
__NPKCEE_FP16VL __m256d _mm256_cvtph_pd(__m128h __a) { __NPKCEE_1(__m256d, "vcvtph2pd ") }
__NPKCEE_FP16VL __m256d _mm256_mask_cvtph_pd(__m256d __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2pd ") }
__NPKCEE_FP16VL __m256d _mm256_maskz_cvtph_pd(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m256d, "vcvtph2pd ") }
__NPKCEE_FP16VL __m128d _mm_cvtph_pd(__m128h __a) { __NPKCEE_1(__m128d, "vcvtph2pd ") }
__NPKCEE_FP16VL __m128d _mm_mask_cvtph_pd(__m128d __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2pd ") }
__NPKCEE_FP16VL __m128d _mm_maskz_cvtph_pd(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128d, "vcvtph2pd ") }
__NPKCEE_FP16 __m128h _mm512_cvtpd_ph(__m512d __a) { __NPKCEE_1(__m128h, "vcvtpd2ph ") }
__NPKCEE_FP16 __m128h _mm512_mask_cvtpd_ph(__m128h __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvtpd2ph ") }
__NPKCEE_FP16 __m128h _mm512_maskz_cvtpd_ph(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m128h, "vcvtpd2ph ") }
#define _mm512_cvt_roundpd_ph(__a, __n) __NPKCEE_1N(__m128h, "vcvtpd2ph %R[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvt_roundpd_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m128h, "vcvtpd2ph %R[n]", (__m128h)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvt_roundpd_ph(__u, __a, __n) __NPKCEE_1NZ(__m128h, "vcvtpd2ph %R[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
__NPKCEE_FP16VL __m128h _mm256_cvtpd_ph(__m256d __a) { __NPKCEE_1(__m128h, "vcvtpd2ph ") }
__NPKCEE_FP16VL __m128h _mm256_mask_cvtpd_ph(__m128h __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvtpd2ph ") }
__NPKCEE_FP16VL __m128h _mm256_maskz_cvtpd_ph(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m128h, "vcvtpd2ph ") }
__NPKCEE_FP16VL __m128h _mm_cvtpd_ph(__m128d __a) { __NPKCEE_1(__m128h, "vcvtpd2ph ") }
__NPKCEE_FP16VL __m128h _mm_mask_cvtpd_ph(__m128h __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvtpd2ph ") }
__NPKCEE_FP16VL __m128h _mm_maskz_cvtpd_ph(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128h, "vcvtpd2ph ") }
__NPKCEE_FP16 __m512 _mm512_cvtxph_ps(__m256h __a) { __NPKCEE_1(__m512, "vcvtph2psx ") }
__NPKCEE_FP16 __m512 _mm512_mask_cvtxph_ps(__m512 __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvtph2psx ") }
__NPKCEE_FP16 __m512 _mm512_maskz_cvtxph_ps(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m512, "vcvtph2psx ") }
#define _mm512_cvtx_roundph_ps(__a, __n) __NPKCEE_1N(__m512, "vcvtph2psx %r[n]", (__m256h)(__a), (__n))
#define _mm512_mask_cvtx_roundph_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m512, "vcvtph2psx %r[n]", (__m512)(__w), (__mmask16)(__u), (__m256h)(__a), (__n))
#define _mm512_maskz_cvtx_roundph_ps(__u, __a, __n) __NPKCEE_1NZ(__m512, "vcvtph2psx %r[n]", (__mmask16)(__u), (__m256h)(__a), (__n))
__NPKCEE_FP16VL __m256 _mm256_cvtxph_ps(__m128h __a) { __NPKCEE_1(__m256, "vcvtph2psx ") }
__NPKCEE_FP16VL __m256 _mm256_mask_cvtxph_ps(__m256 __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2psx ") }
__NPKCEE_FP16VL __m256 _mm256_maskz_cvtxph_ps(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m256, "vcvtph2psx ") }
__NPKCEE_FP16VL __m128 _mm_cvtxph_ps(__m128h __a) { __NPKCEE_1(__m128, "vcvtph2psx ") }
__NPKCEE_FP16VL __m128 _mm_mask_cvtxph_ps(__m128 __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2psx ") }
__NPKCEE_FP16VL __m128 _mm_maskz_cvtxph_ps(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128, "vcvtph2psx ") }
__NPKCEE_FP16 __m256h _mm512_cvtxps_ph(__m512 __a) { __NPKCEE_1(__m256h, "vcvtps2phx ") }
__NPKCEE_FP16 __m256h _mm512_mask_cvtxps_ph(__m256h __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vcvtps2phx ") }
__NPKCEE_FP16 __m256h _mm512_maskz_cvtxps_ph(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m256h, "vcvtps2phx ") }
#define _mm512_cvtx_roundps_ph(__a, __n) __NPKCEE_1N(__m256h, "vcvtps2phx %R[n]", (__m512)(__a), (__n))
#define _mm512_mask_cvtx_roundps_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m256h, "vcvtps2phx %R[n]", (__m256h)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_cvtx_roundps_ph(__u, __a, __n) __NPKCEE_1NZ(__m256h, "vcvtps2phx %R[n]", (__mmask16)(__u), (__m512)(__a), (__n))
__NPKCEE_FP16VL __m128h _mm256_cvtxps_ph(__m256 __a) { __NPKCEE_1(__m128h, "vcvtps2phx ") }
__NPKCEE_FP16VL __m128h _mm256_mask_cvtxps_ph(__m128h __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvtps2phx ") }
__NPKCEE_FP16VL __m128h _mm256_maskz_cvtxps_ph(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m128h, "vcvtps2phx ") }
__NPKCEE_FP16VL __m128h _mm_cvtxps_ph(__m128 __a) { __NPKCEE_1(__m128h, "vcvtps2phx ") }
__NPKCEE_FP16VL __m128h _mm_mask_cvtxps_ph(__m128h __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvtps2phx ") }
__NPKCEE_FP16VL __m128h _mm_maskz_cvtxps_ph(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128h, "vcvtps2phx ") }

// --- comparisons, which give a mask -------------------------------------------------------------------------------
#define _mm512_cmp_ph_mask(__a, __b, __n) __NPKCEE_K2N(__mmask32, "vcmpph %[n], ", (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mask_cmp_ph_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask32, "vcmpph %[n], ", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_fpclass_ph_mask(__a, __n) __NPKCEE_K1N(__mmask32, "vfpclassphz %[n], ", (__m512h)(__a), (__n))
#define _mm512_mask_fpclass_ph_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask32, "vfpclassphz %[n], ", (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm256_cmp_ph_mask(__a, __b, __n) __NPKCEE_K2N(__mmask16, "vcmpph %[n], ", (__m256h)(__a), (__m256h)(__b), (__n))
#define _mm256_mask_cmp_ph_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask16, "vcmpph %[n], ", (__mmask16)(__u), (__m256h)(__a), (__m256h)(__b), (__n))
#define _mm256_fpclass_ph_mask(__a, __n) __NPKCEE_K1N(__mmask16, "vfpclassphy %[n], ", (__m256h)(__a), (__n))
#define _mm256_mask_fpclass_ph_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask16, "vfpclassphy %[n], ", (__mmask16)(__u), (__m256h)(__a), (__n))
#define _mm_cmp_ph_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vcmpph %[n], ", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_cmp_ph_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vcmpph %[n], ", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_fpclass_ph_mask(__a, __n) __NPKCEE_K1N(__mmask8, "vfpclassphx %[n], ", (__m128h)(__a), (__n))
#define _mm_mask_fpclass_ph_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask8, "vfpclassphx %[n], ", (__mmask8)(__u), (__m128h)(__a), (__n))
#define _mm512_cmp_round_ph_mask(__a, __b, __m, __n) __NPKCEE_K2NN(__mmask32, "vcmpph %[i], %r[n]", (__m512h)(__a), (__m512h)(__b), (__m), (__n))
#define _mm512_mask_cmp_round_ph_mask(__u, __a, __b, __m, __n) __NPKCEE_K2NNM(__mmask32, "vcmpph %[i], %r[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__m), (__n))
#define _mm_fpclass_sh_mask(__a, __n) __NPKCEE_K1N(__mmask8, "vfpclasssh %[n], ", (__m128h)(__a), (__n))
#define _mm_mask_fpclass_sh_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask8, "vfpclasssh %[n], ", (__mmask8)(__u), (__m128h)(__a), (__n))

// --- all elements as one ------------------------------------------------------------------------------------------
__NPKCEE_FP16 _Float16 _mm512_reduce_add_ph(__m512h __a) { typedef _Float16 __e; __NPKCEE_REDUCE_ADD(__a) }
__NPKCEE_FP16 _Float16 _mm512_mask_reduce_add_ph(__mmask32 __u, __m512h __a) { return _mm512_reduce_add_ph((__m512h)__builtin_npkcee_pick(__u, (__m512h)__a, (__m512h){ 0 } + (_Float16)(0))); }
__NPKCEE_FP16VL _Float16 _mm256_reduce_add_ph(__m256h __a) { typedef _Float16 __e; __NPKCEE_REDUCE_ADD(__a) }
__NPKCEE_FP16VL _Float16 _mm256_mask_reduce_add_ph(__mmask16 __u, __m256h __a) { return _mm256_reduce_add_ph((__m256h)__builtin_npkcee_pick(__u, (__m256h)__a, (__m256h){ 0 } + (_Float16)(0))); }
__NPKCEE_FP16VL _Float16 _mm_reduce_add_ph(__m128h __a) { typedef _Float16 __e; __NPKCEE_REDUCE_ADD(__a) }
__NPKCEE_FP16VL _Float16 _mm_mask_reduce_add_ph(__mmask8 __u, __m128h __a) { return _mm_reduce_add_ph((__m128h)__builtin_npkcee_pick(__u, (__m128h)__a, (__m128h){ 0 } + (_Float16)(0))); }
__NPKCEE_FP16 _Float16 _mm512_reduce_mul_ph(__m512h __a) { typedef _Float16 __e; __NPKCEE_REDUCE_MUL(__a) }
__NPKCEE_FP16 _Float16 _mm512_mask_reduce_mul_ph(__mmask32 __u, __m512h __a) { return _mm512_reduce_mul_ph((__m512h)__builtin_npkcee_pick(__u, (__m512h)__a, (__m512h){ 0 } + (_Float16)(1))); }
__NPKCEE_FP16VL _Float16 _mm256_reduce_mul_ph(__m256h __a) { typedef _Float16 __e; __NPKCEE_REDUCE_MUL(__a) }
__NPKCEE_FP16VL _Float16 _mm256_mask_reduce_mul_ph(__mmask16 __u, __m256h __a) { return _mm256_reduce_mul_ph((__m256h)__builtin_npkcee_pick(__u, (__m256h)__a, (__m256h){ 0 } + (_Float16)(1))); }
__NPKCEE_FP16VL _Float16 _mm_reduce_mul_ph(__m128h __a) { typedef _Float16 __e; __NPKCEE_REDUCE_MUL(__a) }
__NPKCEE_FP16VL _Float16 _mm_mask_reduce_mul_ph(__mmask8 __u, __m128h __a) { return _mm_reduce_mul_ph((__m128h)__builtin_npkcee_pick(__u, (__m128h)__a, (__m128h){ 0 } + (_Float16)(1))); }
__NPKCEE_FP16 _Float16 _mm512_reduce_max_ph(__m512h __a) { typedef _Float16 __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_FP16 _Float16 _mm512_mask_reduce_max_ph(__mmask32 __u, __m512h __a) { return _mm512_reduce_max_ph((__m512h)__builtin_npkcee_pick(__u, (__m512h)__a, (__m512h){ 0 } + (_Float16)(-__builtin_inff16()))); }
__NPKCEE_FP16VL _Float16 _mm256_reduce_max_ph(__m256h __a) { typedef _Float16 __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_FP16VL _Float16 _mm256_mask_reduce_max_ph(__mmask16 __u, __m256h __a) { return _mm256_reduce_max_ph((__m256h)__builtin_npkcee_pick(__u, (__m256h)__a, (__m256h){ 0 } + (_Float16)(-__builtin_inff16()))); }
__NPKCEE_FP16VL _Float16 _mm_reduce_max_ph(__m128h __a) { typedef _Float16 __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_FP16VL _Float16 _mm_mask_reduce_max_ph(__mmask8 __u, __m128h __a) { return _mm_reduce_max_ph((__m128h)__builtin_npkcee_pick(__u, (__m128h)__a, (__m128h){ 0 } + (_Float16)(-__builtin_inff16()))); }
__NPKCEE_FP16 _Float16 _mm512_reduce_min_ph(__m512h __a) { typedef _Float16 __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_FP16 _Float16 _mm512_mask_reduce_min_ph(__mmask32 __u, __m512h __a) { return _mm512_reduce_min_ph((__m512h)__builtin_npkcee_pick(__u, (__m512h)__a, (__m512h){ 0 } + (_Float16)(__builtin_inff16()))); }
__NPKCEE_FP16VL _Float16 _mm256_reduce_min_ph(__m256h __a) { typedef _Float16 __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_FP16VL _Float16 _mm256_mask_reduce_min_ph(__mmask16 __u, __m256h __a) { return _mm256_reduce_min_ph((__m256h)__builtin_npkcee_pick(__u, (__m256h)__a, (__m256h){ 0 } + (_Float16)(__builtin_inff16()))); }
__NPKCEE_FP16VL _Float16 _mm_reduce_min_ph(__m128h __a) { typedef _Float16 __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_FP16VL _Float16 _mm_mask_reduce_min_ph(__mmask8 __u, __m128h __a) { return _mm_reduce_min_ph((__m128h)__builtin_npkcee_pick(__u, (__m128h)__a, (__m128h){ 0 } + (_Float16)(__builtin_inff16()))); }

#endif
