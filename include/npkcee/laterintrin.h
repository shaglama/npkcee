// What came after AVX2 for 16 and 32 bytes at a time, and AMX: hashes, ciphers, fields with 256 elements, and sums of products.
// Written from Intel's Intrinsics Guide and the instructions' own descriptions. {vex} says that it isn't AVX-512's instruction of that name.
#ifndef __NPKCEE_LATERINTRIN_H
#define __NPKCEE_LATERINTRIN_H
#pragma npkcee later

#include <avx512fp16intrin.h>
#include <avx512moreintrin.h>
#include <avx10intrin.h>

#define __NPKCEE_SHA __NPKCEE_TARGET("sha")
#define __NPKCEE_LAST __NPKCEE_TARGET("avx")
#define __NPKCEE_VAES __NPKCEE_TARGET("vaes")
#define __NPKCEE_VAES5 __NPKCEE_TARGET("vaes,avx512f")
#define __NPKCEE_FIELD __NPKCEE_TARGET("gfni")
#define __NPKCEE_FIELD2 __NPKCEE_TARGET("gfni,avx")
#define __NPKCEE_FIELD5 __NPKCEE_TARGET("gfni,avx512f")
#define __NPKCEE_NNI __NPKCEE_TARGET("avxvnni")
#define __NPKCEE_NNI8 __NPKCEE_TARGET("avxvnniint8")
#define __NPKCEE_NNI16 __NPKCEE_TARGET("avxvnniint16")
#define __NPKCEE_FMA52 __NPKCEE_TARGET("avxifma")
#define __NPKCEE_NE __NPKCEE_TARGET("avxneconvert")

// --- SHA-1 and SHA-256 ----------------------------------------------------------------------------------------
__NPKCEE_SHA __m128i _mm_sha1msg1_epu32(__m128i __a, __m128i __b) { __asm__("sha1msg1 %1, %0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SHA __m128i _mm_sha1msg2_epu32(__m128i __a, __m128i __b) { __asm__("sha1msg2 %1, %0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SHA __m128i _mm_sha1nexte_epu32(__m128i __a, __m128i __b) { __asm__("sha1nexte %1, %0" : "+x"(__a) : "x"(__b)); return __a; }
#define _mm_sha1rnds4_epu32(__a, __b, __n) (__extension__({ __m128i __r = (__m128i)(__a); __asm__("sha1rnds4 %2, %1, %0" : "+x"(__r) : "x"((__m128i)(__b)), "i"(__n)); __r; }))
__NPKCEE_SHA __m128i _mm_sha256msg1_epu32(__m128i __a, __m128i __b) { __asm__("sha256msg1 %1, %0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SHA __m128i _mm_sha256msg2_epu32(__m128i __a, __m128i __b) { __asm__("sha256msg2 %1, %0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SHA __m128i _mm_sha256rnds2_epu32(__m128i __a, __m128i __b, __m128i __c) { __asm__("sha256rnds2 %2, %1, %0" : "+x"(__a) : "x"(__b), "Yz"(__c)); return __a; }

// --- SHA-512, SM3 and SM4 ----------------------------------------------------------------------------------------
__NPKCEE_LAST __m256i _mm256_sha512msg1_epi64(__m256i __a, __m128i __b) { __asm__("vsha512msg1 %1, %0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_LAST __m256i _mm256_sha512msg2_epi64(__m256i __a, __m256i __b) { __asm__("vsha512msg2 %1, %0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_LAST __m256i _mm256_sha512rnds2_epi64(__m256i __a, __m256i __b, __m128i __c) { __asm__("vsha512rnds2 %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_LAST __m128i _mm_sm3msg1_epi32(__m128i __a, __m128i __b, __m128i __c) { __asm__("vsm3msg1 %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_LAST __m128i _mm_sm3msg2_epi32(__m128i __a, __m128i __b, __m128i __c) { __asm__("vsm3msg2 %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
#define _mm_sm3rnds2_epi32(__a, __b, __c, __n) \
    (__extension__({ __m128i __r = (__m128i)(__a); __asm__("vsm3rnds2 %3, %2, %1, %0" : "+x"(__r) : "x"((__m128i)(__b)), "x"((__m128i)(__c)), "i"(__n)); __r; }))
__NPKCEE_LAST __m128i _mm_sm4key4_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vsm4key4 %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_LAST __m256i _mm256_sm4key4_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vsm4key4 %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_LAST __m128i _mm_sm4rnds4_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vsm4rnds4 %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_LAST __m256i _mm256_sm4rnds4_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vsm4rnds4 %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }

// --- AES, and products without carries ----------------------------------------------------------------------------------------
__NPKCEE_VAES __m256i _mm256_aesenc_epi128(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vaesenc ") }
__NPKCEE_VAES __m256i _mm256_aesenclast_epi128(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vaesenclast ") }
__NPKCEE_VAES __m256i _mm256_aesdec_epi128(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vaesdec ") }
__NPKCEE_VAES __m256i _mm256_aesdeclast_epi128(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vaesdeclast ") }
__NPKCEE_VAES5 __m512i _mm512_aesenc_epi128(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vaesenc ") }
__NPKCEE_VAES5 __m512i _mm512_aesenclast_epi128(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vaesenclast ") }
__NPKCEE_VAES5 __m512i _mm512_aesdec_epi128(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vaesdec ") }
__NPKCEE_VAES5 __m512i _mm512_aesdeclast_epi128(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vaesdeclast ") }
#define _mm256_clmulepi64_epi128(__a, __b, __n) __NPKCEE_2N(__m256i, "vpclmulqdq %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm512_clmulepi64_epi128(__a, __b, __n) __NPKCEE_2N(__m512i, "vpclmulqdq %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))

// --- a field with 256 elements ----------------------------------------------------------------------------------------
__NPKCEE_FIELD __m128i _mm_gf2p8mul_epi8(__m128i __a, __m128i __b) { __asm__("%vgf2p8mulb %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_FIELD2 __m256i _mm256_gf2p8mul_epi8(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vgf2p8mulb ") }
#define _mm_gf2p8affine_epi64_epi8(__a, __b, __n) \
    (__extension__({ __m128i __r = (__m128i)(__a); __asm__("%vgf2p8affineqb %2, %1, %d0" : "+x"(__r) : "x"((__m128i)(__b)), "i"(__n)); __r; }))
#define _mm_gf2p8affineinv_epi64_epi8(__a, __b, __n) \
    (__extension__({ __m128i __r = (__m128i)(__a); __asm__("%vgf2p8affineinvqb %2, %1, %d0" : "+x"(__r) : "x"((__m128i)(__b)), "i"(__n)); __r; }))
#define _mm256_gf2p8affine_epi64_epi8(__a, __b, __n) __NPKCEE_2N(__m256i, "vgf2p8affineqb %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_gf2p8affineinv_epi64_epi8(__a, __b, __n) __NPKCEE_2N(__m256i, "vgf2p8affineinvqb %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
__NPKCEE_FIELD5 __m512i _mm512_gf2p8mul_epi8(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vgf2p8mulb ") }
#define _mm512_gf2p8affine_epi64_epi8(__a, __b, __n) __NPKCEE_2N(__m512i, "vgf2p8affineqb %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_gf2p8affineinv_epi64_epi8(__a, __b, __n) __NPKCEE_2N(__m512i, "vgf2p8affineinvqb %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))

// --- sums of products ----------------------------------------------------------------------------------------
#define __NPKCEE_SUM(__i) __asm__(__i " %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a;
__NPKCEE_NNI __m256i _mm256_dpbusd_avx_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("%{vex%} vpdpbusd") }
__NPKCEE_NNI __m128i _mm_dpbusd_avx_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("%{vex%} vpdpbusd") }
__NPKCEE_NNI __m256i _mm256_dpbusds_avx_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("%{vex%} vpdpbusds") }
__NPKCEE_NNI __m128i _mm_dpbusds_avx_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("%{vex%} vpdpbusds") }
__NPKCEE_NNI __m256i _mm256_dpwssd_avx_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("%{vex%} vpdpwssd") }
__NPKCEE_NNI __m128i _mm_dpwssd_avx_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("%{vex%} vpdpwssd") }
__NPKCEE_NNI __m256i _mm256_dpwssds_avx_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("%{vex%} vpdpwssds") }
__NPKCEE_NNI __m128i _mm_dpwssds_avx_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("%{vex%} vpdpwssds") }
__NPKCEE_NNI8 __m256i _mm256_dpbssd_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpbssd") }
__NPKCEE_NNI8 __m128i _mm_dpbssd_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpbssd") }
__NPKCEE_NNI8 __m256i _mm256_dpbssds_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpbssds") }
__NPKCEE_NNI8 __m128i _mm_dpbssds_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpbssds") }
__NPKCEE_NNI8 __m256i _mm256_dpbsud_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpbsud") }
__NPKCEE_NNI8 __m128i _mm_dpbsud_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpbsud") }
__NPKCEE_NNI8 __m256i _mm256_dpbsuds_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpbsuds") }
__NPKCEE_NNI8 __m128i _mm_dpbsuds_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpbsuds") }
__NPKCEE_NNI8 __m256i _mm256_dpbuud_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpbuud") }
__NPKCEE_NNI8 __m128i _mm_dpbuud_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpbuud") }
__NPKCEE_NNI8 __m256i _mm256_dpbuuds_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpbuuds") }
__NPKCEE_NNI8 __m128i _mm_dpbuuds_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpbuuds") }
__NPKCEE_NNI16 __m256i _mm256_dpwsud_avx_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpwsud") }
__NPKCEE_NNI16 __m128i _mm_dpwsud_avx_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpwsud") }
__NPKCEE_NNI16 __m256i _mm256_dpwsud_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpwsud") }
__NPKCEE_NNI16 __m128i _mm_dpwsud_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpwsud") }
__NPKCEE_NNI16 __m256i _mm256_dpwsuds_avx_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpwsuds") }
__NPKCEE_NNI16 __m128i _mm_dpwsuds_avx_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpwsuds") }
__NPKCEE_NNI16 __m256i _mm256_dpwsuds_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpwsuds") }
__NPKCEE_NNI16 __m128i _mm_dpwsuds_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpwsuds") }
__NPKCEE_NNI16 __m256i _mm256_dpwusd_avx_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpwusd") }
__NPKCEE_NNI16 __m128i _mm_dpwusd_avx_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpwusd") }
__NPKCEE_NNI16 __m256i _mm256_dpwusd_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpwusd") }
__NPKCEE_NNI16 __m128i _mm_dpwusd_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpwusd") }
__NPKCEE_NNI16 __m256i _mm256_dpwusds_avx_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpwusds") }
__NPKCEE_NNI16 __m128i _mm_dpwusds_avx_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpwusds") }
__NPKCEE_NNI16 __m256i _mm256_dpwusds_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpwusds") }
__NPKCEE_NNI16 __m128i _mm_dpwusds_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpwusds") }
__NPKCEE_NNI16 __m256i _mm256_dpwuud_avx_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpwuud") }
__NPKCEE_NNI16 __m128i _mm_dpwuud_avx_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpwuud") }
__NPKCEE_NNI16 __m256i _mm256_dpwuud_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpwuud") }
__NPKCEE_NNI16 __m128i _mm_dpwuud_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpwuud") }
__NPKCEE_NNI16 __m256i _mm256_dpwuuds_avx_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpwuuds") }
__NPKCEE_NNI16 __m128i _mm_dpwuuds_avx_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpwuuds") }
__NPKCEE_NNI16 __m256i _mm256_dpwuuds_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("vpdpwuuds") }
__NPKCEE_NNI16 __m128i _mm_dpwuuds_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("vpdpwuuds") }
__NPKCEE_FMA52 __m256i _mm256_madd52lo_avx_epu64(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("%{vex%} vpmadd52luq") }
__NPKCEE_FMA52 __m128i _mm_madd52lo_avx_epu64(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("%{vex%} vpmadd52luq") }
__NPKCEE_FMA52 __m256i _mm256_madd52hi_avx_epu64(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_SUM("%{vex%} vpmadd52huq") }
__NPKCEE_FMA52 __m128i _mm_madd52hi_avx_epu64(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_SUM("%{vex%} vpmadd52huq") }
// Without AVX-512's these names stand for the others too.
#if defined(__AVXVNNI__) && !(defined(__AVX512VNNI__) && defined(__AVX512VL__))
#define _mm_dpbusd_epi32 _mm_dpbusd_avx_epi32
#define _mm256_dpbusd_epi32 _mm256_dpbusd_avx_epi32
#define _mm_dpbusds_epi32 _mm_dpbusds_avx_epi32
#define _mm256_dpbusds_epi32 _mm256_dpbusds_avx_epi32
#define _mm_dpwssd_epi32 _mm_dpwssd_avx_epi32
#define _mm256_dpwssd_epi32 _mm256_dpwssd_avx_epi32
#define _mm_dpwssds_epi32 _mm_dpwssds_avx_epi32
#define _mm256_dpwssds_epi32 _mm256_dpwssds_avx_epi32
#endif
#if defined(__AVXIFMA__) && !(defined(__AVX512IFMA__) && defined(__AVX512VL__))
#define _mm_madd52lo_epu64 _mm_madd52lo_avx_epu64
#define _mm256_madd52lo_epu64 _mm256_madd52lo_avx_epu64
#define _mm_madd52hi_epu64 _mm_madd52hi_avx_epu64
#define _mm256_madd52hi_epu64 _mm256_madd52hi_avx_epu64
#endif

// --- floats of 16 bits as others ----------------------------------------------------------------------------------------
__NPKCEE_NE __m256 _mm256_bcstnebf16_ps(const void *__p) { __m256 __r; __asm__("vbcstnebf162ps %1, %0" : "=x"(__r) : "m"(*(const short *)__p)); return __r; }
__NPKCEE_NE __m256 _mm256_bcstnesh_ps(const void *__p) { __m256 __r; __asm__("vbcstnesh2ps %1, %0" : "=x"(__r) : "m"(*(const short *)__p)); return __r; }
__NPKCEE_NE __m256 _mm256_cvtneebf16_ps(const __m256bh *__p) { __m256 __r; __asm__("vcvtneebf162ps %1, %0" : "=x"(__r) : "m"(*(const __m256bh *)__p)); return __r; }
__NPKCEE_NE __m256 _mm256_cvtneobf16_ps(const __m256bh *__p) { __m256 __r; __asm__("vcvtneobf162ps %1, %0" : "=x"(__r) : "m"(*(const __m256bh *)__p)); return __r; }
__NPKCEE_NE __m256 _mm256_cvtneeph_ps(const __m256h *__p) { __m256 __r; __asm__("vcvtneeph2ps %1, %0" : "=x"(__r) : "m"(*(const __m256h *)__p)); return __r; }
__NPKCEE_NE __m256 _mm256_cvtneoph_ps(const __m256h *__p) { __m256 __r; __asm__("vcvtneoph2ps %1, %0" : "=x"(__r) : "m"(*(const __m256h *)__p)); return __r; }
__NPKCEE_NE __m128bh _mm256_cvtneps_avx_pbh(__m256 __a) { __m128bh __r; __asm__("%{vex%} vcvtneps2bf16 %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_NE __m128 _mm_bcstnebf16_ps(const void *__p) { __m128 __r; __asm__("vbcstnebf162ps %1, %0" : "=x"(__r) : "m"(*(const short *)__p)); return __r; }
__NPKCEE_NE __m128 _mm_bcstnesh_ps(const void *__p) { __m128 __r; __asm__("vbcstnesh2ps %1, %0" : "=x"(__r) : "m"(*(const short *)__p)); return __r; }
__NPKCEE_NE __m128 _mm_cvtneebf16_ps(const __m128bh *__p) { __m128 __r; __asm__("vcvtneebf162ps %1, %0" : "=x"(__r) : "m"(*(const __m128bh *)__p)); return __r; }
__NPKCEE_NE __m128 _mm_cvtneobf16_ps(const __m128bh *__p) { __m128 __r; __asm__("vcvtneobf162ps %1, %0" : "=x"(__r) : "m"(*(const __m128bh *)__p)); return __r; }
__NPKCEE_NE __m128 _mm_cvtneeph_ps(const __m128h *__p) { __m128 __r; __asm__("vcvtneeph2ps %1, %0" : "=x"(__r) : "m"(*(const __m128h *)__p)); return __r; }
__NPKCEE_NE __m128 _mm_cvtneoph_ps(const __m128h *__p) { __m128 __r; __asm__("vcvtneoph2ps %1, %0" : "=x"(__r) : "m"(*(const __m128h *)__p)); return __r; }
__NPKCEE_NE __m128bh _mm_cvtneps_avx_pbh(__m128 __a) { __m128bh __r; __asm__("%{vex%} vcvtneps2bf16 %1, %0" : "=x"(__r) : "x"(__a)); return __r; }

// --- AMX: eight registers of rows and columns, each with a number from 0 to 7 that is known now -------------------------------------------
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SSE void _tile_loadconfig(const void *__p) { __asm__ __volatile__("ldtilecfg %0" : : "m"(*(const char (*)[64])__p)); }
__NPKCEE_SSE void _tile_storeconfig(void *__p) { __asm__ __volatile__("sttilecfg %0" : "=m"(*(char (*)[64])__p)); }
__NPKCEE_SSE void _tile_release(void) { __asm__ __volatile__("tilerelease"); }
#endif
#define _tile_zero(__a) __asm__ __volatile__("tilezero %%tmm%c0" : : "i"(__a))
#define __NPKCEE_TILE_LOAD(__i, __a, __p, __n) __asm__ __volatile__(__i " (%0,%1,1), %%tmm%c2" : : "r"((const void *)(__p)), "r"((long)(__n)), "i"(__a) : "memory")
#define __NPKCEE_TILE_2(__i, __a, __b) __asm__ __volatile__(__i " %%tmm%c1, %%tmm%c0" : : "i"(__a), "i"(__b))
#define __NPKCEE_TILE_3(__i, __a, __b, __c) __asm__ __volatile__(__i " %%tmm%c2, %%tmm%c1, %%tmm%c0" : : "i"(__a), "i"(__b), "i"(__c))
#define __NPKCEE_TILE_ROW(__t, __i, __a, __n) (__extension__({ __t __r; __asm__ __volatile__(__i " %1, %%tmm%c2, %0" : "=v"(__r) : "r"((unsigned)(__n)), "i"(__a)); __r; }))
#define __NPKCEE_TILE_ROWI(__t, __i, __a, __n) (__extension__({ __t __r; __asm__ __volatile__(__i " %1, %%tmm%c2, %0" : "=v"(__r) : "i"(__n), "i"(__a)); __r; }))
#define _tile_stored(__a, __p, __n) __asm__ __volatile__("tilestored %%tmm%c2, (%0,%1,1)" : : "r"((void *)(__p)), "r"((long)(__n)), "i"(__a) : "memory")
#define _tile_loadd(__a, __p, __n) __NPKCEE_TILE_LOAD("tileloadd", __a, __p, __n)
#define _tile_stream_loadd(__a, __p, __n) __NPKCEE_TILE_LOAD("tileloaddt1", __a, __p, __n)
#define _tile_loaddrs(__a, __p, __n) __NPKCEE_TILE_LOAD("tileloaddrs", __a, __p, __n)
#define _tile_loaddrst1(__a, __p, __n) __NPKCEE_TILE_LOAD("tileloaddrst1", __a, __p, __n)
#define _tile_2rpntlvwz0(__a, __p, __n) __NPKCEE_TILE_LOAD("t2rpntlvwz0", __a, __p, __n)
#define _tile_2rpntlvwz0t1(__a, __p, __n) __NPKCEE_TILE_LOAD("t2rpntlvwz0t1", __a, __p, __n)
#define _tile_2rpntlvwz1(__a, __p, __n) __NPKCEE_TILE_LOAD("t2rpntlvwz1", __a, __p, __n)
#define _tile_2rpntlvwz1t1(__a, __p, __n) __NPKCEE_TILE_LOAD("t2rpntlvwz1t1", __a, __p, __n)
#define _tile_2rpntlvwz0rs(__a, __p, __n) __NPKCEE_TILE_LOAD("t2rpntlvwz0rs", __a, __p, __n)
#define _tile_2rpntlvwz0rst1(__a, __p, __n) __NPKCEE_TILE_LOAD("t2rpntlvwz0rst1", __a, __p, __n)
#define _tile_2rpntlvwz1rs(__a, __p, __n) __NPKCEE_TILE_LOAD("t2rpntlvwz1rs", __a, __p, __n)
#define _tile_2rpntlvwz1rst1(__a, __p, __n) __NPKCEE_TILE_LOAD("t2rpntlvwz1rst1", __a, __p, __n)
#define _tile_transposed(__a, __b) __NPKCEE_TILE_2("ttransposed", __a, __b)
#define _tile_conjtfp16(__a, __b) __NPKCEE_TILE_2("tconjtfp16", __a, __b)
#define _tile_dpbssd(__a, __b, __c) __NPKCEE_TILE_3("tdpbssd", __a, __b, __c)
#define _tile_dpbsud(__a, __b, __c) __NPKCEE_TILE_3("tdpbsud", __a, __b, __c)
#define _tile_dpbusd(__a, __b, __c) __NPKCEE_TILE_3("tdpbusd", __a, __b, __c)
#define _tile_dpbuud(__a, __b, __c) __NPKCEE_TILE_3("tdpbuud", __a, __b, __c)
#define _tile_dpbf16ps(__a, __b, __c) __NPKCEE_TILE_3("tdpbf16ps", __a, __b, __c)
#define _tile_dpfp16ps(__a, __b, __c) __NPKCEE_TILE_3("tdpfp16ps", __a, __b, __c)
#define _tile_cmmimfp16ps(__a, __b, __c) __NPKCEE_TILE_3("tcmmimfp16ps", __a, __b, __c)
#define _tile_cmmrlfp16ps(__a, __b, __c) __NPKCEE_TILE_3("tcmmrlfp16ps", __a, __b, __c)
#define _tile_dpbf8ps(__a, __b, __c) __NPKCEE_TILE_3("tdpbf8ps", __a, __b, __c)
#define _tile_dpbhf8ps(__a, __b, __c) __NPKCEE_TILE_3("tdpbhf8ps", __a, __b, __c)
#define _tile_dphbf8ps(__a, __b, __c) __NPKCEE_TILE_3("tdphbf8ps", __a, __b, __c)
#define _tile_dphf8ps(__a, __b, __c) __NPKCEE_TILE_3("tdphf8ps", __a, __b, __c)
#define _tile_mmultf32ps(__a, __b, __c) __NPKCEE_TILE_3("tmmultf32ps", __a, __b, __c)
#define _tile_tdpbf16ps(__a, __b, __c) __NPKCEE_TILE_3("ttdpbf16ps", __a, __b, __c)
#define _tile_tdpfp16ps(__a, __b, __c) __NPKCEE_TILE_3("ttdpfp16ps", __a, __b, __c)
#define _tile_conjtcmmimfp16ps(__a, __b, __c) __NPKCEE_TILE_3("tconjtcmmimfp16ps", __a, __b, __c)
#define _tile_tcmmimfp16ps(__a, __b, __c) __NPKCEE_TILE_3("ttcmmimfp16ps", __a, __b, __c)
#define _tile_tcmmrlfp16ps(__a, __b, __c) __NPKCEE_TILE_3("ttcmmrlfp16ps", __a, __b, __c)
#define _tile_tmmultf32ps(__a, __b, __c) __NPKCEE_TILE_3("ttmmultf32ps", __a, __b, __c)
#define _tile_cvtrowd2ps(__a, __n) __NPKCEE_TILE_ROW(__m512, "tcvtrowd2ps", __a, __n)
#define _tile_cvtrowd2psi(__a, __n) __NPKCEE_TILE_ROWI(__m512, "tcvtrowd2ps", __a, __n)
#define _tile_cvtrowps2bf16h(__a, __n) __NPKCEE_TILE_ROW(__m512bh, "tcvtrowps2bf16h", __a, __n)
#define _tile_cvtrowps2bf16hi(__a, __n) __NPKCEE_TILE_ROWI(__m512bh, "tcvtrowps2bf16h", __a, __n)
#define _tile_cvtrowps2bf16l(__a, __n) __NPKCEE_TILE_ROW(__m512bh, "tcvtrowps2bf16l", __a, __n)
#define _tile_cvtrowps2bf16li(__a, __n) __NPKCEE_TILE_ROWI(__m512bh, "tcvtrowps2bf16l", __a, __n)
#define _tile_cvtrowps2phh(__a, __n) __NPKCEE_TILE_ROW(__m512h, "tcvtrowps2phh", __a, __n)
#define _tile_cvtrowps2phhi(__a, __n) __NPKCEE_TILE_ROWI(__m512h, "tcvtrowps2phh", __a, __n)
#define _tile_cvtrowps2phl(__a, __n) __NPKCEE_TILE_ROW(__m512h, "tcvtrowps2phl", __a, __n)
#define _tile_cvtrowps2phli(__a, __n) __NPKCEE_TILE_ROWI(__m512h, "tcvtrowps2phl", __a, __n)
#define _tile_movrow(__a, __n) __NPKCEE_TILE_ROW(__m512i, "tilemovrow", __a, __n)
#define _tile_movrowi(__a, __n) __NPKCEE_TILE_ROWI(__m512i, "tilemovrow", __a, __n)

#endif
