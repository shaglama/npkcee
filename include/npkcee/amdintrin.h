// What only AMD's processors had, and have no longer: 3DNow! for MMX's registers, FMA4 and XOP beside AVX, TBM for single bits, and LWP, by which a
// program watched itself. Written from AMD's manuals. An instruction that isn't there ends the program, so it's for whoever asks cpuid first.
#ifndef __NPKCEE_AMDINTRIN_H
#define __NPKCEE_AMDINTRIN_H
#pragma npkcee later

#include <avxintrin.h>

#define __NPKCEE_AMD __NPKCEE_SSE
#define __NPKCEE_FMA4 __NPKCEE_TARGET("avx")


// --- 3DNow! -------------------------------------------------------------------------------------------------------
__NPKCEE_AMD void _m_femms(void) { __asm__ __volatile__("femms"); }
__NPKCEE_AMD __m64 _m_pavgusb(__m64 __a, __m64 __b) { __asm__("pavgusb %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfacc(__m64 __a, __m64 __b) { __asm__("pfacc %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfadd(__m64 __a, __m64 __b) { __asm__("pfadd %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfcmpeq(__m64 __a, __m64 __b) { __asm__("pfcmpeq %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfcmpge(__m64 __a, __m64 __b) { __asm__("pfcmpge %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfcmpgt(__m64 __a, __m64 __b) { __asm__("pfcmpgt %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfmax(__m64 __a, __m64 __b) { __asm__("pfmax %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfmin(__m64 __a, __m64 __b) { __asm__("pfmin %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfmul(__m64 __a, __m64 __b) { __asm__("pfmul %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfrcpit1(__m64 __a, __m64 __b) { __asm__("pfrcpit1 %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfrcpit2(__m64 __a, __m64 __b) { __asm__("pfrcpit2 %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfrsqit1(__m64 __a, __m64 __b) { __asm__("pfrsqit1 %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfsub(__m64 __a, __m64 __b) { __asm__("pfsub %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfsubr(__m64 __a, __m64 __b) { __asm__("pfsubr %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pmulhrw(__m64 __a, __m64 __b) { __asm__("pmulhrw %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfnacc(__m64 __a, __m64 __b) { __asm__("pfnacc %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pfpnacc(__m64 __a, __m64 __b) { __asm__("pfpnacc %1, %0" : "+y"(__a) : "y"(__b)); return __a; }
__NPKCEE_AMD __m64 _m_pf2id(__m64 __a) { __asm__("pf2id %0, %0" : "+y"(__a)); return __a; }
__NPKCEE_AMD __m64 _m_pfrcp(__m64 __a) { __asm__("pfrcp %0, %0" : "+y"(__a)); return __a; }
__NPKCEE_AMD __m64 _m_pfrsqrt(__m64 __a) { __asm__("pfrsqrt %0, %0" : "+y"(__a)); return __a; }
__NPKCEE_AMD __m64 _m_pi2fd(__m64 __a) { __asm__("pi2fd %0, %0" : "+y"(__a)); return __a; }
__NPKCEE_AMD __m64 _m_pf2iw(__m64 __a) { __asm__("pf2iw %0, %0" : "+y"(__a)); return __a; }
__NPKCEE_AMD __m64 _m_pi2fw(__m64 __a) { __asm__("pi2fw %0, %0" : "+y"(__a)); return __a; }
__NPKCEE_AMD __m64 _m_pswapd(__m64 __a) { __asm__("pswapd %0, %0" : "+y"(__a)); return __a; }
__NPKCEE_AMD __m64 _m_from_float(float __a) { return (__m64)(__v2sf){ __a, 0 }; }
__NPKCEE_AMD float _m_to_float(__m64 __a) { return ((__v2sf)__a)[0]; }

// --- FMA4: a * b + c, with the result wherever it's wanted --------------------------------------------------------
__NPKCEE_FMA4 __m128 _mm_macc_ps(__m128 __a, __m128 __b, __m128 __c) { __m128 __r; __asm__("vfmaddps %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128d _mm_macc_pd(__m128d __a, __m128d __b, __m128d __c) { __m128d __r; __asm__("vfmaddpd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128 _mm_macc_ss(__m128 __a, __m128 __b, __m128 __c) { __m128 __r; __asm__("vfmaddss %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128d _mm_macc_sd(__m128d __a, __m128d __b, __m128d __c) { __m128d __r; __asm__("vfmaddsd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m256 _mm256_macc_ps(__m256 __a, __m256 __b, __m256 __c) { __m256 __r; __asm__("vfmaddps %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m256d _mm256_macc_pd(__m256d __a, __m256d __b, __m256d __c) { __m256d __r; __asm__("vfmaddpd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128 _mm_msub_ps(__m128 __a, __m128 __b, __m128 __c) { __m128 __r; __asm__("vfmsubps %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128d _mm_msub_pd(__m128d __a, __m128d __b, __m128d __c) { __m128d __r; __asm__("vfmsubpd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128 _mm_msub_ss(__m128 __a, __m128 __b, __m128 __c) { __m128 __r; __asm__("vfmsubss %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128d _mm_msub_sd(__m128d __a, __m128d __b, __m128d __c) { __m128d __r; __asm__("vfmsubsd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m256 _mm256_msub_ps(__m256 __a, __m256 __b, __m256 __c) { __m256 __r; __asm__("vfmsubps %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m256d _mm256_msub_pd(__m256d __a, __m256d __b, __m256d __c) { __m256d __r; __asm__("vfmsubpd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128 _mm_nmacc_ps(__m128 __a, __m128 __b, __m128 __c) { __m128 __r; __asm__("vfnmaddps %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128d _mm_nmacc_pd(__m128d __a, __m128d __b, __m128d __c) { __m128d __r; __asm__("vfnmaddpd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128 _mm_nmacc_ss(__m128 __a, __m128 __b, __m128 __c) { __m128 __r; __asm__("vfnmaddss %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128d _mm_nmacc_sd(__m128d __a, __m128d __b, __m128d __c) { __m128d __r; __asm__("vfnmaddsd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m256 _mm256_nmacc_ps(__m256 __a, __m256 __b, __m256 __c) { __m256 __r; __asm__("vfnmaddps %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m256d _mm256_nmacc_pd(__m256d __a, __m256d __b, __m256d __c) { __m256d __r; __asm__("vfnmaddpd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128 _mm_nmsub_ps(__m128 __a, __m128 __b, __m128 __c) { __m128 __r; __asm__("vfnmsubps %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128d _mm_nmsub_pd(__m128d __a, __m128d __b, __m128d __c) { __m128d __r; __asm__("vfnmsubpd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128 _mm_nmsub_ss(__m128 __a, __m128 __b, __m128 __c) { __m128 __r; __asm__("vfnmsubss %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128d _mm_nmsub_sd(__m128d __a, __m128d __b, __m128d __c) { __m128d __r; __asm__("vfnmsubsd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m256 _mm256_nmsub_ps(__m256 __a, __m256 __b, __m256 __c) { __m256 __r; __asm__("vfnmsubps %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m256d _mm256_nmsub_pd(__m256d __a, __m256d __b, __m256d __c) { __m256d __r; __asm__("vfnmsubpd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128 _mm_maddsub_ps(__m128 __a, __m128 __b, __m128 __c) { __m128 __r; __asm__("vfmaddsubps %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128d _mm_maddsub_pd(__m128d __a, __m128d __b, __m128d __c) { __m128d __r; __asm__("vfmaddsubpd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m256 _mm256_maddsub_ps(__m256 __a, __m256 __b, __m256 __c) { __m256 __r; __asm__("vfmaddsubps %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m256d _mm256_maddsub_pd(__m256d __a, __m256d __b, __m256d __c) { __m256d __r; __asm__("vfmaddsubpd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128 _mm_msubadd_ps(__m128 __a, __m128 __b, __m128 __c) { __m128 __r; __asm__("vfmsubaddps %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128d _mm_msubadd_pd(__m128d __a, __m128d __b, __m128d __c) { __m128d __r; __asm__("vfmsubaddpd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m256 _mm256_msubadd_ps(__m256 __a, __m256 __b, __m256 __c) { __m256 __r; __asm__("vfmsubaddps %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m256d _mm256_msubadd_pd(__m256d __a, __m256d __b, __m256d __c) { __m256d __r; __asm__("vfmsubaddpd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }

// --- XOP: products of whole numbers, and sums of them -------------------------------------------------------------
__NPKCEE_FMA4 __m128i _mm_maccs_epi16(__m128i __a, __m128i __b, __m128i __c) { __m128i __r; __asm__("vpmacssww %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128i _mm_macc_epi16(__m128i __a, __m128i __b, __m128i __c) { __m128i __r; __asm__("vpmacsww %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128i _mm_maccsd_epi16(__m128i __a, __m128i __b, __m128i __c) { __m128i __r; __asm__("vpmacsswd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128i _mm_maccd_epi16(__m128i __a, __m128i __b, __m128i __c) { __m128i __r; __asm__("vpmacswd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128i _mm_maccs_epi32(__m128i __a, __m128i __b, __m128i __c) { __m128i __r; __asm__("vpmacssdd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128i _mm_macc_epi32(__m128i __a, __m128i __b, __m128i __c) { __m128i __r; __asm__("vpmacsdd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128i _mm_maccslo_epi32(__m128i __a, __m128i __b, __m128i __c) { __m128i __r; __asm__("vpmacssdql %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128i _mm_macclo_epi32(__m128i __a, __m128i __b, __m128i __c) { __m128i __r; __asm__("vpmacsdql %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128i _mm_maccshi_epi32(__m128i __a, __m128i __b, __m128i __c) { __m128i __r; __asm__("vpmacssdqh %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128i _mm_macchi_epi32(__m128i __a, __m128i __b, __m128i __c) { __m128i __r; __asm__("vpmacsdqh %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128i _mm_maddsd_epi16(__m128i __a, __m128i __b, __m128i __c) { __m128i __r; __asm__("vpmadcsswd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128i _mm_maddd_epi16(__m128i __a, __m128i __b, __m128i __c) { __m128i __r; __asm__("vpmadcswd %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128i _mm_haddw_epi8(__m128i __a) { __m128i __r; __asm__("vphaddbw %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_haddd_epi8(__m128i __a) { __m128i __r; __asm__("vphaddbd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_haddq_epi8(__m128i __a) { __m128i __r; __asm__("vphaddbq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_haddd_epi16(__m128i __a) { __m128i __r; __asm__("vphaddwd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_haddq_epi16(__m128i __a) { __m128i __r; __asm__("vphaddwq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_haddq_epi32(__m128i __a) { __m128i __r; __asm__("vphadddq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_haddw_epu8(__m128i __a) { __m128i __r; __asm__("vphaddubw %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_haddd_epu8(__m128i __a) { __m128i __r; __asm__("vphaddubd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_haddq_epu8(__m128i __a) { __m128i __r; __asm__("vphaddubq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_haddd_epu16(__m128i __a) { __m128i __r; __asm__("vphadduwd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_haddq_epu16(__m128i __a) { __m128i __r; __asm__("vphadduwq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_haddq_epu32(__m128i __a) { __m128i __r; __asm__("vphaddudq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_hsubw_epi8(__m128i __a) { __m128i __r; __asm__("vphsubbw %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_hsubd_epi16(__m128i __a) { __m128i __r; __asm__("vphsubwd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128i _mm_hsubq_epi32(__m128i __a) { __m128i __r; __asm__("vphsubdq %1, %0" : "=x"(__r) : "x"(__a)); return __r; }

// --- XOP: bytes and bits from here and there ----------------------------------------------------------------------
__NPKCEE_FMA4 __m128i _mm_cmov_si128(__m128i __a, __m128i __b, __m128i __c) { return (__m128i)(((__v2di)__a & (__v2di)__c) | ((__v2di)__b & ~(__v2di)__c)); }
__NPKCEE_FMA4 __m256i _mm256_cmov_si256(__m256i __a, __m256i __b, __m256i __c) { return (__m256i)(((__v4di)__a & (__v4di)__c) | ((__v4di)__b & ~(__v4di)__c)); }
__NPKCEE_FMA4 __m128i _mm_perm_epi8(__m128i __a, __m128i __b, __m128i __c) { __m128i __r; __asm__("vpperm %3, %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b), "x"(__c)); return __r; }
__NPKCEE_FMA4 __m128i _mm_rot_epi8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vprotb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_rot_epi16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vprotw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_rot_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vprotd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_rot_epi64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vprotq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_shl_epi8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpshlb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_shl_epi16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpshlw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_shl_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpshld %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_shl_epi64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpshlq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_sha_epi8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpshab %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_sha_epi16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpshaw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_sha_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpshad %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_sha_epi64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpshaq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_roti_epi8(__m128i __a, int __n) { __v16qu __b = (__v16qu)__a; return (__m128i)(__b << (__n & 7) | __b >> (-__n & 7)); }
__NPKCEE_FMA4 __m128i _mm_roti_epi16(__m128i __a, int __n) { __v8hu __b = (__v8hu)__a; return (__m128i)(__b << (__n & 15) | __b >> (-__n & 15)); }
__NPKCEE_FMA4 __m128i _mm_roti_epi32(__m128i __a, int __n) { __v4su __b = (__v4su)__a; return (__m128i)(__b << (__n & 31) | __b >> (-__n & 31)); }
__NPKCEE_FMA4 __m128i _mm_roti_epi64(__m128i __a, int __n) { __v2du __b = (__v2du)__a; return (__m128i)(__b << (__n & 63) | __b >> (-__n & 63)); }
#define _mm_permute2_pd(__a, __b, __c, __n) \
    (__extension__({ __m128d __r; __asm__("vpermil2pd %4, %3, %2, %1, %0" : "=x"(__r) : "x"((__m128d)(__a)), "x"((__m128d)(__b)), "x"((__m128i)(__c)), "i"(__n)); __r; }))
#define _mm256_permute2_pd(__a, __b, __c, __n) \
    (__extension__({ __m256d __r; __asm__("vpermil2pd %4, %3, %2, %1, %0" : "=x"(__r) : "x"((__m256d)(__a)), "x"((__m256d)(__b)), "x"((__m256i)(__c)), "i"(__n)); __r; }))
#define _mm_permute2_ps(__a, __b, __c, __n) \
    (__extension__({ __m128 __r; __asm__("vpermil2ps %4, %3, %2, %1, %0" : "=x"(__r) : "x"((__m128)(__a)), "x"((__m128)(__b)), "x"((__m128i)(__c)), "i"(__n)); __r; }))
#define _mm256_permute2_ps(__a, __b, __c, __n) \
    (__extension__({ __m256 __r; __asm__("vpermil2ps %4, %3, %2, %1, %0" : "=x"(__r) : "x"((__m256)(__a)), "x"((__m256)(__b)), "x"((__m256i)(__c)), "i"(__n)); __r; }))

// --- XOP: comparisons ---------------------------------------------------------------------------------------------
__NPKCEE_FMA4 __m128i _mm_comlt_epu8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomltub %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comle_epu8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomleub %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comgt_epu8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgtub %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comge_epu8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgeub %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comeq_epu8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomequb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comneq_epu8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomnequb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comfalse_epu8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomfalseub %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comtrue_epu8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomtrueub %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comlt_epu16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomltuw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comle_epu16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomleuw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comgt_epu16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgtuw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comge_epu16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgeuw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comeq_epu16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomequw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comneq_epu16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomnequw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comfalse_epu16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomfalseuw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comtrue_epu16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomtrueuw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comlt_epu32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomltud %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comle_epu32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomleud %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comgt_epu32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgtud %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comge_epu32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgeud %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comeq_epu32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomequd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comneq_epu32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomnequd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comfalse_epu32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomfalseud %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comtrue_epu32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomtrueud %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comlt_epu64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomltuq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comle_epu64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomleuq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comgt_epu64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgtuq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comge_epu64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgeuq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comeq_epu64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomequq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comneq_epu64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomnequq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comfalse_epu64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomfalseuq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comtrue_epu64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomtrueuq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comlt_epi8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomltb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comle_epi8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomleb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comgt_epi8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgtb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comge_epi8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgeb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comeq_epi8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomeqb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comneq_epi8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomneqb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comfalse_epi8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomfalseb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comtrue_epi8(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomtrueb %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comlt_epi16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomltw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comle_epi16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomlew %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comgt_epi16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgtw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comge_epi16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgew %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comeq_epi16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomeqw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comneq_epi16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomneqw %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comfalse_epi16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomfalsew %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comtrue_epi16(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomtruew %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comlt_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomltd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comle_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomled %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comgt_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgtd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comge_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomged %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comeq_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomeqd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comneq_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomneqd %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comfalse_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomfalsed %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comtrue_epi32(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomtrued %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comlt_epi64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomltq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comle_epi64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomleq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comgt_epi64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgtq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comge_epi64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomgeq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comeq_epi64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomeqq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comneq_epi64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomneqq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comfalse_epi64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomfalseq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }
__NPKCEE_FMA4 __m128i _mm_comtrue_epi64(__m128i __a, __m128i __b) { __m128i __r; __asm__("vpcomtrueq %2, %1, %0" : "=x"(__r) : "x"(__a), "x"(__b)); return __r; }

// --- XOP: what comes after the point ------------------------------------------------------------------------------
__NPKCEE_FMA4 __m128 _mm_frcz_ps(__m128 __a) { __m128 __r; __asm__("vfrczps %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128d _mm_frcz_pd(__m128d __a) { __m128d __r; __asm__("vfrczpd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m256 _mm256_frcz_ps(__m256 __a) { __m256 __r; __asm__("vfrczps %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m256d _mm256_frcz_pd(__m256d __a) { __m256d __r; __asm__("vfrczpd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_FMA4 __m128 _mm_frcz_ss(__m128 __a, __m128 __b) { __m128 __r; __asm__("vfrczss %1, %0" : "=x"(__r) : "x"(__b)); return _mm_move_ss(__a, __r); }
__NPKCEE_FMA4 __m128d _mm_frcz_sd(__m128d __a, __m128d __b) { __m128d __r; __asm__("vfrczsd %1, %0" : "=x"(__r) : "x"(__b)); return _mm_move_sd(__a, __r); }

// --- TBM: the lowest bits that are 0 or 1 -------------------------------------------------------------------------
#define __bextri_u32(__a, __n) (__extension__({ unsigned __r; __asm__("bextrl %2, %1, %0" : "=r"(__r) : "rm"((unsigned)(__a)), "i"((unsigned)(__n)) : "cc"); __r; }))
__NPKCEE_AMD unsigned __blcfill_u32(unsigned __a) { return __a & (__a + 1); }
__NPKCEE_AMD unsigned __blci_u32(unsigned __a) { return __a | ~(__a + 1); }
__NPKCEE_AMD unsigned __blcic_u32(unsigned __a) { return ~__a & (__a + 1); }
__NPKCEE_AMD unsigned __blcmsk_u32(unsigned __a) { return __a ^ (__a + 1); }
__NPKCEE_AMD unsigned __blcs_u32(unsigned __a) { return __a | (__a + 1); }
__NPKCEE_AMD unsigned __blsfill_u32(unsigned __a) { return __a | (__a - 1); }
__NPKCEE_AMD unsigned __blsic_u32(unsigned __a) { return ~__a | (__a - 1); }
__NPKCEE_AMD unsigned __t1mskc_u32(unsigned __a) { return ~__a | (__a + 1); }
__NPKCEE_AMD unsigned __tzmsk_u32(unsigned __a) { return ~__a & (__a - 1); }
#ifdef __x86_64__          // a register of 64 bits
#define __bextri_u64(__a, __n) (__extension__({ unsigned long long __r; __asm__("bextrq %2, %1, %0" : "=r"(__r) : "rm"((unsigned long long)(__a)), "i"((unsigned)(__n)) : "cc"); __r; }))
__NPKCEE_AMD unsigned long long __blcfill_u64(unsigned long long __a) { return __a & (__a + 1); }
__NPKCEE_AMD unsigned long long __blci_u64(unsigned long long __a) { return __a | ~(__a + 1); }
__NPKCEE_AMD unsigned long long __blcic_u64(unsigned long long __a) { return ~__a & (__a + 1); }
__NPKCEE_AMD unsigned long long __blcmsk_u64(unsigned long long __a) { return __a ^ (__a + 1); }
__NPKCEE_AMD unsigned long long __blcs_u64(unsigned long long __a) { return __a | (__a + 1); }
__NPKCEE_AMD unsigned long long __blsfill_u64(unsigned long long __a) { return __a | (__a - 1); }
__NPKCEE_AMD unsigned long long __blsic_u64(unsigned long long __a) { return ~__a | (__a - 1); }
__NPKCEE_AMD unsigned long long __t1mskc_u64(unsigned long long __a) { return ~__a | (__a + 1); }
__NPKCEE_AMD unsigned long long __tzmsk_u64(unsigned long long __a) { return ~__a & (__a - 1); }
#endif

// --- LWP ----------------------------------------------------------------------------------------------------------
__NPKCEE_AMD void __llwpcb(void *__p) { __asm__ __volatile__("llwpcb %0" : : "r"(__p) : "memory"); }
__NPKCEE_AMD void *__slwpcb(void) { void *__r; __asm__ __volatile__("slwpcb %0" : "=r"(__r) : : "memory"); return __r; }
#define __lwpval32(__a, __b, __n) \
    (__extension__({ __asm__ __volatile__("lwpval %2, %1, %0" : : "r"((unsigned)(__a)), "rm"((unsigned)(__b)), "i"((unsigned)(__n)) : "memory"); (void)0; }))
#ifdef __x86_64__          // a register of 64 bits
#define __lwpval64(__a, __b, __n) \
    (__extension__({ __asm__ __volatile__("lwpval %2, %k1, %0" : : "r"((unsigned long long)(__a)), "r"((unsigned)(__b)), "i"((unsigned)(__n)) : "memory"); (void)0; }))
#endif
#define __lwpins32(__a, __b, __n) \
    (__extension__({ unsigned char __r; __asm__ __volatile__("lwpins %3, %2, %1" : "=@ccc"(__r) : "r"((unsigned)(__a)), "rm"((unsigned)(__b)), "i"((unsigned)(__n)) : "memory"); __r; }))
#ifdef __x86_64__          // a register of 64 bits
#define __lwpins64(__a, __b, __n) \
    (__extension__({ unsigned char __r; __asm__ __volatile__("lwpins %3, %k2, %1" : "=@ccc"(__r) : "r"((unsigned long long)(__a)), "r"((unsigned)(__b)), "i"((unsigned)(__n)) : "memory"); __r; }))
#endif

#endif
