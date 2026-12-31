// AVX: eight floats or four doubles at a time. See xmmintrin.h on how this is written. Each function is for processors that have it, whatever
// the program around it is for, so one that calls them has to be made for those: with an option such as -mavx2 or the attribute `target`.
#ifndef __NPKCEE_AVXINTRIN_H
#define __NPKCEE_AVXINTRIN_H
#pragma npkcee later

#include <smmintrin.h>

typedef float __m256 __attribute__((__vector_size__(32), __may_alias__));
typedef double __m256d __attribute__((__vector_size__(32), __may_alias__));
typedef long long __m256i __attribute__((__vector_size__(32), __may_alias__));
typedef float __v8sf __attribute__((__vector_size__(32)));
typedef double __v4df __attribute__((__vector_size__(32)));
typedef long long __v4di __attribute__((__vector_size__(32)));
typedef unsigned long long __v4du __attribute__((__vector_size__(32)));
typedef int __v8si __attribute__((__vector_size__(32)));
typedef unsigned __v8su __attribute__((__vector_size__(32)));
typedef short __v16hi __attribute__((__vector_size__(32)));
typedef unsigned short __v16hu __attribute__((__vector_size__(32)));
typedef char __v32qi __attribute__((__vector_size__(32)));
typedef signed char __v32qs __attribute__((__vector_size__(32)));
typedef unsigned char __v32qu __attribute__((__vector_size__(32)));
struct __npkcee_m256_u { __m256 __v; } __attribute__((__packed__, __may_alias__));      // wherever it is
struct __npkcee_m256d_u { __m256d __v; } __attribute__((__packed__, __may_alias__));
struct __npkcee_m256i_u { __m256i __v; } __attribute__((__packed__, __may_alias__));
typedef __m256 __m256_u __attribute__((__aligned__(1)));
typedef __m256d __m256d_u __attribute__((__aligned__(1)));
typedef __m256i __m256i_u __attribute__((__aligned__(1)));

#define __NPKCEE_AVX static __inline__ __attribute__((__always_inline__, __unused__, __target__("avx")))

// --- arithmetic ----------------------------------------------------------------------------------------------
__NPKCEE_AVX __m256 _mm256_add_ps(__m256 __a, __m256 __b) { return (__m256)((__v8sf)__a + (__v8sf)__b); }
__NPKCEE_AVX __m256 _mm256_sub_ps(__m256 __a, __m256 __b) { return (__m256)((__v8sf)__a - (__v8sf)__b); }
__NPKCEE_AVX __m256 _mm256_mul_ps(__m256 __a, __m256 __b) { return (__m256)((__v8sf)__a * (__v8sf)__b); }
__NPKCEE_AVX __m256 _mm256_div_ps(__m256 __a, __m256 __b) { return (__m256)((__v8sf)__a / (__v8sf)__b); }
__NPKCEE_AVX __m256 _mm256_addsub_ps(__m256 __a, __m256 __b) { __m256 __r; __asm__("vaddsubps %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m256 _mm256_hadd_ps(__m256 __a, __m256 __b) { __m256 __r; __asm__("vhaddps %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m256 _mm256_hsub_ps(__m256 __a, __m256 __b) { __m256 __r; __asm__("vhsubps %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m256 _mm256_max_ps(__m256 __a, __m256 __b) { __m256 __r; __asm__("vmaxps %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m256 _mm256_min_ps(__m256 __a, __m256 __b) { __m256 __r; __asm__("vminps %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m256 _mm256_sqrt_ps(__m256 __a) { __m256 __r; __asm__("vsqrtps %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX __m256 _mm256_and_ps(__m256 __a, __m256 __b) { return (__m256)((__v8si)__a & (__v8si)__b); }
__NPKCEE_AVX __m256 _mm256_andnot_ps(__m256 __a, __m256 __b) { return (__m256)(~(__v8si)__a & (__v8si)__b); }
__NPKCEE_AVX __m256 _mm256_or_ps(__m256 __a, __m256 __b) { return (__m256)((__v8si)__a | (__v8si)__b); }
__NPKCEE_AVX __m256 _mm256_xor_ps(__m256 __a, __m256 __b) { return (__m256)((__v8si)__a ^ (__v8si)__b); }
__NPKCEE_AVX __m256 _mm256_blendv_ps(__m256 __a, __m256 __b, __m256 __m) { __v8si __w = (__v8si)__m < 0; return (__m256)((__v8si)__a & ~__w | (__v8si)__b & __w); }
__NPKCEE_AVX __m256d _mm256_add_pd(__m256d __a, __m256d __b) { return (__m256d)((__v4df)__a + (__v4df)__b); }
__NPKCEE_AVX __m256d _mm256_sub_pd(__m256d __a, __m256d __b) { return (__m256d)((__v4df)__a - (__v4df)__b); }
__NPKCEE_AVX __m256d _mm256_mul_pd(__m256d __a, __m256d __b) { return (__m256d)((__v4df)__a * (__v4df)__b); }
__NPKCEE_AVX __m256d _mm256_div_pd(__m256d __a, __m256d __b) { return (__m256d)((__v4df)__a / (__v4df)__b); }
__NPKCEE_AVX __m256d _mm256_addsub_pd(__m256d __a, __m256d __b) { __m256d __r; __asm__("vaddsubpd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m256d _mm256_hadd_pd(__m256d __a, __m256d __b) { __m256d __r; __asm__("vhaddpd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m256d _mm256_hsub_pd(__m256d __a, __m256d __b) { __m256d __r; __asm__("vhsubpd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m256d _mm256_max_pd(__m256d __a, __m256d __b) { __m256d __r; __asm__("vmaxpd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m256d _mm256_min_pd(__m256d __a, __m256d __b) { __m256d __r; __asm__("vminpd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m256d _mm256_sqrt_pd(__m256d __a) { __m256d __r; __asm__("vsqrtpd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX __m256d _mm256_and_pd(__m256d __a, __m256d __b) { return (__m256d)((__v4di)__a & (__v4di)__b); }
__NPKCEE_AVX __m256d _mm256_andnot_pd(__m256d __a, __m256d __b) { return (__m256d)(~(__v4di)__a & (__v4di)__b); }
__NPKCEE_AVX __m256d _mm256_or_pd(__m256d __a, __m256d __b) { return (__m256d)((__v4di)__a | (__v4di)__b); }
__NPKCEE_AVX __m256d _mm256_xor_pd(__m256d __a, __m256d __b) { return (__m256d)((__v4di)__a ^ (__v4di)__b); }
__NPKCEE_AVX __m256d _mm256_blendv_pd(__m256d __a, __m256d __b, __m256d __m) { __v4di __w = (__v4di)__m < 0; return (__m256d)((__v4di)__a & ~__w | (__v4di)__b & __w); }
__NPKCEE_AVX __m256 _mm256_rsqrt_ps(__m256 __a) { __m256 __r; __asm__("vrsqrtps %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX __m256 _mm256_rcp_ps(__m256 __a) { __m256 __r; __asm__("vrcpps %1, %0" : "=x"(__r) : "x"(__a)); return __r; }

#define _mm256_blend_ps(__a, __b, __n) (__extension__({ __m256 __r; __asm__("vblendps %3, %2, %1, %0" : "=x"(__r) : "x"((__m256)(__a)), "x"((__m256)(__b)), "i"(__n)); __r; }))
#define _mm256_cmp_ps(__a, __b, __n) (__extension__({ __m256 __r; __asm__("vcmpps %3, %2, %1, %0" : "=x"(__r) : "x"((__m256)(__a)), "x"((__m256)(__b)), "i"(__n)); __r; }))
#define _mm256_shuffle_ps(__a, __b, __n) (__extension__({ __m256 __r; __asm__("vshufps %3, %2, %1, %0" : "=x"(__r) : "x"((__m256)(__a)), "x"((__m256)(__b)), "i"(__n)); __r; }))
#define _mm256_round_ps(__a, __n) (__extension__({ __m256 __r; __asm__("vroundps %2, %1, %0" : "=x"(__r) : "x"((__m256)(__a)), "i"(__n)); __r; }))
#define _mm256_permute_ps(__a, __n) (__extension__({ __m256 __r; __asm__("vpermilps %2, %1, %0" : "=x"(__r) : "x"((__m256)(__a)), "i"(__n)); __r; }))
#define _mm256_permute2f128_ps(__a, __b, __n) (__extension__({ __m256 __r; __asm__("vperm2f128 %3, %2, %1, %0" : "=x"(__r) : "x"((__m256)(__a)), "x"((__m256)(__b)), "i"(__n)); __r; }))
#define _mm256_ceil_ps(__a) _mm256_round_ps((__a), _MM_FROUND_CEIL)
#define _mm256_floor_ps(__a) _mm256_round_ps((__a), _MM_FROUND_FLOOR)
#define _mm256_blend_pd(__a, __b, __n) (__extension__({ __m256d __r; __asm__("vblendpd %3, %2, %1, %0" : "=x"(__r) : "x"((__m256d)(__a)), "x"((__m256d)(__b)), "i"(__n)); __r; }))
#define _mm256_cmp_pd(__a, __b, __n) (__extension__({ __m256d __r; __asm__("vcmppd %3, %2, %1, %0" : "=x"(__r) : "x"((__m256d)(__a)), "x"((__m256d)(__b)), "i"(__n)); __r; }))
#define _mm256_shuffle_pd(__a, __b, __n) (__extension__({ __m256d __r; __asm__("vshufpd %3, %2, %1, %0" : "=x"(__r) : "x"((__m256d)(__a)), "x"((__m256d)(__b)), "i"(__n)); __r; }))
#define _mm256_round_pd(__a, __n) (__extension__({ __m256d __r; __asm__("vroundpd %2, %1, %0" : "=x"(__r) : "x"((__m256d)(__a)), "i"(__n)); __r; }))
#define _mm256_permute_pd(__a, __n) (__extension__({ __m256d __r; __asm__("vpermilpd %2, %1, %0" : "=x"(__r) : "x"((__m256d)(__a)), "i"(__n)); __r; }))
#define _mm256_permute2f128_pd(__a, __b, __n) (__extension__({ __m256d __r; __asm__("vperm2f128 %3, %2, %1, %0" : "=x"(__r) : "x"((__m256d)(__a)), "x"((__m256d)(__b)), "i"(__n)); __r; }))
#define _mm256_ceil_pd(__a) _mm256_round_pd((__a), _MM_FROUND_CEIL)
#define _mm256_floor_pd(__a) _mm256_round_pd((__a), _MM_FROUND_FLOOR)
#define _mm256_dp_ps(__a, __b, __n) (__extension__({ __m256 __r; __asm__("vdpps %3, %2, %1, %0" : "=x"(__r) : "x"((__m256)(__a)), "x"((__m256)(__b)), "i"(__n)); __r; }))
#define _mm256_permute2f128_si256(__a, __b, __n) (__extension__({ __m256i __r; __asm__("vperm2f128 %3, %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "x"((__m256i)(__b)), "i"(__n)); __r; }))
#define _mm_cmp_ps(__a, __b, __n) (__extension__({ __m128 __r; __asm__("vcmpps %3, %2, %1, %0" : "=x"(__r) : "x"((__m128)(__a)), "x"((__m128)(__b)), "i"(__n)); __r; }))
#define _mm_permute_ps(__a, __n) (__extension__({ __m128 __r; __asm__("vpermilps %2, %1, %0" : "=x"(__r) : "x"((__m128)(__a)), "i"(__n)); __r; }))
#define _mm_cmp_pd(__a, __b, __n) (__extension__({ __m128d __r; __asm__("vcmppd %3, %2, %1, %0" : "=x"(__r) : "x"((__m128d)(__a)), "x"((__m128d)(__b)), "i"(__n)); __r; }))
#define _mm_permute_pd(__a, __n) (__extension__({ __m128d __r; __asm__("vpermilpd %2, %1, %0" : "=x"(__r) : "x"((__m128d)(__a)), "i"(__n)); __r; }))
#define _mm_cmp_ss(__a, __b, __n) (__extension__({ __m128 __r; __asm__("vcmpss %3, %2, %1, %0" : "=x"(__r) : "x"((__m128)(__a)), "x"((__m128)(__b)), "i"(__n)); __r; }))
#define _mm_cmp_sd(__a, __b, __n) (__extension__({ __m128d __r; __asm__("vcmpsd %3, %2, %1, %0" : "=x"(__r) : "x"((__m128d)(__a)), "x"((__m128d)(__b)), "i"(__n)); __r; }))

// What to compare for. Those that end in Q say nothing of a NaN, and those in S raise a flag.
#define _CMP_EQ_OQ 0
#define _CMP_LT_OS 1
#define _CMP_LE_OS 2
#define _CMP_UNORD_Q 3
#define _CMP_NEQ_UQ 4
#define _CMP_NLT_US 5
#define _CMP_NLE_US 6
#define _CMP_ORD_Q 7
#define _CMP_EQ_UQ 8
#define _CMP_NGE_US 9
#define _CMP_NGT_US 10
#define _CMP_FALSE_OQ 11
#define _CMP_NEQ_OQ 12
#define _CMP_GE_OS 13
#define _CMP_GT_OS 14
#define _CMP_TRUE_UQ 15
#define _CMP_EQ_OS 16
#define _CMP_LT_OQ 17
#define _CMP_LE_OQ 18
#define _CMP_UNORD_S 19
#define _CMP_NEQ_US 20
#define _CMP_NLT_UQ 21
#define _CMP_NLE_UQ 22
#define _CMP_ORD_S 23
#define _CMP_EQ_US 24
#define _CMP_NGE_UQ 25
#define _CMP_NGT_UQ 26
#define _CMP_FALSE_OS 27
#define _CMP_NEQ_OS 28
#define _CMP_GE_OQ 29
#define _CMP_GT_OQ 30
#define _CMP_TRUE_US 31

// --- from one kind of number to another --------------------------------------------------------------------
__NPKCEE_AVX __m256d _mm256_cvtepi32_pd(__m128i __a) { __m256d __r; __asm__("vcvtdq2pd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX __m256 _mm256_cvtepi32_ps(__m256i __a) { __m256 __r; __asm__("vcvtdq2ps %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX __m128 _mm256_cvtpd_ps(__m256d __a) { __m128 __r; __asm__("vcvtpd2psy %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX __m256i _mm256_cvtps_epi32(__m256 __a) { __m256i __r; __asm__("vcvtps2dq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX __m256d _mm256_cvtps_pd(__m128 __a) { __m256d __r; __asm__("vcvtps2pd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX __m128i _mm256_cvttpd_epi32(__m256d __a) { __m128i __r; __asm__("vcvttpd2dqy %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX __m128i _mm256_cvtpd_epi32(__m256d __a) { __m128i __r; __asm__("vcvtpd2dqy %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX __m256i _mm256_cvttps_epi32(__m256 __a) { __m256i __r; __asm__("vcvttps2dq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX double _mm256_cvtsd_f64(__m256d __a) { return __a[0]; }
__NPKCEE_AVX float _mm256_cvtss_f32(__m256 __a) { return __a[0]; }
__NPKCEE_AVX int _mm256_cvtsi256_si32(__m256i __a) { return ((__v8si)__a)[0]; }

// --- halves and elements -----------------------------------------------------------------------------------
#define _mm256_extractf128_ps(__a, __n) (__extension__({ __m128 __r; __asm__("vextractf128 %2, %1, %0" : "=x"(__r) : "x"((__m256)(__a)), "i"((__n) & 1)); __r; }))
#define _mm256_insertf128_ps(__a, __b, __n) (__extension__({ __m256 __r; __asm__("vinsertf128 %3, %2, %1, %0" : "=x"(__r) : "x"((__m256)(__a)), "x"((__m128)(__b)), "i"((__n) & 1)); __r; }))
#define _mm256_extractf128_pd(__a, __n) (__extension__({ __m128d __r; __asm__("vextractf128 %2, %1, %0" : "=x"(__r) : "x"((__m256d)(__a)), "i"((__n) & 1)); __r; }))
#define _mm256_insertf128_pd(__a, __b, __n) (__extension__({ __m256d __r; __asm__("vinsertf128 %3, %2, %1, %0" : "=x"(__r) : "x"((__m256d)(__a)), "x"((__m128d)(__b)), "i"((__n) & 1)); __r; }))
#define _mm256_extractf128_si256(__a, __n) (__extension__({ __m128i __r; __asm__("vextractf128 %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "i"((__n) & 1)); __r; }))
#define _mm256_insertf128_si256(__a, __b, __n) (__extension__({ __m256i __r; __asm__("vinsertf128 %3, %2, %1, %0" : "=x"(__r) : "x"((__m256i)(__a)), "x"((__m128i)(__b)), "i"((__n) & 1)); __r; }))
__NPKCEE_AVX int _mm256_extract_epi8(__m256i __a, int __n) { return ((__v32qu)__a)[__n & 31]; }
__NPKCEE_AVX __m256i _mm256_insert_epi8(__m256i __a, char __b, int __n) { __v32qi __r = (__v32qi)__a; __r[__n & 31] = __b; return (__m256i)__r; }
__NPKCEE_AVX int _mm256_extract_epi16(__m256i __a, int __n) { return ((__v16hu)__a)[__n & 15]; }
__NPKCEE_AVX __m256i _mm256_insert_epi16(__m256i __a, short __b, int __n) { __v16hi __r = (__v16hi)__a; __r[__n & 15] = __b; return (__m256i)__r; }
__NPKCEE_AVX int _mm256_extract_epi32(__m256i __a, int __n) { return ((__v8si)__a)[__n & 7]; }
__NPKCEE_AVX __m256i _mm256_insert_epi32(__m256i __a, int __b, int __n) { __v8si __r = (__v8si)__a; __r[__n & 7] = __b; return (__m256i)__r; }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_AVX long long _mm256_extract_epi64(__m256i __a, int __n) { return ((__v4di)__a)[__n & 3]; }
__NPKCEE_AVX __m256i _mm256_insert_epi64(__m256i __a, long long __b, int __n) { __v4di __r = (__v4di)__a; __r[__n & 3] = __b; return (__m256i)__r; }
#endif
__NPKCEE_AVX __m256d _mm256_castps_pd(__m256 __a) { return (__m256d)__a; }
__NPKCEE_AVX __m256i _mm256_castps_si256(__m256 __a) { return (__m256i)__a; }
__NPKCEE_AVX __m256 _mm256_castpd_ps(__m256d __a) { return (__m256)__a; }
__NPKCEE_AVX __m256i _mm256_castpd_si256(__m256d __a) { return (__m256i)__a; }
__NPKCEE_AVX __m256 _mm256_castsi256_ps(__m256i __a) { return (__m256)__a; }
__NPKCEE_AVX __m256d _mm256_castsi256_pd(__m256i __a) { return (__m256d)__a; }
__NPKCEE_AVX __m128 _mm256_castps256_ps128(__m256 __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3); }
__NPKCEE_AVX __m256 _mm256_castps128_ps256(__m128 __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, -1, -1, -1, -1); }
__NPKCEE_AVX __m256 _mm256_zextps128_ps256(__m128 __a) { __m128 __z = { 0 }; return __builtin_shufflevector(__a, __z, 0, 1, 2, 3, 4, 5, 6, 7); }
__NPKCEE_AVX __m256 _mm256_set_m128(__m128 __b, __m128 __a) { return __builtin_shufflevector(__a, __b, 0, 1, 2, 3, 4, 5, 6, 7); }
__NPKCEE_AVX __m256 _mm256_setr_m128(__m128 __a, __m128 __b) { return __builtin_shufflevector(__a, __b, 0, 1, 2, 3, 4, 5, 6, 7); }
__NPKCEE_AVX __m128d _mm256_castpd256_pd128(__m256d __a) { return __builtin_shufflevector(__a, __a, 0, 1); }
__NPKCEE_AVX __m256d _mm256_castpd128_pd256(__m128d __a) { return __builtin_shufflevector(__a, __a, 0, 1, -1, -1); }
__NPKCEE_AVX __m256d _mm256_zextpd128_pd256(__m128d __a) { __m128d __z = { 0 }; return __builtin_shufflevector(__a, __z, 0, 1, 2, 3); }
__NPKCEE_AVX __m256d _mm256_set_m128d(__m128d __b, __m128d __a) { return __builtin_shufflevector(__a, __b, 0, 1, 2, 3); }
__NPKCEE_AVX __m256d _mm256_setr_m128d(__m128d __a, __m128d __b) { return __builtin_shufflevector(__a, __b, 0, 1, 2, 3); }
__NPKCEE_AVX __m128i _mm256_castsi256_si128(__m256i __a) { return __builtin_shufflevector(__a, __a, 0, 1); }
__NPKCEE_AVX __m256i _mm256_castsi128_si256(__m128i __a) { return __builtin_shufflevector(__a, __a, 0, 1, -1, -1); }
__NPKCEE_AVX __m256i _mm256_zextsi128_si256(__m128i __a) { __m128i __z = { 0 }; return __builtin_shufflevector(__a, __z, 0, 1, 2, 3); }
__NPKCEE_AVX __m256i _mm256_set_m128i(__m128i __b, __m128i __a) { return __builtin_shufflevector(__a, __b, 0, 1, 2, 3); }
__NPKCEE_AVX __m256i _mm256_setr_m128i(__m128i __a, __m128i __b) { return __builtin_shufflevector(__a, __b, 0, 1, 2, 3); }

// --- one after the other -----------------------------------------------------------------------------------
__NPKCEE_AVX __m256 _mm256_unpackhi_ps(__m256 __a, __m256 __b) { return __builtin_shufflevector(__a, __b, 2, 10, 3, 11, 6, 14, 7, 15); }
__NPKCEE_AVX __m256 _mm256_unpacklo_ps(__m256 __a, __m256 __b) { return __builtin_shufflevector(__a, __b, 0, 8, 1, 9, 4, 12, 5, 13); }
__NPKCEE_AVX __m256 _mm256_permutevar_ps(__m256 __a, __m256i __b) { __m256 __r; __asm__("vpermilps %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m128 _mm_permutevar_ps(__m128 __a, __m128i __b) { __m128 __r; __asm__("vpermilps %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m256d _mm256_unpackhi_pd(__m256d __a, __m256d __b) { return __builtin_shufflevector(__a, __b, 1, 5, 3, 7); }
__NPKCEE_AVX __m256d _mm256_unpacklo_pd(__m256d __a, __m256d __b) { return __builtin_shufflevector(__a, __b, 0, 4, 2, 6); }
__NPKCEE_AVX __m256d _mm256_permutevar_pd(__m256d __a, __m256i __b) { __m256d __r; __asm__("vpermilpd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m128d _mm_permutevar_pd(__m128d __a, __m128i __b) { __m128d __r; __asm__("vpermilpd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_AVX __m256 _mm256_movehdup_ps(__m256 __a) { return __builtin_shufflevector(__a, __a, 1, 1, 3, 3, 5, 5, 7, 7); }
__NPKCEE_AVX __m256 _mm256_moveldup_ps(__m256 __a) { return __builtin_shufflevector(__a, __a, 0, 0, 2, 2, 4, 4, 6, 6); }
__NPKCEE_AVX __m256d _mm256_movedup_pd(__m256d __a) { return __builtin_shufflevector(__a, __a, 0, 0, 2, 2); }

// --- memory ------------------------------------------------------------------------------------------------
__NPKCEE_AVX __m256 _mm256_load_ps(const float *__p) { return *(const __m256 *)__p; }
__NPKCEE_AVX __m256 _mm256_loadu_ps(const float *__p) { return ((const struct __npkcee_m256_u *)__p)->__v; }
__NPKCEE_AVX void _mm256_store_ps(float *__p, __m256 __a) { *(__m256 *)__p = __a; }
__NPKCEE_AVX void _mm256_storeu_ps(float *__p, __m256 __a) { ((struct __npkcee_m256_u *)__p)->__v = __a; }
__NPKCEE_AVX void _mm256_stream_ps(float *__p, __m256 __a) { __asm__("vmovntps %1, %0" : "=m"(*(__m256 *)__p) : "x"(__a)); }
__NPKCEE_AVX __m256d _mm256_load_pd(const double *__p) { return *(const __m256d *)__p; }
__NPKCEE_AVX __m256d _mm256_loadu_pd(const double *__p) { return ((const struct __npkcee_m256d_u *)__p)->__v; }
__NPKCEE_AVX void _mm256_store_pd(double *__p, __m256d __a) { *(__m256d *)__p = __a; }
__NPKCEE_AVX void _mm256_storeu_pd(double *__p, __m256d __a) { ((struct __npkcee_m256d_u *)__p)->__v = __a; }
__NPKCEE_AVX void _mm256_stream_pd(double *__p, __m256d __a) { __asm__("vmovntpd %1, %0" : "=m"(*(__m256d *)__p) : "x"(__a)); }
__NPKCEE_AVX __m256i _mm256_load_si256(const __m256i *__p) { return *(const __m256i *)__p; }
__NPKCEE_AVX __m256i _mm256_loadu_si256(const __m256i *__p) { return ((const struct __npkcee_m256i_u *)__p)->__v; }
__NPKCEE_AVX void _mm256_store_si256(__m256i *__p, __m256i __a) { *(__m256i *)__p = __a; }
__NPKCEE_AVX void _mm256_storeu_si256(__m256i *__p, __m256i __a) { ((struct __npkcee_m256i_u *)__p)->__v = __a; }
__NPKCEE_AVX void _mm256_stream_si256(__m256i *__p, __m256i __a) { __asm__("vmovntdq %1, %0" : "=m"(*(__m256i *)__p) : "x"(__a)); }
__NPKCEE_AVX __m256i _mm256_lddqu_si256(const __m256i *__p) { return ((const struct __npkcee_m256i_u *)__p)->__v; }
__NPKCEE_AVX __m256 _mm256_broadcast_ss(const float *__p) { float __x = *__p; return (__m256){ __x, __x, __x, __x, __x, __x, __x, __x }; }
__NPKCEE_AVX __m128 _mm_broadcast_ss(const float *__p) { float __x = *__p; return (__m128){ __x, __x, __x, __x }; }
__NPKCEE_AVX __m256d _mm256_broadcast_sd(const double *__p) { double __x = *__p; return (__m256d){ __x, __x, __x, __x }; }
__NPKCEE_AVX __m256 _mm256_broadcast_ps(const __m128 *__p) { __m128 __x = ((const struct __npkcee_m128_u *)__p)->__v; return __builtin_shufflevector(__x, __x, 0, 1, 2, 3, 0, 1, 2, 3); }
__NPKCEE_AVX __m256d _mm256_broadcast_pd(const __m128d *__p) { __m128d __x = ((const struct __npkcee_m128d_u *)__p)->__v; return __builtin_shufflevector(__x, __x, 0, 1, 0, 1); }
__NPKCEE_AVX __m256 _mm256_maskload_ps(const float *__p, __m256i __m) { __m256 __r; __asm__("vmaskmovps %1, %2, %0" : "=x"(__r) : "m"(*(__m256 *)__p), "x"(__m)); return __r; }
__NPKCEE_AVX void _mm256_maskstore_ps(float *__p, __m256i __m, __m256 __a) { __asm__("vmaskmovps %2, %1, %0" : "+m"(*(__m256 *)__p) : "x"(__m), "x"(__a)); }
__NPKCEE_AVX __m128 _mm_maskload_ps(const float *__p, __m128i __m) { __m128 __r; __asm__("vmaskmovps %1, %2, %0" : "=x"(__r) : "m"(*(__m128 *)__p), "x"(__m)); return __r; }
__NPKCEE_AVX void _mm_maskstore_ps(float *__p, __m128i __m, __m128 __a) { __asm__("vmaskmovps %2, %1, %0" : "+m"(*(__m128 *)__p) : "x"(__m), "x"(__a)); }
__NPKCEE_AVX __m256d _mm256_maskload_pd(const double *__p, __m256i __m) { __m256d __r; __asm__("vmaskmovpd %1, %2, %0" : "=x"(__r) : "m"(*(__m256d *)__p), "x"(__m)); return __r; }
__NPKCEE_AVX void _mm256_maskstore_pd(double *__p, __m256i __m, __m256d __a) { __asm__("vmaskmovpd %2, %1, %0" : "+m"(*(__m256d *)__p) : "x"(__m), "x"(__a)); }
__NPKCEE_AVX __m128d _mm_maskload_pd(const double *__p, __m128i __m) { __m128d __r; __asm__("vmaskmovpd %1, %2, %0" : "=x"(__r) : "m"(*(__m128d *)__p), "x"(__m)); return __r; }
__NPKCEE_AVX void _mm_maskstore_pd(double *__p, __m128i __m, __m128d __a) { __asm__("vmaskmovpd %2, %1, %0" : "+m"(*(__m128d *)__p) : "x"(__m), "x"(__a)); }
__NPKCEE_AVX __m256 _mm256_loadu2_m128(const float *__q, const float *__p) { return _mm256_set_m128(_mm_loadu_ps(__q), _mm_loadu_ps(__p)); }
__NPKCEE_AVX void _mm256_storeu2_m128(float *__q, float *__p, __m256 __a) { _mm_storeu_ps(__p, _mm256_extractf128_ps(__a, 0)); _mm_storeu_ps(__q, _mm256_extractf128_ps(__a, 1)); }
__NPKCEE_AVX __m256d _mm256_loadu2_m128d(const double *__q, const double *__p) { return _mm256_set_m128d(_mm_loadu_pd(__q), _mm_loadu_pd(__p)); }
__NPKCEE_AVX void _mm256_storeu2_m128d(double *__q, double *__p, __m256d __a) { _mm_storeu_pd(__p, _mm256_extractf128_pd(__a, 0)); _mm_storeu_pd(__q, _mm256_extractf128_pd(__a, 1)); }
__NPKCEE_AVX __m256i _mm256_loadu2_m128i(const __m128i *__q, const __m128i *__p) { return _mm256_set_m128i(_mm_loadu_si128(__q), _mm_loadu_si128(__p)); }
__NPKCEE_AVX void _mm256_storeu2_m128i(__m128i *__q, __m128i *__p, __m256i __a) { _mm_storeu_si128(__p, _mm256_extractf128_si256(__a, 0)); _mm_storeu_si128(__q, _mm256_extractf128_si256(__a, 1)); }

// --- questions ---------------------------------------------------------------------------------------------
__NPKCEE_AVX int _mm256_testz_si256(__m256i __a, __m256i __b) { unsigned char __r; __asm__("vptest %2, %1; sete %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm256_testz_ps(__m256 __a, __m256 __b) { unsigned char __r; __asm__("vtestps %2, %1; sete %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm_testz_ps(__m128 __a, __m128 __b) { unsigned char __r; __asm__("vtestps %2, %1; sete %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm256_testz_pd(__m256d __a, __m256d __b) { unsigned char __r; __asm__("vtestpd %2, %1; sete %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm_testz_pd(__m128d __a, __m128d __b) { unsigned char __r; __asm__("vtestpd %2, %1; sete %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm256_testc_si256(__m256i __a, __m256i __b) { unsigned char __r; __asm__("vptest %2, %1; setc %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm256_testc_ps(__m256 __a, __m256 __b) { unsigned char __r; __asm__("vtestps %2, %1; setc %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm_testc_ps(__m128 __a, __m128 __b) { unsigned char __r; __asm__("vtestps %2, %1; setc %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm256_testc_pd(__m256d __a, __m256d __b) { unsigned char __r; __asm__("vtestpd %2, %1; setc %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm_testc_pd(__m128d __a, __m128d __b) { unsigned char __r; __asm__("vtestpd %2, %1; setc %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm256_testnzc_si256(__m256i __a, __m256i __b) { unsigned char __r; __asm__("vptest %2, %1; seta %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm256_testnzc_ps(__m256 __a, __m256 __b) { unsigned char __r; __asm__("vtestps %2, %1; seta %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm_testnzc_ps(__m128 __a, __m128 __b) { unsigned char __r; __asm__("vtestps %2, %1; seta %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm256_testnzc_pd(__m256d __a, __m256d __b) { unsigned char __r; __asm__("vtestpd %2, %1; seta %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm_testnzc_pd(__m128d __a, __m128d __b) { unsigned char __r; __asm__("vtestpd %2, %1; seta %0" : "=q"(__r) : "x"(__a), "x"(__b) : "cc"); return __r; }
__NPKCEE_AVX int _mm256_movemask_ps(__m256 __a) { int __r; __asm__("vmovmskps %1, %0" : "=r"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX int _mm256_movemask_pd(__m256d __a) { int __r; __asm__("vmovmskpd %1, %0" : "=r"(__r) : "x"(__a)); return __r; }
__NPKCEE_AVX void _mm256_zeroall(void) { __asm__ __volatile__("vzeroall" : : : "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8", "xmm9", "xmm10", "xmm11", "xmm12", "xmm13", "xmm14", "xmm15"); }
__NPKCEE_AVX void _mm256_zeroupper(void) { __asm__ __volatile__("vzeroupper" : : : "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8", "xmm9", "xmm10", "xmm11", "xmm12", "xmm13", "xmm14", "xmm15"); }

// --- made of numbers ---------------------------------------------------------------------------------------
__NPKCEE_AVX __m256 _mm256_setzero_ps(void) { return (__m256){ 0 }; }
__NPKCEE_AVX __m256 _mm256_undefined_ps(void) { __m256 __a; __asm__("" : "=x"(__a)); return __a; }
__NPKCEE_AVX __m256d _mm256_setzero_pd(void) { return (__m256d){ 0 }; }
__NPKCEE_AVX __m256d _mm256_undefined_pd(void) { __m256d __a; __asm__("" : "=x"(__a)); return __a; }
__NPKCEE_AVX __m256i _mm256_setzero_si256(void) { return (__m256i){ 0 }; }
__NPKCEE_AVX __m256i _mm256_undefined_si256(void) { __m256i __a; __asm__("" : "=x"(__a)); return __a; }
__NPKCEE_AVX __m256 _mm256_setr_ps(float __a, float __b, float __c, float __d, float __e, float __f, float __g, float __h) { return (__m256)(__v8sf){ __a, __b, __c, __d, __e, __f, __g, __h }; }
__NPKCEE_AVX __m256 _mm256_set_ps(float __a, float __b, float __c, float __d, float __e, float __f, float __g, float __h) { return (__m256)(__v8sf){ __h, __g, __f, __e, __d, __c, __b, __a }; }
__NPKCEE_AVX __m256 _mm256_set1_ps(float __a) { return (__m256)(__v8sf){ __a, __a, __a, __a, __a, __a, __a, __a }; }
__NPKCEE_AVX __m256d _mm256_setr_pd(double __a, double __b, double __c, double __d) { return (__m256d)(__v4df){ __a, __b, __c, __d }; }
__NPKCEE_AVX __m256d _mm256_set_pd(double __a, double __b, double __c, double __d) { return (__m256d)(__v4df){ __d, __c, __b, __a }; }
__NPKCEE_AVX __m256d _mm256_set1_pd(double __a) { return (__m256d)(__v4df){ __a, __a, __a, __a }; }
__NPKCEE_AVX __m256i _mm256_setr_epi32(int __a, int __b, int __c, int __d, int __e, int __f, int __g, int __h) { return (__m256i)(__v8si){ __a, __b, __c, __d, __e, __f, __g, __h }; }
__NPKCEE_AVX __m256i _mm256_set_epi32(int __a, int __b, int __c, int __d, int __e, int __f, int __g, int __h) { return (__m256i)(__v8si){ __h, __g, __f, __e, __d, __c, __b, __a }; }
__NPKCEE_AVX __m256i _mm256_set1_epi32(int __a) { return (__m256i)(__v8si){ __a, __a, __a, __a, __a, __a, __a, __a }; }
__NPKCEE_AVX __m256i _mm256_setr_epi16(short __a, short __b, short __c, short __d, short __e, short __f, short __g, short __h, short __i, short __j, short __k, short __l, short __m, short __n, short __o, short __p) { return (__m256i)(__v16hi){ __a, __b, __c, __d, __e, __f, __g, __h, __i, __j, __k, __l, __m, __n, __o, __p }; }
__NPKCEE_AVX __m256i _mm256_set_epi16(short __a, short __b, short __c, short __d, short __e, short __f, short __g, short __h, short __i, short __j, short __k, short __l, short __m, short __n, short __o, short __p) { return (__m256i)(__v16hi){ __p, __o, __n, __m, __l, __k, __j, __i, __h, __g, __f, __e, __d, __c, __b, __a }; }
__NPKCEE_AVX __m256i _mm256_set1_epi16(short __a) { return (__m256i)(__v16hi){ __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a }; }
__NPKCEE_AVX __m256i _mm256_setr_epi8(char __a0, char __a1, char __a2, char __a3, char __a4, char __a5, char __a6, char __a7, char __b0, char __b1, char __b2, char __b3, char __b4, char __b5, char __b6, char __b7, char __c0, char __c1, char __c2, char __c3, char __c4, char __c5, char __c6, char __c7, char __d0, char __d1, char __d2, char __d3, char __d4, char __d5, char __d6, char __d7) { return (__m256i)(__v32qi){ __a0, __a1, __a2, __a3, __a4, __a5, __a6, __a7, __b0, __b1, __b2, __b3, __b4, __b5, __b6, __b7, __c0, __c1, __c2, __c3, __c4, __c5, __c6, __c7, __d0, __d1, __d2, __d3, __d4, __d5, __d6, __d7 }; }
__NPKCEE_AVX __m256i _mm256_set_epi8(char __a0, char __a1, char __a2, char __a3, char __a4, char __a5, char __a6, char __a7, char __b0, char __b1, char __b2, char __b3, char __b4, char __b5, char __b6, char __b7, char __c0, char __c1, char __c2, char __c3, char __c4, char __c5, char __c6, char __c7, char __d0, char __d1, char __d2, char __d3, char __d4, char __d5, char __d6, char __d7) { return (__m256i)(__v32qi){ __d7, __d6, __d5, __d4, __d3, __d2, __d1, __d0, __c7, __c6, __c5, __c4, __c3, __c2, __c1, __c0, __b7, __b6, __b5, __b4, __b3, __b2, __b1, __b0, __a7, __a6, __a5, __a4, __a3, __a2, __a1, __a0 }; }
__NPKCEE_AVX __m256i _mm256_set1_epi8(char __a) { return (__m256i)(__v32qi){ __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a }; }
__NPKCEE_AVX __m256i _mm256_setr_epi64x(long long __a, long long __b, long long __c, long long __d) { return (__m256i)(__v4di){ __a, __b, __c, __d }; }
__NPKCEE_AVX __m256i _mm256_set_epi64x(long long __a, long long __b, long long __c, long long __d) { return (__m256i)(__v4di){ __d, __c, __b, __a }; }
__NPKCEE_AVX __m256i _mm256_set1_epi64x(long long __a) { return (__m256i)(__v4di){ __a, __a, __a, __a }; }

#endif
