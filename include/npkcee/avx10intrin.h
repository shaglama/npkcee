// AVX10.2, and MOVRS and SM4 with 64 bytes: no processor has them yet.
// scripts/avx512.py writes this file: change that, and not this.
#ifndef __NPKCEE_AVX10INTRIN_H
#define __NPKCEE_AVX10INTRIN_H
#pragma npkcee later

#include <avx512fintrin.h>

#define __NPKCEE_TEN __NPKCEE_TARGET("avx10.2")
#define __NPKCEE_TENVL __NPKCEE_TARGET("avx10.2,avx512vl")
#define __NPKCEE_MOVRS __NPKCEE_TARGET("movrs,avx512bw")
#define __NPKCEE_MOVRSVL __NPKCEE_TARGET("movrs,avx512bw,avx512vl")
#define __NPKCEE_SM4 __NPKCEE_TARGET("sm4,avx512f")
#define __NPKCEE_SM4VL __NPKCEE_TARGET("sm4,avx512f,avx512vl")

// --- work with __bf16 ---------------------------------------------------------------------------------------------
__NPKCEE_TEN __m512bh _mm512_add_pbh(__m512bh __a, __m512bh __b) { __NPKCEE_2(__m512bh, "vaddbf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_add_pbh(__m512bh __w, __mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2M("vaddbf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_add_pbh(__mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2Z(__m512bh, "vaddbf16 ") }
__NPKCEE_TEN __m512bh _mm512_sub_pbh(__m512bh __a, __m512bh __b) { __NPKCEE_2(__m512bh, "vsubbf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_sub_pbh(__m512bh __w, __mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2M("vsubbf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_sub_pbh(__mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2Z(__m512bh, "vsubbf16 ") }
__NPKCEE_TEN __m512bh _mm512_mul_pbh(__m512bh __a, __m512bh __b) { __NPKCEE_2(__m512bh, "vmulbf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_mul_pbh(__m512bh __w, __mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2M("vmulbf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_mul_pbh(__mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2Z(__m512bh, "vmulbf16 ") }
__NPKCEE_TEN __m512bh _mm512_div_pbh(__m512bh __a, __m512bh __b) { __NPKCEE_2(__m512bh, "vdivbf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_div_pbh(__m512bh __w, __mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2M("vdivbf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_div_pbh(__mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2Z(__m512bh, "vdivbf16 ") }
__NPKCEE_TEN __m512bh _mm512_max_pbh(__m512bh __a, __m512bh __b) { __NPKCEE_2(__m512bh, "vmaxbf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_max_pbh(__m512bh __w, __mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2M("vmaxbf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_max_pbh(__mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2Z(__m512bh, "vmaxbf16 ") }
__NPKCEE_TEN __m512bh _mm512_min_pbh(__m512bh __a, __m512bh __b) { __NPKCEE_2(__m512bh, "vminbf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_min_pbh(__m512bh __w, __mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2M("vminbf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_min_pbh(__mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2Z(__m512bh, "vminbf16 ") }
__NPKCEE_TEN __m512bh _mm512_scalef_pbh(__m512bh __a, __m512bh __b) { __NPKCEE_2(__m512bh, "vscalefbf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_scalef_pbh(__m512bh __w, __mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2M("vscalefbf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_scalef_pbh(__mmask32 __u, __m512bh __a, __m512bh __b) { __NPKCEE_2Z(__m512bh, "vscalefbf16 ") }
__NPKCEE_TEN __m512bh _mm512_rsqrt_pbh(__m512bh __a) { __NPKCEE_1(__m512bh, "vrsqrtbf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_rsqrt_pbh(__m512bh __w, __mmask32 __u, __m512bh __a) { __NPKCEE_1M("vrsqrtbf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_rsqrt_pbh(__mmask32 __u, __m512bh __a) { __NPKCEE_1Z(__m512bh, "vrsqrtbf16 ") }
__NPKCEE_TEN __m512bh _mm512_sqrt_pbh(__m512bh __a) { __NPKCEE_1(__m512bh, "vsqrtbf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_sqrt_pbh(__m512bh __w, __mmask32 __u, __m512bh __a) { __NPKCEE_1M("vsqrtbf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_sqrt_pbh(__mmask32 __u, __m512bh __a) { __NPKCEE_1Z(__m512bh, "vsqrtbf16 ") }
__NPKCEE_TEN __m512bh _mm512_rcp_pbh(__m512bh __a) { __NPKCEE_1(__m512bh, "vrcpbf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_rcp_pbh(__m512bh __w, __mmask32 __u, __m512bh __a) { __NPKCEE_1M("vrcpbf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_rcp_pbh(__mmask32 __u, __m512bh __a) { __NPKCEE_1Z(__m512bh, "vrcpbf16 ") }
__NPKCEE_TEN __m512bh _mm512_getexp_pbh(__m512bh __a) { __NPKCEE_1(__m512bh, "vgetexpbf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_getexp_pbh(__m512bh __w, __mmask32 __u, __m512bh __a) { __NPKCEE_1M("vgetexpbf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_getexp_pbh(__mmask32 __u, __m512bh __a) { __NPKCEE_1Z(__m512bh, "vgetexpbf16 ") }
#define _mm512_roundscale_pbh(__a, __n) __NPKCEE_1N(__m512bh, "vrndscalebf16 %[n], ", (__m512bh)(__a), (__n))
#define _mm512_mask_roundscale_pbh(__w, __u, __a, __n) __NPKCEE_1NM(__m512bh, "vrndscalebf16 %[n], ", (__m512bh)(__w), (__mmask32)(__u), (__m512bh)(__a), (__n))
#define _mm512_maskz_roundscale_pbh(__u, __a, __n) __NPKCEE_1NZ(__m512bh, "vrndscalebf16 %[n], ", (__mmask32)(__u), (__m512bh)(__a), (__n))
#define _mm512_reduce_pbh(__a, __n) __NPKCEE_1N(__m512bh, "vreducebf16 %[n], ", (__m512bh)(__a), (__n))
#define _mm512_mask_reduce_pbh(__w, __u, __a, __n) __NPKCEE_1NM(__m512bh, "vreducebf16 %[n], ", (__m512bh)(__w), (__mmask32)(__u), (__m512bh)(__a), (__n))
#define _mm512_maskz_reduce_pbh(__u, __a, __n) __NPKCEE_1NZ(__m512bh, "vreducebf16 %[n], ", (__mmask32)(__u), (__m512bh)(__a), (__n))
__NPKCEE_TEN __m512bh _mm512_fmadd_pbh(__m512bh __a, __m512bh __b, __m512bh __c) { __NPKCEE_D("vfmadd213bf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_fmadd_pbh(__m512bh __a, __mmask32 __u, __m512bh __b, __m512bh __c) { __NPKCEE_DM("vfmadd213bf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_fmadd_pbh(__mmask32 __u, __m512bh __a, __m512bh __b, __m512bh __c) { __NPKCEE_DZ("vfmadd213bf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask3_fmadd_pbh(__m512bh __a, __m512bh __b, __m512bh __c, __mmask32 __u) { __NPKCEE_D3("vfmadd231bf16 ") }
__NPKCEE_TEN __m512bh _mm512_fmsub_pbh(__m512bh __a, __m512bh __b, __m512bh __c) { __NPKCEE_D("vfmsub213bf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_fmsub_pbh(__m512bh __a, __mmask32 __u, __m512bh __b, __m512bh __c) { __NPKCEE_DM("vfmsub213bf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_fmsub_pbh(__mmask32 __u, __m512bh __a, __m512bh __b, __m512bh __c) { __NPKCEE_DZ("vfmsub213bf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask3_fmsub_pbh(__m512bh __a, __m512bh __b, __m512bh __c, __mmask32 __u) { __NPKCEE_D3("vfmsub231bf16 ") }
__NPKCEE_TEN __m512bh _mm512_fnmadd_pbh(__m512bh __a, __m512bh __b, __m512bh __c) { __NPKCEE_D("vfnmadd213bf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_fnmadd_pbh(__m512bh __a, __mmask32 __u, __m512bh __b, __m512bh __c) { __NPKCEE_DM("vfnmadd213bf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_fnmadd_pbh(__mmask32 __u, __m512bh __a, __m512bh __b, __m512bh __c) { __NPKCEE_DZ("vfnmadd213bf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask3_fnmadd_pbh(__m512bh __a, __m512bh __b, __m512bh __c, __mmask32 __u) { __NPKCEE_D3("vfnmadd231bf16 ") }
__NPKCEE_TEN __m512bh _mm512_fnmsub_pbh(__m512bh __a, __m512bh __b, __m512bh __c) { __NPKCEE_D("vfnmsub213bf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask_fnmsub_pbh(__m512bh __a, __mmask32 __u, __m512bh __b, __m512bh __c) { __NPKCEE_DM("vfnmsub213bf16 ") }
__NPKCEE_TEN __m512bh _mm512_maskz_fnmsub_pbh(__mmask32 __u, __m512bh __a, __m512bh __b, __m512bh __c) { __NPKCEE_DZ("vfnmsub213bf16 ") }
__NPKCEE_TEN __m512bh _mm512_mask3_fnmsub_pbh(__m512bh __a, __m512bh __b, __m512bh __c, __mmask32 __u) { __NPKCEE_D3("vfnmsub231bf16 ") }
#define _mm512_getmant_pbh(__a, __m, __s) __NPKCEE_1N(__m512bh, "vgetmantbf16 %[n], ", (__m512bh)(__a), ((__s) << 2 | (__m)))
#define _mm512_mask_getmant_pbh(__w, __u, __a, __m, __s) __NPKCEE_1NM(__m512bh, "vgetmantbf16 %[n], ", (__m512bh)(__w), (__mmask32)(__u), (__m512bh)(__a), ((__s) << 2 | (__m)))
#define _mm512_maskz_getmant_pbh(__u, __a, __m, __s) __NPKCEE_1NZ(__m512bh, "vgetmantbf16 %[n], ", (__mmask32)(__u), (__m512bh)(__a), ((__s) << 2 | (__m)))
#define _mm512_fpclass_pbh_mask(__a, __n) __NPKCEE_K1N(__mmask32, "vfpclassbf16z %[n], ", (__m512bh)(__a), (__n))
#define _mm512_mask_fpclass_pbh_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask32, "vfpclassbf16z %[n], ", (__mmask32)(__u), (__m512bh)(__a), (__n))
#define _mm512_cmp_pbh_mask(__a, __b, __n) __NPKCEE_K2N(__mmask32, "vcmpbf16 %[n], ", (__m512bh)(__a), (__m512bh)(__b), (__n))
#define _mm512_mask_cmp_pbh_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask32, "vcmpbf16 %[n], ", (__mmask32)(__u), (__m512bh)(__a), (__m512bh)(__b), (__n))
__NPKCEE_TEN __m256bh _mm256_add_pbh(__m256bh __a, __m256bh __b) { __NPKCEE_2(__m256bh, "vaddbf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_add_pbh(__m256bh __w, __mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2M("vaddbf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_add_pbh(__mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2Z(__m256bh, "vaddbf16 ") }
__NPKCEE_TEN __m256bh _mm256_sub_pbh(__m256bh __a, __m256bh __b) { __NPKCEE_2(__m256bh, "vsubbf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_sub_pbh(__m256bh __w, __mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2M("vsubbf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_sub_pbh(__mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2Z(__m256bh, "vsubbf16 ") }
__NPKCEE_TEN __m256bh _mm256_mul_pbh(__m256bh __a, __m256bh __b) { __NPKCEE_2(__m256bh, "vmulbf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_mul_pbh(__m256bh __w, __mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2M("vmulbf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_mul_pbh(__mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2Z(__m256bh, "vmulbf16 ") }
__NPKCEE_TEN __m256bh _mm256_div_pbh(__m256bh __a, __m256bh __b) { __NPKCEE_2(__m256bh, "vdivbf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_div_pbh(__m256bh __w, __mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2M("vdivbf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_div_pbh(__mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2Z(__m256bh, "vdivbf16 ") }
__NPKCEE_TEN __m256bh _mm256_max_pbh(__m256bh __a, __m256bh __b) { __NPKCEE_2(__m256bh, "vmaxbf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_max_pbh(__m256bh __w, __mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2M("vmaxbf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_max_pbh(__mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2Z(__m256bh, "vmaxbf16 ") }
__NPKCEE_TEN __m256bh _mm256_min_pbh(__m256bh __a, __m256bh __b) { __NPKCEE_2(__m256bh, "vminbf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_min_pbh(__m256bh __w, __mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2M("vminbf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_min_pbh(__mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2Z(__m256bh, "vminbf16 ") }
__NPKCEE_TEN __m256bh _mm256_scalef_pbh(__m256bh __a, __m256bh __b) { __NPKCEE_2(__m256bh, "vscalefbf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_scalef_pbh(__m256bh __w, __mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2M("vscalefbf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_scalef_pbh(__mmask16 __u, __m256bh __a, __m256bh __b) { __NPKCEE_2Z(__m256bh, "vscalefbf16 ") }
__NPKCEE_TEN __m256bh _mm256_rsqrt_pbh(__m256bh __a) { __NPKCEE_1(__m256bh, "vrsqrtbf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_rsqrt_pbh(__m256bh __w, __mmask16 __u, __m256bh __a) { __NPKCEE_1M("vrsqrtbf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_rsqrt_pbh(__mmask16 __u, __m256bh __a) { __NPKCEE_1Z(__m256bh, "vrsqrtbf16 ") }
__NPKCEE_TEN __m256bh _mm256_sqrt_pbh(__m256bh __a) { __NPKCEE_1(__m256bh, "vsqrtbf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_sqrt_pbh(__m256bh __w, __mmask16 __u, __m256bh __a) { __NPKCEE_1M("vsqrtbf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_sqrt_pbh(__mmask16 __u, __m256bh __a) { __NPKCEE_1Z(__m256bh, "vsqrtbf16 ") }
__NPKCEE_TEN __m256bh _mm256_rcp_pbh(__m256bh __a) { __NPKCEE_1(__m256bh, "vrcpbf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_rcp_pbh(__m256bh __w, __mmask16 __u, __m256bh __a) { __NPKCEE_1M("vrcpbf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_rcp_pbh(__mmask16 __u, __m256bh __a) { __NPKCEE_1Z(__m256bh, "vrcpbf16 ") }
__NPKCEE_TEN __m256bh _mm256_getexp_pbh(__m256bh __a) { __NPKCEE_1(__m256bh, "vgetexpbf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_getexp_pbh(__m256bh __w, __mmask16 __u, __m256bh __a) { __NPKCEE_1M("vgetexpbf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_getexp_pbh(__mmask16 __u, __m256bh __a) { __NPKCEE_1Z(__m256bh, "vgetexpbf16 ") }
#define _mm256_roundscale_pbh(__a, __n) __NPKCEE_1N(__m256bh, "vrndscalebf16 %[n], ", (__m256bh)(__a), (__n))
#define _mm256_mask_roundscale_pbh(__w, __u, __a, __n) __NPKCEE_1NM(__m256bh, "vrndscalebf16 %[n], ", (__m256bh)(__w), (__mmask16)(__u), (__m256bh)(__a), (__n))
#define _mm256_maskz_roundscale_pbh(__u, __a, __n) __NPKCEE_1NZ(__m256bh, "vrndscalebf16 %[n], ", (__mmask16)(__u), (__m256bh)(__a), (__n))
#define _mm256_reduce_pbh(__a, __n) __NPKCEE_1N(__m256bh, "vreducebf16 %[n], ", (__m256bh)(__a), (__n))
#define _mm256_mask_reduce_pbh(__w, __u, __a, __n) __NPKCEE_1NM(__m256bh, "vreducebf16 %[n], ", (__m256bh)(__w), (__mmask16)(__u), (__m256bh)(__a), (__n))
#define _mm256_maskz_reduce_pbh(__u, __a, __n) __NPKCEE_1NZ(__m256bh, "vreducebf16 %[n], ", (__mmask16)(__u), (__m256bh)(__a), (__n))
__NPKCEE_TEN __m256bh _mm256_fmadd_pbh(__m256bh __a, __m256bh __b, __m256bh __c) { __NPKCEE_D("vfmadd213bf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_fmadd_pbh(__m256bh __a, __mmask16 __u, __m256bh __b, __m256bh __c) { __NPKCEE_DM("vfmadd213bf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_fmadd_pbh(__mmask16 __u, __m256bh __a, __m256bh __b, __m256bh __c) { __NPKCEE_DZ("vfmadd213bf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask3_fmadd_pbh(__m256bh __a, __m256bh __b, __m256bh __c, __mmask16 __u) { __NPKCEE_D3("vfmadd231bf16 ") }
__NPKCEE_TEN __m256bh _mm256_fmsub_pbh(__m256bh __a, __m256bh __b, __m256bh __c) { __NPKCEE_D("vfmsub213bf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_fmsub_pbh(__m256bh __a, __mmask16 __u, __m256bh __b, __m256bh __c) { __NPKCEE_DM("vfmsub213bf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_fmsub_pbh(__mmask16 __u, __m256bh __a, __m256bh __b, __m256bh __c) { __NPKCEE_DZ("vfmsub213bf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask3_fmsub_pbh(__m256bh __a, __m256bh __b, __m256bh __c, __mmask16 __u) { __NPKCEE_D3("vfmsub231bf16 ") }
__NPKCEE_TEN __m256bh _mm256_fnmadd_pbh(__m256bh __a, __m256bh __b, __m256bh __c) { __NPKCEE_D("vfnmadd213bf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_fnmadd_pbh(__m256bh __a, __mmask16 __u, __m256bh __b, __m256bh __c) { __NPKCEE_DM("vfnmadd213bf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_fnmadd_pbh(__mmask16 __u, __m256bh __a, __m256bh __b, __m256bh __c) { __NPKCEE_DZ("vfnmadd213bf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask3_fnmadd_pbh(__m256bh __a, __m256bh __b, __m256bh __c, __mmask16 __u) { __NPKCEE_D3("vfnmadd231bf16 ") }
__NPKCEE_TEN __m256bh _mm256_fnmsub_pbh(__m256bh __a, __m256bh __b, __m256bh __c) { __NPKCEE_D("vfnmsub213bf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask_fnmsub_pbh(__m256bh __a, __mmask16 __u, __m256bh __b, __m256bh __c) { __NPKCEE_DM("vfnmsub213bf16 ") }
__NPKCEE_TEN __m256bh _mm256_maskz_fnmsub_pbh(__mmask16 __u, __m256bh __a, __m256bh __b, __m256bh __c) { __NPKCEE_DZ("vfnmsub213bf16 ") }
__NPKCEE_TEN __m256bh _mm256_mask3_fnmsub_pbh(__m256bh __a, __m256bh __b, __m256bh __c, __mmask16 __u) { __NPKCEE_D3("vfnmsub231bf16 ") }
#define _mm256_getmant_pbh(__a, __m, __s) __NPKCEE_1N(__m256bh, "vgetmantbf16 %[n], ", (__m256bh)(__a), ((__s) << 2 | (__m)))
#define _mm256_mask_getmant_pbh(__w, __u, __a, __m, __s) __NPKCEE_1NM(__m256bh, "vgetmantbf16 %[n], ", (__m256bh)(__w), (__mmask16)(__u), (__m256bh)(__a), ((__s) << 2 | (__m)))
#define _mm256_maskz_getmant_pbh(__u, __a, __m, __s) __NPKCEE_1NZ(__m256bh, "vgetmantbf16 %[n], ", (__mmask16)(__u), (__m256bh)(__a), ((__s) << 2 | (__m)))
#define _mm256_fpclass_pbh_mask(__a, __n) __NPKCEE_K1N(__mmask16, "vfpclassbf16y %[n], ", (__m256bh)(__a), (__n))
#define _mm256_mask_fpclass_pbh_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask16, "vfpclassbf16y %[n], ", (__mmask16)(__u), (__m256bh)(__a), (__n))
#define _mm256_cmp_pbh_mask(__a, __b, __n) __NPKCEE_K2N(__mmask16, "vcmpbf16 %[n], ", (__m256bh)(__a), (__m256bh)(__b), (__n))
#define _mm256_mask_cmp_pbh_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask16, "vcmpbf16 %[n], ", (__mmask16)(__u), (__m256bh)(__a), (__m256bh)(__b), (__n))
__NPKCEE_TEN __m128bh _mm_add_pbh(__m128bh __a, __m128bh __b) { __NPKCEE_2(__m128bh, "vaddbf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_add_pbh(__m128bh __w, __mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2M("vaddbf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_add_pbh(__mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2Z(__m128bh, "vaddbf16 ") }
__NPKCEE_TEN __m128bh _mm_sub_pbh(__m128bh __a, __m128bh __b) { __NPKCEE_2(__m128bh, "vsubbf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_sub_pbh(__m128bh __w, __mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2M("vsubbf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_sub_pbh(__mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2Z(__m128bh, "vsubbf16 ") }
__NPKCEE_TEN __m128bh _mm_mul_pbh(__m128bh __a, __m128bh __b) { __NPKCEE_2(__m128bh, "vmulbf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_mul_pbh(__m128bh __w, __mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2M("vmulbf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_mul_pbh(__mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2Z(__m128bh, "vmulbf16 ") }
__NPKCEE_TEN __m128bh _mm_div_pbh(__m128bh __a, __m128bh __b) { __NPKCEE_2(__m128bh, "vdivbf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_div_pbh(__m128bh __w, __mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2M("vdivbf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_div_pbh(__mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2Z(__m128bh, "vdivbf16 ") }
__NPKCEE_TEN __m128bh _mm_max_pbh(__m128bh __a, __m128bh __b) { __NPKCEE_2(__m128bh, "vmaxbf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_max_pbh(__m128bh __w, __mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2M("vmaxbf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_max_pbh(__mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2Z(__m128bh, "vmaxbf16 ") }
__NPKCEE_TEN __m128bh _mm_min_pbh(__m128bh __a, __m128bh __b) { __NPKCEE_2(__m128bh, "vminbf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_min_pbh(__m128bh __w, __mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2M("vminbf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_min_pbh(__mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2Z(__m128bh, "vminbf16 ") }
__NPKCEE_TEN __m128bh _mm_scalef_pbh(__m128bh __a, __m128bh __b) { __NPKCEE_2(__m128bh, "vscalefbf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_scalef_pbh(__m128bh __w, __mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2M("vscalefbf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_scalef_pbh(__mmask8 __u, __m128bh __a, __m128bh __b) { __NPKCEE_2Z(__m128bh, "vscalefbf16 ") }
__NPKCEE_TEN __m128bh _mm_rsqrt_pbh(__m128bh __a) { __NPKCEE_1(__m128bh, "vrsqrtbf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_rsqrt_pbh(__m128bh __w, __mmask8 __u, __m128bh __a) { __NPKCEE_1M("vrsqrtbf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_rsqrt_pbh(__mmask8 __u, __m128bh __a) { __NPKCEE_1Z(__m128bh, "vrsqrtbf16 ") }
__NPKCEE_TEN __m128bh _mm_sqrt_pbh(__m128bh __a) { __NPKCEE_1(__m128bh, "vsqrtbf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_sqrt_pbh(__m128bh __w, __mmask8 __u, __m128bh __a) { __NPKCEE_1M("vsqrtbf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_sqrt_pbh(__mmask8 __u, __m128bh __a) { __NPKCEE_1Z(__m128bh, "vsqrtbf16 ") }
__NPKCEE_TEN __m128bh _mm_rcp_pbh(__m128bh __a) { __NPKCEE_1(__m128bh, "vrcpbf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_rcp_pbh(__m128bh __w, __mmask8 __u, __m128bh __a) { __NPKCEE_1M("vrcpbf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_rcp_pbh(__mmask8 __u, __m128bh __a) { __NPKCEE_1Z(__m128bh, "vrcpbf16 ") }
__NPKCEE_TEN __m128bh _mm_getexp_pbh(__m128bh __a) { __NPKCEE_1(__m128bh, "vgetexpbf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_getexp_pbh(__m128bh __w, __mmask8 __u, __m128bh __a) { __NPKCEE_1M("vgetexpbf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_getexp_pbh(__mmask8 __u, __m128bh __a) { __NPKCEE_1Z(__m128bh, "vgetexpbf16 ") }
#define _mm_roundscale_pbh(__a, __n) __NPKCEE_1N(__m128bh, "vrndscalebf16 %[n], ", (__m128bh)(__a), (__n))
#define _mm_mask_roundscale_pbh(__w, __u, __a, __n) __NPKCEE_1NM(__m128bh, "vrndscalebf16 %[n], ", (__m128bh)(__w), (__mmask8)(__u), (__m128bh)(__a), (__n))
#define _mm_maskz_roundscale_pbh(__u, __a, __n) __NPKCEE_1NZ(__m128bh, "vrndscalebf16 %[n], ", (__mmask8)(__u), (__m128bh)(__a), (__n))
#define _mm_reduce_pbh(__a, __n) __NPKCEE_1N(__m128bh, "vreducebf16 %[n], ", (__m128bh)(__a), (__n))
#define _mm_mask_reduce_pbh(__w, __u, __a, __n) __NPKCEE_1NM(__m128bh, "vreducebf16 %[n], ", (__m128bh)(__w), (__mmask8)(__u), (__m128bh)(__a), (__n))
#define _mm_maskz_reduce_pbh(__u, __a, __n) __NPKCEE_1NZ(__m128bh, "vreducebf16 %[n], ", (__mmask8)(__u), (__m128bh)(__a), (__n))
__NPKCEE_TEN __m128bh _mm_fmadd_pbh(__m128bh __a, __m128bh __b, __m128bh __c) { __NPKCEE_D("vfmadd213bf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_fmadd_pbh(__m128bh __a, __mmask8 __u, __m128bh __b, __m128bh __c) { __NPKCEE_DM("vfmadd213bf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_fmadd_pbh(__mmask8 __u, __m128bh __a, __m128bh __b, __m128bh __c) { __NPKCEE_DZ("vfmadd213bf16 ") }
__NPKCEE_TEN __m128bh _mm_mask3_fmadd_pbh(__m128bh __a, __m128bh __b, __m128bh __c, __mmask8 __u) { __NPKCEE_D3("vfmadd231bf16 ") }
__NPKCEE_TEN __m128bh _mm_fmsub_pbh(__m128bh __a, __m128bh __b, __m128bh __c) { __NPKCEE_D("vfmsub213bf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_fmsub_pbh(__m128bh __a, __mmask8 __u, __m128bh __b, __m128bh __c) { __NPKCEE_DM("vfmsub213bf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_fmsub_pbh(__mmask8 __u, __m128bh __a, __m128bh __b, __m128bh __c) { __NPKCEE_DZ("vfmsub213bf16 ") }
__NPKCEE_TEN __m128bh _mm_mask3_fmsub_pbh(__m128bh __a, __m128bh __b, __m128bh __c, __mmask8 __u) { __NPKCEE_D3("vfmsub231bf16 ") }
__NPKCEE_TEN __m128bh _mm_fnmadd_pbh(__m128bh __a, __m128bh __b, __m128bh __c) { __NPKCEE_D("vfnmadd213bf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_fnmadd_pbh(__m128bh __a, __mmask8 __u, __m128bh __b, __m128bh __c) { __NPKCEE_DM("vfnmadd213bf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_fnmadd_pbh(__mmask8 __u, __m128bh __a, __m128bh __b, __m128bh __c) { __NPKCEE_DZ("vfnmadd213bf16 ") }
__NPKCEE_TEN __m128bh _mm_mask3_fnmadd_pbh(__m128bh __a, __m128bh __b, __m128bh __c, __mmask8 __u) { __NPKCEE_D3("vfnmadd231bf16 ") }
__NPKCEE_TEN __m128bh _mm_fnmsub_pbh(__m128bh __a, __m128bh __b, __m128bh __c) { __NPKCEE_D("vfnmsub213bf16 ") }
__NPKCEE_TEN __m128bh _mm_mask_fnmsub_pbh(__m128bh __a, __mmask8 __u, __m128bh __b, __m128bh __c) { __NPKCEE_DM("vfnmsub213bf16 ") }
__NPKCEE_TEN __m128bh _mm_maskz_fnmsub_pbh(__mmask8 __u, __m128bh __a, __m128bh __b, __m128bh __c) { __NPKCEE_DZ("vfnmsub213bf16 ") }
__NPKCEE_TEN __m128bh _mm_mask3_fnmsub_pbh(__m128bh __a, __m128bh __b, __m128bh __c, __mmask8 __u) { __NPKCEE_D3("vfnmsub231bf16 ") }
#define _mm_getmant_pbh(__a, __m, __s) __NPKCEE_1N(__m128bh, "vgetmantbf16 %[n], ", (__m128bh)(__a), ((__s) << 2 | (__m)))
#define _mm_mask_getmant_pbh(__w, __u, __a, __m, __s) __NPKCEE_1NM(__m128bh, "vgetmantbf16 %[n], ", (__m128bh)(__w), (__mmask8)(__u), (__m128bh)(__a), ((__s) << 2 | (__m)))
#define _mm_maskz_getmant_pbh(__u, __a, __m, __s) __NPKCEE_1NZ(__m128bh, "vgetmantbf16 %[n], ", (__mmask8)(__u), (__m128bh)(__a), ((__s) << 2 | (__m)))
#define _mm_fpclass_pbh_mask(__a, __n) __NPKCEE_K1N(__mmask8, "vfpclassbf16x %[n], ", (__m128bh)(__a), (__n))
#define _mm_mask_fpclass_pbh_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask8, "vfpclassbf16x %[n], ", (__mmask8)(__u), (__m128bh)(__a), (__n))
#define _mm_cmp_pbh_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vcmpbf16 %[n], ", (__m128bh)(__a), (__m128bh)(__b), (__n))
#define _mm_mask_cmp_pbh_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vcmpbf16 %[n], ", (__mmask8)(__u), (__m128bh)(__a), (__m128bh)(__b), (__n))
__NPKCEE_TEN int _mm_comigt_sbh(__m128bh __a, __m128bh __b) { char __r; __asm__("vcomisbf16 %2, %1" : "=@cca"(__r) : "v"(__a), "v"(__b)); return __r; }
__NPKCEE_TEN int _mm_comige_sbh(__m128bh __a, __m128bh __b) { char __r; __asm__("vcomisbf16 %2, %1" : "=@ccae"(__r) : "v"(__a), "v"(__b)); return __r; }
__NPKCEE_TEN int _mm_comilt_sbh(__m128bh __a, __m128bh __b) { char __r; __asm__("vcomisbf16 %2, %1" : "=@cca"(__r) : "v"(__b), "v"(__a)); return __r; }
__NPKCEE_TEN int _mm_comile_sbh(__m128bh __a, __m128bh __b) { char __r; __asm__("vcomisbf16 %2, %1" : "=@ccae"(__r) : "v"(__b), "v"(__a)); return __r; }
__NPKCEE_TEN int _mm_comieq_sbh(__m128bh __a, __m128bh __b) { char __r, __p; __asm__("vcomisbf16 %3, %2" : "=@cce"(__r), "=@ccnp"(__p) : "v"(__a), "v"(__b)); return __r & __p; }
__NPKCEE_TEN int _mm_comineq_sbh(__m128bh __a, __m128bh __b) { char __r, __p; __asm__("vcomisbf16 %3, %2" : "=@ccne"(__r), "=@ccp"(__p) : "v"(__a), "v"(__b)); return __r | __p; }

// --- other formats: bf8 and hf8 are two of 8 bits -----------------------------------------------------------------
__NPKCEE_TEN __m512h _mm512_cvtx2ps_ph(__m512 __a, __m512 __b) { __NPKCEE_2(__m512h, "vcvt2ps2phx ") }
__NPKCEE_TEN __m512h _mm512_mask_cvtx2ps_ph(__m512h __w, __mmask32 __u, __m512 __a, __m512 __b) { __NPKCEE_2M("vcvt2ps2phx ") }
__NPKCEE_TEN __m512h _mm512_maskz_cvtx2ps_ph(__mmask32 __u, __m512 __a, __m512 __b) { __NPKCEE_2Z(__m512h, "vcvt2ps2phx ") }
#define _mm512_cvtx_round2ps_ph(__a, __b, __n) __NPKCEE_2N(__m512h, "vcvt2ps2phx %R[n]", (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_mask_cvtx_round2ps_ph(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512h, "vcvt2ps2phx %R[n]", (__m512h)(__w), (__mmask32)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_maskz_cvtx_round2ps_ph(__u, __a, __b, __n) __NPKCEE_2NZ(__m512h, "vcvt2ps2phx %R[n]", (__mmask32)(__u), (__m512)(__a), (__m512)(__b), (__n))
__NPKCEE_TEN __m256i _mm512_cvtbiasph_bf8(__m512i __a, __m512h __b) { __NPKCEE_2(__m256i, "vcvtbiasph2bf8 ") }
__NPKCEE_TEN __m256i _mm512_mask_cvtbiasph_bf8(__m256i __w, __mmask32 __u, __m512i __a, __m512h __b) { __NPKCEE_2M("vcvtbiasph2bf8 ") }
__NPKCEE_TEN __m256i _mm512_maskz_cvtbiasph_bf8(__mmask32 __u, __m512i __a, __m512h __b) { __NPKCEE_2Z(__m256i, "vcvtbiasph2bf8 ") }
__NPKCEE_TEN __m512i _mm512_cvt2ph_bf8(__m512h __a, __m512h __b) { __NPKCEE_2(__m512i, "vcvt2ph2bf8 ") }
__NPKCEE_TEN __m512i _mm512_mask_cvt2ph_bf8(__m512i __w, __mmask64 __u, __m512h __a, __m512h __b) { __NPKCEE_2M("vcvt2ph2bf8 ") }
__NPKCEE_TEN __m512i _mm512_maskz_cvt2ph_bf8(__mmask64 __u, __m512h __a, __m512h __b) { __NPKCEE_2Z(__m512i, "vcvt2ph2bf8 ") }
__NPKCEE_TEN __m256i _mm512_cvtph_bf8(__m512h __a) { __NPKCEE_1(__m256i, "vcvtph2bf8 ") }
__NPKCEE_TEN __m256i _mm512_mask_cvtph_bf8(__m256i __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vcvtph2bf8 ") }
__NPKCEE_TEN __m256i _mm512_maskz_cvtph_bf8(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m256i, "vcvtph2bf8 ") }
__NPKCEE_TEN __m256i _mm512_cvts_biasph_bf8(__m512i __a, __m512h __b) { __NPKCEE_2(__m256i, "vcvtbiasph2bf8s ") }
__NPKCEE_TEN __m256i _mm512_mask_cvts_biasph_bf8(__m256i __w, __mmask32 __u, __m512i __a, __m512h __b) { __NPKCEE_2M("vcvtbiasph2bf8s ") }
__NPKCEE_TEN __m256i _mm512_maskz_cvts_biasph_bf8(__mmask32 __u, __m512i __a, __m512h __b) { __NPKCEE_2Z(__m256i, "vcvtbiasph2bf8s ") }
__NPKCEE_TEN __m512i _mm512_cvts_2ph_bf8(__m512h __a, __m512h __b) { __NPKCEE_2(__m512i, "vcvt2ph2bf8s ") }
__NPKCEE_TEN __m512i _mm512_mask_cvts_2ph_bf8(__m512i __w, __mmask64 __u, __m512h __a, __m512h __b) { __NPKCEE_2M("vcvt2ph2bf8s ") }
__NPKCEE_TEN __m512i _mm512_maskz_cvts_2ph_bf8(__mmask64 __u, __m512h __a, __m512h __b) { __NPKCEE_2Z(__m512i, "vcvt2ph2bf8s ") }
__NPKCEE_TEN __m256i _mm512_cvts_ph_bf8(__m512h __a) { __NPKCEE_1(__m256i, "vcvtph2bf8s ") }
__NPKCEE_TEN __m256i _mm512_mask_cvts_ph_bf8(__m256i __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vcvtph2bf8s ") }
__NPKCEE_TEN __m256i _mm512_maskz_cvts_ph_bf8(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m256i, "vcvtph2bf8s ") }
__NPKCEE_TEN __m256i _mm512_cvtbiasph_hf8(__m512i __a, __m512h __b) { __NPKCEE_2(__m256i, "vcvtbiasph2hf8 ") }
__NPKCEE_TEN __m256i _mm512_mask_cvtbiasph_hf8(__m256i __w, __mmask32 __u, __m512i __a, __m512h __b) { __NPKCEE_2M("vcvtbiasph2hf8 ") }
__NPKCEE_TEN __m256i _mm512_maskz_cvtbiasph_hf8(__mmask32 __u, __m512i __a, __m512h __b) { __NPKCEE_2Z(__m256i, "vcvtbiasph2hf8 ") }
__NPKCEE_TEN __m512i _mm512_cvt2ph_hf8(__m512h __a, __m512h __b) { __NPKCEE_2(__m512i, "vcvt2ph2hf8 ") }
__NPKCEE_TEN __m512i _mm512_mask_cvt2ph_hf8(__m512i __w, __mmask64 __u, __m512h __a, __m512h __b) { __NPKCEE_2M("vcvt2ph2hf8 ") }
__NPKCEE_TEN __m512i _mm512_maskz_cvt2ph_hf8(__mmask64 __u, __m512h __a, __m512h __b) { __NPKCEE_2Z(__m512i, "vcvt2ph2hf8 ") }
__NPKCEE_TEN __m256i _mm512_cvtph_hf8(__m512h __a) { __NPKCEE_1(__m256i, "vcvtph2hf8 ") }
__NPKCEE_TEN __m256i _mm512_mask_cvtph_hf8(__m256i __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vcvtph2hf8 ") }
__NPKCEE_TEN __m256i _mm512_maskz_cvtph_hf8(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m256i, "vcvtph2hf8 ") }
__NPKCEE_TEN __m256i _mm512_cvts_biasph_hf8(__m512i __a, __m512h __b) { __NPKCEE_2(__m256i, "vcvtbiasph2hf8s ") }
__NPKCEE_TEN __m256i _mm512_mask_cvts_biasph_hf8(__m256i __w, __mmask32 __u, __m512i __a, __m512h __b) { __NPKCEE_2M("vcvtbiasph2hf8s ") }
__NPKCEE_TEN __m256i _mm512_maskz_cvts_biasph_hf8(__mmask32 __u, __m512i __a, __m512h __b) { __NPKCEE_2Z(__m256i, "vcvtbiasph2hf8s ") }
__NPKCEE_TEN __m512i _mm512_cvts_2ph_hf8(__m512h __a, __m512h __b) { __NPKCEE_2(__m512i, "vcvt2ph2hf8s ") }
__NPKCEE_TEN __m512i _mm512_mask_cvts_2ph_hf8(__m512i __w, __mmask64 __u, __m512h __a, __m512h __b) { __NPKCEE_2M("vcvt2ph2hf8s ") }
__NPKCEE_TEN __m512i _mm512_maskz_cvts_2ph_hf8(__mmask64 __u, __m512h __a, __m512h __b) { __NPKCEE_2Z(__m512i, "vcvt2ph2hf8s ") }
__NPKCEE_TEN __m256i _mm512_cvts_ph_hf8(__m512h __a) { __NPKCEE_1(__m256i, "vcvtph2hf8s ") }
__NPKCEE_TEN __m256i _mm512_mask_cvts_ph_hf8(__m256i __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vcvtph2hf8s ") }
__NPKCEE_TEN __m256i _mm512_maskz_cvts_ph_hf8(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m256i, "vcvtph2hf8s ") }
__NPKCEE_TEN __m512h _mm512_cvthf8_ph(__m256i __a) { __NPKCEE_1(__m512h, "vcvthf82ph ") }
__NPKCEE_TEN __m512h _mm512_mask_cvthf8_ph(__m512h __w, __mmask32 __u, __m256i __a) { __NPKCEE_1M("vcvthf82ph ") }
__NPKCEE_TEN __m512h _mm512_maskz_cvthf8_ph(__mmask32 __u, __m256i __a) { __NPKCEE_1Z(__m512h, "vcvthf82ph ") }
__NPKCEE_TEN __m512h _mm512_cvtbf8_ph(__m256i __a) { return (__m512h)_mm512_slli_epi16(_mm512_cvtepi8_epi16(__a), 8); }
__NPKCEE_TEN __m512h _mm512_mask_cvtbf8_ph(__m512h __w, __mmask32 __u, __m256i __a) { return __builtin_npkcee_pick(__u, _mm512_cvtbf8_ph(__a), __w); }
__NPKCEE_TEN __m512h _mm512_maskz_cvtbf8_ph(__mmask32 __u, __m256i __a) { return __builtin_npkcee_pick(__u, _mm512_cvtbf8_ph(__a), (__m512h){ 0 }); }
__NPKCEE_TEN __m256h _mm256_cvtx2ps_ph(__m256 __a, __m256 __b) { __NPKCEE_2(__m256h, "vcvt2ps2phx ") }
__NPKCEE_TEN __m256h _mm256_mask_cvtx2ps_ph(__m256h __w, __mmask16 __u, __m256 __a, __m256 __b) { __NPKCEE_2M("vcvt2ps2phx ") }
__NPKCEE_TEN __m256h _mm256_maskz_cvtx2ps_ph(__mmask16 __u, __m256 __a, __m256 __b) { __NPKCEE_2Z(__m256h, "vcvt2ps2phx ") }
__NPKCEE_TEN __m128i _mm256_cvtbiasph_bf8(__m256i __a, __m256h __b) { __NPKCEE_2(__m128i, "vcvtbiasph2bf8 ") }
__NPKCEE_TEN __m128i _mm256_mask_cvtbiasph_bf8(__m128i __w, __mmask16 __u, __m256i __a, __m256h __b) { __NPKCEE_2M("vcvtbiasph2bf8 ") }
__NPKCEE_TEN __m128i _mm256_maskz_cvtbiasph_bf8(__mmask16 __u, __m256i __a, __m256h __b) { __NPKCEE_2Z(__m128i, "vcvtbiasph2bf8 ") }
__NPKCEE_TEN __m256i _mm256_cvt2ph_bf8(__m256h __a, __m256h __b) { __NPKCEE_2(__m256i, "vcvt2ph2bf8 ") }
__NPKCEE_TEN __m256i _mm256_mask_cvt2ph_bf8(__m256i __w, __mmask32 __u, __m256h __a, __m256h __b) { __NPKCEE_2M("vcvt2ph2bf8 ") }
__NPKCEE_TEN __m256i _mm256_maskz_cvt2ph_bf8(__mmask32 __u, __m256h __a, __m256h __b) { __NPKCEE_2Z(__m256i, "vcvt2ph2bf8 ") }
__NPKCEE_TEN __m128i _mm256_cvtph_bf8(__m256h __a) { __NPKCEE_1(__m128i, "vcvtph2bf8 ") }
__NPKCEE_TEN __m128i _mm256_mask_cvtph_bf8(__m128i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvtph2bf8 ") }
__NPKCEE_TEN __m128i _mm256_maskz_cvtph_bf8(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m128i, "vcvtph2bf8 ") }
__NPKCEE_TEN __m128i _mm256_cvts_biasph_bf8(__m256i __a, __m256h __b) { __NPKCEE_2(__m128i, "vcvtbiasph2bf8s ") }
__NPKCEE_TEN __m128i _mm256_mask_cvts_biasph_bf8(__m128i __w, __mmask16 __u, __m256i __a, __m256h __b) { __NPKCEE_2M("vcvtbiasph2bf8s ") }
__NPKCEE_TEN __m128i _mm256_maskz_cvts_biasph_bf8(__mmask16 __u, __m256i __a, __m256h __b) { __NPKCEE_2Z(__m128i, "vcvtbiasph2bf8s ") }
__NPKCEE_TEN __m256i _mm256_cvts_2ph_bf8(__m256h __a, __m256h __b) { __NPKCEE_2(__m256i, "vcvt2ph2bf8s ") }
__NPKCEE_TEN __m256i _mm256_mask_cvts_2ph_bf8(__m256i __w, __mmask32 __u, __m256h __a, __m256h __b) { __NPKCEE_2M("vcvt2ph2bf8s ") }
__NPKCEE_TEN __m256i _mm256_maskz_cvts_2ph_bf8(__mmask32 __u, __m256h __a, __m256h __b) { __NPKCEE_2Z(__m256i, "vcvt2ph2bf8s ") }
__NPKCEE_TEN __m128i _mm256_cvts_ph_bf8(__m256h __a) { __NPKCEE_1(__m128i, "vcvtph2bf8s ") }
__NPKCEE_TEN __m128i _mm256_mask_cvts_ph_bf8(__m128i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvtph2bf8s ") }
__NPKCEE_TEN __m128i _mm256_maskz_cvts_ph_bf8(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m128i, "vcvtph2bf8s ") }
__NPKCEE_TEN __m128i _mm256_cvtbiasph_hf8(__m256i __a, __m256h __b) { __NPKCEE_2(__m128i, "vcvtbiasph2hf8 ") }
__NPKCEE_TEN __m128i _mm256_mask_cvtbiasph_hf8(__m128i __w, __mmask16 __u, __m256i __a, __m256h __b) { __NPKCEE_2M("vcvtbiasph2hf8 ") }
__NPKCEE_TEN __m128i _mm256_maskz_cvtbiasph_hf8(__mmask16 __u, __m256i __a, __m256h __b) { __NPKCEE_2Z(__m128i, "vcvtbiasph2hf8 ") }
__NPKCEE_TEN __m256i _mm256_cvt2ph_hf8(__m256h __a, __m256h __b) { __NPKCEE_2(__m256i, "vcvt2ph2hf8 ") }
__NPKCEE_TEN __m256i _mm256_mask_cvt2ph_hf8(__m256i __w, __mmask32 __u, __m256h __a, __m256h __b) { __NPKCEE_2M("vcvt2ph2hf8 ") }
__NPKCEE_TEN __m256i _mm256_maskz_cvt2ph_hf8(__mmask32 __u, __m256h __a, __m256h __b) { __NPKCEE_2Z(__m256i, "vcvt2ph2hf8 ") }
__NPKCEE_TEN __m128i _mm256_cvtph_hf8(__m256h __a) { __NPKCEE_1(__m128i, "vcvtph2hf8 ") }
__NPKCEE_TEN __m128i _mm256_mask_cvtph_hf8(__m128i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvtph2hf8 ") }
__NPKCEE_TEN __m128i _mm256_maskz_cvtph_hf8(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m128i, "vcvtph2hf8 ") }
__NPKCEE_TEN __m128i _mm256_cvts_biasph_hf8(__m256i __a, __m256h __b) { __NPKCEE_2(__m128i, "vcvtbiasph2hf8s ") }
__NPKCEE_TEN __m128i _mm256_mask_cvts_biasph_hf8(__m128i __w, __mmask16 __u, __m256i __a, __m256h __b) { __NPKCEE_2M("vcvtbiasph2hf8s ") }
__NPKCEE_TEN __m128i _mm256_maskz_cvts_biasph_hf8(__mmask16 __u, __m256i __a, __m256h __b) { __NPKCEE_2Z(__m128i, "vcvtbiasph2hf8s ") }
__NPKCEE_TEN __m256i _mm256_cvts_2ph_hf8(__m256h __a, __m256h __b) { __NPKCEE_2(__m256i, "vcvt2ph2hf8s ") }
__NPKCEE_TEN __m256i _mm256_mask_cvts_2ph_hf8(__m256i __w, __mmask32 __u, __m256h __a, __m256h __b) { __NPKCEE_2M("vcvt2ph2hf8s ") }
__NPKCEE_TEN __m256i _mm256_maskz_cvts_2ph_hf8(__mmask32 __u, __m256h __a, __m256h __b) { __NPKCEE_2Z(__m256i, "vcvt2ph2hf8s ") }
__NPKCEE_TEN __m128i _mm256_cvts_ph_hf8(__m256h __a) { __NPKCEE_1(__m128i, "vcvtph2hf8s ") }
__NPKCEE_TEN __m128i _mm256_mask_cvts_ph_hf8(__m128i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvtph2hf8s ") }
__NPKCEE_TEN __m128i _mm256_maskz_cvts_ph_hf8(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m128i, "vcvtph2hf8s ") }
__NPKCEE_TEN __m256h _mm256_cvthf8_ph(__m128i __a) { __NPKCEE_1(__m256h, "vcvthf82ph ") }
__NPKCEE_TEN __m256h _mm256_mask_cvthf8_ph(__m256h __w, __mmask16 __u, __m128i __a) { __NPKCEE_1M("vcvthf82ph ") }
__NPKCEE_TEN __m256h _mm256_maskz_cvthf8_ph(__mmask16 __u, __m128i __a) { __NPKCEE_1Z(__m256h, "vcvthf82ph ") }
__NPKCEE_TEN __m256h _mm256_cvtbf8_ph(__m128i __a) { return (__m256h)_mm256_slli_epi16(_mm256_cvtepi8_epi16(__a), 8); }
__NPKCEE_TEN __m256h _mm256_mask_cvtbf8_ph(__m256h __w, __mmask16 __u, __m128i __a) { return __builtin_npkcee_pick(__u, _mm256_cvtbf8_ph(__a), __w); }
__NPKCEE_TEN __m256h _mm256_maskz_cvtbf8_ph(__mmask16 __u, __m128i __a) { return __builtin_npkcee_pick(__u, _mm256_cvtbf8_ph(__a), (__m256h){ 0 }); }
__NPKCEE_TEN __m128h _mm_cvtx2ps_ph(__m128 __a, __m128 __b) { __NPKCEE_2(__m128h, "vcvt2ps2phx ") }
__NPKCEE_TEN __m128h _mm_mask_cvtx2ps_ph(__m128h __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vcvt2ps2phx ") }
__NPKCEE_TEN __m128h _mm_maskz_cvtx2ps_ph(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128h, "vcvt2ps2phx ") }
__NPKCEE_TEN __m128i _mm_cvtbiasph_bf8(__m128i __a, __m128h __b) { __NPKCEE_2(__m128i, "vcvtbiasph2bf8 ") }
__NPKCEE_TEN __m128i _mm_mask_cvtbiasph_bf8(__m128i __w, __mmask8 __u, __m128i __a, __m128h __b) { __NPKCEE_2M("vcvtbiasph2bf8 ") }
__NPKCEE_TEN __m128i _mm_maskz_cvtbiasph_bf8(__mmask8 __u, __m128i __a, __m128h __b) { __NPKCEE_2Z(__m128i, "vcvtbiasph2bf8 ") }
__NPKCEE_TEN __m128i _mm_cvt2ph_bf8(__m128h __a, __m128h __b) { __NPKCEE_2(__m128i, "vcvt2ph2bf8 ") }
__NPKCEE_TEN __m128i _mm_mask_cvt2ph_bf8(__m128i __w, __mmask16 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vcvt2ph2bf8 ") }
__NPKCEE_TEN __m128i _mm_maskz_cvt2ph_bf8(__mmask16 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128i, "vcvt2ph2bf8 ") }
__NPKCEE_TEN __m128i _mm_cvtph_bf8(__m128h __a) { __NPKCEE_1(__m128i, "vcvtph2bf8 ") }
__NPKCEE_TEN __m128i _mm_mask_cvtph_bf8(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2bf8 ") }
__NPKCEE_TEN __m128i _mm_maskz_cvtph_bf8(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvtph2bf8 ") }
__NPKCEE_TEN __m128i _mm_cvts_biasph_bf8(__m128i __a, __m128h __b) { __NPKCEE_2(__m128i, "vcvtbiasph2bf8s ") }
__NPKCEE_TEN __m128i _mm_mask_cvts_biasph_bf8(__m128i __w, __mmask8 __u, __m128i __a, __m128h __b) { __NPKCEE_2M("vcvtbiasph2bf8s ") }
__NPKCEE_TEN __m128i _mm_maskz_cvts_biasph_bf8(__mmask8 __u, __m128i __a, __m128h __b) { __NPKCEE_2Z(__m128i, "vcvtbiasph2bf8s ") }
__NPKCEE_TEN __m128i _mm_cvts_2ph_bf8(__m128h __a, __m128h __b) { __NPKCEE_2(__m128i, "vcvt2ph2bf8s ") }
__NPKCEE_TEN __m128i _mm_mask_cvts_2ph_bf8(__m128i __w, __mmask16 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vcvt2ph2bf8s ") }
__NPKCEE_TEN __m128i _mm_maskz_cvts_2ph_bf8(__mmask16 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128i, "vcvt2ph2bf8s ") }
__NPKCEE_TEN __m128i _mm_cvts_ph_bf8(__m128h __a) { __NPKCEE_1(__m128i, "vcvtph2bf8s ") }
__NPKCEE_TEN __m128i _mm_mask_cvts_ph_bf8(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2bf8s ") }
__NPKCEE_TEN __m128i _mm_maskz_cvts_ph_bf8(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvtph2bf8s ") }
__NPKCEE_TEN __m128i _mm_cvtbiasph_hf8(__m128i __a, __m128h __b) { __NPKCEE_2(__m128i, "vcvtbiasph2hf8 ") }
__NPKCEE_TEN __m128i _mm_mask_cvtbiasph_hf8(__m128i __w, __mmask8 __u, __m128i __a, __m128h __b) { __NPKCEE_2M("vcvtbiasph2hf8 ") }
__NPKCEE_TEN __m128i _mm_maskz_cvtbiasph_hf8(__mmask8 __u, __m128i __a, __m128h __b) { __NPKCEE_2Z(__m128i, "vcvtbiasph2hf8 ") }
__NPKCEE_TEN __m128i _mm_cvt2ph_hf8(__m128h __a, __m128h __b) { __NPKCEE_2(__m128i, "vcvt2ph2hf8 ") }
__NPKCEE_TEN __m128i _mm_mask_cvt2ph_hf8(__m128i __w, __mmask16 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vcvt2ph2hf8 ") }
__NPKCEE_TEN __m128i _mm_maskz_cvt2ph_hf8(__mmask16 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128i, "vcvt2ph2hf8 ") }
__NPKCEE_TEN __m128i _mm_cvtph_hf8(__m128h __a) { __NPKCEE_1(__m128i, "vcvtph2hf8 ") }
__NPKCEE_TEN __m128i _mm_mask_cvtph_hf8(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2hf8 ") }
__NPKCEE_TEN __m128i _mm_maskz_cvtph_hf8(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvtph2hf8 ") }
__NPKCEE_TEN __m128i _mm_cvts_biasph_hf8(__m128i __a, __m128h __b) { __NPKCEE_2(__m128i, "vcvtbiasph2hf8s ") }
__NPKCEE_TEN __m128i _mm_mask_cvts_biasph_hf8(__m128i __w, __mmask8 __u, __m128i __a, __m128h __b) { __NPKCEE_2M("vcvtbiasph2hf8s ") }
__NPKCEE_TEN __m128i _mm_maskz_cvts_biasph_hf8(__mmask8 __u, __m128i __a, __m128h __b) { __NPKCEE_2Z(__m128i, "vcvtbiasph2hf8s ") }
__NPKCEE_TEN __m128i _mm_cvts_2ph_hf8(__m128h __a, __m128h __b) { __NPKCEE_2(__m128i, "vcvt2ph2hf8s ") }
__NPKCEE_TEN __m128i _mm_mask_cvts_2ph_hf8(__m128i __w, __mmask16 __u, __m128h __a, __m128h __b) { __NPKCEE_2M("vcvt2ph2hf8s ") }
__NPKCEE_TEN __m128i _mm_maskz_cvts_2ph_hf8(__mmask16 __u, __m128h __a, __m128h __b) { __NPKCEE_2Z(__m128i, "vcvt2ph2hf8s ") }
__NPKCEE_TEN __m128i _mm_cvts_ph_hf8(__m128h __a) { __NPKCEE_1(__m128i, "vcvtph2hf8s ") }
__NPKCEE_TEN __m128i _mm_mask_cvts_ph_hf8(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2hf8s ") }
__NPKCEE_TEN __m128i _mm_maskz_cvts_ph_hf8(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvtph2hf8s ") }
__NPKCEE_TEN __m128h _mm_cvthf8_ph(__m128i __a) { __NPKCEE_1(__m128h, "vcvthf82ph ") }
__NPKCEE_TEN __m128h _mm_mask_cvthf8_ph(__m128h __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvthf82ph ") }
__NPKCEE_TEN __m128h _mm_maskz_cvthf8_ph(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128h, "vcvthf82ph ") }
__NPKCEE_TEN __m128h _mm_cvtbf8_ph(__m128i __a) { return (__m128h)_mm_slli_epi16(_mm_cvtepi8_epi16(__a), 8); }
__NPKCEE_TEN __m128h _mm_mask_cvtbf8_ph(__m128h __w, __mmask8 __u, __m128i __a) { return __builtin_npkcee_pick(__u, _mm_cvtbf8_ph(__a), __w); }
__NPKCEE_TEN __m128h _mm_maskz_cvtbf8_ph(__mmask8 __u, __m128i __a) { return __builtin_npkcee_pick(__u, _mm_cvtbf8_ph(__a), (__m128h){ 0 }); }

// --- sums of products ---------------------------------------------------------------------------------------------
__NPKCEE_TEN __m512i _mm512_dpbssd_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpbssd ") }
__NPKCEE_TEN __m512i _mm512_mask_dpbssd_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpbssd ") }
__NPKCEE_TEN __m512i _mm512_maskz_dpbssd_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpbssd ") }
__NPKCEE_TEN __m512i _mm512_dpbssds_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpbssds ") }
__NPKCEE_TEN __m512i _mm512_mask_dpbssds_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpbssds ") }
__NPKCEE_TEN __m512i _mm512_maskz_dpbssds_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpbssds ") }
__NPKCEE_TEN __m512i _mm512_dpbsud_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpbsud ") }
__NPKCEE_TEN __m512i _mm512_mask_dpbsud_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpbsud ") }
__NPKCEE_TEN __m512i _mm512_maskz_dpbsud_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpbsud ") }
__NPKCEE_TEN __m512i _mm512_dpbsuds_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpbsuds ") }
__NPKCEE_TEN __m512i _mm512_mask_dpbsuds_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpbsuds ") }
__NPKCEE_TEN __m512i _mm512_maskz_dpbsuds_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpbsuds ") }
__NPKCEE_TEN __m512i _mm512_dpbuud_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpbuud ") }
__NPKCEE_TEN __m512i _mm512_mask_dpbuud_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpbuud ") }
__NPKCEE_TEN __m512i _mm512_maskz_dpbuud_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpbuud ") }
__NPKCEE_TEN __m512i _mm512_dpbuuds_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpbuuds ") }
__NPKCEE_TEN __m512i _mm512_mask_dpbuuds_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpbuuds ") }
__NPKCEE_TEN __m512i _mm512_maskz_dpbuuds_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpbuuds ") }
__NPKCEE_TEN __m512i _mm512_dpwsud_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpwsud ") }
__NPKCEE_TEN __m512i _mm512_mask_dpwsud_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpwsud ") }
__NPKCEE_TEN __m512i _mm512_maskz_dpwsud_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpwsud ") }
__NPKCEE_TEN __m512i _mm512_dpwsuds_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpwsuds ") }
__NPKCEE_TEN __m512i _mm512_mask_dpwsuds_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpwsuds ") }
__NPKCEE_TEN __m512i _mm512_maskz_dpwsuds_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpwsuds ") }
__NPKCEE_TEN __m512i _mm512_dpwusd_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpwusd ") }
__NPKCEE_TEN __m512i _mm512_mask_dpwusd_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpwusd ") }
__NPKCEE_TEN __m512i _mm512_maskz_dpwusd_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpwusd ") }
__NPKCEE_TEN __m512i _mm512_dpwusds_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpwusds ") }
__NPKCEE_TEN __m512i _mm512_mask_dpwusds_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpwusds ") }
__NPKCEE_TEN __m512i _mm512_maskz_dpwusds_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpwusds ") }
__NPKCEE_TEN __m512i _mm512_dpwuud_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpwuud ") }
__NPKCEE_TEN __m512i _mm512_mask_dpwuud_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpwuud ") }
__NPKCEE_TEN __m512i _mm512_maskz_dpwuud_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpwuud ") }
__NPKCEE_TEN __m512i _mm512_dpwuuds_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpdpwuuds ") }
__NPKCEE_TEN __m512i _mm512_mask_dpwuuds_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpdpwuuds ") }
__NPKCEE_TEN __m512i _mm512_maskz_dpwuuds_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpdpwuuds ") }
__NPKCEE_TEN __m512 _mm512_dpph_ps(__m512 __a, __m512h __b, __m512h __c) { __NPKCEE_D("vdpphps ") }
__NPKCEE_TEN __m512 _mm512_mask_dpph_ps(__m512 __a, __mmask16 __u, __m512h __b, __m512h __c) { __NPKCEE_DM("vdpphps ") }
__NPKCEE_TEN __m512 _mm512_maskz_dpph_ps(__mmask16 __u, __m512 __a, __m512h __b, __m512h __c) { __NPKCEE_DZ("vdpphps ") }
#define _mm512_mpsadbw_epu8(__a, __b, __n) __NPKCEE_2N(__m512i, "vmpsadbw %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_mpsadbw_epu8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vmpsadbw %[n], ", (__m512i)(__w), (__mmask32)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_mpsadbw_epu8(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vmpsadbw %[n], ", (__mmask32)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
__NPKCEE_TEN __m256i _mm256_mask_dpbssd_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpbssd ") }
__NPKCEE_TEN __m256i _mm256_maskz_dpbssd_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpbssd ") }
__NPKCEE_TEN __m256i _mm256_mask_dpbssds_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpbssds ") }
__NPKCEE_TEN __m256i _mm256_maskz_dpbssds_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpbssds ") }
__NPKCEE_TEN __m256i _mm256_mask_dpbsud_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpbsud ") }
__NPKCEE_TEN __m256i _mm256_maskz_dpbsud_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpbsud ") }
__NPKCEE_TEN __m256i _mm256_mask_dpbsuds_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpbsuds ") }
__NPKCEE_TEN __m256i _mm256_maskz_dpbsuds_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpbsuds ") }
__NPKCEE_TEN __m256i _mm256_mask_dpbuud_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpbuud ") }
__NPKCEE_TEN __m256i _mm256_maskz_dpbuud_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpbuud ") }
__NPKCEE_TEN __m256i _mm256_mask_dpbuuds_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpbuuds ") }
__NPKCEE_TEN __m256i _mm256_maskz_dpbuuds_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpbuuds ") }
__NPKCEE_TEN __m256i _mm256_mask_dpwsud_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpwsud ") }
__NPKCEE_TEN __m256i _mm256_maskz_dpwsud_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpwsud ") }
__NPKCEE_TEN __m256i _mm256_mask_dpwsuds_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpwsuds ") }
__NPKCEE_TEN __m256i _mm256_maskz_dpwsuds_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpwsuds ") }
__NPKCEE_TEN __m256i _mm256_mask_dpwusd_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpwusd ") }
__NPKCEE_TEN __m256i _mm256_maskz_dpwusd_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpwusd ") }
__NPKCEE_TEN __m256i _mm256_mask_dpwusds_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpwusds ") }
__NPKCEE_TEN __m256i _mm256_maskz_dpwusds_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpwusds ") }
__NPKCEE_TEN __m256i _mm256_mask_dpwuud_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpwuud ") }
__NPKCEE_TEN __m256i _mm256_maskz_dpwuud_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpwuud ") }
__NPKCEE_TEN __m256i _mm256_mask_dpwuuds_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpdpwuuds ") }
__NPKCEE_TEN __m256i _mm256_maskz_dpwuuds_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpdpwuuds ") }
__NPKCEE_TEN __m256 _mm256_dpph_ps(__m256 __a, __m256h __b, __m256h __c) { __NPKCEE_D("vdpphps ") }
__NPKCEE_TEN __m256 _mm256_mask_dpph_ps(__m256 __a, __mmask8 __u, __m256h __b, __m256h __c) { __NPKCEE_DM("vdpphps ") }
__NPKCEE_TEN __m256 _mm256_maskz_dpph_ps(__mmask8 __u, __m256 __a, __m256h __b, __m256h __c) { __NPKCEE_DZ("vdpphps ") }
#define _mm256_mask_mpsadbw_epu8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vmpsadbw %[n], ", (__m256i)(__w), (__mmask16)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_mpsadbw_epu8(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vmpsadbw %[n], ", (__mmask16)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
__NPKCEE_TEN __m128i _mm_mask_dpbssd_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpbssd ") }
__NPKCEE_TEN __m128i _mm_maskz_dpbssd_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpbssd ") }
__NPKCEE_TEN __m128i _mm_mask_dpbssds_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpbssds ") }
__NPKCEE_TEN __m128i _mm_maskz_dpbssds_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpbssds ") }
__NPKCEE_TEN __m128i _mm_mask_dpbsud_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpbsud ") }
__NPKCEE_TEN __m128i _mm_maskz_dpbsud_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpbsud ") }
__NPKCEE_TEN __m128i _mm_mask_dpbsuds_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpbsuds ") }
__NPKCEE_TEN __m128i _mm_maskz_dpbsuds_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpbsuds ") }
__NPKCEE_TEN __m128i _mm_mask_dpbuud_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpbuud ") }
__NPKCEE_TEN __m128i _mm_maskz_dpbuud_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpbuud ") }
__NPKCEE_TEN __m128i _mm_mask_dpbuuds_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpbuuds ") }
__NPKCEE_TEN __m128i _mm_maskz_dpbuuds_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpbuuds ") }
__NPKCEE_TEN __m128i _mm_mask_dpwsud_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpwsud ") }
__NPKCEE_TEN __m128i _mm_maskz_dpwsud_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpwsud ") }
__NPKCEE_TEN __m128i _mm_mask_dpwsuds_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpwsuds ") }
__NPKCEE_TEN __m128i _mm_maskz_dpwsuds_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpwsuds ") }
__NPKCEE_TEN __m128i _mm_mask_dpwusd_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpwusd ") }
__NPKCEE_TEN __m128i _mm_maskz_dpwusd_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpwusd ") }
__NPKCEE_TEN __m128i _mm_mask_dpwusds_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpwusds ") }
__NPKCEE_TEN __m128i _mm_maskz_dpwusds_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpwusds ") }
__NPKCEE_TEN __m128i _mm_mask_dpwuud_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpwuud ") }
__NPKCEE_TEN __m128i _mm_maskz_dpwuud_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpwuud ") }
__NPKCEE_TEN __m128i _mm_mask_dpwuuds_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpdpwuuds ") }
__NPKCEE_TEN __m128i _mm_maskz_dpwuuds_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpdpwuuds ") }
__NPKCEE_TEN __m128 _mm_dpph_ps(__m128 __a, __m128h __b, __m128h __c) { __NPKCEE_D("vdpphps ") }
__NPKCEE_TEN __m128 _mm_mask_dpph_ps(__m128 __a, __mmask8 __u, __m128h __b, __m128h __c) { __NPKCEE_DM("vdpphps ") }
__NPKCEE_TEN __m128 _mm_maskz_dpph_ps(__mmask8 __u, __m128 __a, __m128h __b, __m128h __c) { __NPKCEE_DZ("vdpphps ") }
#define _mm_mask_mpsadbw_epu8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128i, "vmpsadbw %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_maskz_mpsadbw_epu8(__u, __a, __b, __n) __NPKCEE_2NZ(__m128i, "vmpsadbw %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))

// --- the smaller and the larger one, in all the ways that IEEE 754 has for it -------------------------------------
#define _mm512_minmax_pbh(__a, __b, __n) __NPKCEE_2N(__m512bh, "vminmaxbf16 %[n], ", (__m512bh)(__a), (__m512bh)(__b), (__n))
#define _mm512_mask_minmax_pbh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512bh, "vminmaxbf16 %[n], ", (__m512bh)(__w), (__mmask32)(__u), (__m512bh)(__a), (__m512bh)(__b), (__n))
#define _mm512_maskz_minmax_pbh(__u, __a, __b, __n) __NPKCEE_2NZ(__m512bh, "vminmaxbf16 %[n], ", (__mmask32)(__u), (__m512bh)(__a), (__m512bh)(__b), (__n))
#define _mm256_minmax_pbh(__a, __b, __n) __NPKCEE_2N(__m256bh, "vminmaxbf16 %[n], ", (__m256bh)(__a), (__m256bh)(__b), (__n))
#define _mm256_mask_minmax_pbh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256bh, "vminmaxbf16 %[n], ", (__m256bh)(__w), (__mmask16)(__u), (__m256bh)(__a), (__m256bh)(__b), (__n))
#define _mm256_maskz_minmax_pbh(__u, __a, __b, __n) __NPKCEE_2NZ(__m256bh, "vminmaxbf16 %[n], ", (__mmask16)(__u), (__m256bh)(__a), (__m256bh)(__b), (__n))
#define _mm_minmax_pbh(__a, __b, __n) __NPKCEE_2N(__m128bh, "vminmaxbf16 %[n], ", (__m128bh)(__a), (__m128bh)(__b), (__n))
#define _mm_mask_minmax_pbh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128bh, "vminmaxbf16 %[n], ", (__m128bh)(__w), (__mmask8)(__u), (__m128bh)(__a), (__m128bh)(__b), (__n))
#define _mm_maskz_minmax_pbh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128bh, "vminmaxbf16 %[n], ", (__mmask8)(__u), (__m128bh)(__a), (__m128bh)(__b), (__n))
#define _mm512_minmax_ph(__a, __b, __n) __NPKCEE_2N(__m512h, "vminmaxph %[n], ", (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_mask_minmax_ph(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512h, "vminmaxph %[n], ", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_maskz_minmax_ph(__u, __a, __b, __n) __NPKCEE_2NZ(__m512h, "vminmaxph %[n], ", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__n))
#define _mm512_minmax_round_ph(__a, __b, __m, __n) __NPKCEE_2NN(__m512h, "vminmaxph %[i], %r[n]", (__m512h)(__a), (__m512h)(__b), (__m), (__n))
#define _mm512_mask_minmax_round_ph(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m512h, "vminmaxph %[i], %r[n]", (__m512h)(__w), (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__m), (__n))
#define _mm512_maskz_minmax_round_ph(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m512h, "vminmaxph %[i], %r[n]", (__mmask32)(__u), (__m512h)(__a), (__m512h)(__b), (__m), (__n))
#define _mm256_minmax_ph(__a, __b, __n) __NPKCEE_2N(__m256h, "vminmaxph %[n], ", (__m256h)(__a), (__m256h)(__b), (__n))
#define _mm256_mask_minmax_ph(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256h, "vminmaxph %[n], ", (__m256h)(__w), (__mmask16)(__u), (__m256h)(__a), (__m256h)(__b), (__n))
#define _mm256_maskz_minmax_ph(__u, __a, __b, __n) __NPKCEE_2NZ(__m256h, "vminmaxph %[n], ", (__mmask16)(__u), (__m256h)(__a), (__m256h)(__b), (__n))
#define _mm_minmax_ph(__a, __b, __n) __NPKCEE_2N(__m128h, "vminmaxph %[n], ", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_minmax_ph(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vminmaxph %[n], ", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_minmax_ph(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vminmaxph %[n], ", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm512_minmax_ps(__a, __b, __n) __NPKCEE_2N(__m512, "vminmaxps %[n], ", (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_mask_minmax_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512, "vminmaxps %[n], ", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_maskz_minmax_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m512, "vminmaxps %[n], ", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_minmax_round_ps(__a, __b, __m, __n) __NPKCEE_2NN(__m512, "vminmaxps %[i], %r[n]", (__m512)(__a), (__m512)(__b), (__m), (__n))
#define _mm512_mask_minmax_round_ps(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m512, "vminmaxps %[i], %r[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__m), (__n))
#define _mm512_maskz_minmax_round_ps(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m512, "vminmaxps %[i], %r[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__m), (__n))
#define _mm256_minmax_ps(__a, __b, __n) __NPKCEE_2N(__m256, "vminmaxps %[n], ", (__m256)(__a), (__m256)(__b), (__n))
#define _mm256_mask_minmax_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256, "vminmaxps %[n], ", (__m256)(__w), (__mmask8)(__u), (__m256)(__a), (__m256)(__b), (__n))
#define _mm256_maskz_minmax_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m256, "vminmaxps %[n], ", (__mmask8)(__u), (__m256)(__a), (__m256)(__b), (__n))
#define _mm_minmax_ps(__a, __b, __n) __NPKCEE_2N(__m128, "vminmaxps %[n], ", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_minmax_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vminmaxps %[n], ", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_minmax_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vminmaxps %[n], ", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm512_minmax_pd(__a, __b, __n) __NPKCEE_2N(__m512d, "vminmaxpd %[n], ", (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_mask_minmax_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512d, "vminmaxpd %[n], ", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_maskz_minmax_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m512d, "vminmaxpd %[n], ", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_minmax_round_pd(__a, __b, __m, __n) __NPKCEE_2NN(__m512d, "vminmaxpd %[i], %r[n]", (__m512d)(__a), (__m512d)(__b), (__m), (__n))
#define _mm512_mask_minmax_round_pd(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m512d, "vminmaxpd %[i], %r[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__m), (__n))
#define _mm512_maskz_minmax_round_pd(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m512d, "vminmaxpd %[i], %r[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__m), (__n))
#define _mm256_minmax_pd(__a, __b, __n) __NPKCEE_2N(__m256d, "vminmaxpd %[n], ", (__m256d)(__a), (__m256d)(__b), (__n))
#define _mm256_mask_minmax_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256d, "vminmaxpd %[n], ", (__m256d)(__w), (__mmask8)(__u), (__m256d)(__a), (__m256d)(__b), (__n))
#define _mm256_maskz_minmax_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m256d, "vminmaxpd %[n], ", (__mmask8)(__u), (__m256d)(__a), (__m256d)(__b), (__n))
#define _mm_minmax_pd(__a, __b, __n) __NPKCEE_2N(__m128d, "vminmaxpd %[n], ", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_minmax_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vminmaxpd %[n], ", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_minmax_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vminmaxpd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_minmax_sh(__a, __b, __n) __NPKCEE_2N(__m128h, "vminmaxsh %[n], ", (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_mask_minmax_sh(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128h, "vminmaxsh %[n], ", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_maskz_minmax_sh(__u, __a, __b, __n) __NPKCEE_2NZ(__m128h, "vminmaxsh %[n], ", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__n))
#define _mm_minmax_round_sh(__a, __b, __m, __n) __NPKCEE_2NN(__m128h, "vminmaxsh %[i], %r[n]", (__m128h)(__a), (__m128h)(__b), (__m), (__n))
#define _mm_mask_minmax_round_sh(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m128h, "vminmaxsh %[i], %r[n]", (__m128h)(__w), (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m), (__n))
#define _mm_maskz_minmax_round_sh(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m128h, "vminmaxsh %[i], %r[n]", (__mmask8)(__u), (__m128h)(__a), (__m128h)(__b), (__m), (__n))
#define _mm_minmax_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vminmaxss %[n], ", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_minmax_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vminmaxss %[n], ", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_minmax_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vminmaxss %[n], ", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_minmax_round_ss(__a, __b, __m, __n) __NPKCEE_2NN(__m128, "vminmaxss %[i], %r[n]", (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_mask_minmax_round_ss(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m128, "vminmaxss %[i], %r[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_maskz_minmax_round_ss(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m128, "vminmaxss %[i], %r[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_minmax_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vminmaxsd %[n], ", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_minmax_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vminmaxsd %[n], ", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_minmax_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vminmaxsd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_minmax_round_sd(__a, __b, __m, __n) __NPKCEE_2NN(__m128d, "vminmaxsd %[i], %r[n]", (__m128d)(__a), (__m128d)(__b), (__m), (__n))
#define _mm_mask_minmax_round_sd(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m128d, "vminmaxsd %[i], %r[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m), (__n))
#define _mm_maskz_minmax_round_sd(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m128d, "vminmaxsd %[i], %r[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m), (__n))

// --- whole numbers, where what doesn't fit is the largest or the smallest there is --------------------------------
__NPKCEE_TEN __m512i _mm512_ipcvts_bf16_epi8(__m512bh __a) { __NPKCEE_1(__m512i, "vcvtbf162ibs ") }
__NPKCEE_TEN __m512i _mm512_mask_ipcvts_bf16_epi8(__m512i __w, __mmask32 __u, __m512bh __a) { __NPKCEE_1M("vcvtbf162ibs ") }
__NPKCEE_TEN __m512i _mm512_maskz_ipcvts_bf16_epi8(__mmask32 __u, __m512bh __a) { __NPKCEE_1Z(__m512i, "vcvtbf162ibs ") }
__NPKCEE_TEN __m512i _mm512_ipcvts_bf16_epu8(__m512bh __a) { __NPKCEE_1(__m512i, "vcvtbf162iubs ") }
__NPKCEE_TEN __m512i _mm512_mask_ipcvts_bf16_epu8(__m512i __w, __mmask32 __u, __m512bh __a) { __NPKCEE_1M("vcvtbf162iubs ") }
__NPKCEE_TEN __m512i _mm512_maskz_ipcvts_bf16_epu8(__mmask32 __u, __m512bh __a) { __NPKCEE_1Z(__m512i, "vcvtbf162iubs ") }
__NPKCEE_TEN __m512i _mm512_ipcvtts_bf16_epi8(__m512bh __a) { __NPKCEE_1(__m512i, "vcvttbf162ibs ") }
__NPKCEE_TEN __m512i _mm512_mask_ipcvtts_bf16_epi8(__m512i __w, __mmask32 __u, __m512bh __a) { __NPKCEE_1M("vcvttbf162ibs ") }
__NPKCEE_TEN __m512i _mm512_maskz_ipcvtts_bf16_epi8(__mmask32 __u, __m512bh __a) { __NPKCEE_1Z(__m512i, "vcvttbf162ibs ") }
__NPKCEE_TEN __m512i _mm512_ipcvtts_bf16_epu8(__m512bh __a) { __NPKCEE_1(__m512i, "vcvttbf162iubs ") }
__NPKCEE_TEN __m512i _mm512_mask_ipcvtts_bf16_epu8(__m512i __w, __mmask32 __u, __m512bh __a) { __NPKCEE_1M("vcvttbf162iubs ") }
__NPKCEE_TEN __m512i _mm512_maskz_ipcvtts_bf16_epu8(__mmask32 __u, __m512bh __a) { __NPKCEE_1Z(__m512i, "vcvttbf162iubs ") }
__NPKCEE_TEN __m512i _mm512_ipcvts_ph_epi8(__m512h __a) { __NPKCEE_1(__m512i, "vcvtph2ibs ") }
__NPKCEE_TEN __m512i _mm512_mask_ipcvts_ph_epi8(__m512i __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vcvtph2ibs ") }
__NPKCEE_TEN __m512i _mm512_maskz_ipcvts_ph_epi8(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m512i, "vcvtph2ibs ") }
#define _mm512_ipcvts_roundph_epi8(__a, __n) __NPKCEE_1N(__m512i, "vcvtph2ibs %R[n]", (__m512h)(__a), (__n))
#define _mm512_mask_ipcvts_roundph_epi8(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtph2ibs %R[n]", (__m512i)(__w), (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm512_maskz_ipcvts_roundph_epi8(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtph2ibs %R[n]", (__mmask32)(__u), (__m512h)(__a), (__n))
__NPKCEE_TEN __m512i _mm512_ipcvts_ph_epu8(__m512h __a) { __NPKCEE_1(__m512i, "vcvtph2iubs ") }
__NPKCEE_TEN __m512i _mm512_mask_ipcvts_ph_epu8(__m512i __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vcvtph2iubs ") }
__NPKCEE_TEN __m512i _mm512_maskz_ipcvts_ph_epu8(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m512i, "vcvtph2iubs ") }
#define _mm512_ipcvts_roundph_epu8(__a, __n) __NPKCEE_1N(__m512i, "vcvtph2iubs %R[n]", (__m512h)(__a), (__n))
#define _mm512_mask_ipcvts_roundph_epu8(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtph2iubs %R[n]", (__m512i)(__w), (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm512_maskz_ipcvts_roundph_epu8(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtph2iubs %R[n]", (__mmask32)(__u), (__m512h)(__a), (__n))
__NPKCEE_TEN __m512i _mm512_ipcvtts_ph_epi8(__m512h __a) { __NPKCEE_1(__m512i, "vcvttph2ibs ") }
__NPKCEE_TEN __m512i _mm512_mask_ipcvtts_ph_epi8(__m512i __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vcvttph2ibs ") }
__NPKCEE_TEN __m512i _mm512_maskz_ipcvtts_ph_epi8(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m512i, "vcvttph2ibs ") }
#define _mm512_ipcvtts_roundph_epi8(__a, __n) __NPKCEE_1N(__m512i, "vcvttph2ibs %r[n]", (__m512h)(__a), (__n))
#define _mm512_mask_ipcvtts_roundph_epi8(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttph2ibs %r[n]", (__m512i)(__w), (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm512_maskz_ipcvtts_roundph_epi8(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttph2ibs %r[n]", (__mmask32)(__u), (__m512h)(__a), (__n))
__NPKCEE_TEN __m512i _mm512_ipcvtts_ph_epu8(__m512h __a) { __NPKCEE_1(__m512i, "vcvttph2iubs ") }
__NPKCEE_TEN __m512i _mm512_mask_ipcvtts_ph_epu8(__m512i __w, __mmask32 __u, __m512h __a) { __NPKCEE_1M("vcvttph2iubs ") }
__NPKCEE_TEN __m512i _mm512_maskz_ipcvtts_ph_epu8(__mmask32 __u, __m512h __a) { __NPKCEE_1Z(__m512i, "vcvttph2iubs ") }
#define _mm512_ipcvtts_roundph_epu8(__a, __n) __NPKCEE_1N(__m512i, "vcvttph2iubs %r[n]", (__m512h)(__a), (__n))
#define _mm512_mask_ipcvtts_roundph_epu8(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttph2iubs %r[n]", (__m512i)(__w), (__mmask32)(__u), (__m512h)(__a), (__n))
#define _mm512_maskz_ipcvtts_roundph_epu8(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttph2iubs %r[n]", (__mmask32)(__u), (__m512h)(__a), (__n))
__NPKCEE_TEN __m512i _mm512_ipcvts_ps_epi8(__m512 __a) { __NPKCEE_1(__m512i, "vcvtps2ibs ") }
__NPKCEE_TEN __m512i _mm512_mask_ipcvts_ps_epi8(__m512i __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vcvtps2ibs ") }
__NPKCEE_TEN __m512i _mm512_maskz_ipcvts_ps_epi8(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512i, "vcvtps2ibs ") }
#define _mm512_ipcvts_roundps_epi8(__a, __n) __NPKCEE_1N(__m512i, "vcvtps2ibs %R[n]", (__m512)(__a), (__n))
#define _mm512_mask_ipcvts_roundps_epi8(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtps2ibs %R[n]", (__m512i)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_ipcvts_roundps_epi8(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtps2ibs %R[n]", (__mmask16)(__u), (__m512)(__a), (__n))
__NPKCEE_TEN __m512i _mm512_ipcvts_ps_epu8(__m512 __a) { __NPKCEE_1(__m512i, "vcvtps2iubs ") }
__NPKCEE_TEN __m512i _mm512_mask_ipcvts_ps_epu8(__m512i __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vcvtps2iubs ") }
__NPKCEE_TEN __m512i _mm512_maskz_ipcvts_ps_epu8(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512i, "vcvtps2iubs ") }
#define _mm512_ipcvts_roundps_epu8(__a, __n) __NPKCEE_1N(__m512i, "vcvtps2iubs %R[n]", (__m512)(__a), (__n))
#define _mm512_mask_ipcvts_roundps_epu8(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtps2iubs %R[n]", (__m512i)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_ipcvts_roundps_epu8(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtps2iubs %R[n]", (__mmask16)(__u), (__m512)(__a), (__n))
__NPKCEE_TEN __m512i _mm512_ipcvtts_ps_epi8(__m512 __a) { __NPKCEE_1(__m512i, "vcvttps2ibs ") }
__NPKCEE_TEN __m512i _mm512_mask_ipcvtts_ps_epi8(__m512i __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vcvttps2ibs ") }
__NPKCEE_TEN __m512i _mm512_maskz_ipcvtts_ps_epi8(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512i, "vcvttps2ibs ") }
#define _mm512_ipcvtts_roundps_epi8(__a, __n) __NPKCEE_1N(__m512i, "vcvttps2ibs %r[n]", (__m512)(__a), (__n))
#define _mm512_mask_ipcvtts_roundps_epi8(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttps2ibs %r[n]", (__m512i)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_ipcvtts_roundps_epi8(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttps2ibs %r[n]", (__mmask16)(__u), (__m512)(__a), (__n))
__NPKCEE_TEN __m512i _mm512_ipcvtts_ps_epu8(__m512 __a) { __NPKCEE_1(__m512i, "vcvttps2iubs ") }
__NPKCEE_TEN __m512i _mm512_mask_ipcvtts_ps_epu8(__m512i __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vcvttps2iubs ") }
__NPKCEE_TEN __m512i _mm512_maskz_ipcvtts_ps_epu8(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512i, "vcvttps2iubs ") }
#define _mm512_ipcvtts_roundps_epu8(__a, __n) __NPKCEE_1N(__m512i, "vcvttps2iubs %r[n]", (__m512)(__a), (__n))
#define _mm512_mask_ipcvtts_roundps_epu8(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttps2iubs %r[n]", (__m512i)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_ipcvtts_roundps_epu8(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttps2iubs %r[n]", (__mmask16)(__u), (__m512)(__a), (__n))
__NPKCEE_TEN __m256i _mm512_cvtts_pd_epi32(__m512d __a) { __NPKCEE_1(__m256i, "vcvttpd2dqs ") }
__NPKCEE_TEN __m256i _mm512_mask_cvtts_pd_epi32(__m256i __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvttpd2dqs ") }
__NPKCEE_TEN __m256i _mm512_maskz_cvtts_pd_epi32(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m256i, "vcvttpd2dqs ") }
#define _mm512_cvtts_roundpd_epi32(__a, __n) __NPKCEE_1N(__m256i, "vcvttpd2dqs %r[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvtts_roundpd_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vcvttpd2dqs %r[n]", (__m256i)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvtts_roundpd_epi32(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vcvttpd2dqs %r[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
__NPKCEE_TEN __m256i _mm512_cvtts_pd_epu32(__m512d __a) { __NPKCEE_1(__m256i, "vcvttpd2udqs ") }
__NPKCEE_TEN __m256i _mm512_mask_cvtts_pd_epu32(__m256i __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvttpd2udqs ") }
__NPKCEE_TEN __m256i _mm512_maskz_cvtts_pd_epu32(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m256i, "vcvttpd2udqs ") }
#define _mm512_cvtts_roundpd_epu32(__a, __n) __NPKCEE_1N(__m256i, "vcvttpd2udqs %r[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvtts_roundpd_epu32(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vcvttpd2udqs %r[n]", (__m256i)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvtts_roundpd_epu32(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vcvttpd2udqs %r[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
__NPKCEE_TEN __m512i _mm512_cvtts_pd_epi64(__m512d __a) { __NPKCEE_1(__m512i, "vcvttpd2qqs ") }
__NPKCEE_TEN __m512i _mm512_mask_cvtts_pd_epi64(__m512i __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvttpd2qqs ") }
__NPKCEE_TEN __m512i _mm512_maskz_cvtts_pd_epi64(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m512i, "vcvttpd2qqs ") }
#define _mm512_cvtts_roundpd_epi64(__a, __n) __NPKCEE_1N(__m512i, "vcvttpd2qqs %r[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvtts_roundpd_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttpd2qqs %r[n]", (__m512i)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvtts_roundpd_epi64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttpd2qqs %r[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
__NPKCEE_TEN __m512i _mm512_cvtts_pd_epu64(__m512d __a) { __NPKCEE_1(__m512i, "vcvttpd2uqqs ") }
__NPKCEE_TEN __m512i _mm512_mask_cvtts_pd_epu64(__m512i __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvttpd2uqqs ") }
__NPKCEE_TEN __m512i _mm512_maskz_cvtts_pd_epu64(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m512i, "vcvttpd2uqqs ") }
#define _mm512_cvtts_roundpd_epu64(__a, __n) __NPKCEE_1N(__m512i, "vcvttpd2uqqs %r[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvtts_roundpd_epu64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttpd2uqqs %r[n]", (__m512i)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvtts_roundpd_epu64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttpd2uqqs %r[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
__NPKCEE_TEN __m512i _mm512_cvtts_ps_epi32(__m512 __a) { __NPKCEE_1(__m512i, "vcvttps2dqs ") }
__NPKCEE_TEN __m512i _mm512_mask_cvtts_ps_epi32(__m512i __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vcvttps2dqs ") }
__NPKCEE_TEN __m512i _mm512_maskz_cvtts_ps_epi32(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512i, "vcvttps2dqs ") }
#define _mm512_cvtts_roundps_epi32(__a, __n) __NPKCEE_1N(__m512i, "vcvttps2dqs %r[n]", (__m512)(__a), (__n))
#define _mm512_mask_cvtts_roundps_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttps2dqs %r[n]", (__m512i)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_cvtts_roundps_epi32(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttps2dqs %r[n]", (__mmask16)(__u), (__m512)(__a), (__n))
__NPKCEE_TEN __m512i _mm512_cvtts_ps_epu32(__m512 __a) { __NPKCEE_1(__m512i, "vcvttps2udqs ") }
__NPKCEE_TEN __m512i _mm512_mask_cvtts_ps_epu32(__m512i __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vcvttps2udqs ") }
__NPKCEE_TEN __m512i _mm512_maskz_cvtts_ps_epu32(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512i, "vcvttps2udqs ") }
#define _mm512_cvtts_roundps_epu32(__a, __n) __NPKCEE_1N(__m512i, "vcvttps2udqs %r[n]", (__m512)(__a), (__n))
#define _mm512_mask_cvtts_roundps_epu32(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttps2udqs %r[n]", (__m512i)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_cvtts_roundps_epu32(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttps2udqs %r[n]", (__mmask16)(__u), (__m512)(__a), (__n))
__NPKCEE_TEN __m512i _mm512_cvtts_ps_epi64(__m256 __a) { __NPKCEE_1(__m512i, "vcvttps2qqs ") }
__NPKCEE_TEN __m512i _mm512_mask_cvtts_ps_epi64(__m512i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvttps2qqs ") }
__NPKCEE_TEN __m512i _mm512_maskz_cvtts_ps_epi64(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m512i, "vcvttps2qqs ") }
#define _mm512_cvtts_roundps_epi64(__a, __n) __NPKCEE_1N(__m512i, "vcvttps2qqs %r[n]", (__m256)(__a), (__n))
#define _mm512_mask_cvtts_roundps_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttps2qqs %r[n]", (__m512i)(__w), (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm512_maskz_cvtts_roundps_epi64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttps2qqs %r[n]", (__mmask8)(__u), (__m256)(__a), (__n))
__NPKCEE_TEN __m512i _mm512_cvtts_ps_epu64(__m256 __a) { __NPKCEE_1(__m512i, "vcvttps2uqqs ") }
__NPKCEE_TEN __m512i _mm512_mask_cvtts_ps_epu64(__m512i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvttps2uqqs ") }
__NPKCEE_TEN __m512i _mm512_maskz_cvtts_ps_epu64(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m512i, "vcvttps2uqqs ") }
#define _mm512_cvtts_roundps_epu64(__a, __n) __NPKCEE_1N(__m512i, "vcvttps2uqqs %r[n]", (__m256)(__a), (__n))
#define _mm512_mask_cvtts_roundps_epu64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttps2uqqs %r[n]", (__m512i)(__w), (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm512_maskz_cvtts_roundps_epu64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttps2uqqs %r[n]", (__mmask8)(__u), (__m256)(__a), (__n))
__NPKCEE_TEN __m256i _mm256_ipcvts_bf16_epi8(__m256bh __a) { __NPKCEE_1(__m256i, "vcvtbf162ibs ") }
__NPKCEE_TEN __m256i _mm256_mask_ipcvts_bf16_epi8(__m256i __w, __mmask16 __u, __m256bh __a) { __NPKCEE_1M("vcvtbf162ibs ") }
__NPKCEE_TEN __m256i _mm256_maskz_ipcvts_bf16_epi8(__mmask16 __u, __m256bh __a) { __NPKCEE_1Z(__m256i, "vcvtbf162ibs ") }
__NPKCEE_TEN __m256i _mm256_ipcvts_bf16_epu8(__m256bh __a) { __NPKCEE_1(__m256i, "vcvtbf162iubs ") }
__NPKCEE_TEN __m256i _mm256_mask_ipcvts_bf16_epu8(__m256i __w, __mmask16 __u, __m256bh __a) { __NPKCEE_1M("vcvtbf162iubs ") }
__NPKCEE_TEN __m256i _mm256_maskz_ipcvts_bf16_epu8(__mmask16 __u, __m256bh __a) { __NPKCEE_1Z(__m256i, "vcvtbf162iubs ") }
__NPKCEE_TEN __m256i _mm256_ipcvtts_bf16_epi8(__m256bh __a) { __NPKCEE_1(__m256i, "vcvttbf162ibs ") }
__NPKCEE_TEN __m256i _mm256_mask_ipcvtts_bf16_epi8(__m256i __w, __mmask16 __u, __m256bh __a) { __NPKCEE_1M("vcvttbf162ibs ") }
__NPKCEE_TEN __m256i _mm256_maskz_ipcvtts_bf16_epi8(__mmask16 __u, __m256bh __a) { __NPKCEE_1Z(__m256i, "vcvttbf162ibs ") }
__NPKCEE_TEN __m256i _mm256_ipcvtts_bf16_epu8(__m256bh __a) { __NPKCEE_1(__m256i, "vcvttbf162iubs ") }
__NPKCEE_TEN __m256i _mm256_mask_ipcvtts_bf16_epu8(__m256i __w, __mmask16 __u, __m256bh __a) { __NPKCEE_1M("vcvttbf162iubs ") }
__NPKCEE_TEN __m256i _mm256_maskz_ipcvtts_bf16_epu8(__mmask16 __u, __m256bh __a) { __NPKCEE_1Z(__m256i, "vcvttbf162iubs ") }
__NPKCEE_TEN __m256i _mm256_ipcvts_ph_epi8(__m256h __a) { __NPKCEE_1(__m256i, "vcvtph2ibs ") }
__NPKCEE_TEN __m256i _mm256_mask_ipcvts_ph_epi8(__m256i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvtph2ibs ") }
__NPKCEE_TEN __m256i _mm256_maskz_ipcvts_ph_epi8(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m256i, "vcvtph2ibs ") }
__NPKCEE_TEN __m256i _mm256_ipcvts_ph_epu8(__m256h __a) { __NPKCEE_1(__m256i, "vcvtph2iubs ") }
__NPKCEE_TEN __m256i _mm256_mask_ipcvts_ph_epu8(__m256i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvtph2iubs ") }
__NPKCEE_TEN __m256i _mm256_maskz_ipcvts_ph_epu8(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m256i, "vcvtph2iubs ") }
__NPKCEE_TEN __m256i _mm256_ipcvtts_ph_epi8(__m256h __a) { __NPKCEE_1(__m256i, "vcvttph2ibs ") }
__NPKCEE_TEN __m256i _mm256_mask_ipcvtts_ph_epi8(__m256i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvttph2ibs ") }
__NPKCEE_TEN __m256i _mm256_maskz_ipcvtts_ph_epi8(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m256i, "vcvttph2ibs ") }
__NPKCEE_TEN __m256i _mm256_ipcvtts_ph_epu8(__m256h __a) { __NPKCEE_1(__m256i, "vcvttph2iubs ") }
__NPKCEE_TEN __m256i _mm256_mask_ipcvtts_ph_epu8(__m256i __w, __mmask16 __u, __m256h __a) { __NPKCEE_1M("vcvttph2iubs ") }
__NPKCEE_TEN __m256i _mm256_maskz_ipcvtts_ph_epu8(__mmask16 __u, __m256h __a) { __NPKCEE_1Z(__m256i, "vcvttph2iubs ") }
__NPKCEE_TEN __m256i _mm256_ipcvts_ps_epi8(__m256 __a) { __NPKCEE_1(__m256i, "vcvtps2ibs ") }
__NPKCEE_TEN __m256i _mm256_mask_ipcvts_ps_epi8(__m256i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvtps2ibs ") }
__NPKCEE_TEN __m256i _mm256_maskz_ipcvts_ps_epi8(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256i, "vcvtps2ibs ") }
__NPKCEE_TEN __m256i _mm256_ipcvts_ps_epu8(__m256 __a) { __NPKCEE_1(__m256i, "vcvtps2iubs ") }
__NPKCEE_TEN __m256i _mm256_mask_ipcvts_ps_epu8(__m256i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvtps2iubs ") }
__NPKCEE_TEN __m256i _mm256_maskz_ipcvts_ps_epu8(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256i, "vcvtps2iubs ") }
__NPKCEE_TEN __m256i _mm256_ipcvtts_ps_epi8(__m256 __a) { __NPKCEE_1(__m256i, "vcvttps2ibs ") }
__NPKCEE_TEN __m256i _mm256_mask_ipcvtts_ps_epi8(__m256i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvttps2ibs ") }
__NPKCEE_TEN __m256i _mm256_maskz_ipcvtts_ps_epi8(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256i, "vcvttps2ibs ") }
__NPKCEE_TEN __m256i _mm256_ipcvtts_ps_epu8(__m256 __a) { __NPKCEE_1(__m256i, "vcvttps2iubs ") }
__NPKCEE_TEN __m256i _mm256_mask_ipcvtts_ps_epu8(__m256i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvttps2iubs ") }
__NPKCEE_TEN __m256i _mm256_maskz_ipcvtts_ps_epu8(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256i, "vcvttps2iubs ") }
__NPKCEE_TEN __m128i _mm256_cvtts_pd_epi32(__m256d __a) { __NPKCEE_1(__m128i, "vcvttpd2dqs ") }
__NPKCEE_TEN __m128i _mm256_mask_cvtts_pd_epi32(__m128i __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvttpd2dqs ") }
__NPKCEE_TEN __m128i _mm256_maskz_cvtts_pd_epi32(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m128i, "vcvttpd2dqs ") }
__NPKCEE_TEN __m128i _mm256_cvtts_pd_epu32(__m256d __a) { __NPKCEE_1(__m128i, "vcvttpd2udqs ") }
__NPKCEE_TEN __m128i _mm256_mask_cvtts_pd_epu32(__m128i __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvttpd2udqs ") }
__NPKCEE_TEN __m128i _mm256_maskz_cvtts_pd_epu32(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m128i, "vcvttpd2udqs ") }
__NPKCEE_TEN __m256i _mm256_cvtts_pd_epi64(__m256d __a) { __NPKCEE_1(__m256i, "vcvttpd2qqs ") }
__NPKCEE_TEN __m256i _mm256_mask_cvtts_pd_epi64(__m256i __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvttpd2qqs ") }
__NPKCEE_TEN __m256i _mm256_maskz_cvtts_pd_epi64(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m256i, "vcvttpd2qqs ") }
__NPKCEE_TEN __m256i _mm256_cvtts_pd_epu64(__m256d __a) { __NPKCEE_1(__m256i, "vcvttpd2uqqs ") }
__NPKCEE_TEN __m256i _mm256_mask_cvtts_pd_epu64(__m256i __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvttpd2uqqs ") }
__NPKCEE_TEN __m256i _mm256_maskz_cvtts_pd_epu64(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m256i, "vcvttpd2uqqs ") }
__NPKCEE_TEN __m256i _mm256_cvtts_ps_epi32(__m256 __a) { __NPKCEE_1(__m256i, "vcvttps2dqs ") }
__NPKCEE_TEN __m256i _mm256_mask_cvtts_ps_epi32(__m256i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvttps2dqs ") }
__NPKCEE_TEN __m256i _mm256_maskz_cvtts_ps_epi32(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256i, "vcvttps2dqs ") }
__NPKCEE_TEN __m256i _mm256_cvtts_ps_epu32(__m256 __a) { __NPKCEE_1(__m256i, "vcvttps2udqs ") }
__NPKCEE_TEN __m256i _mm256_mask_cvtts_ps_epu32(__m256i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvttps2udqs ") }
__NPKCEE_TEN __m256i _mm256_maskz_cvtts_ps_epu32(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256i, "vcvttps2udqs ") }
__NPKCEE_TEN __m256i _mm256_cvtts_ps_epi64(__m128 __a) { __NPKCEE_1(__m256i, "vcvttps2qqs ") }
__NPKCEE_TEN __m256i _mm256_mask_cvtts_ps_epi64(__m256i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2qqs ") }
__NPKCEE_TEN __m256i _mm256_maskz_cvtts_ps_epi64(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m256i, "vcvttps2qqs ") }
__NPKCEE_TEN __m256i _mm256_cvtts_ps_epu64(__m128 __a) { __NPKCEE_1(__m256i, "vcvttps2uqqs ") }
__NPKCEE_TEN __m256i _mm256_mask_cvtts_ps_epu64(__m256i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2uqqs ") }
__NPKCEE_TEN __m256i _mm256_maskz_cvtts_ps_epu64(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m256i, "vcvttps2uqqs ") }
__NPKCEE_TEN __m128i _mm_ipcvts_bf16_epi8(__m128bh __a) { __NPKCEE_1(__m128i, "vcvtbf162ibs ") }
__NPKCEE_TEN __m128i _mm_mask_ipcvts_bf16_epi8(__m128i __w, __mmask8 __u, __m128bh __a) { __NPKCEE_1M("vcvtbf162ibs ") }
__NPKCEE_TEN __m128i _mm_maskz_ipcvts_bf16_epi8(__mmask8 __u, __m128bh __a) { __NPKCEE_1Z(__m128i, "vcvtbf162ibs ") }
__NPKCEE_TEN __m128i _mm_ipcvts_bf16_epu8(__m128bh __a) { __NPKCEE_1(__m128i, "vcvtbf162iubs ") }
__NPKCEE_TEN __m128i _mm_mask_ipcvts_bf16_epu8(__m128i __w, __mmask8 __u, __m128bh __a) { __NPKCEE_1M("vcvtbf162iubs ") }
__NPKCEE_TEN __m128i _mm_maskz_ipcvts_bf16_epu8(__mmask8 __u, __m128bh __a) { __NPKCEE_1Z(__m128i, "vcvtbf162iubs ") }
__NPKCEE_TEN __m128i _mm_ipcvtts_bf16_epi8(__m128bh __a) { __NPKCEE_1(__m128i, "vcvttbf162ibs ") }
__NPKCEE_TEN __m128i _mm_mask_ipcvtts_bf16_epi8(__m128i __w, __mmask8 __u, __m128bh __a) { __NPKCEE_1M("vcvttbf162ibs ") }
__NPKCEE_TEN __m128i _mm_maskz_ipcvtts_bf16_epi8(__mmask8 __u, __m128bh __a) { __NPKCEE_1Z(__m128i, "vcvttbf162ibs ") }
__NPKCEE_TEN __m128i _mm_ipcvtts_bf16_epu8(__m128bh __a) { __NPKCEE_1(__m128i, "vcvttbf162iubs ") }
__NPKCEE_TEN __m128i _mm_mask_ipcvtts_bf16_epu8(__m128i __w, __mmask8 __u, __m128bh __a) { __NPKCEE_1M("vcvttbf162iubs ") }
__NPKCEE_TEN __m128i _mm_maskz_ipcvtts_bf16_epu8(__mmask8 __u, __m128bh __a) { __NPKCEE_1Z(__m128i, "vcvttbf162iubs ") }
__NPKCEE_TEN __m128i _mm_ipcvts_ph_epi8(__m128h __a) { __NPKCEE_1(__m128i, "vcvtph2ibs ") }
__NPKCEE_TEN __m128i _mm_mask_ipcvts_ph_epi8(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2ibs ") }
__NPKCEE_TEN __m128i _mm_maskz_ipcvts_ph_epi8(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvtph2ibs ") }
__NPKCEE_TEN __m128i _mm_ipcvts_ph_epu8(__m128h __a) { __NPKCEE_1(__m128i, "vcvtph2iubs ") }
__NPKCEE_TEN __m128i _mm_mask_ipcvts_ph_epu8(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvtph2iubs ") }
__NPKCEE_TEN __m128i _mm_maskz_ipcvts_ph_epu8(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvtph2iubs ") }
__NPKCEE_TEN __m128i _mm_ipcvtts_ph_epi8(__m128h __a) { __NPKCEE_1(__m128i, "vcvttph2ibs ") }
__NPKCEE_TEN __m128i _mm_mask_ipcvtts_ph_epi8(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2ibs ") }
__NPKCEE_TEN __m128i _mm_maskz_ipcvtts_ph_epi8(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvttph2ibs ") }
__NPKCEE_TEN __m128i _mm_ipcvtts_ph_epu8(__m128h __a) { __NPKCEE_1(__m128i, "vcvttph2iubs ") }
__NPKCEE_TEN __m128i _mm_mask_ipcvtts_ph_epu8(__m128i __w, __mmask8 __u, __m128h __a) { __NPKCEE_1M("vcvttph2iubs ") }
__NPKCEE_TEN __m128i _mm_maskz_ipcvtts_ph_epu8(__mmask8 __u, __m128h __a) { __NPKCEE_1Z(__m128i, "vcvttph2iubs ") }
__NPKCEE_TEN __m128i _mm_ipcvts_ps_epi8(__m128 __a) { __NPKCEE_1(__m128i, "vcvtps2ibs ") }
__NPKCEE_TEN __m128i _mm_mask_ipcvts_ps_epi8(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvtps2ibs ") }
__NPKCEE_TEN __m128i _mm_maskz_ipcvts_ps_epi8(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvtps2ibs ") }
__NPKCEE_TEN __m128i _mm_ipcvts_ps_epu8(__m128 __a) { __NPKCEE_1(__m128i, "vcvtps2iubs ") }
__NPKCEE_TEN __m128i _mm_mask_ipcvts_ps_epu8(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvtps2iubs ") }
__NPKCEE_TEN __m128i _mm_maskz_ipcvts_ps_epu8(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvtps2iubs ") }
__NPKCEE_TEN __m128i _mm_ipcvtts_ps_epi8(__m128 __a) { __NPKCEE_1(__m128i, "vcvttps2ibs ") }
__NPKCEE_TEN __m128i _mm_mask_ipcvtts_ps_epi8(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2ibs ") }
__NPKCEE_TEN __m128i _mm_maskz_ipcvtts_ps_epi8(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvttps2ibs ") }
__NPKCEE_TEN __m128i _mm_ipcvtts_ps_epu8(__m128 __a) { __NPKCEE_1(__m128i, "vcvttps2iubs ") }
__NPKCEE_TEN __m128i _mm_mask_ipcvtts_ps_epu8(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2iubs ") }
__NPKCEE_TEN __m128i _mm_maskz_ipcvtts_ps_epu8(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvttps2iubs ") }
__NPKCEE_TEN __m128i _mm_cvtts_pd_epi32(__m128d __a) { __NPKCEE_1(__m128i, "vcvttpd2dqs ") }
__NPKCEE_TEN __m128i _mm_mask_cvtts_pd_epi32(__m128i __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvttpd2dqs ") }
__NPKCEE_TEN __m128i _mm_maskz_cvtts_pd_epi32(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128i, "vcvttpd2dqs ") }
__NPKCEE_TEN __m128i _mm_cvtts_pd_epu32(__m128d __a) { __NPKCEE_1(__m128i, "vcvttpd2udqs ") }
__NPKCEE_TEN __m128i _mm_mask_cvtts_pd_epu32(__m128i __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvttpd2udqs ") }
__NPKCEE_TEN __m128i _mm_maskz_cvtts_pd_epu32(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128i, "vcvttpd2udqs ") }
__NPKCEE_TEN __m128i _mm_cvtts_pd_epi64(__m128d __a) { __NPKCEE_1(__m128i, "vcvttpd2qqs ") }
__NPKCEE_TEN __m128i _mm_mask_cvtts_pd_epi64(__m128i __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvttpd2qqs ") }
__NPKCEE_TEN __m128i _mm_maskz_cvtts_pd_epi64(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128i, "vcvttpd2qqs ") }
__NPKCEE_TEN __m128i _mm_cvtts_pd_epu64(__m128d __a) { __NPKCEE_1(__m128i, "vcvttpd2uqqs ") }
__NPKCEE_TEN __m128i _mm_mask_cvtts_pd_epu64(__m128i __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvttpd2uqqs ") }
__NPKCEE_TEN __m128i _mm_maskz_cvtts_pd_epu64(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128i, "vcvttpd2uqqs ") }
__NPKCEE_TEN __m128i _mm_cvtts_ps_epi32(__m128 __a) { __NPKCEE_1(__m128i, "vcvttps2dqs ") }
__NPKCEE_TEN __m128i _mm_mask_cvtts_ps_epi32(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2dqs ") }
__NPKCEE_TEN __m128i _mm_maskz_cvtts_ps_epi32(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvttps2dqs ") }
__NPKCEE_TEN __m128i _mm_cvtts_ps_epu32(__m128 __a) { __NPKCEE_1(__m128i, "vcvttps2udqs ") }
__NPKCEE_TEN __m128i _mm_mask_cvtts_ps_epu32(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2udqs ") }
__NPKCEE_TEN __m128i _mm_maskz_cvtts_ps_epu32(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvttps2udqs ") }
__NPKCEE_TEN __m128i _mm_cvtts_ps_epi64(__m128 __a) { __NPKCEE_1(__m128i, "vcvttps2qqs ") }
__NPKCEE_TEN __m128i _mm_mask_cvtts_ps_epi64(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2qqs ") }
__NPKCEE_TEN __m128i _mm_maskz_cvtts_ps_epi64(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvttps2qqs ") }
__NPKCEE_TEN __m128i _mm_cvtts_ps_epu64(__m128 __a) { __NPKCEE_1(__m128i, "vcvttps2uqqs ") }
__NPKCEE_TEN __m128i _mm_mask_cvtts_ps_epu64(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2uqqs ") }
__NPKCEE_TEN __m128i _mm_maskz_cvtts_ps_epu64(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvttps2uqqs ") }
__NPKCEE_TEN int _mm_cvtts_sd_epi32(__m128d __a) { int __r; __asm__("vcvttsd2sis %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtts_roundsd_epi32(__a, __n) (__extension__({ int __r; __asm__("vcvttsd2sis %r[n]%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), [n] "i"(__n)); __r; }))
__NPKCEE_TEN unsigned _mm_cvtts_sd_epu32(__m128d __a) { unsigned __r; __asm__("vcvttsd2usis %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtts_roundsd_epu32(__a, __n) (__extension__({ unsigned __r; __asm__("vcvttsd2usis %r[n]%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), [n] "i"(__n)); __r; }))
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_TEN long long _mm_cvtts_sd_epi64(__m128d __a) { long long __r; __asm__("vcvttsd2sis %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtts_roundsd_epi64(__a, __n) (__extension__({ long long __r; __asm__("vcvttsd2sis %r[n]%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), [n] "i"(__n)); __r; }))
__NPKCEE_TEN unsigned long long _mm_cvtts_sd_epu64(__m128d __a) { unsigned long long __r; __asm__("vcvttsd2usis %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtts_roundsd_epu64(__a, __n) (__extension__({ unsigned long long __r; __asm__("vcvttsd2usis %r[n]%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), [n] "i"(__n)); __r; }))
#endif
__NPKCEE_TEN int _mm_cvtts_ss_epi32(__m128 __a) { int __r; __asm__("vcvttss2sis %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtts_roundss_epi32(__a, __n) (__extension__({ int __r; __asm__("vcvttss2sis %r[n]%1, %0" : "=r"(__r) : "v"((__m128)(__a)), [n] "i"(__n)); __r; }))
__NPKCEE_TEN unsigned _mm_cvtts_ss_epu32(__m128 __a) { unsigned __r; __asm__("vcvttss2usis %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtts_roundss_epu32(__a, __n) (__extension__({ unsigned __r; __asm__("vcvttss2usis %r[n]%1, %0" : "=r"(__r) : "v"((__m128)(__a)), [n] "i"(__n)); __r; }))
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_TEN long long _mm_cvtts_ss_epi64(__m128 __a) { long long __r; __asm__("vcvttss2sis %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtts_roundss_epi64(__a, __n) (__extension__({ long long __r; __asm__("vcvttss2sis %r[n]%1, %0" : "=r"(__r) : "v"((__m128)(__a)), [n] "i"(__n)); __r; }))
__NPKCEE_TEN unsigned long long _mm_cvtts_ss_epu64(__m128 __a) { unsigned long long __r; __asm__("vcvttss2usis %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtts_roundss_epu64(__a, __n) (__extension__({ unsigned long long __r; __asm__("vcvttss2usis %r[n]%1, %0" : "=r"(__r) : "v"((__m128)(__a)), [n] "i"(__n)); __r; }))
#endif

// --- one element, with zeros above it -----------------------------------------------------------------------------
__NPKCEE_TEN __m128i _mm_move_epi32(__m128i __a) { return (__m128i)(__v4si){ ((__v4si)__a)[0], 0, 0, 0 }; }
__NPKCEE_TEN __m128i _mm_move_epi16(__m128i __a) { return (__m128i)(__v8hi){ ((__v8hi)__a)[0], 0, 0, 0, 0, 0, 0, 0 }; }

// --- MOVRS: from memory that others read too, and SM4 -------------------------------------------------------------
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_MOVRS __m512i _mm512_loadrs_epi8(const void *__p) { __m512i __r; __asm__("vmovrsb %1, %0" : "=v"(__r) : "m"(*(const __m512i_u *)__p)); return __r; }
__NPKCEE_MOVRS __m512i _mm512_mask_loadrs_epi8(__m512i __w, __mmask64 __u, const void *__p) { __NPKCEE_LM(__m512i_u, "vmovrsb ") }
__NPKCEE_MOVRS __m512i _mm512_maskz_loadrs_epi8(__mmask64 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vmovrsb ", __m512i_u) }
__NPKCEE_MOVRS __m512i _mm512_loadrs_epi16(const void *__p) { __m512i __r; __asm__("vmovrsw %1, %0" : "=v"(__r) : "m"(*(const __m512i_u *)__p)); return __r; }
__NPKCEE_MOVRS __m512i _mm512_mask_loadrs_epi16(__m512i __w, __mmask32 __u, const void *__p) { __NPKCEE_LM(__m512i_u, "vmovrsw ") }
__NPKCEE_MOVRS __m512i _mm512_maskz_loadrs_epi16(__mmask32 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vmovrsw ", __m512i_u) }
__NPKCEE_MOVRS __m512i _mm512_loadrs_epi32(const void *__p) { __m512i __r; __asm__("vmovrsd %1, %0" : "=v"(__r) : "m"(*(const __m512i_u *)__p)); return __r; }
__NPKCEE_MOVRS __m512i _mm512_mask_loadrs_epi32(__m512i __w, __mmask16 __u, const void *__p) { __NPKCEE_LM(__m512i_u, "vmovrsd ") }
__NPKCEE_MOVRS __m512i _mm512_maskz_loadrs_epi32(__mmask16 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vmovrsd ", __m512i_u) }
__NPKCEE_MOVRS __m512i _mm512_loadrs_epi64(const void *__p) { __m512i __r; __asm__("vmovrsq %1, %0" : "=v"(__r) : "m"(*(const __m512i_u *)__p)); return __r; }
__NPKCEE_MOVRS __m512i _mm512_mask_loadrs_epi64(__m512i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m512i_u, "vmovrsq ") }
__NPKCEE_MOVRS __m512i _mm512_maskz_loadrs_epi64(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vmovrsq ", __m512i_u) }
__NPKCEE_MOVRSVL __m256i _mm256_loadrs_epi8(const void *__p) { __m256i __r; __asm__("vmovrsb %1, %0" : "=v"(__r) : "m"(*(const __m256i_u *)__p)); return __r; }
__NPKCEE_MOVRSVL __m256i _mm256_mask_loadrs_epi8(__m256i __w, __mmask32 __u, const void *__p) { __NPKCEE_LM(__m256i_u, "vmovrsb ") }
__NPKCEE_MOVRSVL __m256i _mm256_maskz_loadrs_epi8(__mmask32 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vmovrsb ", __m256i_u) }
__NPKCEE_MOVRSVL __m256i _mm256_loadrs_epi16(const void *__p) { __m256i __r; __asm__("vmovrsw %1, %0" : "=v"(__r) : "m"(*(const __m256i_u *)__p)); return __r; }
__NPKCEE_MOVRSVL __m256i _mm256_mask_loadrs_epi16(__m256i __w, __mmask16 __u, const void *__p) { __NPKCEE_LM(__m256i_u, "vmovrsw ") }
__NPKCEE_MOVRSVL __m256i _mm256_maskz_loadrs_epi16(__mmask16 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vmovrsw ", __m256i_u) }
__NPKCEE_MOVRSVL __m256i _mm256_loadrs_epi32(const void *__p) { __m256i __r; __asm__("vmovrsd %1, %0" : "=v"(__r) : "m"(*(const __m256i_u *)__p)); return __r; }
__NPKCEE_MOVRSVL __m256i _mm256_mask_loadrs_epi32(__m256i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256i_u, "vmovrsd ") }
__NPKCEE_MOVRSVL __m256i _mm256_maskz_loadrs_epi32(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vmovrsd ", __m256i_u) }
__NPKCEE_MOVRSVL __m256i _mm256_loadrs_epi64(const void *__p) { __m256i __r; __asm__("vmovrsq %1, %0" : "=v"(__r) : "m"(*(const __m256i_u *)__p)); return __r; }
__NPKCEE_MOVRSVL __m256i _mm256_mask_loadrs_epi64(__m256i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256i_u, "vmovrsq ") }
__NPKCEE_MOVRSVL __m256i _mm256_maskz_loadrs_epi64(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vmovrsq ", __m256i_u) }
__NPKCEE_MOVRSVL __m128i _mm_loadrs_epi8(const void *__p) { __m128i __r; __asm__("vmovrsb %1, %0" : "=v"(__r) : "m"(*(const __m128i_u *)__p)); return __r; }
__NPKCEE_MOVRSVL __m128i _mm_mask_loadrs_epi8(__m128i __w, __mmask16 __u, const void *__p) { __NPKCEE_LM(__m128i_u, "vmovrsb ") }
__NPKCEE_MOVRSVL __m128i _mm_maskz_loadrs_epi8(__mmask16 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vmovrsb ", __m128i_u) }
__NPKCEE_MOVRSVL __m128i _mm_loadrs_epi16(const void *__p) { __m128i __r; __asm__("vmovrsw %1, %0" : "=v"(__r) : "m"(*(const __m128i_u *)__p)); return __r; }
__NPKCEE_MOVRSVL __m128i _mm_mask_loadrs_epi16(__m128i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128i_u, "vmovrsw ") }
__NPKCEE_MOVRSVL __m128i _mm_maskz_loadrs_epi16(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vmovrsw ", __m128i_u) }
__NPKCEE_MOVRSVL __m128i _mm_loadrs_epi32(const void *__p) { __m128i __r; __asm__("vmovrsd %1, %0" : "=v"(__r) : "m"(*(const __m128i_u *)__p)); return __r; }
__NPKCEE_MOVRSVL __m128i _mm_mask_loadrs_epi32(__m128i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128i_u, "vmovrsd ") }
__NPKCEE_MOVRSVL __m128i _mm_maskz_loadrs_epi32(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vmovrsd ", __m128i_u) }
__NPKCEE_MOVRSVL __m128i _mm_loadrs_epi64(const void *__p) { __m128i __r; __asm__("vmovrsq %1, %0" : "=v"(__r) : "m"(*(const __m128i_u *)__p)); return __r; }
__NPKCEE_MOVRSVL __m128i _mm_mask_loadrs_epi64(__m128i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128i_u, "vmovrsq ") }
__NPKCEE_MOVRSVL __m128i _mm_maskz_loadrs_epi64(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vmovrsq ", __m128i_u) }
#endif
__NPKCEE_SM4 __m512i _mm512_sm4key4_epi32(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vsm4key4 ") }
__NPKCEE_SM4 __m512i _mm512_sm4rnds4_epi32(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vsm4rnds4 ") }

#endif
