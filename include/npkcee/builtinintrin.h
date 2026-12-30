// The names under which GCC has the instructions itself. <immintrin.h> is what programs are meant to use, and all of these are one of its functions, or
// an operator. This is read before the first file of a program that has a `__builtin_ia32_` in it: see src/pp/unseen.npk. GCC's names for AVX-512 aren't there.
#ifndef __NPKCEE_BUILTININTRIN_H
#define __NPKCEE_BUILTININTRIN_H
#pragma npkcee later

#define __NPKCEE_BARE
#include <x86intrin.h>
#include <mm3dnow.h>
#undef __NPKCEE_BARE

// --- MMX, SSE and SSE2 --------------------------------------------------------------------------------------------
__NPKCEE_SSE void __builtin_ia32_emms(void) { _mm_empty(); }
__NPKCEE_SSE __v2si __builtin_ia32_vec_init_v2si(int __a, int __b) { return (__v2si)_mm_set_pi32(__b, __a); }
__NPKCEE_SSE __v8qi __builtin_ia32_packsswb(__v4hi __a, __v4hi __b) { return (__v8qi)_mm_packs_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_packssdw(__v2si __a, __v2si __b) { return (__v4hi)_mm_packs_pi32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_packuswb(__v4hi __a, __v4hi __b) { return (__v8qi)_mm_packs_pu16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_punpckhbw(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_unpackhi_pi8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_punpckhwd(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_unpackhi_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_punpckhdq(__v2si __a, __v2si __b) { return (__v2si)_mm_unpackhi_pi32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_punpcklbw(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_unpacklo_pi8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_punpcklwd(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_unpacklo_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_punpckldq(__v2si __a, __v2si __b) { return (__v2si)_mm_unpacklo_pi32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_paddb(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_add_pi8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_paddw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_add_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_paddd(__v2si __a, __v2si __b) { return (__v2si)_mm_add_pi32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v1di __builtin_ia32_paddq(__v1di __a, __v1di __b) { return (__v1di)_mm_add_si64((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_paddsb(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_adds_pi8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_paddsw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_adds_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_paddusb(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_adds_pu8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_paddusw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_adds_pu16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_psubb(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_sub_pi8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_psubw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_sub_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_psubd(__v2si __a, __v2si __b) { return (__v2si)_mm_sub_pi32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v1di __builtin_ia32_psubq(__v1di __a, __v1di __b) { return (__v1di)_mm_sub_si64((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_psubsb(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_subs_pi8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_psubsw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_subs_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_psubusb(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_subs_pu8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_psubusw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_subs_pu16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_pmaddwd(__v4hi __a, __v4hi __b) { return (__v2si)_mm_madd_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_pmulhw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_mulhi_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_pmullw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_mullo_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_psllw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_sll_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_psllwi(__v4hi __a, int __b) { return (__v4hi)_mm_slli_pi16((__m64)__a, __b); }
__NPKCEE_SSE __v2si __builtin_ia32_pslld(__v2si __a, __v2si __b) { return (__v2si)_mm_sll_pi32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_pslldi(__v2si __a, int __b) { return (__v2si)_mm_slli_pi32((__m64)__a, __b); }
__NPKCEE_SSE __v1di __builtin_ia32_psllq(__v1di __a, __v1di __b) { return (__v1di)_mm_sll_si64((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v1di __builtin_ia32_psllqi(__v1di __a, int __b) { return (__v1di)_mm_slli_si64((__m64)__a, __b); }
__NPKCEE_SSE __v4hi __builtin_ia32_psraw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_sra_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_psrawi(__v4hi __a, int __b) { return (__v4hi)_mm_srai_pi16((__m64)__a, __b); }
__NPKCEE_SSE __v2si __builtin_ia32_psrad(__v2si __a, __v2si __b) { return (__v2si)_mm_sra_pi32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_psradi(__v2si __a, int __b) { return (__v2si)_mm_srai_pi32((__m64)__a, __b); }
__NPKCEE_SSE __v4hi __builtin_ia32_psrlw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_srl_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_psrlwi(__v4hi __a, int __b) { return (__v4hi)_mm_srli_pi16((__m64)__a, __b); }
__NPKCEE_SSE __v2si __builtin_ia32_psrld(__v2si __a, __v2si __b) { return (__v2si)_mm_srl_pi32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_psrldi(__v2si __a, int __b) { return (__v2si)_mm_srli_pi32((__m64)__a, __b); }
__NPKCEE_SSE __v1di __builtin_ia32_psrlq(__v1di __a, __v1di __b) { return (__v1di)_mm_srl_si64((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v1di __builtin_ia32_psrlqi(__v1di __a, int __b) { return (__v1di)_mm_srli_si64((__m64)__a, __b); }
__NPKCEE_SSE __v2si __builtin_ia32_pand(__v2si __a, __v2si __b) { return (__v2si)_mm_and_si64((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_pandn(__v2si __a, __v2si __b) { return (__v2si)_mm_andnot_si64((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_por(__v2si __a, __v2si __b) { return (__v2si)_mm_or_si64((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_pxor(__v2si __a, __v2si __b) { return (__v2si)_mm_xor_si64((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_pcmpeqb(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_cmpeq_pi8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_pcmpgtb(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_cmpgt_pi8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_pcmpeqw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_cmpeq_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_pcmpgtw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_cmpgt_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_pcmpeqd(__v2si __a, __v2si __b) { return (__v2si)_mm_cmpeq_pi32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_pcmpgtd(__v2si __a, __v2si __b) { return (__v2si)_mm_cmpgt_pi32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_vec_init_v4hi(short __a, short __b, short __c, short __d) { return (__v4hi)_mm_set_pi16(__d, __c, __b, __a); }
__NPKCEE_SSE __v8qi __builtin_ia32_vec_init_v8qi(char __a, char __b, char __c, char __d, char __e, char __f, char __g, char __h) { return (__v8qi)_mm_set_pi8(__h, __g, __f, __e, __d, __c, __b, __a); }
__NPKCEE_SSE __v4sf __builtin_ia32_addss(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_add_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_subss(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_sub_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_mulss(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_mul_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_divss(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_div_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_sqrtss(__v4sf __a) { return (__v4sf)_mm_sqrt_ss((__m128)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_rcpss(__v4sf __a) { return (__v4sf)_mm_rcp_ss((__m128)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_rsqrtss(__v4sf __a) { return (__v4sf)_mm_rsqrt_ss((__m128)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_minss(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_min_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_maxss(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_max_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_sqrtps(__v4sf __a) { return (__v4sf)_mm_sqrt_ps((__m128)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_rcpps(__v4sf __a) { return (__v4sf)_mm_rcp_ps((__m128)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_rsqrtps(__v4sf __a) { return (__v4sf)_mm_rsqrt_ps((__m128)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_minps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_min_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_maxps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_max_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_andps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_and_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_andnps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_andnot_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_orps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_or_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_xorps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_xor_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpeqss(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpeq_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpltss(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmplt_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpless(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmple_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpneqss(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpneq_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpnltss(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpnlt_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpnless(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpnle_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpordss(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpord_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpunordss(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpunord_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpeqps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpeq_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpltps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmplt_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpleps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmple_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpgtps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpgt_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpgeps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpge_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpneqps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpneq_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpnltps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpnlt_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpnleps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpnle_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpngtps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpngt_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpngeps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpnge_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpordps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpord_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cmpunordps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_cmpunord_ps((__m128)__a, (__m128)__b); }
#define __builtin_ia32_cmpps(__a, __b, __c) ((__v4sf)_mm_cmp_ps((__m128)(__a), (__m128)(__b), (__c)))
#define __builtin_ia32_cmpss(__a, __b, __c) ((__v4sf)_mm_cmp_ss((__m128)(__a), (__m128)(__b), (__c)))
__NPKCEE_SSE int __builtin_ia32_comieq(__v4sf __a, __v4sf __b) { return _mm_comieq_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE int __builtin_ia32_comilt(__v4sf __a, __v4sf __b) { return _mm_comilt_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE int __builtin_ia32_comile(__v4sf __a, __v4sf __b) { return _mm_comile_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE int __builtin_ia32_comigt(__v4sf __a, __v4sf __b) { return _mm_comigt_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE int __builtin_ia32_comige(__v4sf __a, __v4sf __b) { return _mm_comige_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE int __builtin_ia32_comineq(__v4sf __a, __v4sf __b) { return _mm_comineq_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE int __builtin_ia32_ucomieq(__v4sf __a, __v4sf __b) { return _mm_ucomieq_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE int __builtin_ia32_ucomilt(__v4sf __a, __v4sf __b) { return _mm_ucomilt_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE int __builtin_ia32_ucomile(__v4sf __a, __v4sf __b) { return _mm_ucomile_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE int __builtin_ia32_ucomigt(__v4sf __a, __v4sf __b) { return _mm_ucomigt_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE int __builtin_ia32_ucomige(__v4sf __a, __v4sf __b) { return _mm_ucomige_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE int __builtin_ia32_ucomineq(__v4sf __a, __v4sf __b) { return _mm_ucomineq_ss((__m128)__a, (__m128)__b); }
__NPKCEE_SSE int __builtin_ia32_cvtss2si(__v4sf __a) { return _mm_cvtss_si32((__m128)__a); }
__NPKCEE_SSE long long __builtin_ia32_cvtss2si64(__v4sf __a) { return _mm_cvtss_si64((__m128)__a); }
__NPKCEE_SSE __v2si __builtin_ia32_cvtps2pi(__v4sf __a) { return (__v2si)_mm_cvtps_pi32((__m128)__a); }
__NPKCEE_SSE int __builtin_ia32_cvttss2si(__v4sf __a) { return _mm_cvttss_si32((__m128)__a); }
__NPKCEE_SSE long long __builtin_ia32_cvttss2si64(__v4sf __a) { return _mm_cvttss_si64((__m128)__a); }
__NPKCEE_SSE __v2si __builtin_ia32_cvttps2pi(__v4sf __a) { return (__v2si)_mm_cvttps_pi32((__m128)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_cvtsi2ss(__v4sf __a, int __b) { return (__v4sf)_mm_cvtsi32_ss((__m128)__a, __b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cvtsi642ss(__v4sf __a, long long __b) { return (__v4sf)_mm_cvtsi64_ss((__m128)__a, __b); }
__NPKCEE_SSE __v4sf __builtin_ia32_cvtpi2ps(__v4sf __a, __v2si __b) { return (__v4sf)_mm_cvtpi32_ps((__m128)__a, (__m64)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_movlhps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_movelh_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_movhlps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_movehl_ps((__m128)__a, (__m128)__b); }
#define __builtin_ia32_shufps(__a, __b, __c) ((__v4sf)_mm_shuffle_ps((__m128)(__a), (__m128)(__b), (__c)))
__NPKCEE_SSE __v4sf __builtin_ia32_unpckhps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_unpackhi_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_unpcklps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_unpacklo_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_loadhps(__v4sf __a, const __v2sf *__b) { return (__v4sf)_mm_loadh_pi((__m128)__a, (__m64_u const *)__b); }
__NPKCEE_SSE void __builtin_ia32_storehps(__v2sf *__a, __v4sf __b) { _mm_storeh_pi((__m64 *)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_loadlps(__v4sf __a, const __v2sf *__b) { return (__v4sf)_mm_loadl_pi((__m128)__a, (__m64_u const *)__b); }
__NPKCEE_SSE void __builtin_ia32_storelps(__v2sf *__a, __v4sf __b) { _mm_storel_pi((__m64 *)__a, (__m128)__b); }
__NPKCEE_SSE int __builtin_ia32_movmskps(__v4sf __a) { return _mm_movemask_ps((__m128)__a); }
__NPKCEE_SSE unsigned __builtin_ia32_stmxcsr(void) { return _mm_getcsr(); }
__NPKCEE_SSE void __builtin_ia32_ldmxcsr(unsigned __a) { _mm_setcsr(__a); }
__NPKCEE_SSE short __builtin_ia32_vec_ext_v4hi(__v4hi __a, int __b) { return _mm_extract_pi16((__m64 const)__a, __b); }
__NPKCEE_SSE __v4hi __builtin_ia32_vec_set_v4hi(__v4hi __a, short __b, int __c) { return (__v4hi)_mm_insert_pi16((__m64 const)__a, __b, __c); }
__NPKCEE_SSE __v4hi __builtin_ia32_pmaxsw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_max_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_pmaxub(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_max_pu8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_pminsw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_min_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_pminub(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_min_pu8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE int __builtin_ia32_pmovmskb(__v8qi __a) { return _mm_movemask_pi8((__m64)__a); }
__NPKCEE_SSE __v4hi __builtin_ia32_pmulhuw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_mulhi_pu16((__m64)__a, (__m64)__b); }
#define __builtin_ia32_pshufw(__a, __b) ((__v4hi)_mm_shuffle_pi16((__m64)(__a), (__b)))
__NPKCEE_SSE void __builtin_ia32_maskmovdqu(__v16qi __a, __v16qi __b, char *__c) { _mm_maskmoveu_si128((__m128i)__a, (__m128i)__b, (char *)__c); }
__NPKCEE_SSE __v8qi __builtin_ia32_pavgb(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_avg_pu8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_pavgw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_avg_pu16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v1di __builtin_ia32_psadbw(__v8qi __a, __v8qi __b) { return (__v1di)_mm_sad_pu8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE void __builtin_ia32_movntq(unsigned long long *__a, unsigned long long __b) { _mm_stream_pi((__m64 *)__a, (__m64)__b); }
__NPKCEE_SSE void __builtin_ia32_movntps(float *__a, __v4sf __b) { _mm_stream_ps((float *)__a, (__m128)__b); }
#define __builtin_ia32_shufpd(__a, __b, __c) ((__v2df)_mm_shuffle_pd((__m128d)(__a), (__m128d)(__b), (__c)))
__NPKCEE_SSE int __builtin_ia32_vec_ext_v4si(__v4si __a, int __b) { return _mm_extract_epi32((__m128i)__a, __b); }
__NPKCEE_SSE __v2df __builtin_ia32_addsd(__v2df __a, __v2df __b) { return (__v2df)_mm_add_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_subsd(__v2df __a, __v2df __b) { return (__v2df)_mm_sub_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_mulsd(__v2df __a, __v2df __b) { return (__v2df)_mm_mul_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_divsd(__v2df __a, __v2df __b) { return (__v2df)_mm_div_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_sqrtpd(__v2df __a) { return (__v2df)_mm_sqrt_pd((__m128d)__a); }
__NPKCEE_SSE __v2df __builtin_ia32_minpd(__v2df __a, __v2df __b) { return (__v2df)_mm_min_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_minsd(__v2df __a, __v2df __b) { return (__v2df)_mm_min_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_maxpd(__v2df __a, __v2df __b) { return (__v2df)_mm_max_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_maxsd(__v2df __a, __v2df __b) { return (__v2df)_mm_max_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_andpd(__v2df __a, __v2df __b) { return (__v2df)_mm_and_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_andnpd(__v2df __a, __v2df __b) { return (__v2df)_mm_andnot_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_orpd(__v2df __a, __v2df __b) { return (__v2df)_mm_or_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_xorpd(__v2df __a, __v2df __b) { return (__v2df)_mm_xor_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpeqpd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpeq_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpltpd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmplt_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmplepd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmple_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpgtpd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpgt_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpgepd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpge_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpneqpd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpneq_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpnltpd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpnlt_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpnlepd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpnle_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpngtpd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpngt_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpngepd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpnge_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpordpd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpord_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpunordpd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpunord_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpeqsd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpeq_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpltsd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmplt_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmplesd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmple_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpneqsd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpneq_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpnltsd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpnlt_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpnlesd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpnle_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpordsd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpord_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cmpunordsd(__v2df __a, __v2df __b) { return (__v2df)_mm_cmpunord_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE int __builtin_ia32_comisdeq(__v2df __a, __v2df __b) { return _mm_comieq_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE int __builtin_ia32_comisdlt(__v2df __a, __v2df __b) { return _mm_comilt_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE int __builtin_ia32_comisdle(__v2df __a, __v2df __b) { return _mm_comile_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE int __builtin_ia32_comisdgt(__v2df __a, __v2df __b) { return _mm_comigt_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE int __builtin_ia32_comisdge(__v2df __a, __v2df __b) { return _mm_comige_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE int __builtin_ia32_comisdneq(__v2df __a, __v2df __b) { return _mm_comineq_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE int __builtin_ia32_ucomisdeq(__v2df __a, __v2df __b) { return _mm_ucomieq_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE int __builtin_ia32_ucomisdlt(__v2df __a, __v2df __b) { return _mm_ucomilt_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE int __builtin_ia32_ucomisdle(__v2df __a, __v2df __b) { return _mm_ucomile_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE int __builtin_ia32_ucomisdgt(__v2df __a, __v2df __b) { return _mm_ucomigt_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE int __builtin_ia32_ucomisdge(__v2df __a, __v2df __b) { return _mm_ucomige_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE int __builtin_ia32_ucomisdneq(__v2df __a, __v2df __b) { return _mm_ucomineq_sd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_movq128(__v2di __a) { return (__v2di)_mm_move_epi64((__m128i)__a); }
__NPKCEE_SSE __v2df __builtin_ia32_cvtdq2pd(__v4si __a) { return (__v2df)_mm_cvtepi32_pd((__m128i)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_cvtdq2ps(__v4si __a) { return (__v4sf)_mm_cvtepi32_ps((__m128i)__a); }
__NPKCEE_SSE __v4si __builtin_ia32_cvtpd2dq(__v2df __a) { return (__v4si)_mm_cvtpd_epi32((__m128d)__a); }
__NPKCEE_SSE __v2si __builtin_ia32_cvtpd2pi(__v2df __a) { return (__v2si)_mm_cvtpd_pi32((__m128d)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_cvtpd2ps(__v2df __a) { return (__v4sf)_mm_cvtpd_ps((__m128d)__a); }
__NPKCEE_SSE __v4si __builtin_ia32_cvttpd2dq(__v2df __a) { return (__v4si)_mm_cvttpd_epi32((__m128d)__a); }
__NPKCEE_SSE __v2si __builtin_ia32_cvttpd2pi(__v2df __a) { return (__v2si)_mm_cvttpd_pi32((__m128d)__a); }
__NPKCEE_SSE __v2df __builtin_ia32_cvtpi2pd(__v2si __a) { return (__v2df)_mm_cvtpi32_pd((__m64)__a); }
__NPKCEE_SSE __v4si __builtin_ia32_cvtps2dq(__v4sf __a) { return (__v4si)_mm_cvtps_epi32((__m128)__a); }
__NPKCEE_SSE __v4si __builtin_ia32_cvttps2dq(__v4sf __a) { return (__v4si)_mm_cvttps_epi32((__m128)__a); }
__NPKCEE_SSE __v2df __builtin_ia32_cvtps2pd(__v4sf __a) { return (__v2df)_mm_cvtps_pd((__m128)__a); }
__NPKCEE_SSE int __builtin_ia32_cvtsd2si(__v2df __a) { return _mm_cvtsd_si32((__m128d)__a); }
__NPKCEE_SSE long long __builtin_ia32_cvtsd2si64(__v2df __a) { return _mm_cvtsd_si64((__m128d)__a); }
__NPKCEE_SSE int __builtin_ia32_cvttsd2si(__v2df __a) { return _mm_cvttsd_si32((__m128d)__a); }
__NPKCEE_SSE long long __builtin_ia32_cvttsd2si64(__v2df __a) { return _mm_cvttsd_si64((__m128d)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_cvtsd2ss(__v4sf __a, __v2df __b) { return (__v4sf)_mm_cvtsd_ss((__m128)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_cvtsi2sd(__v2df __a, int __b) { return (__v2df)_mm_cvtsi32_sd((__m128d)__a, __b); }
__NPKCEE_SSE __v2df __builtin_ia32_cvtsi642sd(__v2df __a, long long __b) { return (__v2df)_mm_cvtsi64_sd((__m128d)__a, __b); }
__NPKCEE_SSE __v2df __builtin_ia32_cvtss2sd(__v2df __a, __v4sf __b) { return (__v2df)_mm_cvtss_sd((__m128d)__a, (__m128)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_unpckhpd(__v2df __a, __v2df __b) { return (__v2df)_mm_unpackhi_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_unpcklpd(__v2df __a, __v2df __b) { return (__v2df)_mm_unpacklo_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE int __builtin_ia32_movmskpd(__v2df __a) { return _mm_movemask_pd((__m128d)__a); }
__NPKCEE_SSE __v16qi __builtin_ia32_packsswb128(__v8hi __a, __v8hi __b) { return (__v16qi)_mm_packs_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_packssdw128(__v4si __a, __v4si __b) { return (__v8hi)_mm_packs_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_packuswb128(__v8hi __a, __v8hi __b) { return (__v16qi)_mm_packus_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_punpckhbw128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_unpackhi_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_punpckhwd128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_unpackhi_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_punpckhdq128(__v4si __a, __v4si __b) { return (__v4si)_mm_unpackhi_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_punpckhqdq128(__v2di __a, __v2di __b) { return (__v2di)_mm_unpackhi_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_punpcklbw128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_unpacklo_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_punpcklwd128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_unpacklo_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_punpckldq128(__v4si __a, __v4si __b) { return (__v4si)_mm_unpacklo_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_punpcklqdq128(__v2di __a, __v2di __b) { return (__v2di)_mm_unpacklo_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_paddsb128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_adds_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_paddsw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_adds_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_paddusb128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_adds_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_paddusw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_adds_epu16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_psubsb128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_subs_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_psubsw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_subs_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_psubusb128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_subs_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_psubusw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_subs_epu16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_pmaddwd128(__v8hi __a, __v8hi __b) { return (__v4si)_mm_madd_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_pmulhw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_mulhi_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v1di __builtin_ia32_pmuludq(__v2si __a, __v2si __b) { return (__v1di)_mm_mul_su32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_pmuludq128(__v4si __a, __v4si __b) { return (__v2di)_mm_mul_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_psllwi128(__v8hi __a, int __b) { return (__v8hi)_mm_slli_epi16((__m128i)__a, __b); }
__NPKCEE_SSE __v4si __builtin_ia32_pslldi128(__v4si __a, int __b) { return (__v4si)_mm_slli_epi32((__m128i)__a, __b); }
__NPKCEE_SSE __v2di __builtin_ia32_psllqi128(__v2di __a, int __b) { return (__v2di)_mm_slli_epi64((__m128i)__a, __b); }
__NPKCEE_SSE __v8hi __builtin_ia32_psrawi128(__v8hi __a, int __b) { return (__v8hi)_mm_srai_epi16((__m128i)__a, __b); }
__NPKCEE_SSE __v4si __builtin_ia32_psradi128(__v4si __a, int __b) { return (__v4si)_mm_srai_epi32((__m128i)__a, __b); }
__NPKCEE_SSE __v8hi __builtin_ia32_psrlwi128(__v8hi __a, int __b) { return (__v8hi)_mm_srli_epi16((__m128i)__a, __b); }
__NPKCEE_SSE __v4si __builtin_ia32_psrldi128(__v4si __a, int __b) { return (__v4si)_mm_srli_epi32((__m128i)__a, __b); }
__NPKCEE_SSE __v2di __builtin_ia32_psrlqi128(__v2di __a, int __b) { return (__v2di)_mm_srli_epi64((__m128i)__a, __b); }
__NPKCEE_SSE __v8hi __builtin_ia32_psllw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_sll_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_pslld128(__v4si __a, __v4si __b) { return (__v4si)_mm_sll_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_psllq128(__v2di __a, __v2di __b) { return (__v2di)_mm_sll_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_psraw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_sra_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_psrad128(__v4si __a, __v4si __b) { return (__v4si)_mm_sra_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_psrlw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_srl_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_psrld128(__v4si __a, __v4si __b) { return (__v4si)_mm_srl_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_psrlq128(__v2di __a, __v2di __b) { return (__v2di)_mm_srl_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_pandn128(__v2di __a, __v2di __b) { return (__v2di)_mm_andnot_si128((__m128i)__a, (__m128i)__b); }
#define __builtin_ia32_cmppd(__a, __b, __c) ((__v2df)_mm_cmp_pd((__m128d)(__a), (__m128d)(__b), (__c)))
#define __builtin_ia32_cmpsd(__a, __b, __c) ((__v2df)_mm_cmp_sd((__m128d)(__a), (__m128d)(__b), (__c)))
__NPKCEE_SSE short __builtin_ia32_vec_ext_v8hi(__v8hi __a, int __b) { return _mm_extract_epi16((__m128i const)__a, __b); }
__NPKCEE_SSE __v8hi __builtin_ia32_vec_set_v8hi(__v8hi __a, short __b, int __c) { return (__v8hi)_mm_insert_epi16((__m128i const)__a, __b, __c); }
__NPKCEE_SSE __v8hi __builtin_ia32_pmaxsw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_max_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_pmaxub128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_max_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_pminsw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_min_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_pminub128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_min_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE int __builtin_ia32_pmovmskb128(__v16qi __a) { return _mm_movemask_epi8((__m128i)__a); }
__NPKCEE_SSE __v8hi __builtin_ia32_pmulhuw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_mulhi_epu16((__m128i)__a, (__m128i)__b); }
#define __builtin_ia32_pshufhw(__a, __b) ((__v8hi)_mm_shufflehi_epi16((__m128i)(__a), (__b)))
#define __builtin_ia32_pshuflw(__a, __b) ((__v8hi)_mm_shufflelo_epi16((__m128i)(__a), (__b)))
#define __builtin_ia32_pshufd(__a, __b) ((__v4si)_mm_shuffle_epi32((__m128i)(__a), (__b)))
__NPKCEE_SSE __v16qi __builtin_ia32_pavgb128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_avg_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_pavgw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_avg_epu16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_psadbw128(__v16qi __a, __v16qi __b) { return (__v2di)_mm_sad_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE void __builtin_ia32_movnti(int *__a, int __b) { _mm_stream_si32((int *)__a, __b); }
__NPKCEE_SSE void __builtin_ia32_movnti64(long long *__a, long long __b) { _mm_stream_si64((long long int *)__a, __b); }
__NPKCEE_SSE void __builtin_ia32_movntdq(__v2di *__a, __v2di __b) { _mm_stream_si128((__m128i *)__a, (__m128i)__b); }
__NPKCEE_SSE void __builtin_ia32_movntpd(double *__a, __v2df __b) { _mm_stream_pd((double *)__a, (__m128d)__b); }
__NPKCEE_SSE void __builtin_ia32_clflush(const void *__a) { _mm_clflush((void const *)__a); }

// --- SSE3 to SSE4.2, SSE4a and AES --------------------------------------------------------------------------------
__NPKCEE_SSE __v4sf __builtin_ia32_addsubps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_addsub_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_haddps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_hadd_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_hsubps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_hsub_ps((__m128)__a, (__m128)__b); }
__NPKCEE_SSE __v4sf __builtin_ia32_movshdup(__v4sf __a) { return (__v4sf)_mm_movehdup_ps((__m128)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_movsldup(__v4sf __a) { return (__v4sf)_mm_moveldup_ps((__m128)__a); }
__NPKCEE_SSE __v2df __builtin_ia32_addsubpd(__v2df __a, __v2df __b) { return (__v2df)_mm_addsub_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_haddpd(__v2df __a, __v2df __b) { return (__v2df)_mm_hadd_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v2df __builtin_ia32_hsubpd(__v2df __a, __v2df __b) { return (__v2df)_mm_hsub_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_lddqu(const char *__a) { return (__v16qi)_mm_lddqu_si128((__m128i const *)__a); }
__NPKCEE_SSE __v8hi __builtin_ia32_phaddw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_hadd_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_phaddd128(__v4si __a, __v4si __b) { return (__v4si)_mm_hadd_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_phaddsw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_hadds_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_phaddw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_hadd_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_phaddd(__v2si __a, __v2si __b) { return (__v2si)_mm_hadd_pi32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_phaddsw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_hadds_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_phsubw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_hsub_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_phsubd128(__v4si __a, __v4si __b) { return (__v4si)_mm_hsub_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_phsubsw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_hsubs_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_phsubw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_hsub_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_phsubd(__v2si __a, __v2si __b) { return (__v2si)_mm_hsub_pi32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_phsubsw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_hsubs_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_pmaddubsw128(__v16qi __a, __v16qi __b) { return (__v8hi)_mm_maddubs_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_pmaddubsw(__v8qi __a, __v8qi __b) { return (__v4hi)_mm_maddubs_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_pmulhrsw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_mulhrs_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_pmulhrsw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_mulhrs_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_pshufb128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_shuffle_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_pshufb(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_shuffle_pi8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_psignb128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_sign_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_psignw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_sign_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_psignd128(__v4si __a, __v4si __b) { return (__v4si)_mm_sign_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8qi __builtin_ia32_psignb(__v8qi __a, __v8qi __b) { return (__v8qi)_mm_sign_pi8((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v4hi __builtin_ia32_psignw(__v4hi __a, __v4hi __b) { return (__v4hi)_mm_sign_pi16((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v2si __builtin_ia32_psignd(__v2si __a, __v2si __b) { return (__v2si)_mm_sign_pi32((__m64)__a, (__m64)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_pabsb128(__v16qi __a) { return (__v16qi)_mm_abs_epi8((__m128i)__a); }
__NPKCEE_SSE __v8hi __builtin_ia32_pabsw128(__v8hi __a) { return (__v8hi)_mm_abs_epi16((__m128i)__a); }
__NPKCEE_SSE __v4si __builtin_ia32_pabsd128(__v4si __a) { return (__v4si)_mm_abs_epi32((__m128i)__a); }
__NPKCEE_SSE __v8qi __builtin_ia32_pabsb(__v8qi __a) { return (__v8qi)_mm_abs_pi8((__m64)__a); }
__NPKCEE_SSE __v4hi __builtin_ia32_pabsw(__v4hi __a) { return (__v4hi)_mm_abs_pi16((__m64)__a); }
__NPKCEE_SSE __v2si __builtin_ia32_pabsd(__v2si __a) { return (__v2si)_mm_abs_pi32((__m64)__a); }
__NPKCEE_SSE int __builtin_ia32_ptestz128(__v2di __a, __v2di __b) { return _mm_testz_si128((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE int __builtin_ia32_ptestc128(__v2di __a, __v2di __b) { return _mm_testc_si128((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE int __builtin_ia32_ptestnzc128(__v2di __a, __v2di __b) { return _mm_testnzc_si128((__m128i)__a, (__m128i)__b); }
#define __builtin_ia32_roundpd(__a, __b) ((__v2df)_mm_round_pd((__m128d)(__a), (__b)))
#define __builtin_ia32_roundsd(__a, __b, __c) ((__v2df)_mm_round_sd((__m128d)(__a), (__m128d)(__b), (__c)))
#define __builtin_ia32_roundps(__a, __b) ((__v4sf)_mm_round_ps((__m128)(__a), (__b)))
#define __builtin_ia32_roundss(__a, __b, __c) ((__v4sf)_mm_round_ss((__m128)(__a), (__m128)(__b), (__c)))
#define __builtin_ia32_pblendw128(__a, __b, __c) ((__v8hi)_mm_blend_epi16((__m128i)(__a), (__m128i)(__b), (__c)))
__NPKCEE_SSE __v16qi __builtin_ia32_pblendvb128(__v16qi __a, __v16qi __b, __v16qi __c) { return (__v16qi)_mm_blendv_epi8((__m128i)__a, (__m128i)__b, (__m128i)__c); }
#define __builtin_ia32_blendps(__a, __b, __c) ((__v4sf)_mm_blend_ps((__m128)(__a), (__m128)(__b), (__c)))
__NPKCEE_SSE __v4sf __builtin_ia32_blendvps(__v4sf __a, __v4sf __b, __v4sf __c) { return (__v4sf)_mm_blendv_ps((__m128)__a, (__m128)__b, (__m128)__c); }
#define __builtin_ia32_blendpd(__a, __b, __c) ((__v2df)_mm_blend_pd((__m128d)(__a), (__m128d)(__b), (__c)))
__NPKCEE_SSE __v2df __builtin_ia32_blendvpd(__v2df __a, __v2df __b, __v2df __c) { return (__v2df)_mm_blendv_pd((__m128d)__a, (__m128d)__b, (__m128d)__c); }
#define __builtin_ia32_dpps(__a, __b, __c) ((__v4sf)_mm_dp_ps((__m128)(__a), (__m128)(__b), (__c)))
#define __builtin_ia32_dppd(__a, __b, __c) ((__v2df)_mm_dp_pd((__m128d)(__a), (__m128d)(__b), (__c)))
__NPKCEE_SSE __v16qi __builtin_ia32_pminsb128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_min_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_pmaxsb128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_max_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_pminuw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_min_epu16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_pmaxuw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_max_epu16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_pminsd128(__v4si __a, __v4si __b) { return (__v4si)_mm_min_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_pmaxsd128(__v4si __a, __v4si __b) { return (__v4si)_mm_max_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_pminud128(__v4si __a, __v4si __b) { return (__v4si)_mm_min_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_pmaxud128(__v4si __a, __v4si __b) { return (__v4si)_mm_max_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_pmuldq128(__v4si __a, __v4si __b) { return (__v2di)_mm_mul_epi32((__m128i)__a, (__m128i)__b); }
#define __builtin_ia32_insertps128(__a, __b, __c) ((__v4sf)_mm_insert_ps((__m128)(__a), (__m128)(__b), (__c)))
__NPKCEE_SSE __v16qi __builtin_ia32_vec_set_v16qi(__v16qi __a, char __b, int __c) { return (__v16qi)_mm_insert_epi8((__m128i)__a, __b, __c); }
__NPKCEE_SSE __v4si __builtin_ia32_vec_set_v4si(__v4si __a, int __b, int __c) { return (__v4si)_mm_insert_epi32((__m128i)__a, __b, __c); }
__NPKCEE_SSE __v2di __builtin_ia32_vec_set_v2di(__v2di __a, long long __b, int __c) { return (__v2di)_mm_insert_epi64((__m128i)__a, __b, __c); }
__NPKCEE_SSE char __builtin_ia32_vec_ext_v16qi(__v16qi __a, int __b) { return _mm_extract_epi8((__m128i)__a, __b); }
__NPKCEE_SSE long long __builtin_ia32_vec_ext_v2di(__v2di __a, int __b) { return _mm_extract_epi64((__m128i)__a, __b); }
__NPKCEE_SSE __v8hi __builtin_ia32_phminposuw128(__v8hi __a) { return (__v8hi)_mm_minpos_epu16((__m128i)__a); }
__NPKCEE_SSE __v4si __builtin_ia32_pmovsxbd128(__v16qi __a) { return (__v4si)_mm_cvtepi8_epi32((__m128i)__a); }
__NPKCEE_SSE __v4si __builtin_ia32_pmovsxwd128(__v8hi __a) { return (__v4si)_mm_cvtepi16_epi32((__m128i)__a); }
__NPKCEE_SSE __v2di __builtin_ia32_pmovsxbq128(__v16qi __a) { return (__v2di)_mm_cvtepi8_epi64((__m128i)__a); }
__NPKCEE_SSE __v2di __builtin_ia32_pmovsxdq128(__v4si __a) { return (__v2di)_mm_cvtepi32_epi64((__m128i)__a); }
__NPKCEE_SSE __v2di __builtin_ia32_pmovsxwq128(__v8hi __a) { return (__v2di)_mm_cvtepi16_epi64((__m128i)__a); }
__NPKCEE_SSE __v8hi __builtin_ia32_pmovsxbw128(__v16qi __a) { return (__v8hi)_mm_cvtepi8_epi16((__m128i)__a); }
__NPKCEE_SSE __v4si __builtin_ia32_pmovzxbd128(__v16qi __a) { return (__v4si)_mm_cvtepu8_epi32((__m128i)__a); }
__NPKCEE_SSE __v4si __builtin_ia32_pmovzxwd128(__v8hi __a) { return (__v4si)_mm_cvtepu16_epi32((__m128i)__a); }
__NPKCEE_SSE __v2di __builtin_ia32_pmovzxbq128(__v16qi __a) { return (__v2di)_mm_cvtepu8_epi64((__m128i)__a); }
__NPKCEE_SSE __v2di __builtin_ia32_pmovzxdq128(__v4si __a) { return (__v2di)_mm_cvtepu32_epi64((__m128i)__a); }
__NPKCEE_SSE __v2di __builtin_ia32_pmovzxwq128(__v8hi __a) { return (__v2di)_mm_cvtepu16_epi64((__m128i)__a); }
__NPKCEE_SSE __v8hi __builtin_ia32_pmovzxbw128(__v16qi __a) { return (__v8hi)_mm_cvtepu8_epi16((__m128i)__a); }
__NPKCEE_SSE __v8hi __builtin_ia32_packusdw128(__v4si __a, __v4si __b) { return (__v8hi)_mm_packus_epi32((__m128i)__a, (__m128i)__b); }
#define __builtin_ia32_mpsadbw128(__a, __b, __c) ((__v16qi)_mm_mpsadbw_epu8((__m128i)(__a), (__m128i)(__b), (__c)))
__NPKCEE_SSE __v2di __builtin_ia32_movntdqa(__v2di *__a) { return (__v2di)_mm_stream_load_si128((__m128i *)__a); }
#define __builtin_ia32_pcmpistrm128(__a, __b, __c) ((__v16qi)_mm_cmpistrm((__m128i)(__a), (__m128i)(__b), (__c)))
#define __builtin_ia32_pcmpistri128(__a, __b, __c) ((int)_mm_cmpistri((__m128i)(__a), (__m128i)(__b), (__c)))
#define __builtin_ia32_pcmpestrm128(__a, __b, __c, __d, __e) ((__v16qi)_mm_cmpestrm((__m128i)(__a), (__b), (__m128i)(__c), (__d), (__e)))
#define __builtin_ia32_pcmpestri128(__a, __b, __c, __d, __e) ((int)_mm_cmpestri((__m128i)(__a), (__b), (__m128i)(__c), (__d), (__e)))
#define __builtin_ia32_pcmpistria128(__a, __b, __c) ((int)_mm_cmpistra((__m128i)(__a), (__m128i)(__b), (__c)))
#define __builtin_ia32_pcmpistric128(__a, __b, __c) ((int)_mm_cmpistrc((__m128i)(__a), (__m128i)(__b), (__c)))
#define __builtin_ia32_pcmpistrio128(__a, __b, __c) ((int)_mm_cmpistro((__m128i)(__a), (__m128i)(__b), (__c)))
#define __builtin_ia32_pcmpistris128(__a, __b, __c) ((int)_mm_cmpistrs((__m128i)(__a), (__m128i)(__b), (__c)))
#define __builtin_ia32_pcmpistriz128(__a, __b, __c) ((int)_mm_cmpistrz((__m128i)(__a), (__m128i)(__b), (__c)))
#define __builtin_ia32_pcmpestria128(__a, __b, __c, __d, __e) ((int)_mm_cmpestra((__m128i)(__a), (__b), (__m128i)(__c), (__d), (__e)))
#define __builtin_ia32_pcmpestric128(__a, __b, __c, __d, __e) ((int)_mm_cmpestrc((__m128i)(__a), (__b), (__m128i)(__c), (__d), (__e)))
#define __builtin_ia32_pcmpestrio128(__a, __b, __c, __d, __e) ((int)_mm_cmpestro((__m128i)(__a), (__b), (__m128i)(__c), (__d), (__e)))
#define __builtin_ia32_pcmpestris128(__a, __b, __c, __d, __e) ((int)_mm_cmpestrs((__m128i)(__a), (__b), (__m128i)(__c), (__d), (__e)))
#define __builtin_ia32_pcmpestriz128(__a, __b, __c, __d, __e) ((int)_mm_cmpestrz((__m128i)(__a), (__b), (__m128i)(__c), (__d), (__e)))
__NPKCEE_SSE unsigned __builtin_ia32_crc32qi(unsigned __a, unsigned char __b) { return _mm_crc32_u8(__a, __b); }
__NPKCEE_SSE unsigned __builtin_ia32_crc32hi(unsigned __a, unsigned short __b) { return _mm_crc32_u16(__a, __b); }
__NPKCEE_SSE unsigned __builtin_ia32_crc32si(unsigned __a, unsigned __b) { return _mm_crc32_u32(__a, __b); }
__NPKCEE_SSE unsigned long long __builtin_ia32_crc32di(unsigned long long __a, unsigned long long __b) { return _mm_crc32_u64(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_movntsd(double *__a, __v2df __b) { _mm_stream_sd((double *)__a, (__m128d)__b); }
__NPKCEE_SYSTEM void __builtin_ia32_movntss(float *__a, __v4sf __b) { _mm_stream_ss((float *)__a, (__m128)__b); }
__NPKCEE_SYSTEM __v2di __builtin_ia32_extrq(__v2di __a, __v16qi __b) { return (__v2di)_mm_extract_si64((__m128i)__a, (__m128i)__b); }
#define __builtin_ia32_extrqi(__a, __b, __c) ((__v2di)_mm_extracti_si64((__m128i)(__a), (__b), (__c)))
__NPKCEE_SYSTEM __v2di __builtin_ia32_insertq(__v2di __a, __v2di __b) { return (__v2di)_mm_insert_si64((__m128i)__a, (__m128i)__b); }
#define __builtin_ia32_insertqi(__a, __b, __c, __d) ((__v2di)_mm_inserti_si64((__m128i)(__a), (__m128i)(__b), (__c), (__d)))
__NPKCEE_SSE __v2di __builtin_ia32_aesimc128(__v2di __a) { return (__v2di)_mm_aesimc_si128((__m128i)__a); }
#define __builtin_ia32_aeskeygenassist128(__a, __b) ((__v2di)_mm_aeskeygenassist_si128((__m128i)(__a), (__b)))
#define __builtin_ia32_pclmulqdq128(__a, __b, __c) ((__v2di)_mm_clmulepi64_si128((__m128i)(__a), (__m128i)(__b), (__c)))

// --- AVX, FMA and F16C --------------------------------------------------------------------------------------------
__NPKCEE_AVX __v4df __builtin_ia32_addsubpd256(__v4df __a, __v4df __b) { return (__v4df)_mm256_addsub_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX __v8sf __builtin_ia32_addsubps256(__v8sf __a, __v8sf __b) { return (__v8sf)_mm256_addsub_ps((__m256)__a, (__m256)__b); }
__NPKCEE_AVX __v4df __builtin_ia32_andpd256(__v4df __a, __v4df __b) { return (__v4df)_mm256_and_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX __v8sf __builtin_ia32_andps256(__v8sf __a, __v8sf __b) { return (__v8sf)_mm256_and_ps((__m256)__a, (__m256)__b); }
__NPKCEE_AVX __v4df __builtin_ia32_andnpd256(__v4df __a, __v4df __b) { return (__v4df)_mm256_andnot_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX __v8sf __builtin_ia32_andnps256(__v8sf __a, __v8sf __b) { return (__v8sf)_mm256_andnot_ps((__m256)__a, (__m256)__b); }
#define __builtin_ia32_blendpd256(__a, __b, __c) ((__v4df)_mm256_blend_pd((__m256d)(__a), (__m256d)(__b), (__c)))
#define __builtin_ia32_blendps256(__a, __b, __c) ((__v8sf)_mm256_blend_ps((__m256)(__a), (__m256)(__b), (__c)))
__NPKCEE_AVX __v4df __builtin_ia32_blendvpd256(__v4df __a, __v4df __b, __v4df __c) { return (__v4df)_mm256_blendv_pd((__m256d)__a, (__m256d)__b, (__m256d)__c); }
__NPKCEE_AVX __v8sf __builtin_ia32_blendvps256(__v8sf __a, __v8sf __b, __v8sf __c) { return (__v8sf)_mm256_blendv_ps((__m256)__a, (__m256)__b, (__m256)__c); }
#define __builtin_ia32_dpps256(__a, __b, __c) ((__v8sf)_mm256_dp_ps((__m256)(__a), (__m256)(__b), (__c)))
__NPKCEE_AVX __v4df __builtin_ia32_haddpd256(__v4df __a, __v4df __b) { return (__v4df)_mm256_hadd_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX __v8sf __builtin_ia32_haddps256(__v8sf __a, __v8sf __b) { return (__v8sf)_mm256_hadd_ps((__m256)__a, (__m256)__b); }
__NPKCEE_AVX __v4df __builtin_ia32_hsubpd256(__v4df __a, __v4df __b) { return (__v4df)_mm256_hsub_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX __v8sf __builtin_ia32_hsubps256(__v8sf __a, __v8sf __b) { return (__v8sf)_mm256_hsub_ps((__m256)__a, (__m256)__b); }
__NPKCEE_AVX __v4df __builtin_ia32_maxpd256(__v4df __a, __v4df __b) { return (__v4df)_mm256_max_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX __v8sf __builtin_ia32_maxps256(__v8sf __a, __v8sf __b) { return (__v8sf)_mm256_max_ps((__m256)__a, (__m256)__b); }
__NPKCEE_AVX __v4df __builtin_ia32_minpd256(__v4df __a, __v4df __b) { return (__v4df)_mm256_min_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX __v8sf __builtin_ia32_minps256(__v8sf __a, __v8sf __b) { return (__v8sf)_mm256_min_ps((__m256)__a, (__m256)__b); }
__NPKCEE_AVX __v4df __builtin_ia32_orpd256(__v4df __a, __v4df __b) { return (__v4df)_mm256_or_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX __v8sf __builtin_ia32_orps256(__v8sf __a, __v8sf __b) { return (__v8sf)_mm256_or_ps((__m256)__a, (__m256)__b); }
#define __builtin_ia32_shufpd256(__a, __b, __c) ((__v4df)_mm256_shuffle_pd((__m256d)(__a), (__m256d)(__b), (__c)))
#define __builtin_ia32_shufps256(__a, __b, __c) ((__v8sf)_mm256_shuffle_ps((__m256)(__a), (__m256)(__b), (__c)))
__NPKCEE_AVX __v4df __builtin_ia32_xorpd256(__v4df __a, __v4df __b) { return (__v4df)_mm256_xor_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX __v8sf __builtin_ia32_xorps256(__v8sf __a, __v8sf __b) { return (__v8sf)_mm256_xor_ps((__m256)__a, (__m256)__b); }
#define __builtin_ia32_cmppd256(__a, __b, __c) ((__v4df)_mm256_cmp_pd((__m256d)(__a), (__m256d)(__b), (__c)))
#define __builtin_ia32_cmpps256(__a, __b, __c) ((__v8sf)_mm256_cmp_ps((__m256)(__a), (__m256)(__b), (__c)))
__NPKCEE_AVX __v4df __builtin_ia32_cvtdq2pd256(__v4si __a) { return (__v4df)_mm256_cvtepi32_pd((__m128i)__a); }
__NPKCEE_AVX __v8sf __builtin_ia32_cvtdq2ps256(__v8si __a) { return (__v8sf)_mm256_cvtepi32_ps((__m256i)__a); }
__NPKCEE_AVX __v4sf __builtin_ia32_cvtpd2ps256(__v4df __a) { return (__v4sf)_mm256_cvtpd_ps((__m256d)__a); }
__NPKCEE_AVX __v8si __builtin_ia32_cvtps2dq256(__v8sf __a) { return (__v8si)_mm256_cvtps_epi32((__m256)__a); }
__NPKCEE_AVX __v4df __builtin_ia32_cvtps2pd256(__v4sf __a) { return (__v4df)_mm256_cvtps_pd((__m128)__a); }
__NPKCEE_AVX __v4si __builtin_ia32_cvttpd2dq256(__v4df __a) { return (__v4si)_mm256_cvttpd_epi32((__m256d)__a); }
__NPKCEE_AVX __v4si __builtin_ia32_cvtpd2dq256(__v4df __a) { return (__v4si)_mm256_cvtpd_epi32((__m256d)__a); }
__NPKCEE_AVX __v8si __builtin_ia32_cvttps2dq256(__v8sf __a) { return (__v8si)_mm256_cvttps_epi32((__m256)__a); }
#define __builtin_ia32_vextractf128_pd256(__a, __b) ((__v2df)_mm256_extractf128_pd((__m256d)(__a), (__b)))
#define __builtin_ia32_vextractf128_ps256(__a, __b) ((__v4sf)_mm256_extractf128_ps((__m256)(__a), (__b)))
#define __builtin_ia32_vextractf128_si256(__a, __b) ((__v4si)_mm256_extractf128_si256((__m256i)(__a), (__b)))
__NPKCEE_AVX void __builtin_ia32_vzeroall(void) { _mm256_zeroall(); }
__NPKCEE_AVX void __builtin_ia32_vzeroupper(void) { _mm256_zeroupper(); }
__NPKCEE_AVX __v2df __builtin_ia32_vpermilvarpd(__v2df __a, __v2di __b) { return (__v2df)_mm_permutevar_pd((__m128d)__a, (__m128i)__b); }
__NPKCEE_AVX __v4df __builtin_ia32_vpermilvarpd256(__v4df __a, __v4di __b) { return (__v4df)_mm256_permutevar_pd((__m256d)__a, (__m256i)__b); }
__NPKCEE_AVX __v4sf __builtin_ia32_vpermilvarps(__v4sf __a, __v4si __b) { return (__v4sf)_mm_permutevar_ps((__m128)__a, (__m128i)__b); }
__NPKCEE_AVX __v8sf __builtin_ia32_vpermilvarps256(__v8sf __a, __v8si __b) { return (__v8sf)_mm256_permutevar_ps((__m256)__a, (__m256i)__b); }
#define __builtin_ia32_vpermilpd(__a, __b) ((__v2df)_mm_permute_pd((__m128d)(__a), (__b)))
#define __builtin_ia32_vpermilpd256(__a, __b) ((__v4df)_mm256_permute_pd((__m256d)(__a), (__b)))
#define __builtin_ia32_vpermilps(__a, __b) ((__v4sf)_mm_permute_ps((__m128)(__a), (__b)))
#define __builtin_ia32_vpermilps256(__a, __b) ((__v8sf)_mm256_permute_ps((__m256)(__a), (__b)))
#define __builtin_ia32_vperm2f128_pd256(__a, __b, __c) ((__v4df)_mm256_permute2f128_pd((__m256d)(__a), (__m256d)(__b), (__c)))
#define __builtin_ia32_vperm2f128_ps256(__a, __b, __c) ((__v8sf)_mm256_permute2f128_ps((__m256)(__a), (__m256)(__b), (__c)))
#define __builtin_ia32_vperm2f128_si256(__a, __b, __c) ((__v8si)_mm256_permute2f128_si256((__m256i)(__a), (__m256i)(__b), (__c)))
__NPKCEE_AVX __v4sf __builtin_ia32_vbroadcastss(const float *__a) { return (__v4sf)_mm_broadcast_ss((const float *)__a); }
__NPKCEE_AVX __v4df __builtin_ia32_vbroadcastsd256(const double *__a) { return (__v4df)_mm256_broadcast_sd((const double *)__a); }
__NPKCEE_AVX __v8sf __builtin_ia32_vbroadcastss256(const float *__a) { return (__v8sf)_mm256_broadcast_ss((const float *)__a); }
__NPKCEE_AVX __v4df __builtin_ia32_vbroadcastf128_pd256(const __v2df *__a) { return (__v4df)_mm256_broadcast_pd((__m128d const *)__a); }
__NPKCEE_AVX __v8sf __builtin_ia32_vbroadcastf128_ps256(const __v4sf *__a) { return (__v8sf)_mm256_broadcast_ps((__m128 const *)__a); }
#define __builtin_ia32_vinsertf128_pd256(__a, __b, __c) ((__v4df)_mm256_insertf128_pd((__m256d)(__a), (__m128d)(__b), (__c)))
#define __builtin_ia32_vinsertf128_ps256(__a, __b, __c) ((__v8sf)_mm256_insertf128_ps((__m256)(__a), (__m128)(__b), (__c)))
#define __builtin_ia32_vinsertf128_si256(__a, __b, __c) ((__v8si)_mm256_insertf128_si256((__m256i)(__a), (__m128i)(__b), (__c)))
__NPKCEE_AVX __v2df __builtin_ia32_maskloadpd(const __v2df *__a, __v2di __b) { return (__v2df)_mm_maskload_pd((const double *)__a, (__m128i)__b); }
__NPKCEE_AVX void __builtin_ia32_maskstorepd(__v2df *__a, __v2di __b, __v2df __c) { _mm_maskstore_pd((double *)__a, (__m128i)__b, (__m128d)__c); }
__NPKCEE_AVX __v4df __builtin_ia32_maskloadpd256(const __v4df *__a, __v4di __b) { return (__v4df)_mm256_maskload_pd((const double *)__a, (__m256i)__b); }
__NPKCEE_AVX void __builtin_ia32_maskstorepd256(__v4df *__a, __v4di __b, __v4df __c) { _mm256_maskstore_pd((double *)__a, (__m256i)__b, (__m256d)__c); }
__NPKCEE_AVX __v4sf __builtin_ia32_maskloadps(const __v4sf *__a, __v4si __b) { return (__v4sf)_mm_maskload_ps((const float *)__a, (__m128i)__b); }
__NPKCEE_AVX void __builtin_ia32_maskstoreps(__v4sf *__a, __v4si __b, __v4sf __c) { _mm_maskstore_ps((float *)__a, (__m128i)__b, (__m128)__c); }
__NPKCEE_AVX __v8sf __builtin_ia32_maskloadps256(const __v8sf *__a, __v8si __b) { return (__v8sf)_mm256_maskload_ps((const float *)__a, (__m256i)__b); }
__NPKCEE_AVX void __builtin_ia32_maskstoreps256(__v8sf *__a, __v8si __b, __v8sf __c) { _mm256_maskstore_ps((float *)__a, (__m256i)__b, (__m256)__c); }
__NPKCEE_AVX __v8sf __builtin_ia32_movshdup256(__v8sf __a) { return (__v8sf)_mm256_movehdup_ps((__m256)__a); }
__NPKCEE_AVX __v8sf __builtin_ia32_movsldup256(__v8sf __a) { return (__v8sf)_mm256_moveldup_ps((__m256)__a); }
__NPKCEE_AVX __v4df __builtin_ia32_movddup256(__v4df __a) { return (__v4df)_mm256_movedup_pd((__m256d)__a); }
__NPKCEE_AVX __v32qi __builtin_ia32_lddqu256(const char *__a) { return (__v32qi)_mm256_lddqu_si256((__m256i const *)__a); }
__NPKCEE_AVX void __builtin_ia32_movntdq256(__v4di *__a, __v4di __b) { _mm256_stream_si256((__m256i *)__a, (__m256i)__b); }
__NPKCEE_AVX void __builtin_ia32_movntpd256(double *__a, __v4df __b) { _mm256_stream_pd((double *)__a, (__m256d)__b); }
__NPKCEE_AVX void __builtin_ia32_movntps256(float *__a, __v8sf __b) { _mm256_stream_ps((float *)__a, (__m256)__b); }
__NPKCEE_AVX __v8sf __builtin_ia32_rcpps256(__v8sf __a) { return (__v8sf)_mm256_rcp_ps((__m256)__a); }
__NPKCEE_AVX __v8sf __builtin_ia32_rsqrtps256(__v8sf __a) { return (__v8sf)_mm256_rsqrt_ps((__m256)__a); }
__NPKCEE_AVX __v4df __builtin_ia32_sqrtpd256(__v4df __a) { return (__v4df)_mm256_sqrt_pd((__m256d)__a); }
__NPKCEE_AVX __v8sf __builtin_ia32_sqrtps256(__v8sf __a) { return (__v8sf)_mm256_sqrt_ps((__m256)__a); }
#define __builtin_ia32_roundpd256(__a, __b) ((__v4df)_mm256_round_pd((__m256d)(__a), (__b)))
#define __builtin_ia32_roundps256(__a, __b) ((__v8sf)_mm256_round_ps((__m256)(__a), (__b)))
__NPKCEE_AVX __v4df __builtin_ia32_unpckhpd256(__v4df __a, __v4df __b) { return (__v4df)_mm256_unpackhi_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX __v4df __builtin_ia32_unpcklpd256(__v4df __a, __v4df __b) { return (__v4df)_mm256_unpacklo_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX __v8sf __builtin_ia32_unpckhps256(__v8sf __a, __v8sf __b) { return (__v8sf)_mm256_unpackhi_ps((__m256)__a, (__m256)__b); }
__NPKCEE_AVX __v8sf __builtin_ia32_unpcklps256(__v8sf __a, __v8sf __b) { return (__v8sf)_mm256_unpacklo_ps((__m256)__a, (__m256)__b); }
__NPKCEE_AVX int __builtin_ia32_vtestzpd(__v2df __a, __v2df __b) { return _mm_testz_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_AVX int __builtin_ia32_vtestcpd(__v2df __a, __v2df __b) { return _mm_testc_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_AVX int __builtin_ia32_vtestnzcpd(__v2df __a, __v2df __b) { return _mm_testnzc_pd((__m128d)__a, (__m128d)__b); }
__NPKCEE_AVX int __builtin_ia32_vtestzps(__v4sf __a, __v4sf __b) { return _mm_testz_ps((__m128)__a, (__m128)__b); }
__NPKCEE_AVX int __builtin_ia32_vtestcps(__v4sf __a, __v4sf __b) { return _mm_testc_ps((__m128)__a, (__m128)__b); }
__NPKCEE_AVX int __builtin_ia32_vtestnzcps(__v4sf __a, __v4sf __b) { return _mm_testnzc_ps((__m128)__a, (__m128)__b); }
__NPKCEE_AVX int __builtin_ia32_vtestzpd256(__v4df __a, __v4df __b) { return _mm256_testz_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX int __builtin_ia32_vtestcpd256(__v4df __a, __v4df __b) { return _mm256_testc_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX int __builtin_ia32_vtestnzcpd256(__v4df __a, __v4df __b) { return _mm256_testnzc_pd((__m256d)__a, (__m256d)__b); }
__NPKCEE_AVX int __builtin_ia32_vtestzps256(__v8sf __a, __v8sf __b) { return _mm256_testz_ps((__m256)__a, (__m256)__b); }
__NPKCEE_AVX int __builtin_ia32_vtestcps256(__v8sf __a, __v8sf __b) { return _mm256_testc_ps((__m256)__a, (__m256)__b); }
__NPKCEE_AVX int __builtin_ia32_vtestnzcps256(__v8sf __a, __v8sf __b) { return _mm256_testnzc_ps((__m256)__a, (__m256)__b); }
__NPKCEE_AVX int __builtin_ia32_ptestz256(__v4di __a, __v4di __b) { return _mm256_testz_si256((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX int __builtin_ia32_ptestc256(__v4di __a, __v4di __b) { return _mm256_testc_si256((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX int __builtin_ia32_ptestnzc256(__v4di __a, __v4di __b) { return _mm256_testnzc_si256((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX int __builtin_ia32_movmskpd256(__v4df __a) { return _mm256_movemask_pd((__m256d)__a); }
__NPKCEE_AVX int __builtin_ia32_movmskps256(__v8sf __a) { return _mm256_movemask_ps((__m256)__a); }
__NPKCEE_AVX __v2df __builtin_ia32_pd_pd256(__v4df __a) { return (__v2df)_mm256_castpd256_pd128((__m256d)__a); }
__NPKCEE_AVX __v4sf __builtin_ia32_ps_ps256(__v8sf __a) { return (__v4sf)_mm256_castps256_ps128((__m256)__a); }
__NPKCEE_AVX __v4si __builtin_ia32_si_si256(__v8si __a) { return (__v4si)_mm256_castsi256_si128((__m256i)__a); }
__NPKCEE_AVX __v4df __builtin_ia32_pd256_pd(__v2df __a) { return (__v4df)_mm256_castpd128_pd256((__m128d)__a); }
__NPKCEE_AVX __v8sf __builtin_ia32_ps256_ps(__v4sf __a) { return (__v8sf)_mm256_castps128_ps256((__m128)__a); }
__NPKCEE_AVX __v8si __builtin_ia32_si256_si(__v4si __a) { return (__v8si)_mm256_castsi128_si256((__m128i)__a); }
__NPKCEE_FMA __v2df __builtin_ia32_vfmaddpd(__v2df __a, __v2df __b, __v2df __c) { return (__v2df)_mm_fmadd_pd((__m128d)__a, (__m128d)__b, (__m128d)__c); }
__NPKCEE_FMA __v4df __builtin_ia32_vfmaddpd256(__v4df __a, __v4df __b, __v4df __c) { return (__v4df)_mm256_fmadd_pd((__m256d)__a, (__m256d)__b, (__m256d)__c); }
__NPKCEE_FMA __v4sf __builtin_ia32_vfmaddps(__v4sf __a, __v4sf __b, __v4sf __c) { return (__v4sf)_mm_fmadd_ps((__m128)__a, (__m128)__b, (__m128)__c); }
__NPKCEE_FMA __v8sf __builtin_ia32_vfmaddps256(__v8sf __a, __v8sf __b, __v8sf __c) { return (__v8sf)_mm256_fmadd_ps((__m256)__a, (__m256)__b, (__m256)__c); }
__NPKCEE_FMA __v2df __builtin_ia32_vfmaddsd3(__v2df __a, __v2df __b, __v2df __c) { return (__v2df)_mm_fmadd_sd((__m128d)__a, (__m128d)__b, (__m128d)__c); }
__NPKCEE_FMA __v4sf __builtin_ia32_vfmaddss3(__v4sf __a, __v4sf __b, __v4sf __c) { return (__v4sf)_mm_fmadd_ss((__m128)__a, (__m128)__b, (__m128)__c); }
__NPKCEE_FMA __v2df __builtin_ia32_vfmsubpd(__v2df __a, __v2df __b, __v2df __c) { return (__v2df)_mm_fmsub_pd((__m128d)__a, (__m128d)__b, (__m128d)__c); }
__NPKCEE_FMA __v4df __builtin_ia32_vfmsubpd256(__v4df __a, __v4df __b, __v4df __c) { return (__v4df)_mm256_fmsub_pd((__m256d)__a, (__m256d)__b, (__m256d)__c); }
__NPKCEE_FMA __v4sf __builtin_ia32_vfmsubps(__v4sf __a, __v4sf __b, __v4sf __c) { return (__v4sf)_mm_fmsub_ps((__m128)__a, (__m128)__b, (__m128)__c); }
__NPKCEE_FMA __v8sf __builtin_ia32_vfmsubps256(__v8sf __a, __v8sf __b, __v8sf __c) { return (__v8sf)_mm256_fmsub_ps((__m256)__a, (__m256)__b, (__m256)__c); }
__NPKCEE_FMA __v2df __builtin_ia32_vfmsubsd3(__v2df __a, __v2df __b, __v2df __c) { return (__v2df)_mm_fmsub_sd((__m128d)__a, (__m128d)__b, (__m128d)__c); }
__NPKCEE_FMA __v4sf __builtin_ia32_vfmsubss3(__v4sf __a, __v4sf __b, __v4sf __c) { return (__v4sf)_mm_fmsub_ss((__m128)__a, (__m128)__b, (__m128)__c); }
__NPKCEE_FMA __v2df __builtin_ia32_vfnmaddpd(__v2df __a, __v2df __b, __v2df __c) { return (__v2df)_mm_fnmadd_pd((__m128d)__a, (__m128d)__b, (__m128d)__c); }
__NPKCEE_FMA __v4df __builtin_ia32_vfnmaddpd256(__v4df __a, __v4df __b, __v4df __c) { return (__v4df)_mm256_fnmadd_pd((__m256d)__a, (__m256d)__b, (__m256d)__c); }
__NPKCEE_FMA __v4sf __builtin_ia32_vfnmaddps(__v4sf __a, __v4sf __b, __v4sf __c) { return (__v4sf)_mm_fnmadd_ps((__m128)__a, (__m128)__b, (__m128)__c); }
__NPKCEE_FMA __v8sf __builtin_ia32_vfnmaddps256(__v8sf __a, __v8sf __b, __v8sf __c) { return (__v8sf)_mm256_fnmadd_ps((__m256)__a, (__m256)__b, (__m256)__c); }
__NPKCEE_FMA __v2df __builtin_ia32_vfnmaddsd3(__v2df __a, __v2df __b, __v2df __c) { return (__v2df)_mm_fnmadd_sd((__m128d)__a, (__m128d)__b, (__m128d)__c); }
__NPKCEE_FMA __v4sf __builtin_ia32_vfnmaddss3(__v4sf __a, __v4sf __b, __v4sf __c) { return (__v4sf)_mm_fnmadd_ss((__m128)__a, (__m128)__b, (__m128)__c); }
__NPKCEE_FMA __v2df __builtin_ia32_vfnmsubpd(__v2df __a, __v2df __b, __v2df __c) { return (__v2df)_mm_fnmsub_pd((__m128d)__a, (__m128d)__b, (__m128d)__c); }
__NPKCEE_FMA __v4df __builtin_ia32_vfnmsubpd256(__v4df __a, __v4df __b, __v4df __c) { return (__v4df)_mm256_fnmsub_pd((__m256d)__a, (__m256d)__b, (__m256d)__c); }
__NPKCEE_FMA __v4sf __builtin_ia32_vfnmsubps(__v4sf __a, __v4sf __b, __v4sf __c) { return (__v4sf)_mm_fnmsub_ps((__m128)__a, (__m128)__b, (__m128)__c); }
__NPKCEE_FMA __v8sf __builtin_ia32_vfnmsubps256(__v8sf __a, __v8sf __b, __v8sf __c) { return (__v8sf)_mm256_fnmsub_ps((__m256)__a, (__m256)__b, (__m256)__c); }
__NPKCEE_FMA __v2df __builtin_ia32_vfnmsubsd3(__v2df __a, __v2df __b, __v2df __c) { return (__v2df)_mm_fnmsub_sd((__m128d)__a, (__m128d)__b, (__m128d)__c); }
__NPKCEE_FMA __v4sf __builtin_ia32_vfnmsubss3(__v4sf __a, __v4sf __b, __v4sf __c) { return (__v4sf)_mm_fnmsub_ss((__m128)__a, (__m128)__b, (__m128)__c); }
__NPKCEE_FMA __v2df __builtin_ia32_vfmaddsubpd(__v2df __a, __v2df __b, __v2df __c) { return (__v2df)_mm_fmaddsub_pd((__m128d)__a, (__m128d)__b, (__m128d)__c); }
__NPKCEE_FMA __v4df __builtin_ia32_vfmaddsubpd256(__v4df __a, __v4df __b, __v4df __c) { return (__v4df)_mm256_fmaddsub_pd((__m256d)__a, (__m256d)__b, (__m256d)__c); }
__NPKCEE_FMA __v4sf __builtin_ia32_vfmaddsubps(__v4sf __a, __v4sf __b, __v4sf __c) { return (__v4sf)_mm_fmaddsub_ps((__m128)__a, (__m128)__b, (__m128)__c); }
__NPKCEE_FMA __v8sf __builtin_ia32_vfmaddsubps256(__v8sf __a, __v8sf __b, __v8sf __c) { return (__v8sf)_mm256_fmaddsub_ps((__m256)__a, (__m256)__b, (__m256)__c); }
__NPKCEE_F16C __v4sf __builtin_ia32_vcvtph2ps(__v8hi __a) { return (__v4sf)_mm_cvtph_ps((__m128i)__a); }
__NPKCEE_F16C __v8sf __builtin_ia32_vcvtph2ps256(__v8hi __a) { return (__v8sf)_mm256_cvtph_ps((__m128i)__a); }
#define __builtin_ia32_vcvtps2ph(__a, __b) ((__v8hi)_mm_cvtps_ph((__m128)(__a), (__b)))
#define __builtin_ia32_vcvtps2ph256(__a, __b) ((__v8hi)_mm256_cvtps_ph((__m256)(__a), (__b)))

// --- AVX2 ---------------------------------------------------------------------------------------------------------
#define __builtin_ia32_mpsadbw256(__a, __b, __c) ((__v32qi)_mm256_mpsadbw_epu8((__m256i)(__a), (__m256i)(__b), (__c)))
__NPKCEE_AVX2 __v32qi __builtin_ia32_pabsb256(__v32qi __a) { return (__v32qi)_mm256_abs_epi8((__m256i)__a); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pabsw256(__v16hi __a) { return (__v16hi)_mm256_abs_epi16((__m256i)__a); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pabsd256(__v8si __a) { return (__v8si)_mm256_abs_epi32((__m256i)__a); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_packssdw256(__v8si __a, __v8si __b) { return (__v16hi)_mm256_packs_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_packsswb256(__v16hi __a, __v16hi __b) { return (__v32qi)_mm256_packs_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_packusdw256(__v8si __a, __v8si __b) { return (__v16hi)_mm256_packus_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_packuswb256(__v16hi __a, __v16hi __b) { return (__v32qi)_mm256_packus_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_paddsb256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_adds_epi8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_paddsw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_adds_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_paddusb256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_adds_epu8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_paddusw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_adds_epu16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_andnotsi256(__v4di __a, __v4di __b) { return (__v4di)_mm256_andnot_si256((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_pavgb256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_avg_epu8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pavgw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_avg_epu16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_pblendvb256(__v32qi __a, __v32qi __b, __v32qi __c) { return (__v32qi)_mm256_blendv_epi8((__m256i)__a, (__m256i)__b, (__m256i)__c); }
#define __builtin_ia32_pblendw256(__a, __b, __c) ((__v16hi)_mm256_blend_epi16((__m256i)(__a), (__m256i)(__b), (__c)))
__NPKCEE_AVX2 __v16hi __builtin_ia32_phaddw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_hadd_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_phaddd256(__v8si __a, __v8si __b) { return (__v8si)_mm256_hadd_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_phaddsw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_hadds_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_phsubw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_hsub_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_phsubd256(__v8si __a, __v8si __b) { return (__v8si)_mm256_hsub_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_phsubsw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_hsubs_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pmaddubsw256(__v32qi __a, __v32qi __b) { return (__v16hi)_mm256_maddubs_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pmaddwd256(__v16hi __a, __v16hi __b) { return (__v8si)_mm256_madd_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_pmaxsb256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_max_epi8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pmaxsw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_max_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pmaxsd256(__v8si __a, __v8si __b) { return (__v8si)_mm256_max_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_pmaxub256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_max_epu8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pmaxuw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_max_epu16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pmaxud256(__v8si __a, __v8si __b) { return (__v8si)_mm256_max_epu32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_pminsb256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_min_epi8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pminsw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_min_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pminsd256(__v8si __a, __v8si __b) { return (__v8si)_mm256_min_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_pminub256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_min_epu8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pminuw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_min_epu16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pminud256(__v8si __a, __v8si __b) { return (__v8si)_mm256_min_epu32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 int __builtin_ia32_pmovmskb256(__v32qi __a) { return _mm256_movemask_epi8((__m256i)__a); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pmovsxbw256(__v16qi __a) { return (__v16hi)_mm256_cvtepi8_epi16((__m128i)__a); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pmovsxbd256(__v16qi __a) { return (__v8si)_mm256_cvtepi8_epi32((__m128i)__a); }
__NPKCEE_AVX2 __v4di __builtin_ia32_pmovsxbq256(__v16qi __a) { return (__v4di)_mm256_cvtepi8_epi64((__m128i)__a); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pmovsxwd256(__v8hi __a) { return (__v8si)_mm256_cvtepi16_epi32((__m128i)__a); }
__NPKCEE_AVX2 __v4di __builtin_ia32_pmovsxwq256(__v8hi __a) { return (__v4di)_mm256_cvtepi16_epi64((__m128i)__a); }
__NPKCEE_AVX2 __v4di __builtin_ia32_pmovsxdq256(__v4si __a) { return (__v4di)_mm256_cvtepi32_epi64((__m128i)__a); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pmovzxbw256(__v16qi __a) { return (__v16hi)_mm256_cvtepu8_epi16((__m128i)__a); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pmovzxbd256(__v16qi __a) { return (__v8si)_mm256_cvtepu8_epi32((__m128i)__a); }
__NPKCEE_AVX2 __v4di __builtin_ia32_pmovzxbq256(__v16qi __a) { return (__v4di)_mm256_cvtepu8_epi64((__m128i)__a); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pmovzxwd256(__v8hi __a) { return (__v8si)_mm256_cvtepu16_epi32((__m128i)__a); }
__NPKCEE_AVX2 __v4di __builtin_ia32_pmovzxwq256(__v8hi __a) { return (__v4di)_mm256_cvtepu16_epi64((__m128i)__a); }
__NPKCEE_AVX2 __v4di __builtin_ia32_pmovzxdq256(__v4si __a) { return (__v4di)_mm256_cvtepu32_epi64((__m128i)__a); }
__NPKCEE_AVX2 __v4di __builtin_ia32_pmuldq256(__v8si __a, __v8si __b) { return (__v4di)_mm256_mul_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pmulhrsw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_mulhrs_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pmulhuw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_mulhi_epu16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pmulhw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_mulhi_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_pmuludq256(__v8si __a, __v8si __b) { return (__v4di)_mm256_mul_epu32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_psadbw256(__v32qi __a, __v32qi __b) { return (__v4di)_mm256_sad_epu8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_pshufb256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_shuffle_epi8((__m256i)__a, (__m256i)__b); }
#define __builtin_ia32_pshufd256(__a, __b) ((__v8si)_mm256_shuffle_epi32((__m256i)(__a), (__b)))
#define __builtin_ia32_pshufhw256(__a, __b) ((__v16hi)_mm256_shufflehi_epi16((__m256i)(__a), (__b)))
#define __builtin_ia32_pshuflw256(__a, __b) ((__v16hi)_mm256_shufflelo_epi16((__m256i)(__a), (__b)))
__NPKCEE_AVX2 __v32qi __builtin_ia32_psignb256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_sign_epi8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_psignw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_sign_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_psignd256(__v8si __a, __v8si __b) { return (__v8si)_mm256_sign_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_psllwi256(__v16hi __a, int __b) { return (__v16hi)_mm256_slli_epi16((__m256i)__a, __b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_psllw256(__v16hi __a, __v8hi __b) { return (__v16hi)_mm256_sll_epi16((__m256i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pslldi256(__v8si __a, int __b) { return (__v8si)_mm256_slli_epi32((__m256i)__a, __b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pslld256(__v8si __a, __v4si __b) { return (__v8si)_mm256_sll_epi32((__m256i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_psllqi256(__v4di __a, int __b) { return (__v4di)_mm256_slli_epi64((__m256i)__a, __b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_psllq256(__v4di __a, __v2di __b) { return (__v4di)_mm256_sll_epi64((__m256i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_psrawi256(__v16hi __a, int __b) { return (__v16hi)_mm256_srai_epi16((__m256i)__a, __b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_psraw256(__v16hi __a, __v8hi __b) { return (__v16hi)_mm256_sra_epi16((__m256i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_psradi256(__v8si __a, int __b) { return (__v8si)_mm256_srai_epi32((__m256i)__a, __b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_psrad256(__v8si __a, __v4si __b) { return (__v8si)_mm256_sra_epi32((__m256i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_psrlwi256(__v16hi __a, int __b) { return (__v16hi)_mm256_srli_epi16((__m256i)__a, __b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_psrlw256(__v16hi __a, __v8hi __b) { return (__v16hi)_mm256_srl_epi16((__m256i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_psrldi256(__v8si __a, int __b) { return (__v8si)_mm256_srli_epi32((__m256i)__a, __b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_psrld256(__v8si __a, __v4si __b) { return (__v8si)_mm256_srl_epi32((__m256i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_psrlqi256(__v4di __a, int __b) { return (__v4di)_mm256_srli_epi64((__m256i)__a, __b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_psrlq256(__v4di __a, __v2di __b) { return (__v4di)_mm256_srl_epi64((__m256i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_psubsb256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_subs_epi8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_psubsw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_subs_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_psubusb256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_subs_epu8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_psubusw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_subs_epu16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_punpckhbw256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_unpackhi_epi8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_punpckhwd256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_unpackhi_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_punpckhdq256(__v8si __a, __v8si __b) { return (__v8si)_mm256_unpackhi_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_punpckhqdq256(__v4di __a, __v4di __b) { return (__v4di)_mm256_unpackhi_epi64((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_punpcklbw256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_unpacklo_epi8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_punpcklwd256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_unpacklo_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_punpckldq256(__v8si __a, __v8si __b) { return (__v8si)_mm256_unpacklo_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_punpcklqdq256(__v4di __a, __v4di __b) { return (__v4di)_mm256_unpacklo_epi64((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_movntdqa256(__v4di *__a) { return (__v4di)_mm256_stream_load_si256((__m256i const *)__a); }
__NPKCEE_AVX2 __v4sf __builtin_ia32_vbroadcastss_ps(__v4sf __a) { return (__v4sf)_mm_broadcastss_ps((__m128)__a); }
__NPKCEE_AVX2 __v8sf __builtin_ia32_vbroadcastss_ps256(__v4sf __a) { return (__v8sf)_mm256_broadcastss_ps((__m128)__a); }
__NPKCEE_AVX2 __v4df __builtin_ia32_vbroadcastsd_pd256(__v2df __a) { return (__v4df)_mm256_broadcastsd_pd((__m128d)__a); }
__NPKCEE_AVX2 __v4di __builtin_ia32_vbroadcastsi256(__v2di __a) { return (__v4di)_mm256_broadcastsi128_si256((__m128i)__a); }
#define __builtin_ia32_pblendd128(__a, __b, __c) ((__v4si)_mm_blend_epi32((__m128i)(__a), (__m128i)(__b), (__c)))
#define __builtin_ia32_pblendd256(__a, __b, __c) ((__v8si)_mm256_blend_epi32((__m256i)(__a), (__m256i)(__b), (__c)))
__NPKCEE_AVX2 __v32qi __builtin_ia32_pbroadcastb256(__v16qi __a) { return (__v32qi)_mm256_broadcastb_epi8((__m128i)__a); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pbroadcastw256(__v8hi __a) { return (__v16hi)_mm256_broadcastw_epi16((__m128i)__a); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pbroadcastd256(__v4si __a) { return (__v8si)_mm256_broadcastd_epi32((__m128i)__a); }
__NPKCEE_AVX2 __v4di __builtin_ia32_pbroadcastq256(__v2di __a) { return (__v4di)_mm256_broadcastq_epi64((__m128i)__a); }
__NPKCEE_AVX2 __v16qi __builtin_ia32_pbroadcastb128(__v16qi __a) { return (__v16qi)_mm_broadcastb_epi8((__m128i)__a); }
__NPKCEE_AVX2 __v8hi __builtin_ia32_pbroadcastw128(__v8hi __a) { return (__v8hi)_mm_broadcastw_epi16((__m128i)__a); }
__NPKCEE_AVX2 __v4si __builtin_ia32_pbroadcastd128(__v4si __a) { return (__v4si)_mm_broadcastd_epi32((__m128i)__a); }
__NPKCEE_AVX2 __v2di __builtin_ia32_pbroadcastq128(__v2di __a) { return (__v2di)_mm_broadcastq_epi64((__m128i)__a); }
__NPKCEE_AVX2 __v8si __builtin_ia32_permvarsi256(__v8si __a, __v8si __b) { return (__v8si)_mm256_permutevar8x32_epi32((__m256i)__a, (__m256i)__b); }
#define __builtin_ia32_permdf256(__a, __b) ((__v4df)_mm256_permute4x64_pd((__m256d)(__a), (__b)))
__NPKCEE_AVX2 __v8sf __builtin_ia32_permvarsf256(__v8sf __a, __v8si __b) { return (__v8sf)_mm256_permutevar8x32_ps((__m256)__a, (__m256i)__b); }
#define __builtin_ia32_permdi256(__a, __b) ((__v4di)_mm256_permute4x64_epi64((__m256i)(__a), (__b)))
#define __builtin_ia32_permti256(__a, __b, __c) ((__v4di)_mm256_permute2x128_si256((__m256i)(__a), (__m256i)(__b), (__c)))
#define __builtin_ia32_extract128i256(__a, __b) ((__v2di)_mm256_extracti128_si256((__m256i)(__a), (__b)))
#define __builtin_ia32_insert128i256(__a, __b, __c) ((__v4di)_mm256_inserti128_si256((__m256i)(__a), (__m128i)(__b), (__c)))
__NPKCEE_AVX2 __v8si __builtin_ia32_maskloadd256(const __v8si *__a, __v8si __b) { return (__v8si)_mm256_maskload_epi32((const int *)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_maskloadq256(const __v4di *__a, __v4di __b) { return (__v4di)_mm256_maskload_epi64((const long long *)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4si __builtin_ia32_maskloadd(const __v4si *__a, __v4si __b) { return (__v4si)_mm_maskload_epi32((const int *)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v2di __builtin_ia32_maskloadq(const __v2di *__a, __v2di __b) { return (__v2di)_mm_maskload_epi64((const long long *)__a, (__m128i)__b); }
__NPKCEE_AVX2 void __builtin_ia32_maskstored256(__v8si *__a, __v8si __b, __v8si __c) { _mm256_maskstore_epi32((int *)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_AVX2 void __builtin_ia32_maskstoreq256(__v4di *__a, __v4di __b, __v4di __c) { _mm256_maskstore_epi64((long long *)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_AVX2 void __builtin_ia32_maskstored(__v4si *__a, __v4si __b, __v4si __c) { _mm_maskstore_epi32((int *)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_AVX2 void __builtin_ia32_maskstoreq(__v2di *__a, __v2di __b, __v2di __c) { _mm_maskstore_epi64((long long *)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_AVX2 __v8si __builtin_ia32_psllv8si(__v8si __a, __v8si __b) { return (__v8si)_mm256_sllv_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4si __builtin_ia32_psllv4si(__v4si __a, __v4si __b) { return (__v4si)_mm_sllv_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_psllv4di(__v4di __a, __v4di __b) { return (__v4di)_mm256_sllv_epi64((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v2di __builtin_ia32_psllv2di(__v2di __a, __v2di __b) { return (__v2di)_mm_sllv_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_psrav8si(__v8si __a, __v8si __b) { return (__v8si)_mm256_srav_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4si __builtin_ia32_psrav4si(__v4si __a, __v4si __b) { return (__v4si)_mm_srav_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_psrlv8si(__v8si __a, __v8si __b) { return (__v8si)_mm256_srlv_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4si __builtin_ia32_psrlv4si(__v4si __a, __v4si __b) { return (__v4si)_mm_srlv_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_psrlv4di(__v4di __a, __v4di __b) { return (__v4di)_mm256_srlv_epi64((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v2di __builtin_ia32_psrlv2di(__v2di __a, __v2di __b) { return (__v2di)_mm_srlv_epi64((__m128i)__a, (__m128i)__b); }
#define __builtin_ia32_gathersiv2df(__a, __b, __c, __d, __e) ((__v2df)_mm_mask_i32gather_pd((__m128d)(__a), (const double *)(__b), (__m128i)(__c), (__m128d)(__d), (__e)))
#define __builtin_ia32_gathersiv4df(__a, __b, __c, __d, __e) ((__v4df)_mm256_mask_i32gather_pd((__m256d)(__a), (const double *)(__b), (__m128i)(__c), (__m256d)(__d), (__e)))
#define __builtin_ia32_gatherdiv2df(__a, __b, __c, __d, __e) ((__v2df)_mm_mask_i64gather_pd((__m128d)(__a), (const double *)(__b), (__m128i)(__c), (__m128d)(__d), (__e)))
#define __builtin_ia32_gatherdiv4df(__a, __b, __c, __d, __e) ((__v4df)_mm256_mask_i64gather_pd((__m256d)(__a), (const double *)(__b), (__m256i)(__c), (__m256d)(__d), (__e)))
#define __builtin_ia32_gathersiv4sf(__a, __b, __c, __d, __e) ((__v4sf)_mm_mask_i32gather_ps((__m128)(__a), (const float *)(__b), (__m128i)(__c), (__m128)(__d), (__e)))
#define __builtin_ia32_gathersiv8sf(__a, __b, __c, __d, __e) ((__v8sf)_mm256_mask_i32gather_ps((__m256)(__a), (const float *)(__b), (__m256i)(__c), (__m256)(__d), (__e)))
#define __builtin_ia32_gatherdiv4sf(__a, __b, __c, __d, __e) ((__v4sf)_mm_mask_i64gather_ps((__m128)(__a), (const float *)(__b), (__m128i)(__c), (__m128)(__d), (__e)))
#define __builtin_ia32_gatherdiv4sf256(__a, __b, __c, __d, __e) ((__v4sf)_mm256_mask_i64gather_ps((__m128)(__a), (const float *)(__b), (__m256i)(__c), (__m128)(__d), (__e)))
#define __builtin_ia32_gathersiv2di(__a, __b, __c, __d, __e) ((__v2di)_mm_mask_i32gather_epi64((__m128i)(__a), (long long int const *)(__b), (__m128i)(__c), (__m128i)(__d), (__e)))
#define __builtin_ia32_gathersiv4di(__a, __b, __c, __d, __e) ((__v4di)_mm256_mask_i32gather_epi64((__m256i)(__a), (long long int const *)(__b), (__m128i)(__c), (__m256i)(__d), (__e)))
#define __builtin_ia32_gatherdiv2di(__a, __b, __c, __d, __e) ((__v2di)_mm_mask_i64gather_epi64((__m128i)(__a), (long long int const *)(__b), (__m128i)(__c), (__m128i)(__d), (__e)))
#define __builtin_ia32_gatherdiv4di(__a, __b, __c, __d, __e) ((__v4di)_mm256_mask_i64gather_epi64((__m256i)(__a), (long long int const *)(__b), (__m256i)(__c), (__m256i)(__d), (__e)))
#define __builtin_ia32_gathersiv4si(__a, __b, __c, __d, __e) ((__v4si)_mm_mask_i32gather_epi32((__m128i)(__a), (const int *)(__b), (__m128i)(__c), (__m128i)(__d), (__e)))
#define __builtin_ia32_gathersiv8si(__a, __b, __c, __d, __e) ((__v8si)_mm256_mask_i32gather_epi32((__m256i)(__a), (const int *)(__b), (__m256i)(__c), (__m256i)(__d), (__e)))
#define __builtin_ia32_gatherdiv4si(__a, __b, __c, __d, __e) ((__v4si)_mm_mask_i64gather_epi32((__m128i)(__a), (const int *)(__b), (__m128i)(__c), (__m128i)(__d), (__e)))
#define __builtin_ia32_gatherdiv4si256(__a, __b, __c, __d, __e) ((__v4si)_mm256_mask_i64gather_epi32((__m128i)(__a), (const int *)(__b), (__m256i)(__c), (__m128i)(__d), (__e)))

// --- single bits, and numbers -------------------------------------------------------------------------------------
__NPKCEE_SSE unsigned short __builtin_ia32_tzcnt_u16(unsigned short __a) { return __tzcnt_u16(__a); }
__NPKCEE_SSE unsigned __builtin_ia32_bextr_u32(unsigned __a, unsigned __b) { return __bextr_u32(__a, __b); }
__NPKCEE_SSE unsigned __builtin_ia32_tzcnt_u32(unsigned __a) { return __tzcnt_u32(__a); }
__NPKCEE_SSE unsigned long long __builtin_ia32_bextr_u64(unsigned long long __a, unsigned long long __b) { return __bextr_u64(__a, __b); }
__NPKCEE_SSE unsigned long long __builtin_ia32_tzcnt_u64(unsigned long long __a) { return __tzcnt_u64(__a); }
__NPKCEE_SSE unsigned __builtin_ia32_bzhi_si(unsigned __a, unsigned __b) { return _bzhi_u32(__a, __b); }
__NPKCEE_SSE unsigned __builtin_ia32_pdep_si(unsigned __a, unsigned __b) { return _pdep_u32(__a, __b); }
__NPKCEE_SSE unsigned __builtin_ia32_pext_si(unsigned __a, unsigned __b) { return _pext_u32(__a, __b); }
__NPKCEE_SSE unsigned long long __builtin_ia32_bzhi_di(unsigned long long __a, unsigned long long __b) { return _bzhi_u64(__a, __b); }
__NPKCEE_SSE unsigned long long __builtin_ia32_pdep_di(unsigned long long __a, unsigned long long __b) { return _pdep_u64(__a, __b); }
__NPKCEE_SSE unsigned long long __builtin_ia32_pext_di(unsigned long long __a, unsigned long long __b) { return _pext_u64(__a, __b); }
__NPKCEE_SSE unsigned short __builtin_ia32_lzcnt_u16(unsigned short __a) { return __lzcnt16(__a); }
__NPKCEE_SSE unsigned __builtin_ia32_lzcnt_u32(unsigned __a) { return __lzcnt32(__a); }
__NPKCEE_SSE unsigned long long __builtin_ia32_lzcnt_u64(unsigned long long __a) { return __lzcnt64(__a); }
__NPKCEE_SSE int __builtin_ia32_bsrsi(int __a) { return __bsrd(__a); }
__NPKCEE_SYSTEM unsigned long long __builtin_ia32_rdpmc(int __a) { return __rdpmc(__a); }
__NPKCEE_SSE unsigned long long __builtin_ia32_rdtscp(unsigned *__a) { return __rdtscp(__a); }
__NPKCEE_SSE unsigned char __builtin_ia32_rolqi(unsigned char __a, int __b) { return __rolb(__a, __b); }
__NPKCEE_SSE unsigned short __builtin_ia32_rolhi(unsigned short __a, int __b) { return __rolw(__a, __b); }
__NPKCEE_SSE unsigned char __builtin_ia32_rorqi(unsigned char __a, int __b) { return __rorb(__a, __b); }
__NPKCEE_SSE unsigned short __builtin_ia32_rorhi(unsigned short __a, int __b) { return __rorw(__a, __b); }
__NPKCEE_SSE long long __builtin_ia32_bsrdi(long long __a) { return __bsrq(__a); }
__NPKCEE_SYSTEM unsigned long long __builtin_ia32_readeflags_u64(void) { return __readeflags(); }
__NPKCEE_SYSTEM void __builtin_ia32_writeeflags_u64(unsigned long long __a) { __writeeflags(__a); }
__NPKCEE_SSE unsigned char __builtin_ia32_sbb_u32(unsigned char __a, unsigned __b, unsigned __c, unsigned *__d) { return _subborrow_u32(__a, __b, __c, __d); }
__NPKCEE_SSE unsigned char __builtin_ia32_addcarryx_u32(unsigned char __a, unsigned __b, unsigned __c, unsigned *__d) { return _addcarry_u32(__a, __b, __c, __d); }
__NPKCEE_SSE unsigned char __builtin_ia32_sbb_u64(unsigned char __a, unsigned long long __b, unsigned long long __c, unsigned long long *__d) { return _subborrow_u64(__a, __b, __c, __d); }
__NPKCEE_SSE unsigned char __builtin_ia32_addcarryx_u64(unsigned char __a, unsigned long long __b, unsigned long long __c, unsigned long long *__d) { return _addcarry_u64(__a, __b, __c, __d); }
__NPKCEE_SSE int __builtin_ia32_rdseed_hi_step(unsigned short *__a) { return _rdseed16_step((unsigned short *)__a); }
__NPKCEE_SSE int __builtin_ia32_rdseed_si_step(unsigned *__a) { return _rdseed32_step(__a); }
__NPKCEE_SSE int __builtin_ia32_rdseed_di_step(unsigned long long *__a) { return _rdseed64_step((unsigned long long *)__a); }
__NPKCEE_SYSTEM void __builtin_ia32_wbinvd(void) { _wbinvd(); }
__NPKCEE_SSE int __builtin_ia32_rdrand16_step(unsigned short *__a) { return _rdrand16_step((unsigned short *)__a); }
__NPKCEE_SSE int __builtin_ia32_rdrand32_step(unsigned *__a) { return _rdrand32_step(__a); }
__NPKCEE_SYSTEM unsigned __builtin_ia32_rdpid(void) { return _rdpid_u32(); }
__NPKCEE_SYSTEM unsigned __builtin_ia32_rdfsbase32(void) { return _readfsbase_u32(); }
__NPKCEE_SYSTEM unsigned long long __builtin_ia32_rdfsbase64(void) { return _readfsbase_u64(); }
__NPKCEE_SYSTEM unsigned __builtin_ia32_rdgsbase32(void) { return _readgsbase_u32(); }
__NPKCEE_SYSTEM unsigned long long __builtin_ia32_rdgsbase64(void) { return _readgsbase_u64(); }
__NPKCEE_SYSTEM void __builtin_ia32_wrfsbase32(unsigned __a) { _writefsbase_u32(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_wrfsbase64(unsigned long long __a) { _writefsbase_u64(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_wrgsbase32(unsigned __a) { _writegsbase_u32(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_wrgsbase64(unsigned long long __a) { _writegsbase_u64(__a); }
__NPKCEE_SSE int __builtin_ia32_rdrand64_step(unsigned long long *__a) { return _rdrand64_step((unsigned long long *)__a); }
__NPKCEE_SYSTEM void __builtin_ia32_ptwrite64(unsigned long long __a) { _ptwrite64(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_ptwrite32(unsigned __a) { _ptwrite32(__a); }
#define __builtin_ia32_bextri_u32(__a, __b) ((unsigned)__bextri_u32((__a), (__b)))
#define __builtin_ia32_bextri_u64(__a, __b) ((unsigned long long)__bextri_u64((__a), (__b)))

// --- hashes, ciphers and sums of products -------------------------------------------------------------------------
__NPKCEE_SHA __v4si __builtin_ia32_sha1msg1(__v4si __a, __v4si __b) { return (__v4si)_mm_sha1msg1_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SHA __v4si __builtin_ia32_sha1msg2(__v4si __a, __v4si __b) { return (__v4si)_mm_sha1msg2_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SHA __v4si __builtin_ia32_sha1nexte(__v4si __a, __v4si __b) { return (__v4si)_mm_sha1nexte_epu32((__m128i)__a, (__m128i)__b); }
#define __builtin_ia32_sha1rnds4(__a, __b, __c) ((__v4si)_mm_sha1rnds4_epu32((__m128i)(__a), (__m128i)(__b), (__c)))
__NPKCEE_SHA __v4si __builtin_ia32_sha256msg1(__v4si __a, __v4si __b) { return (__v4si)_mm_sha256msg1_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SHA __v4si __builtin_ia32_sha256msg2(__v4si __a, __v4si __b) { return (__v4si)_mm_sha256msg2_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SHA __v4si __builtin_ia32_sha256rnds2(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_sha256rnds2_epu32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FIELD __v16qi __builtin_ia32_vgf2p8mulb_v16qi(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_gf2p8mul_epi8((__m128i)__a, (__m128i)__b); }
#define __builtin_ia32_vgf2p8affineinvqb_v16qi(__a, __b, __c) ((__v16qi)_mm_gf2p8affineinv_epi64_epi8((__m128i)(__a), (__m128i)(__b), (__c)))
#define __builtin_ia32_vgf2p8affineqb_v16qi(__a, __b, __c) ((__v16qi)_mm_gf2p8affine_epi64_epi8((__m128i)(__a), (__m128i)(__b), (__c)))
__NPKCEE_FIELD2 __v32qi __builtin_ia32_vgf2p8mulb_v32qi(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_gf2p8mul_epi8((__m256i)__a, (__m256i)__b); }
#define __builtin_ia32_vgf2p8affineinvqb_v32qi(__a, __b, __c) ((__v32qi)_mm256_gf2p8affineinv_epi64_epi8((__m256i)(__a), (__m256i)(__b), (__c)))
#define __builtin_ia32_vgf2p8affineqb_v32qi(__a, __b, __c) ((__v32qi)_mm256_gf2p8affine_epi64_epi8((__m256i)(__a), (__m256i)(__b), (__c)))
__NPKCEE_VAES __v32qi __builtin_ia32_vaesdec_v32qi(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_aesdec_epi128((__m256i)__a, (__m256i)__b); }
__NPKCEE_VAES __v32qi __builtin_ia32_vaesdeclast_v32qi(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_aesdeclast_epi128((__m256i)__a, (__m256i)__b); }
__NPKCEE_VAES __v32qi __builtin_ia32_vaesenc_v32qi(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_aesenc_epi128((__m256i)__a, (__m256i)__b); }
__NPKCEE_VAES __v32qi __builtin_ia32_vaesenclast_v32qi(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_aesenclast_epi128((__m256i)__a, (__m256i)__b); }
__NPKCEE_VAES5 __v64qi __builtin_ia32_vaesdec_v64qi(__v64qi __a, __v64qi __b) { return (__v64qi)_mm512_aesdec_epi128((__m512i)__a, (__m512i)__b); }
__NPKCEE_VAES5 __v64qi __builtin_ia32_vaesdeclast_v64qi(__v64qi __a, __v64qi __b) { return (__v64qi)_mm512_aesdeclast_epi128((__m512i)__a, (__m512i)__b); }
__NPKCEE_VAES5 __v64qi __builtin_ia32_vaesenc_v64qi(__v64qi __a, __v64qi __b) { return (__v64qi)_mm512_aesenc_epi128((__m512i)__a, (__m512i)__b); }
__NPKCEE_VAES5 __v64qi __builtin_ia32_vaesenclast_v64qi(__v64qi __a, __v64qi __b) { return (__v64qi)_mm512_aesenclast_epi128((__m512i)__a, (__m512i)__b); }
#define __builtin_ia32_vpclmulqdq_v4di(__a, __b, __c) ((__v4di)_mm256_clmulepi64_epi128((__m256i)(__a), (__m256i)(__b), (__c)))
__NPKCEE_NNI __v8si __builtin_ia32_vpdpbusd_v8si(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpbusd_avx_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI __v4si __builtin_ia32_vpdpbusd_v4si(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpbusd_avx_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI __v8si __builtin_ia32_vpdpbusds_v8si(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpbusds_avx_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI __v4si __builtin_ia32_vpdpbusds_v4si(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpbusds_avx_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI __v8si __builtin_ia32_vpdpwssd_v8si(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpwssd_avx_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI __v4si __builtin_ia32_vpdpwssd_v4si(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpwssd_avx_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI __v8si __builtin_ia32_vpdpwssds_v8si(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpwssds_avx_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI __v4si __builtin_ia32_vpdpwssds_v4si(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpwssds_avx_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA52 __v2di __builtin_ia32_vpmadd52luq128(__v2di __a, __v2di __b, __v2di __c) { return (__v2di)_mm_madd52lo_avx_epu64((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA52 __v2di __builtin_ia32_vpmadd52huq128(__v2di __a, __v2di __b, __v2di __c) { return (__v2di)_mm_madd52hi_avx_epu64((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA52 __v4di __builtin_ia32_vpmadd52luq256(__v4di __a, __v4di __b, __v4di __c) { return (__v4di)_mm256_madd52lo_avx_epu64((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_FMA52 __v4di __builtin_ia32_vpmadd52huq256(__v4di __a, __v4di __b, __v4di __c) { return (__v4di)_mm256_madd52hi_avx_epu64((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI8 __v4si __builtin_ia32_vpdpbssd128(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpbssd_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI8 __v4si __builtin_ia32_vpdpbssds128(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpbssds_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI8 __v4si __builtin_ia32_vpdpbsud128(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpbsud_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI8 __v4si __builtin_ia32_vpdpbsuds128(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpbsuds_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI8 __v4si __builtin_ia32_vpdpbuud128(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpbuud_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI8 __v4si __builtin_ia32_vpdpbuuds128(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpbuuds_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI8 __v8si __builtin_ia32_vpdpbssd256(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpbssd_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI8 __v8si __builtin_ia32_vpdpbssds256(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpbssds_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI8 __v8si __builtin_ia32_vpdpbsud256(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpbsud_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI8 __v8si __builtin_ia32_vpdpbsuds256(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpbsuds_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI8 __v8si __builtin_ia32_vpdpbuud256(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpbuud_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI8 __v8si __builtin_ia32_vpdpbuuds256(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpbuuds_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI16 __v4si __builtin_ia32_vpdpwsud128(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpwsud_avx_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI16 __v4si __builtin_ia32_vpdpwsuds128(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpwsuds_avx_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI16 __v4si __builtin_ia32_vpdpwusd128(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpwusd_avx_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI16 __v4si __builtin_ia32_vpdpwusds128(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpwusds_avx_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI16 __v4si __builtin_ia32_vpdpwuud128(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpwuud_avx_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI16 __v4si __builtin_ia32_vpdpwuuds128(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_dpwuuds_avx_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_NNI16 __v8si __builtin_ia32_vpdpwsud256(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpwsud_avx_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI16 __v8si __builtin_ia32_vpdpwsuds256(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpwsuds_avx_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI16 __v8si __builtin_ia32_vpdpwusd256(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpwusd_avx_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI16 __v8si __builtin_ia32_vpdpwusds256(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpwusds_avx_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI16 __v8si __builtin_ia32_vpdpwuud256(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpwuud_avx_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NNI16 __v8si __builtin_ia32_vpdpwuuds256(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_dpwuuds_avx_epi32((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_NE __v4sf __builtin_ia32_vbcstnebf162ps128(const __bf16 *__a) { return (__v4sf)_mm_bcstnebf16_ps((const void *)__a); }
__NPKCEE_NE __v8sf __builtin_ia32_vbcstnebf162ps256(const __bf16 *__a) { return (__v8sf)_mm256_bcstnebf16_ps((const void *)__a); }
__NPKCEE_NE __v4sf __builtin_ia32_vbcstnesh2ps128(const _Float16 *__a) { return (__v4sf)_mm_bcstnesh_ps((const void *)__a); }
__NPKCEE_NE __v8sf __builtin_ia32_vbcstnesh2ps256(const _Float16 *__a) { return (__v8sf)_mm256_bcstnesh_ps((const void *)__a); }
__NPKCEE_NE __v4sf __builtin_ia32_vcvtneebf162ps128(const __v8bf *__a) { return (__v4sf)_mm_cvtneebf16_ps((const __m128bh *)__a); }
__NPKCEE_NE __v8sf __builtin_ia32_vcvtneebf162ps256(const __v16bf *__a) { return (__v8sf)_mm256_cvtneebf16_ps((const __m256bh *)__a); }
__NPKCEE_NE __v4sf __builtin_ia32_vcvtneeph2ps128(const __v8hf *__a) { return (__v4sf)_mm_cvtneeph_ps((const __m128h *)__a); }
__NPKCEE_NE __v8sf __builtin_ia32_vcvtneeph2ps256(const __v16hf *__a) { return (__v8sf)_mm256_cvtneeph_ps((const __m256h *)__a); }
__NPKCEE_NE __v4sf __builtin_ia32_vcvtneobf162ps128(const __v8bf *__a) { return (__v4sf)_mm_cvtneobf16_ps((const __m128bh *)__a); }
__NPKCEE_NE __v8sf __builtin_ia32_vcvtneobf162ps256(const __v16bf *__a) { return (__v8sf)_mm256_cvtneobf16_ps((const __m256bh *)__a); }
__NPKCEE_NE __v4sf __builtin_ia32_vcvtneoph2ps128(const __v8hf *__a) { return (__v4sf)_mm_cvtneoph_ps((const __m128h *)__a); }
__NPKCEE_NE __v8sf __builtin_ia32_vcvtneoph2ps256(const __v16hf *__a) { return (__v8sf)_mm256_cvtneoph_ps((const __m256h *)__a); }
__NPKCEE_NE __v8bf __builtin_ia32_cvtneps2bf16_v4sf(__v4sf __a) { return (__v8bf)_mm_cvtneps_avx_pbh((__m128)__a); }
__NPKCEE_NE __v8bf __builtin_ia32_cvtneps2bf16_v8sf(__v8sf __a) { return (__v8bf)_mm256_cvtneps_avx_pbh((__m256)__a); }
__NPKCEE_LAST __v4di __builtin_ia32_vsha512msg1(__v4di __a, __v2di __b) { return (__v4di)_mm256_sha512msg1_epi64((__m256i)__a, (__m128i)__b); }
__NPKCEE_LAST __v4di __builtin_ia32_vsha512msg2(__v4di __a, __v4di __b) { return (__v4di)_mm256_sha512msg2_epi64((__m256i)__a, (__m256i)__b); }
__NPKCEE_LAST __v4di __builtin_ia32_vsha512rnds2(__v4di __a, __v4di __b, __v2di __c) { return (__v4di)_mm256_sha512rnds2_epi64((__m256i)__a, (__m256i)__b, (__m128i)__c); }
__NPKCEE_LAST __v4si __builtin_ia32_vsm3msg1(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_sm3msg1_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_LAST __v4si __builtin_ia32_vsm3msg2(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_sm3msg2_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
#define __builtin_ia32_vsm3rnds2(__a, __b, __c, __d) ((__v4si)_mm_sm3rnds2_epi32((__m128i)(__a), (__m128i)(__b), (__m128i)(__c), (__d)))
__NPKCEE_LAST __v4si __builtin_ia32_vsm4key4128(__v4si __a, __v4si __b) { return (__v4si)_mm_sm4key4_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_LAST __v8si __builtin_ia32_vsm4key4256(__v8si __a, __v8si __b) { return (__v8si)_mm256_sm4key4_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_LAST __v4si __builtin_ia32_vsm4rnds4128(__v4si __a, __v4si __b) { return (__v4si)_mm_sm4rnds4_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_LAST __v8si __builtin_ia32_vsm4rnds4256(__v8si __a, __v8si __b) { return (__v8si)_mm256_sm4rnds4_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_SYSTEM void __builtin_ia32_loadiwkey(__v2di __a, __v2di __b, __v2di __c, unsigned __d) { _mm_loadiwkey(__d, (__m128i)__c, (__m128i)__a, (__m128i)__b); }
__NPKCEE_SYSTEM unsigned __builtin_ia32_encodekey128_u32(unsigned __a, __v2di __b, void *__c) { return _mm_encodekey128_u32(__a, (__m128i)__b, (void *)__c); }
__NPKCEE_SYSTEM unsigned __builtin_ia32_encodekey256_u32(unsigned __a, __v2di __b, __v2di __c, void *__d) { return _mm_encodekey256_u32(__a, (__m128i)__b, (__m128i)__c, (void *)__d); }
__NPKCEE_SYSTEM unsigned char __builtin_ia32_aesdec128kl_u8(__v2di *__a, __v2di __b, const void *__c) { return _mm_aesdec128kl_u8((__m128i *)__a, (__m128i)__b, (const void *)__c); }
__NPKCEE_SYSTEM unsigned char __builtin_ia32_aesdec256kl_u8(__v2di *__a, __v2di __b, const void *__c) { return _mm_aesdec256kl_u8((__m128i *)__a, (__m128i)__b, (const void *)__c); }
__NPKCEE_SYSTEM unsigned char __builtin_ia32_aesenc128kl_u8(__v2di *__a, __v2di __b, const void *__c) { return _mm_aesenc128kl_u8((__m128i *)__a, (__m128i)__b, (const void *)__c); }
__NPKCEE_SYSTEM unsigned char __builtin_ia32_aesenc256kl_u8(__v2di *__a, __v2di __b, const void *__c) { return _mm_aesenc256kl_u8((__m128i *)__a, (__m128i)__b, (const void *)__c); }
__NPKCEE_SYSTEM unsigned char __builtin_ia32_aesdecwide128kl_u8(__v2di *__a, const __v2di *__b, const void *__c) { return _mm_aesdecwide128kl_u8((__m128i *)__a, (const __m128i *)__b, (const void *)__c); }
__NPKCEE_SYSTEM unsigned char __builtin_ia32_aesdecwide256kl_u8(__v2di *__a, const __v2di *__b, const void *__c) { return _mm_aesdecwide256kl_u8((__m128i *)__a, (const __m128i *)__b, (const void *)__c); }
__NPKCEE_SYSTEM unsigned char __builtin_ia32_aesencwide128kl_u8(__v2di *__a, const __v2di *__b, const void *__c) { return _mm_aesencwide128kl_u8((__m128i *)__a, (const __m128i *)__b, (const void *)__c); }
__NPKCEE_SYSTEM unsigned char __builtin_ia32_aesencwide256kl_u8(__v2di *__a, const __v2di *__b, const void *__c) { return _mm_aesencwide256kl_u8((__m128i *)__a, (const __m128i *)__b, (const void *)__c); }

// --- AMD's --------------------------------------------------------------------------------------------------------
__NPKCEE_FMA4 __v4sf __builtin_ia32_vfmaddss(__v4sf __a, __v4sf __b, __v4sf __c) { return (__v4sf)_mm_macc_ss((__m128)__a, (__m128)__b, (__m128)__c); }
__NPKCEE_FMA4 __v2df __builtin_ia32_vfmaddsd(__v2df __a, __v2df __b, __v2df __c) { return (__v2df)_mm_macc_sd((__m128d)__a, (__m128d)__b, (__m128d)__c); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpmacssww(__v8hi __a, __v8hi __b, __v8hi __c) { return (__v8hi)_mm_maccs_epi16((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpmacsww(__v8hi __a, __v8hi __b, __v8hi __c) { return (__v8hi)_mm_macc_epi16((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpmacsswd(__v8hi __a, __v8hi __b, __v4si __c) { return (__v8hi)_mm_maccsd_epi16((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpmacswd(__v8hi __a, __v8hi __b, __v4si __c) { return (__v8hi)_mm_maccd_epi16((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpmacssdd(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_maccs_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpmacsdd(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_macc_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpmacssdql(__v4si __a, __v4si __b, __v2di __c) { return (__v4si)_mm_maccslo_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpmacsdql(__v4si __a, __v4si __b, __v2di __c) { return (__v4si)_mm_macclo_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpmacssdqh(__v4si __a, __v4si __b, __v2di __c) { return (__v4si)_mm_maccshi_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpmacsdqh(__v4si __a, __v4si __b, __v2di __c) { return (__v4si)_mm_macchi_epi32((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpmadcsswd(__v8hi __a, __v8hi __b, __v4si __c) { return (__v8hi)_mm_maddsd_epi16((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpmadcswd(__v8hi __a, __v8hi __b, __v4si __c) { return (__v8hi)_mm_maddd_epi16((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vphaddbw(__v16qi __a) { return (__v8hi)_mm_haddw_epi8((__m128i)__a); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vphaddbd(__v16qi __a) { return (__v4si)_mm_haddd_epi8((__m128i)__a); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vphaddbq(__v16qi __a) { return (__v2di)_mm_haddq_epi8((__m128i)__a); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vphaddwd(__v8hi __a) { return (__v4si)_mm_haddd_epi16((__m128i)__a); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vphaddwq(__v8hi __a) { return (__v2di)_mm_haddq_epi16((__m128i)__a); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vphadddq(__v4si __a) { return (__v2di)_mm_haddq_epi32((__m128i)__a); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vphaddubw(__v16qi __a) { return (__v8hi)_mm_haddw_epu8((__m128i)__a); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vphaddubd(__v16qi __a) { return (__v4si)_mm_haddd_epu8((__m128i)__a); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vphaddubq(__v16qi __a) { return (__v2di)_mm_haddq_epu8((__m128i)__a); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vphadduwd(__v8hi __a) { return (__v4si)_mm_haddd_epu16((__m128i)__a); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vphadduwq(__v8hi __a) { return (__v2di)_mm_haddq_epu16((__m128i)__a); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vphaddudq(__v4si __a) { return (__v2di)_mm_haddq_epu32((__m128i)__a); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vphsubbw(__v16qi __a) { return (__v8hi)_mm_hsubw_epi8((__m128i)__a); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vphsubwd(__v8hi __a) { return (__v4si)_mm_hsubd_epi16((__m128i)__a); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vphsubdq(__v4si __a) { return (__v2di)_mm_hsubq_epi32((__m128i)__a); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcmov(__v2di __a, __v2di __b, __v2di __c) { return (__v2di)_mm_cmov_si128((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v4di __builtin_ia32_vpcmov256(__v4di __a, __v4di __b, __v4di __c) { return (__v4di)_mm256_cmov_si256((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpperm(__v16qi __a, __v16qi __b, __v16qi __c) { return (__v16qi)_mm_perm_epi8((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vprotb(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_rot_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vprotw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_rot_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vprotd(__v4si __a, __v4si __b) { return (__v4si)_mm_rot_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vprotq(__v2di __a, __v2di __b) { return (__v2di)_mm_rot_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vprotbi(__v16qi __a, int __b) { return (__v16qi)_mm_roti_epi8((__m128i)__a, __b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vprotwi(__v8hi __a, int __b) { return (__v8hi)_mm_roti_epi16((__m128i)__a, __b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vprotdi(__v4si __a, int __b) { return (__v4si)_mm_roti_epi32((__m128i)__a, __b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vprotqi(__v2di __a, int __b) { return (__v2di)_mm_roti_epi64((__m128i)__a, __b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpshlb(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_shl_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpshlw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_shl_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpshld(__v4si __a, __v4si __b) { return (__v4si)_mm_shl_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpshlq(__v2di __a, __v2di __b) { return (__v2di)_mm_shl_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpshab(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_sha_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpshaw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_sha_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpshad(__v4si __a, __v4si __b) { return (__v4si)_mm_sha_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpshaq(__v2di __a, __v2di __b) { return (__v2di)_mm_sha_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomltub(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comlt_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomleub(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comle_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomgtub(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comgt_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomgeub(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comge_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomequb(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comeq_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomnequb(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comneq_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomfalseub(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comfalse_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomtrueub(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comtrue_epu8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomltuw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comlt_epu16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomleuw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comle_epu16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomgtuw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comgt_epu16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomgeuw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comge_epu16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomequw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comeq_epu16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomnequw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comneq_epu16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomfalseuw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comfalse_epu16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomtrueuw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comtrue_epu16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomltud(__v4si __a, __v4si __b) { return (__v4si)_mm_comlt_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomleud(__v4si __a, __v4si __b) { return (__v4si)_mm_comle_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomgtud(__v4si __a, __v4si __b) { return (__v4si)_mm_comgt_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomgeud(__v4si __a, __v4si __b) { return (__v4si)_mm_comge_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomequd(__v4si __a, __v4si __b) { return (__v4si)_mm_comeq_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomnequd(__v4si __a, __v4si __b) { return (__v4si)_mm_comneq_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomfalseud(__v4si __a, __v4si __b) { return (__v4si)_mm_comfalse_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomtrueud(__v4si __a, __v4si __b) { return (__v4si)_mm_comtrue_epu32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomltuq(__v2di __a, __v2di __b) { return (__v2di)_mm_comlt_epu64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomleuq(__v2di __a, __v2di __b) { return (__v2di)_mm_comle_epu64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomgtuq(__v2di __a, __v2di __b) { return (__v2di)_mm_comgt_epu64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomgeuq(__v2di __a, __v2di __b) { return (__v2di)_mm_comge_epu64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomequq(__v2di __a, __v2di __b) { return (__v2di)_mm_comeq_epu64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomnequq(__v2di __a, __v2di __b) { return (__v2di)_mm_comneq_epu64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomfalseuq(__v2di __a, __v2di __b) { return (__v2di)_mm_comfalse_epu64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomtrueuq(__v2di __a, __v2di __b) { return (__v2di)_mm_comtrue_epu64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomltb(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comlt_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomleb(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comle_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomgtb(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comgt_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomgeb(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comge_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomeqb(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comeq_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomneqb(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comneq_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomfalseb(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comfalse_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v16qi __builtin_ia32_vpcomtrueb(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_comtrue_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomltw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comlt_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomlew(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comle_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomgtw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comgt_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomgew(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comge_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomeqw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comeq_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomneqw(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comneq_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomfalsew(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comfalse_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v8hi __builtin_ia32_vpcomtruew(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_comtrue_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomltd(__v4si __a, __v4si __b) { return (__v4si)_mm_comlt_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomled(__v4si __a, __v4si __b) { return (__v4si)_mm_comle_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomgtd(__v4si __a, __v4si __b) { return (__v4si)_mm_comgt_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomged(__v4si __a, __v4si __b) { return (__v4si)_mm_comge_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomeqd(__v4si __a, __v4si __b) { return (__v4si)_mm_comeq_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomneqd(__v4si __a, __v4si __b) { return (__v4si)_mm_comneq_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomfalsed(__v4si __a, __v4si __b) { return (__v4si)_mm_comfalse_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4si __builtin_ia32_vpcomtrued(__v4si __a, __v4si __b) { return (__v4si)_mm_comtrue_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomltq(__v2di __a, __v2di __b) { return (__v2di)_mm_comlt_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomleq(__v2di __a, __v2di __b) { return (__v2di)_mm_comle_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomgtq(__v2di __a, __v2di __b) { return (__v2di)_mm_comgt_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomgeq(__v2di __a, __v2di __b) { return (__v2di)_mm_comge_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomeqq(__v2di __a, __v2di __b) { return (__v2di)_mm_comeq_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomneqq(__v2di __a, __v2di __b) { return (__v2di)_mm_comneq_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomfalseq(__v2di __a, __v2di __b) { return (__v2di)_mm_comfalse_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v2di __builtin_ia32_vpcomtrueq(__v2di __a, __v2di __b) { return (__v2di)_mm_comtrue_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_FMA4 __v4sf __builtin_ia32_vfrczps(__v4sf __a) { return (__v4sf)_mm_frcz_ps((__m128)__a); }
__NPKCEE_FMA4 __v2df __builtin_ia32_vfrczpd(__v2df __a) { return (__v2df)_mm_frcz_pd((__m128d)__a); }
__NPKCEE_FMA4 __v8sf __builtin_ia32_vfrczps256(__v8sf __a) { return (__v8sf)_mm256_frcz_ps((__m256)__a); }
__NPKCEE_FMA4 __v4df __builtin_ia32_vfrczpd256(__v4df __a) { return (__v4df)_mm256_frcz_pd((__m256d)__a); }
#define __builtin_ia32_vpermil2pd(__a, __b, __c, __d) ((__v2df)_mm_permute2_pd((__m128d)(__a), (__m128d)(__b), (__m128i)(__c), (__d)))
#define __builtin_ia32_vpermil2pd256(__a, __b, __c, __d) ((__v4df)_mm256_permute2_pd((__m256d)(__a), (__m256d)(__b), (__m256i)(__c), (__d)))
#define __builtin_ia32_vpermil2ps(__a, __b, __c, __d) ((__v4sf)_mm_permute2_ps((__m128)(__a), (__m128)(__b), (__m128i)(__c), (__d)))
#define __builtin_ia32_vpermil2ps256(__a, __b, __c, __d) ((__v8sf)_mm256_permute2_ps((__m256)(__a), (__m256)(__b), (__m256i)(__c), (__d)))
__NPKCEE_AMD void __builtin_ia32_llwpcb(void *__a) { __llwpcb(__a); }
__NPKCEE_AMD void *__builtin_ia32_slwpcb(void) { return __slwpcb(); }
#define __builtin_ia32_lwpval32(__a, __b, __c) (__lwpval32((__a), (__b), (__c)))
#define __builtin_ia32_lwpval64(__a, __b, __c) (__lwpval64((__a), (__b), (__c)))
#define __builtin_ia32_lwpins32(__a, __b, __c) ((unsigned char)__lwpins32((__a), (__b), (__c)))
#define __builtin_ia32_lwpins64(__a, __b, __c) ((unsigned char)__lwpins64((__a), (__b), (__c)))
__NPKCEE_AMD void __builtin_ia32_femms(void) { _m_femms(); }
__NPKCEE_AMD __v8qi __builtin_ia32_pavgusb(__v8qi __a, __v8qi __b) { return (__v8qi)_m_pavgusb((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2si __builtin_ia32_pf2id(__v2sf __a) { return (__v2si)_m_pf2id((__m64)__a); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfacc(__v2sf __a, __v2sf __b) { return (__v2sf)_m_pfacc((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfadd(__v2sf __a, __v2sf __b) { return (__v2sf)_m_pfadd((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2si __builtin_ia32_pfcmpeq(__v2sf __a, __v2sf __b) { return (__v2si)_m_pfcmpeq((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2si __builtin_ia32_pfcmpge(__v2sf __a, __v2sf __b) { return (__v2si)_m_pfcmpge((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2si __builtin_ia32_pfcmpgt(__v2sf __a, __v2sf __b) { return (__v2si)_m_pfcmpgt((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfmax(__v2sf __a, __v2sf __b) { return (__v2sf)_m_pfmax((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfmin(__v2sf __a, __v2sf __b) { return (__v2sf)_m_pfmin((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfmul(__v2sf __a, __v2sf __b) { return (__v2sf)_m_pfmul((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfrcp(__v2sf __a) { return (__v2sf)_m_pfrcp((__m64)__a); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfrcpit1(__v2sf __a, __v2sf __b) { return (__v2sf)_m_pfrcpit1((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfrcpit2(__v2sf __a, __v2sf __b) { return (__v2sf)_m_pfrcpit2((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfrsqrt(__v2sf __a) { return (__v2sf)_m_pfrsqrt((__m64)__a); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfrsqit1(__v2sf __a, __v2sf __b) { return (__v2sf)_m_pfrsqit1((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfsub(__v2sf __a, __v2sf __b) { return (__v2sf)_m_pfsub((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfsubr(__v2sf __a, __v2sf __b) { return (__v2sf)_m_pfsubr((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2sf __builtin_ia32_pi2fd(__v2si __a) { return (__v2sf)_m_pi2fd((__m64)__a); }
__NPKCEE_AMD __v4hi __builtin_ia32_pmulhrw(__v4hi __a, __v4hi __b) { return (__v4hi)_m_pmulhrw((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2si __builtin_ia32_pf2iw(__v2sf __a) { return (__v2si)_m_pf2iw((__m64)__a); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfnacc(__v2sf __a, __v2sf __b) { return (__v2sf)_m_pfnacc((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2sf __builtin_ia32_pfpnacc(__v2sf __a, __v2sf __b) { return (__v2sf)_m_pfpnacc((__m64)__a, (__m64)__b); }
__NPKCEE_AMD __v2sf __builtin_ia32_pi2fw(__v2si __a) { return (__v2sf)_m_pi2fw((__m64)__a); }
__NPKCEE_AMD __v2sf __builtin_ia32_pswapdsf(__v2sf __a) { return (__v2sf)_m_pswapd((__m64)__a); }

// --- the processor itself -----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM unsigned __builtin_ia32_xbegin(void) { return _xbegin(); }
__NPKCEE_SYSTEM void __builtin_ia32_xend(void) { _xend(); }
#define __builtin_ia32_xabort(__a) (_xabort((__a)))
__NPKCEE_SYSTEM void __builtin_ia32_fxsave(void *__a) { _fxsave(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_fxrstor(void *__a) { _fxrstor(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_fxsave64(void *__a) { _fxsave64(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_fxrstor64(void *__a) { _fxrstor64(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_xsave(void *__a, long long __b) { _xsave(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_xrstor(void *__a, long long __b) { _xrstor(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_xsetbv(int __a, long long __b) { _xsetbv(__a, __b); }
__NPKCEE_SYSTEM unsigned long long __builtin_ia32_xgetbv(int __a) { return _xgetbv(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_xsave64(void *__a, long long __b) { _xsave64(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_xrstor64(void *__a, long long __b) { _xrstor64(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_xsaveopt(void *__a, long long __b) { _xsaveopt(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_xsaveopt64(void *__a, long long __b) { _xsaveopt64(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_xsavec(void *__a, long long __b) { _xsavec(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_xsavec64(void *__a, long long __b) { _xsavec64(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_xsaves(void *__a, long long __b) { _xsaves(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_xrstors(void *__a, long long __b) { _xrstors(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_xrstors64(void *__a, long long __b) { _xrstors64(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_xsaves64(void *__a, long long __b) { _xsaves64(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_clflushopt(const void *__a) { _mm_clflushopt(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_clwb(const void *__a) { _mm_clwb(__a); }
__NPKCEE_SYSTEM unsigned long long __builtin_ia32_rdsspq(void) { return _get_ssp(); }
__NPKCEE_SYSTEM unsigned __builtin_ia32_rdsspd(void) { return _get_ssp(); }
__NPKCEE_SYSTEM void __builtin_ia32_saveprevssp(void) { _saveprevssp(); }
__NPKCEE_SYSTEM void __builtin_ia32_rstorssp(void *__a) { _rstorssp(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_wrssd(unsigned __a, void *__b) { _wrssd(__a, (void *)__b); }
__NPKCEE_SYSTEM void __builtin_ia32_wrssq(unsigned long long __a, void *__b) { _wrssq(__a, (void *)__b); }
__NPKCEE_SYSTEM void __builtin_ia32_wrussd(unsigned __a, void *__b) { _wrussd(__a, (void *)__b); }
__NPKCEE_SYSTEM void __builtin_ia32_wrussq(unsigned long long __a, void *__b) { _wrussq(__a, (void *)__b); }
__NPKCEE_SYSTEM void __builtin_ia32_setssbsy(void) { _setssbsy(); }
__NPKCEE_SYSTEM void __builtin_ia32_clrssbsy(void *__a) { _clrssbsy(__a); }
__NPKCEE_SSE void __builtin_ia32_monitor(const void *__a, unsigned __b, unsigned __c) { _mm_monitor((void const *)__a, __b, __c); }
__NPKCEE_SSE void __builtin_ia32_mwait(unsigned __a, unsigned __b) { _mm_mwait(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_monitorx(const void *__a, unsigned __b, unsigned __c) { _mm_monitorx((void const *)__a, __b, __c); }
__NPKCEE_SYSTEM void __builtin_ia32_mwaitx(unsigned __a, unsigned __b, unsigned __c) { _mm_mwaitx(__a, __b, __c); }
__NPKCEE_SYSTEM void __builtin_ia32_clzero(const void *__a) { _mm_clzero(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_umonitor(void *__a) { _umonitor(__a); }
__NPKCEE_SYSTEM unsigned char __builtin_ia32_umwait(unsigned __a, unsigned long long __b) { return _umwait(__a, __b); }
__NPKCEE_SYSTEM unsigned char __builtin_ia32_tpause(unsigned __a, unsigned long long __b) { return _tpause(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_directstoreu_u32(unsigned *__a, unsigned __b) { _directstoreu_u32(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_directstoreu_u64(unsigned long long *__a, unsigned long long __b) { _directstoreu_u64(__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_movdir64b(void *__a, const void *__b) { _movdir64b(__a, (const void *)__b); }
__NPKCEE_SYSTEM void __builtin_ia32_serialize(void) { _serialize(); }
__NPKCEE_SYSTEM unsigned __builtin_ia32_rdpkru(void) { return _rdpkru_u32(); }
__NPKCEE_SYSTEM void __builtin_ia32_wrpkru(unsigned __a) { _wrpkru(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_wbnoinvd(void) { _wbnoinvd(); }
__NPKCEE_SYSTEM int __builtin_ia32_enqcmd(void *__a, const void *__b) { return _enqcmd(__a, (const void *)__b); }
__NPKCEE_SYSTEM int __builtin_ia32_enqcmds(void *__a, const void *__b) { return _enqcmds(__a, (const void *)__b); }
#define __builtin_ia32_cldemote(__a) (_cldemote((void *)(__a)))
__NPKCEE_SYSTEM void __builtin_ia32_hreset(unsigned __a) { _hreset(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_xsusldtrk(void) { _xsusldtrk(); }
__NPKCEE_SYSTEM void __builtin_ia32_xresldtrk(void) { _xresldtrk(); }
__NPKCEE_SYSTEM void __builtin_ia32_clui(void) { _clui(); }
__NPKCEE_SYSTEM void __builtin_ia32_stui(void) { _stui(); }
__NPKCEE_SYSTEM void __builtin_ia32_senduipi(unsigned long long __a) { _senduipi(__a); }
__NPKCEE_SYSTEM unsigned char __builtin_ia32_testui(void) { return _testui(); }
__NPKCEE_SYSTEM void __builtin_ia32_aadd32(int *__a, int __b) { _aadd_i32((int *)__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_aand32(int *__a, int __b) { _aand_i32((int *)__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_aor32(int *__a, int __b) { _aor_i32((int *)__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_axor32(int *__a, int __b) { _axor_i32((int *)__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_aadd64(long long *__a, long long __b) { _aadd_i64((long long *)__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_aand64(long long *__a, long long __b) { _aand_i64((long long *)__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_aor64(long long *__a, long long __b) { _aor_i64((long long *)__a, __b); }
__NPKCEE_SYSTEM void __builtin_ia32_axor64(long long *__a, long long __b) { _axor_i64((long long *)__a, __b); }
__NPKCEE_SYSTEM int __builtin_ia32_cmpccxadd(int *__a, int __b, int __c, int __d) { return _cmpccxadd_epi32((int *)__a, __b, __c, __d); }
__NPKCEE_SYSTEM long long __builtin_ia32_cmpccxadd64(long long *__a, long long __b, long long __c, int __d) { return _cmpccxadd_epi64((long long *)__a, __b, __c, __d); }
__NPKCEE_SYSTEM unsigned long long __builtin_ia32_urdmsr(unsigned long long __a) { return _urdmsr(__a); }
__NPKCEE_SYSTEM void __builtin_ia32_uwrmsr(unsigned long long __a, unsigned long long __b) { _uwrmsr(__a, __b); }
__NPKCEE_SYSTEM char __builtin_ia32_movrsqi(const char *__a) { return _movrs_i8((void const *)__a); }
__NPKCEE_SYSTEM short __builtin_ia32_movrshi(const short *__a) { return _movrs_i16((void const *)__a); }
__NPKCEE_SYSTEM int __builtin_ia32_movrssi(const int *__a) { return _movrs_i32((void const *)__a); }
__NPKCEE_SYSTEM long long __builtin_ia32_movrsdi(const long long *__a) { return _movrs_i64((void const *)__a); }

// --- with the operators -------------------------------------------------------------------------------------------
__NPKCEE_SSE __v4sf __builtin_ia32_addps(__v4sf __a, __v4sf __b) { return __a + __b; }
__NPKCEE_SSE __v2df __builtin_ia32_addpd(__v2df __a, __v2df __b) { return __a + __b; }
__NPKCEE_AVX __v8sf __builtin_ia32_addps256(__v8sf __a, __v8sf __b) { return __a + __b; }
__NPKCEE_AVX __v4df __builtin_ia32_addpd256(__v4df __a, __v4df __b) { return __a + __b; }
__NPKCEE_SSE __v4sf __builtin_ia32_subps(__v4sf __a, __v4sf __b) { return __a - __b; }
__NPKCEE_SSE __v2df __builtin_ia32_subpd(__v2df __a, __v2df __b) { return __a - __b; }
__NPKCEE_AVX __v8sf __builtin_ia32_subps256(__v8sf __a, __v8sf __b) { return __a - __b; }
__NPKCEE_AVX __v4df __builtin_ia32_subpd256(__v4df __a, __v4df __b) { return __a - __b; }
__NPKCEE_SSE __v4sf __builtin_ia32_mulps(__v4sf __a, __v4sf __b) { return __a * __b; }
__NPKCEE_SSE __v2df __builtin_ia32_mulpd(__v2df __a, __v2df __b) { return __a * __b; }
__NPKCEE_AVX __v8sf __builtin_ia32_mulps256(__v8sf __a, __v8sf __b) { return __a * __b; }
__NPKCEE_AVX __v4df __builtin_ia32_mulpd256(__v4df __a, __v4df __b) { return __a * __b; }
__NPKCEE_SSE __v4sf __builtin_ia32_divps(__v4sf __a, __v4sf __b) { return __a / __b; }
__NPKCEE_SSE __v2df __builtin_ia32_divpd(__v2df __a, __v2df __b) { return __a / __b; }
__NPKCEE_AVX __v8sf __builtin_ia32_divps256(__v8sf __a, __v8sf __b) { return __a / __b; }
__NPKCEE_AVX __v4df __builtin_ia32_divpd256(__v4df __a, __v4df __b) { return __a / __b; }
__NPKCEE_SSE __v16qi __builtin_ia32_paddb128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_add_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_psubb128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_sub_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_pcmpeqb128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_cmpeq_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_pcmpgtb128(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_cmpgt_epi8((__m128i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_paddb256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_add_epi8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_psubb256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_sub_epi8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_pcmpeqb256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_cmpeq_epi8((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v32qi __builtin_ia32_pcmpgtb256(__v32qi __a, __v32qi __b) { return (__v32qi)_mm256_cmpgt_epi8((__m256i)__a, (__m256i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_paddw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_add_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_psubw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_sub_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_pcmpeqw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_cmpeq_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_pcmpgtw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_cmpgt_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v8hi __builtin_ia32_pmullw128(__v8hi __a, __v8hi __b) { return (__v8hi)_mm_mullo_epi16((__m128i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_paddw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_add_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_psubw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_sub_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pcmpeqw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_cmpeq_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pcmpgtw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_cmpgt_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v16hi __builtin_ia32_pmullw256(__v16hi __a, __v16hi __b) { return (__v16hi)_mm256_mullo_epi16((__m256i)__a, (__m256i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_paddd128(__v4si __a, __v4si __b) { return (__v4si)_mm_add_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_psubd128(__v4si __a, __v4si __b) { return (__v4si)_mm_sub_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_pcmpeqd128(__v4si __a, __v4si __b) { return (__v4si)_mm_cmpeq_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_pcmpgtd128(__v4si __a, __v4si __b) { return (__v4si)_mm_cmpgt_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v4si __builtin_ia32_pmulld128(__v4si __a, __v4si __b) { return (__v4si)_mm_mullo_epi32((__m128i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_paddd256(__v8si __a, __v8si __b) { return (__v8si)_mm256_add_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_psubd256(__v8si __a, __v8si __b) { return (__v8si)_mm256_sub_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pcmpeqd256(__v8si __a, __v8si __b) { return (__v8si)_mm256_cmpeq_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pcmpgtd256(__v8si __a, __v8si __b) { return (__v8si)_mm256_cmpgt_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v8si __builtin_ia32_pmulld256(__v8si __a, __v8si __b) { return (__v8si)_mm256_mullo_epi32((__m256i)__a, (__m256i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_paddq128(__v2di __a, __v2di __b) { return (__v2di)_mm_add_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_psubq128(__v2di __a, __v2di __b) { return (__v2di)_mm_sub_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_pcmpeqq(__v2di __a, __v2di __b) { return (__v2di)_mm_cmpeq_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_pcmpgtq(__v2di __a, __v2di __b) { return (__v2di)_mm_cmpgt_epi64((__m128i)__a, (__m128i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_paddq256(__v4di __a, __v4di __b) { return (__v4di)_mm256_add_epi64((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_psubq256(__v4di __a, __v4di __b) { return (__v4di)_mm256_sub_epi64((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_pcmpeqq256(__v4di __a, __v4di __b) { return (__v4di)_mm256_cmpeq_epi64((__m256i)__a, (__m256i)__b); }
__NPKCEE_AVX2 __v4di __builtin_ia32_pcmpgtq256(__v4di __a, __v4di __b) { return (__v4di)_mm256_cmpgt_epi64((__m256i)__a, (__m256i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_pand128(__v2di __a, __v2di __b) { return __a & __b; }
__NPKCEE_SSE __v2di __builtin_ia32_por128(__v2di __a, __v2di __b) { return __a | __b; }
__NPKCEE_SSE __v2di __builtin_ia32_pxor128(__v2di __a, __v2di __b) { return __a ^ __b; }
__NPKCEE_AVX2 __v4di __builtin_ia32_por256(__v4di __a, __v4di __b) { return __a | __b; }
__NPKCEE_AVX2 __v4di __builtin_ia32_pxor256(__v4di __a, __v4di __b) { return __a ^ __b; }

// --- to memory, from there and in registers -----------------------------------------------------------------------
__NPKCEE_SSE __v16qi __builtin_ia32_loaddqu(const char *__p) { return (__v16qi)*(const __m128i_u *)__p; }
__NPKCEE_SSE void __builtin_ia32_storedqu(char *__p, __v16qi __a) { *(__m128i_u *)__p = (__m128i)__a; }
__NPKCEE_SSE __v2df __builtin_ia32_loadupd(const double *__p) { return (__v2df)*(const __m128d_u *)__p; }
__NPKCEE_SSE void __builtin_ia32_storeupd(double *__p, __v2df __a) { *(__m128d_u *)__p = (__m128d)__a; }
__NPKCEE_SSE __v4sf __builtin_ia32_loadups(const float *__p) { return (__v4sf)*(const __m128_u *)__p; }
__NPKCEE_SSE void __builtin_ia32_storeups(float *__p, __v4sf __a) { *(__m128_u *)__p = (__m128)__a; }
__NPKCEE_AVX __v32qi __builtin_ia32_loaddqu256(const char *__p) { return (__v32qi)*(const __m256i_u *)__p; }
__NPKCEE_AVX void __builtin_ia32_storedqu256(char *__p, __v32qi __a) { *(__m256i_u *)__p = (__m256i)__a; }
__NPKCEE_AVX __v4df __builtin_ia32_loadupd256(const double *__p) { return (__v4df)*(const __m256d_u *)__p; }
__NPKCEE_AVX void __builtin_ia32_storeupd256(double *__p, __v4df __a) { *(__m256d_u *)__p = (__m256d)__a; }
__NPKCEE_AVX __v8sf __builtin_ia32_loadups256(const float *__p) { return (__v8sf)*(const __m256_u *)__p; }
__NPKCEE_AVX void __builtin_ia32_storeups256(float *__p, __v8sf __a) { *(__m256_u *)__p = (__m256)__a; }
__NPKCEE_SSE __v2df __builtin_ia32_loadhpd(__v2df __a, const double *__p) { __a[1] = *__p; return __a; }
__NPKCEE_SSE __v2df __builtin_ia32_loadlpd(__v2df __a, const double *__p) { __a[0] = *__p; return __a; }
__NPKCEE_SSE __v4sf __builtin_ia32_movss(__v4sf __a, __v4sf __b) { __a[0] = __b[0]; return __a; }
__NPKCEE_SSE __v2df __builtin_ia32_movsd(__v2df __a, __v2df __b) { __a[0] = __b[0]; return __a; }
__NPKCEE_SSE int __builtin_ia32_vec_ext_v2si(__v2si __a, int __n) { return __a[__n]; }
__NPKCEE_SSE float __builtin_ia32_vec_ext_v4sf(__v4sf __a, int __n) { return __a[__n]; }
__NPKCEE_SSE double __builtin_ia32_vec_ext_v2df(__v2df __a, int __n) { return __a[__n]; }
__NPKCEE_SSE __v4sf __builtin_ia32_vec_set_v4sf(__v4sf __a, float __b, int __n) { __a[__n] = __b; return __a; }
__NPKCEE_SSE void __builtin_ia32_maskmovq(__v8qi __a, __v8qi __b, char *__p) { _mm_maskmove_si64((__m64)__a, (__m64)__b, __p); }
__NPKCEE_SSE __v2si __builtin_ia32_pswapdsi(__v2si __a) { return (__v2si){ __a[1], __a[0] }; }
#define __builtin_ia32_pslldqi128(__a, __n) ((__v2di)_mm_slli_si128((__m128i)(__a), (__n) / 8))
#define __builtin_ia32_psrldqi128(__a, __n) ((__v2di)_mm_srli_si128((__m128i)(__a), (__n) / 8))
#define __builtin_ia32_pslldqi256(__a, __n) ((__v4di)_mm256_slli_si256((__m256i)(__a), (__n) / 8))
#define __builtin_ia32_psrldqi256(__a, __n) ((__v4di)_mm256_srli_si256((__m256i)(__a), (__n) / 8))
#define __builtin_ia32_palignr(__a, __b, __n) ((__v1di)_mm_alignr_pi8((__m64)(__a), (__m64)(__b), (__n) / 8))
#define __builtin_ia32_palignr128(__a, __b, __n) ((__v2di)_mm_alignr_epi8((__m128i)(__a), (__m128i)(__b), (__n) / 8))
#define __builtin_ia32_palignr256(__a, __b, __n) ((__v4di)_mm256_alignr_epi8((__m256i)(__a), (__m256i)(__b), (__n) / 8))
#define __builtin_ia32_prefetch(__p, __w, __n, __c) _mm_prefetch((__p), ((__w) & 1) << 2 | ((__n) & 3) | ((__c) & 1) << 4)
#define __builtin_ia32_prefetchi(__p, __n) _mm_prefetch((__p), (__n) + 16)
__NPKCEE_SSE void __builtin_ia32_incsspd(unsigned __a) { _inc_ssp(__a); }
__NPKCEE_SSE void __builtin_ia32_incsspq(unsigned long long __a) { _incsspq(__a); }

// --- roots and rounding -------------------------------------------------------------------------------------------
__NPKCEE_SSE __v4sf __builtin_ia32_floorps(__v4sf __a) { return (__v4sf)_mm_floor_ps((__m128)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_ceilps(__v4sf __a) { return (__v4sf)_mm_ceil_ps((__m128)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_truncps(__v4sf __a) { return (__v4sf)_mm_round_ps((__m128)__a, _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC); }
__NPKCEE_SSE __v4sf __builtin_ia32_roundps_az(__v4sf __a) { return (__v4sf)_mm_round_ps((__m128)__a + _mm_or_ps(_mm_and_ps((__m128)__a, _mm_set1_ps(-0.0)), _mm_set1_ps(0x1.fffffep-2f)), _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC); }
__NPKCEE_SSE __v4sf __builtin_ia32_copysignps(__v4sf __a, __v4sf __b) { return (__v4sf)_mm_or_ps(_mm_and_ps(_mm_set1_ps(-0.0), (__m128)__b), _mm_andnot_ps(_mm_set1_ps(-0.0), (__m128)__a)); }
__NPKCEE_SSE __v2df __builtin_ia32_floorpd(__v2df __a) { return (__v2df)_mm_floor_pd((__m128d)__a); }
__NPKCEE_SSE __v2df __builtin_ia32_ceilpd(__v2df __a) { return (__v2df)_mm_ceil_pd((__m128d)__a); }
__NPKCEE_SSE __v2df __builtin_ia32_truncpd(__v2df __a) { return (__v2df)_mm_round_pd((__m128d)__a, _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC); }
__NPKCEE_SSE __v2df __builtin_ia32_roundpd_az(__v2df __a) { return (__v2df)_mm_round_pd((__m128d)__a + _mm_or_pd(_mm_and_pd((__m128d)__a, _mm_set1_pd(-0.0)), _mm_set1_pd(0x1.fffffffffffffp-2)), _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC); }
__NPKCEE_SSE __v2df __builtin_ia32_copysignpd(__v2df __a, __v2df __b) { return (__v2df)_mm_or_pd(_mm_and_pd(_mm_set1_pd(-0.0), (__m128d)__b), _mm_andnot_pd(_mm_set1_pd(-0.0), (__m128d)__a)); }
__NPKCEE_AVX __v8sf __builtin_ia32_floorps256(__v8sf __a) { return (__v8sf)_mm256_floor_ps((__m256)__a); }
__NPKCEE_AVX __v8sf __builtin_ia32_ceilps256(__v8sf __a) { return (__v8sf)_mm256_ceil_ps((__m256)__a); }
__NPKCEE_AVX __v8sf __builtin_ia32_truncps256(__v8sf __a) { return (__v8sf)_mm256_round_ps((__m256)__a, _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC); }
__NPKCEE_AVX __v8sf __builtin_ia32_roundps_az256(__v8sf __a) { return (__v8sf)_mm256_round_ps((__m256)__a + _mm256_or_ps(_mm256_and_ps((__m256)__a, _mm256_set1_ps(-0.0)), _mm256_set1_ps(0x1.fffffep-2f)), _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC); }
__NPKCEE_AVX __v8sf __builtin_ia32_copysignps256(__v8sf __a, __v8sf __b) { return (__v8sf)_mm256_or_ps(_mm256_and_ps(_mm256_set1_ps(-0.0), (__m256)__b), _mm256_andnot_ps(_mm256_set1_ps(-0.0), (__m256)__a)); }
__NPKCEE_AVX __v4df __builtin_ia32_floorpd256(__v4df __a) { return (__v4df)_mm256_floor_pd((__m256d)__a); }
__NPKCEE_AVX __v4df __builtin_ia32_ceilpd256(__v4df __a) { return (__v4df)_mm256_ceil_pd((__m256d)__a); }
__NPKCEE_AVX __v4df __builtin_ia32_truncpd256(__v4df __a) { return (__v4df)_mm256_round_pd((__m256d)__a, _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC); }
__NPKCEE_AVX __v4df __builtin_ia32_roundpd_az256(__v4df __a) { return (__v4df)_mm256_round_pd((__m256d)__a + _mm256_or_pd(_mm256_and_pd((__m256d)__a, _mm256_set1_pd(-0.0)), _mm256_set1_pd(0x1.fffffffffffffp-2)), _MM_FROUND_TO_ZERO | _MM_FROUND_NO_EXC); }
__NPKCEE_AVX __v4df __builtin_ia32_copysignpd256(__v4df __a, __v4df __b) { return (__v4df)_mm256_or_pd(_mm256_and_pd(_mm256_set1_pd(-0.0), (__m256d)__b), _mm256_andnot_pd(_mm256_set1_pd(-0.0), (__m256d)__a)); }
__NPKCEE_SSE __v2df __builtin_ia32_sqrtsd(__v2df __a) { return (__v2df)_mm_sqrt_sd((__m128d)__a, (__m128d)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_sqrtps_nr(__v4sf __a) { return (__v4sf)_mm_sqrt_ps((__m128)__a); }
__NPKCEE_SSE __v4sf __builtin_ia32_rsqrtps_nr(__v4sf __a) { __v4sf __r = (__v4sf)_mm_rsqrt_ps((__m128)__a); return (__a * __r * __r - 3.0f) * (__r * -0.5f); }
__NPKCEE_AVX __v8sf __builtin_ia32_sqrtps_nr256(__v8sf __a) { return (__v8sf)_mm256_sqrt_ps((__m256)__a); }
__NPKCEE_AVX __v8sf __builtin_ia32_rsqrtps_nr256(__v8sf __a) { __v8sf __r = (__v8sf)_mm256_rsqrt_ps((__m256)__a); return (__a * __r * __r - 3.0f) * (__r * -0.5f); }
__NPKCEE_SSE float __builtin_ia32_rsqrtf(float __a) { float __r = ((__v4sf)_mm_rsqrt_ss((__m128)(__v4sf){ __a }))[0]; return (__a * __r * __r - 3.0f) * (__r * -0.5f); }

// --- the rest -----------------------------------------------------------------------------------------------------
__NPKCEE_SSE int __builtin_ia32_xtest(void) { return _xtest(); }
__NPKCEE_SSE void __builtin_ia32_ldtilecfg(const void *__p) { _tile_loadconfig(__p); }
__NPKCEE_SSE void __builtin_ia32_sttilecfg(void *__p) { _tile_storeconfig(__p); }
__NPKCEE_SSE __v2di __builtin_ia32_aesenc128(__v2di __a, __v2di __b) { return (__v2di)_mm_aesenc_si128((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_vaesenc_v16qi(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_aesenc_si128((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_aesenclast128(__v2di __a, __v2di __b) { return (__v2di)_mm_aesenclast_si128((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_vaesenclast_v16qi(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_aesenclast_si128((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_aesdec128(__v2di __a, __v2di __b) { return (__v2di)_mm_aesdec_si128((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_vaesdec_v16qi(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_aesdec_si128((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v2di __builtin_ia32_aesdeclast128(__v2di __a, __v2di __b) { return (__v2di)_mm_aesdeclast_si128((__m128i)__a, (__m128i)__b); }
__NPKCEE_SSE __v16qi __builtin_ia32_vaesdeclast_v16qi(__v16qi __a, __v16qi __b) { return (__v16qi)_mm_aesdeclast_si128((__m128i)__a, (__m128i)__b); }
#define __builtin_ia32_vpclmulqdq_v2di(__a, __b, __n) ((__v2di)_mm_clmulepi64_si128((__m128i)(__a), (__m128i)(__b), (__n)))
__NPKCEE_AVX __v4sf __builtin_ia32_vfrczss(__v4sf __a) { return (__v4sf)_mm_frcz_ss((__m128)__a, (__m128)__a); }
__NPKCEE_AVX __v2df __builtin_ia32_vfrczsd(__v2df __a) { return (__v2df)_mm_frcz_sd((__m128d)__a, (__m128d)__a); }
__NPKCEE_AVX __v16qi __builtin_ia32_vpcmov_v16qi(__v16qi __a, __v16qi __b, __v16qi __c) { return (__v16qi)_mm_cmov_si128((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_AVX __v8hi __builtin_ia32_vpcmov_v8hi(__v8hi __a, __v8hi __b, __v8hi __c) { return (__v8hi)_mm_cmov_si128((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_AVX __v4si __builtin_ia32_vpcmov_v4si(__v4si __a, __v4si __b, __v4si __c) { return (__v4si)_mm_cmov_si128((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_AVX __v2di __builtin_ia32_vpcmov_v2di(__v2di __a, __v2di __b, __v2di __c) { return (__v2di)_mm_cmov_si128((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_AVX __v4sf __builtin_ia32_vpcmov_v4sf(__v4sf __a, __v4sf __b, __v4sf __c) { return (__v4sf)_mm_cmov_si128((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_AVX __v2df __builtin_ia32_vpcmov_v2df(__v2df __a, __v2df __b, __v2df __c) { return (__v2df)_mm_cmov_si128((__m128i)__a, (__m128i)__b, (__m128i)__c); }
__NPKCEE_AVX __v32qi __builtin_ia32_vpcmov_v32qi256(__v32qi __a, __v32qi __b, __v32qi __c) { return (__v32qi)_mm256_cmov_si256((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_AVX __v16hi __builtin_ia32_vpcmov_v16hi256(__v16hi __a, __v16hi __b, __v16hi __c) { return (__v16hi)_mm256_cmov_si256((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_AVX __v8si __builtin_ia32_vpcmov_v8si256(__v8si __a, __v8si __b, __v8si __c) { return (__v8si)_mm256_cmov_si256((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_AVX __v4di __builtin_ia32_vpcmov_v4di256(__v4di __a, __v4di __b, __v4di __c) { return (__v4di)_mm256_cmov_si256((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_AVX __v8sf __builtin_ia32_vpcmov_v8sf256(__v8sf __a, __v8sf __b, __v8sf __c) { return (__v8sf)_mm256_cmov_si256((__m256i)__a, (__m256i)__b, (__m256i)__c); }
__NPKCEE_AVX __v4df __builtin_ia32_vpcmov_v4df256(__v4df __a, __v4df __b, __v4df __c) { return (__v4df)_mm256_cmov_si256((__m256i)__a, (__m256i)__b, (__m256i)__c); }

#endif
