// AVX-512's instructions for eight longs, for the bits of floating-point numbers, and what had been left out before.
// scripts/avx512.py writes this file: change that, and not this.
#ifndef __NPKCEE_AVX512DQINTRIN_H
#define __NPKCEE_AVX512DQINTRIN_H
#pragma npkcee later

#include <avx512fintrin.h>

#define __NPKCEE_DQ __NPKCEE_TARGET("avx512dq")
#define __NPKCEE_DQVL __NPKCEE_TARGET("avx512dq,avx512vl")

// --- arithmetic ---------------------------------------------------------------------------------------------------
__NPKCEE_DQ __m512i _mm512_mullo_epi64(__m512i __a, __m512i __b) { return (__m512i)((__v8du)__a * (__v8du)__b); }
__NPKCEE_DQVL __m256i _mm256_mullo_epi64(__m256i __a, __m256i __b) { return (__m256i)((__v4du)__a * (__v4du)__b); }
__NPKCEE_DQVL __m128i _mm_mullo_epi64(__m128i __a, __m128i __b) { return (__m128i)((__v2du)__a * (__v2du)__b); }
__NPKCEE_DQ __m512i _mm512_mask_mullo_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_mullo_epi64(__a, __b), (__v8di)__w); }
__NPKCEE_DQ __m512i _mm512_maskz_mullo_epi64(__mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_mullo_epi64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_DQVL __m256i _mm256_mask_mullo_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_mullo_epi64(__a, __b), (__v4di)__w); }
__NPKCEE_DQVL __m256i _mm256_maskz_mullo_epi64(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_mullo_epi64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_DQVL __m128i _mm_mask_mullo_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_mullo_epi64(__a, __b), (__v2di)__w); }
__NPKCEE_DQVL __m128i _mm_maskz_mullo_epi64(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_mullo_epi64(__a, __b), (__v2di){ 0 }); }
__NPKCEE_DQ __m512 _mm512_and_ps(__m512 __a, __m512 __b) { return (__m512)((__m512i)__a & (__m512i)__b); }
__NPKCEE_DQ __m512 _mm512_mask_and_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_and_ps(__a, __b), (__v16sf)__w); }
__NPKCEE_DQ __m512 _mm512_maskz_and_ps(__mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_and_ps(__a, __b), (__v16sf){ 0 }); }
__NPKCEE_DQVL __m256 _mm256_mask_and_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_and_ps(__a, __b), (__v8sf)__w); }
__NPKCEE_DQVL __m256 _mm256_maskz_and_ps(__mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_and_ps(__a, __b), (__v8sf){ 0 }); }
__NPKCEE_DQVL __m128 _mm_mask_and_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_and_ps(__a, __b), (__v4sf)__w); }
__NPKCEE_DQVL __m128 _mm_maskz_and_ps(__mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_and_ps(__a, __b), (__v4sf){ 0 }); }
__NPKCEE_DQ __m512 _mm512_or_ps(__m512 __a, __m512 __b) { return (__m512)((__m512i)__a | (__m512i)__b); }
__NPKCEE_DQ __m512 _mm512_mask_or_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_or_ps(__a, __b), (__v16sf)__w); }
__NPKCEE_DQ __m512 _mm512_maskz_or_ps(__mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_or_ps(__a, __b), (__v16sf){ 0 }); }
__NPKCEE_DQVL __m256 _mm256_mask_or_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_or_ps(__a, __b), (__v8sf)__w); }
__NPKCEE_DQVL __m256 _mm256_maskz_or_ps(__mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_or_ps(__a, __b), (__v8sf){ 0 }); }
__NPKCEE_DQVL __m128 _mm_mask_or_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_or_ps(__a, __b), (__v4sf)__w); }
__NPKCEE_DQVL __m128 _mm_maskz_or_ps(__mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_or_ps(__a, __b), (__v4sf){ 0 }); }
__NPKCEE_DQ __m512 _mm512_xor_ps(__m512 __a, __m512 __b) { return (__m512)((__m512i)__a ^ (__m512i)__b); }
__NPKCEE_DQ __m512 _mm512_mask_xor_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_xor_ps(__a, __b), (__v16sf)__w); }
__NPKCEE_DQ __m512 _mm512_maskz_xor_ps(__mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_xor_ps(__a, __b), (__v16sf){ 0 }); }
__NPKCEE_DQVL __m256 _mm256_mask_xor_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_xor_ps(__a, __b), (__v8sf)__w); }
__NPKCEE_DQVL __m256 _mm256_maskz_xor_ps(__mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_xor_ps(__a, __b), (__v8sf){ 0 }); }
__NPKCEE_DQVL __m128 _mm_mask_xor_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_xor_ps(__a, __b), (__v4sf)__w); }
__NPKCEE_DQVL __m128 _mm_maskz_xor_ps(__mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_xor_ps(__a, __b), (__v4sf){ 0 }); }
__NPKCEE_DQ __m512 _mm512_andnot_ps(__m512 __a, __m512 __b) { return (__m512)(~(__m512i)__a & (__m512i)__b); }
__NPKCEE_DQ __m512 _mm512_mask_andnot_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_andnot_ps(__a, __b), (__v16sf)__w); }
__NPKCEE_DQ __m512 _mm512_maskz_andnot_ps(__mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_andnot_ps(__a, __b), (__v16sf){ 0 }); }
__NPKCEE_DQVL __m256 _mm256_mask_andnot_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_andnot_ps(__a, __b), (__v8sf)__w); }
__NPKCEE_DQVL __m256 _mm256_maskz_andnot_ps(__mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_andnot_ps(__a, __b), (__v8sf){ 0 }); }
__NPKCEE_DQVL __m128 _mm_mask_andnot_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_andnot_ps(__a, __b), (__v4sf)__w); }
__NPKCEE_DQVL __m128 _mm_maskz_andnot_ps(__mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_andnot_ps(__a, __b), (__v4sf){ 0 }); }
#define _mm512_range_ps(__a, __b, __n) __NPKCEE_2N(__m512, "vrangeps %[n], ", (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_mask_range_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512, "vrangeps %[n], ", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_maskz_range_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m512, "vrangeps %[n], ", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm256_range_ps(__a, __b, __n) __NPKCEE_2N(__m256, "vrangeps %[n], ", (__m256)(__a), (__m256)(__b), (__n))
#define _mm256_mask_range_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256, "vrangeps %[n], ", (__m256)(__w), (__mmask8)(__u), (__m256)(__a), (__m256)(__b), (__n))
#define _mm256_maskz_range_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m256, "vrangeps %[n], ", (__mmask8)(__u), (__m256)(__a), (__m256)(__b), (__n))
#define _mm_range_ps(__a, __b, __n) __NPKCEE_2N(__m128, "vrangeps %[n], ", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_range_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vrangeps %[n], ", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_range_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vrangeps %[n], ", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm512_range_round_ps(__a, __b, __m, __n) __NPKCEE_2NN(__m512, "vrangeps %[i], %r[n]", (__m512)(__a), (__m512)(__b), (__m), (__n))
#define _mm512_mask_range_round_ps(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m512, "vrangeps %[i], %r[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__m), (__n))
#define _mm512_maskz_range_round_ps(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m512, "vrangeps %[i], %r[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__m), (__n))
#define _mm512_reduce_ps(__a, __n) __NPKCEE_1N(__m512, "vreduceps %[n], ", (__m512)(__a), (__n))
#define _mm512_mask_reduce_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m512, "vreduceps %[n], ", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_reduce_ps(__u, __a, __n) __NPKCEE_1NZ(__m512, "vreduceps %[n], ", (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm256_reduce_ps(__a, __n) __NPKCEE_1N(__m256, "vreduceps %[n], ", (__m256)(__a), (__n))
#define _mm256_mask_reduce_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m256, "vreduceps %[n], ", (__m256)(__w), (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm256_maskz_reduce_ps(__u, __a, __n) __NPKCEE_1NZ(__m256, "vreduceps %[n], ", (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm_reduce_ps(__a, __n) __NPKCEE_1N(__m128, "vreduceps %[n], ", (__m128)(__a), (__n))
#define _mm_mask_reduce_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m128, "vreduceps %[n], ", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__n))
#define _mm_maskz_reduce_ps(__u, __a, __n) __NPKCEE_1NZ(__m128, "vreduceps %[n], ", (__mmask8)(__u), (__m128)(__a), (__n))
#define _mm512_reduce_round_ps(__a, __m, __n) __NPKCEE_1NN(__m512, "vreduceps %[i], %r[n]", (__m512)(__a), (__m), (__n))
#define _mm512_mask_reduce_round_ps(__w, __u, __a, __m, __n) __NPKCEE_1NNM(__m512, "vreduceps %[i], %r[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m), (__n))
#define _mm512_maskz_reduce_round_ps(__u, __a, __m, __n) __NPKCEE_1NNZ(__m512, "vreduceps %[i], %r[n]", (__mmask16)(__u), (__m512)(__a), (__m), (__n))
#define _mm512_fpclass_ps_mask(__a, __n) __NPKCEE_K1N(__mmask16, "vfpclasspsz %[n], ", (__m512)(__a), (__n))
#define _mm512_mask_fpclass_ps_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask16, "vfpclasspsz %[n], ", (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm256_fpclass_ps_mask(__a, __n) __NPKCEE_K1N(__mmask8, "vfpclasspsy %[n], ", (__m256)(__a), (__n))
#define _mm256_mask_fpclass_ps_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask8, "vfpclasspsy %[n], ", (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm_fpclass_ps_mask(__a, __n) __NPKCEE_K1N(__mmask8, "vfpclasspsx %[n], ", (__m128)(__a), (__n))
#define _mm_mask_fpclass_ps_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask8, "vfpclasspsx %[n], ", (__mmask8)(__u), (__m128)(__a), (__n))
__NPKCEE_DQ __m512d _mm512_and_pd(__m512d __a, __m512d __b) { return (__m512d)((__m512i)__a & (__m512i)__b); }
__NPKCEE_DQ __m512d _mm512_mask_and_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_and_pd(__a, __b), (__v8df)__w); }
__NPKCEE_DQ __m512d _mm512_maskz_and_pd(__mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_and_pd(__a, __b), (__v8df){ 0 }); }
__NPKCEE_DQVL __m256d _mm256_mask_and_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_and_pd(__a, __b), (__v4df)__w); }
__NPKCEE_DQVL __m256d _mm256_maskz_and_pd(__mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_and_pd(__a, __b), (__v4df){ 0 }); }
__NPKCEE_DQVL __m128d _mm_mask_and_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_and_pd(__a, __b), (__v2df)__w); }
__NPKCEE_DQVL __m128d _mm_maskz_and_pd(__mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_and_pd(__a, __b), (__v2df){ 0 }); }
__NPKCEE_DQ __m512d _mm512_or_pd(__m512d __a, __m512d __b) { return (__m512d)((__m512i)__a | (__m512i)__b); }
__NPKCEE_DQ __m512d _mm512_mask_or_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_or_pd(__a, __b), (__v8df)__w); }
__NPKCEE_DQ __m512d _mm512_maskz_or_pd(__mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_or_pd(__a, __b), (__v8df){ 0 }); }
__NPKCEE_DQVL __m256d _mm256_mask_or_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_or_pd(__a, __b), (__v4df)__w); }
__NPKCEE_DQVL __m256d _mm256_maskz_or_pd(__mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_or_pd(__a, __b), (__v4df){ 0 }); }
__NPKCEE_DQVL __m128d _mm_mask_or_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_or_pd(__a, __b), (__v2df)__w); }
__NPKCEE_DQVL __m128d _mm_maskz_or_pd(__mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_or_pd(__a, __b), (__v2df){ 0 }); }
__NPKCEE_DQ __m512d _mm512_xor_pd(__m512d __a, __m512d __b) { return (__m512d)((__m512i)__a ^ (__m512i)__b); }
__NPKCEE_DQ __m512d _mm512_mask_xor_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_xor_pd(__a, __b), (__v8df)__w); }
__NPKCEE_DQ __m512d _mm512_maskz_xor_pd(__mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_xor_pd(__a, __b), (__v8df){ 0 }); }
__NPKCEE_DQVL __m256d _mm256_mask_xor_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_xor_pd(__a, __b), (__v4df)__w); }
__NPKCEE_DQVL __m256d _mm256_maskz_xor_pd(__mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_xor_pd(__a, __b), (__v4df){ 0 }); }
__NPKCEE_DQVL __m128d _mm_mask_xor_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_xor_pd(__a, __b), (__v2df)__w); }
__NPKCEE_DQVL __m128d _mm_maskz_xor_pd(__mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_xor_pd(__a, __b), (__v2df){ 0 }); }
__NPKCEE_DQ __m512d _mm512_andnot_pd(__m512d __a, __m512d __b) { return (__m512d)(~(__m512i)__a & (__m512i)__b); }
__NPKCEE_DQ __m512d _mm512_mask_andnot_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_andnot_pd(__a, __b), (__v8df)__w); }
__NPKCEE_DQ __m512d _mm512_maskz_andnot_pd(__mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_andnot_pd(__a, __b), (__v8df){ 0 }); }
__NPKCEE_DQVL __m256d _mm256_mask_andnot_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_andnot_pd(__a, __b), (__v4df)__w); }
__NPKCEE_DQVL __m256d _mm256_maskz_andnot_pd(__mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_andnot_pd(__a, __b), (__v4df){ 0 }); }
__NPKCEE_DQVL __m128d _mm_mask_andnot_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_andnot_pd(__a, __b), (__v2df)__w); }
__NPKCEE_DQVL __m128d _mm_maskz_andnot_pd(__mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_andnot_pd(__a, __b), (__v2df){ 0 }); }
#define _mm512_range_pd(__a, __b, __n) __NPKCEE_2N(__m512d, "vrangepd %[n], ", (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_mask_range_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512d, "vrangepd %[n], ", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_maskz_range_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m512d, "vrangepd %[n], ", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm256_range_pd(__a, __b, __n) __NPKCEE_2N(__m256d, "vrangepd %[n], ", (__m256d)(__a), (__m256d)(__b), (__n))
#define _mm256_mask_range_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256d, "vrangepd %[n], ", (__m256d)(__w), (__mmask8)(__u), (__m256d)(__a), (__m256d)(__b), (__n))
#define _mm256_maskz_range_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m256d, "vrangepd %[n], ", (__mmask8)(__u), (__m256d)(__a), (__m256d)(__b), (__n))
#define _mm_range_pd(__a, __b, __n) __NPKCEE_2N(__m128d, "vrangepd %[n], ", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_range_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vrangepd %[n], ", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_range_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vrangepd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm512_range_round_pd(__a, __b, __m, __n) __NPKCEE_2NN(__m512d, "vrangepd %[i], %r[n]", (__m512d)(__a), (__m512d)(__b), (__m), (__n))
#define _mm512_mask_range_round_pd(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m512d, "vrangepd %[i], %r[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__m), (__n))
#define _mm512_maskz_range_round_pd(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m512d, "vrangepd %[i], %r[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__m), (__n))
#define _mm512_reduce_pd(__a, __n) __NPKCEE_1N(__m512d, "vreducepd %[n], ", (__m512d)(__a), (__n))
#define _mm512_mask_reduce_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m512d, "vreducepd %[n], ", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_reduce_pd(__u, __a, __n) __NPKCEE_1NZ(__m512d, "vreducepd %[n], ", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm256_reduce_pd(__a, __n) __NPKCEE_1N(__m256d, "vreducepd %[n], ", (__m256d)(__a), (__n))
#define _mm256_mask_reduce_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m256d, "vreducepd %[n], ", (__m256d)(__w), (__mmask8)(__u), (__m256d)(__a), (__n))
#define _mm256_maskz_reduce_pd(__u, __a, __n) __NPKCEE_1NZ(__m256d, "vreducepd %[n], ", (__mmask8)(__u), (__m256d)(__a), (__n))
#define _mm_reduce_pd(__a, __n) __NPKCEE_1N(__m128d, "vreducepd %[n], ", (__m128d)(__a), (__n))
#define _mm_mask_reduce_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m128d, "vreducepd %[n], ", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__n))
#define _mm_maskz_reduce_pd(__u, __a, __n) __NPKCEE_1NZ(__m128d, "vreducepd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__n))
#define _mm512_reduce_round_pd(__a, __m, __n) __NPKCEE_1NN(__m512d, "vreducepd %[i], %r[n]", (__m512d)(__a), (__m), (__n))
#define _mm512_mask_reduce_round_pd(__w, __u, __a, __m, __n) __NPKCEE_1NNM(__m512d, "vreducepd %[i], %r[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m), (__n))
#define _mm512_maskz_reduce_round_pd(__u, __a, __m, __n) __NPKCEE_1NNZ(__m512d, "vreducepd %[i], %r[n]", (__mmask8)(__u), (__m512d)(__a), (__m), (__n))
#define _mm512_fpclass_pd_mask(__a, __n) __NPKCEE_K1N(__mmask8, "vfpclasspdz %[n], ", (__m512d)(__a), (__n))
#define _mm512_mask_fpclass_pd_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask8, "vfpclasspdz %[n], ", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm256_fpclass_pd_mask(__a, __n) __NPKCEE_K1N(__mmask8, "vfpclasspdy %[n], ", (__m256d)(__a), (__n))
#define _mm256_mask_fpclass_pd_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask8, "vfpclasspdy %[n], ", (__mmask8)(__u), (__m256d)(__a), (__n))
#define _mm_fpclass_pd_mask(__a, __n) __NPKCEE_K1N(__mmask8, "vfpclasspdx %[n], ", (__m128d)(__a), (__n))
#define _mm_mask_fpclass_pd_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask8, "vfpclasspdx %[n], ", (__mmask8)(__u), (__m128d)(__a), (__n))
#define _mm_range_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vrangess %[n], ", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_range_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vrangess %[n], ", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_range_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vrangess %[n], ", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_range_round_ss(__a, __b, __m, __n) __NPKCEE_2NN(__m128, "vrangess %[i], %r[n]", (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_mask_range_round_ss(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m128, "vrangess %[i], %r[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_maskz_range_round_ss(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m128, "vrangess %[i], %r[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_reduce_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vreducess %[n], ", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_reduce_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vreducess %[n], ", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_reduce_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vreducess %[n], ", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_reduce_round_ss(__a, __b, __m, __n) __NPKCEE_2NN(__m128, "vreducess %[i], %r[n]", (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_mask_reduce_round_ss(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m128, "vreducess %[i], %r[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_maskz_reduce_round_ss(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m128, "vreducess %[i], %r[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_fpclass_ss_mask(__a, __n) __NPKCEE_K1N(__mmask8, "vfpclassss %[n], ", (__m128)(__a), (__n))
#define _mm_mask_fpclass_ss_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask8, "vfpclassss %[n], ", (__mmask8)(__u), (__m128)(__a), (__n))
#define _mm_range_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vrangesd %[n], ", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_range_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vrangesd %[n], ", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_range_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vrangesd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_range_round_sd(__a, __b, __m, __n) __NPKCEE_2NN(__m128d, "vrangesd %[i], %r[n]", (__m128d)(__a), (__m128d)(__b), (__m), (__n))
#define _mm_mask_range_round_sd(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m128d, "vrangesd %[i], %r[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m), (__n))
#define _mm_maskz_range_round_sd(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m128d, "vrangesd %[i], %r[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m), (__n))
#define _mm_reduce_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vreducesd %[n], ", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_reduce_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vreducesd %[n], ", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_reduce_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vreducesd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_reduce_round_sd(__a, __b, __m, __n) __NPKCEE_2NN(__m128d, "vreducesd %[i], %r[n]", (__m128d)(__a), (__m128d)(__b), (__m), (__n))
#define _mm_mask_reduce_round_sd(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m128d, "vreducesd %[i], %r[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m), (__n))
#define _mm_maskz_reduce_round_sd(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m128d, "vreducesd %[i], %r[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m), (__n))
#define _mm_fpclass_sd_mask(__a, __n) __NPKCEE_K1N(__mmask8, "vfpclasssd %[n], ", (__m128d)(__a), (__n))
#define _mm_mask_fpclass_sd_mask(__u, __a, __n) __NPKCEE_K1NM(__mmask8, "vfpclasssd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__n))

// --- elements in other places -------------------------------------------------------------------------------------
#define _mm512_extractf32x8_ps(__a, __n) __NPKCEE_1N(__m256, "vextractf32x8 %[n], ", (__m512)(__a), (__n))
#define _mm512_mask_extractf32x8_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m256, "vextractf32x8 %[n], ", (__m256)(__w), (__mmask8)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_extractf32x8_ps(__u, __a, __n) __NPKCEE_1NZ(__m256, "vextractf32x8 %[n], ", (__mmask8)(__u), (__m512)(__a), (__n))
#define _mm512_insertf32x8(__a, __b, __n) __NPKCEE_2N(__m512, "vinsertf32x8 %[n], ", (__m512)(__a), (__m256)(__b), (__n))
#define _mm512_mask_insertf32x8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512, "vinsertf32x8 %[n], ", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m256)(__b), (__n))
#define _mm512_maskz_insertf32x8(__u, __a, __b, __n) __NPKCEE_2NZ(__m512, "vinsertf32x8 %[n], ", (__mmask16)(__u), (__m512)(__a), (__m256)(__b), (__n))
#define _mm512_extracti32x8_epi32(__a, __n) __NPKCEE_1N(__m256i, "vextracti32x8 %[n], ", (__m512i)(__a), (__n))
#define _mm512_mask_extracti32x8_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vextracti32x8 %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_extracti32x8_epi32(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vextracti32x8 %[n], ", (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_inserti32x8(__a, __b, __n) __NPKCEE_2N(__m512i, "vinserti32x8 %[n], ", (__m512i)(__a), (__m256i)(__b), (__n))
#define _mm512_mask_inserti32x8(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vinserti32x8 %[n], ", (__m512i)(__w), (__mmask16)(__u), (__m512i)(__a), (__m256i)(__b), (__n))
#define _mm512_maskz_inserti32x8(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vinserti32x8 %[n], ", (__mmask16)(__u), (__m512i)(__a), (__m256i)(__b), (__n))
#define _mm512_extractf64x2_pd(__a, __n) __NPKCEE_1N(__m128d, "vextractf64x2 %[n], ", (__m512d)(__a), (__n))
#define _mm512_mask_extractf64x2_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m128d, "vextractf64x2 %[n], ", (__m128d)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_extractf64x2_pd(__u, __a, __n) __NPKCEE_1NZ(__m128d, "vextractf64x2 %[n], ", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_insertf64x2(__a, __b, __n) __NPKCEE_2N(__m512d, "vinsertf64x2 %[n], ", (__m512d)(__a), (__m128d)(__b), (__n))
#define _mm512_mask_insertf64x2(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512d, "vinsertf64x2 %[n], ", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m128d)(__b), (__n))
#define _mm512_maskz_insertf64x2(__u, __a, __b, __n) __NPKCEE_2NZ(__m512d, "vinsertf64x2 %[n], ", (__mmask8)(__u), (__m512d)(__a), (__m128d)(__b), (__n))
#define _mm256_extractf64x2_pd(__a, __n) __NPKCEE_1N(__m128d, "vextractf64x2 %[n], ", (__m256d)(__a), (__n))
#define _mm256_mask_extractf64x2_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m128d, "vextractf64x2 %[n], ", (__m128d)(__w), (__mmask8)(__u), (__m256d)(__a), (__n))
#define _mm256_maskz_extractf64x2_pd(__u, __a, __n) __NPKCEE_1NZ(__m128d, "vextractf64x2 %[n], ", (__mmask8)(__u), (__m256d)(__a), (__n))
#define _mm256_insertf64x2(__a, __b, __n) __NPKCEE_2N(__m256d, "vinsertf64x2 %[n], ", (__m256d)(__a), (__m128d)(__b), (__n))
#define _mm256_mask_insertf64x2(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256d, "vinsertf64x2 %[n], ", (__m256d)(__w), (__mmask8)(__u), (__m256d)(__a), (__m128d)(__b), (__n))
#define _mm256_maskz_insertf64x2(__u, __a, __b, __n) __NPKCEE_2NZ(__m256d, "vinsertf64x2 %[n], ", (__mmask8)(__u), (__m256d)(__a), (__m128d)(__b), (__n))
#define _mm512_extracti64x2_epi64(__a, __n) __NPKCEE_1N(__m128i, "vextracti64x2 %[n], ", (__m512i)(__a), (__n))
#define _mm512_mask_extracti64x2_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m128i, "vextracti64x2 %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_extracti64x2_epi64(__u, __a, __n) __NPKCEE_1NZ(__m128i, "vextracti64x2 %[n], ", (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_inserti64x2(__a, __b, __n) __NPKCEE_2N(__m512i, "vinserti64x2 %[n], ", (__m512i)(__a), (__m128i)(__b), (__n))
#define _mm512_mask_inserti64x2(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vinserti64x2 %[n], ", (__m512i)(__w), (__mmask8)(__u), (__m512i)(__a), (__m128i)(__b), (__n))
#define _mm512_maskz_inserti64x2(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vinserti64x2 %[n], ", (__mmask8)(__u), (__m512i)(__a), (__m128i)(__b), (__n))
#define _mm256_extracti64x2_epi64(__a, __n) __NPKCEE_1N(__m128i, "vextracti64x2 %[n], ", (__m256i)(__a), (__n))
#define _mm256_mask_extracti64x2_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m128i, "vextracti64x2 %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm256_maskz_extracti64x2_epi64(__u, __a, __n) __NPKCEE_1NZ(__m128i, "vextracti64x2 %[n], ", (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm256_inserti64x2(__a, __b, __n) __NPKCEE_2N(__m256i, "vinserti64x2 %[n], ", (__m256i)(__a), (__m128i)(__b), (__n))
#define _mm256_mask_inserti64x2(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vinserti64x2 %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__m128i)(__b), (__n))
#define _mm256_maskz_inserti64x2(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vinserti64x2 %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m128i)(__b), (__n))
__NPKCEE_DQ __m512 _mm512_broadcast_f32x8(__m256 __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 2, 3, 4, 5, 6, 7); }
__NPKCEE_DQ __m512 _mm512_mask_broadcast_f32x8(__m512 __w, __mmask16 __u, __m256 __a) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_broadcast_f32x8(__a), (__v16sf)__w); }
__NPKCEE_DQ __m512 _mm512_maskz_broadcast_f32x8(__mmask16 __u, __m256 __a) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_broadcast_f32x8(__a), (__v16sf){ 0 }); }
__NPKCEE_DQ __m512i _mm512_broadcast_i32x8(__m256i __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 0, 1, 2, 3); }
__NPKCEE_DQ __m512i _mm512_mask_broadcast_i32x8(__m512i __w, __mmask16 __u, __m256i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_broadcast_i32x8(__a), (__v16si)__w); }
__NPKCEE_DQ __m512i _mm512_maskz_broadcast_i32x8(__mmask16 __u, __m256i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_broadcast_i32x8(__a), (__v16si){ 0 }); }
__NPKCEE_DQ __m512d _mm512_broadcast_f64x2(__m128d __a) { return __builtin_shufflevector(__a, __a, 0, 1, 0, 1, 0, 1, 0, 1); }
__NPKCEE_DQ __m512d _mm512_mask_broadcast_f64x2(__m512d __w, __mmask8 __u, __m128d __a) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_broadcast_f64x2(__a), (__v8df)__w); }
__NPKCEE_DQ __m512d _mm512_maskz_broadcast_f64x2(__mmask8 __u, __m128d __a) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_broadcast_f64x2(__a), (__v8df){ 0 }); }
__NPKCEE_DQVL __m256d _mm256_broadcast_f64x2(__m128d __a) { return __builtin_shufflevector(__a, __a, 0, 1, 0, 1); }
__NPKCEE_DQVL __m256d _mm256_mask_broadcast_f64x2(__m256d __w, __mmask8 __u, __m128d __a) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_broadcast_f64x2(__a), (__v4df)__w); }
__NPKCEE_DQVL __m256d _mm256_maskz_broadcast_f64x2(__mmask8 __u, __m128d __a) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_broadcast_f64x2(__a), (__v4df){ 0 }); }
__NPKCEE_DQ __m512i _mm512_broadcast_i64x2(__m128i __a) { return __builtin_shufflevector(__a, __a, 0, 1, 0, 1, 0, 1, 0, 1); }
__NPKCEE_DQ __m512i _mm512_mask_broadcast_i64x2(__m512i __w, __mmask8 __u, __m128i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_broadcast_i64x2(__a), (__v8di)__w); }
__NPKCEE_DQ __m512i _mm512_maskz_broadcast_i64x2(__mmask8 __u, __m128i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_broadcast_i64x2(__a), (__v8di){ 0 }); }
__NPKCEE_DQVL __m256i _mm256_broadcast_i64x2(__m128i __a) { return __builtin_shufflevector(__a, __a, 0, 1, 0, 1); }
__NPKCEE_DQVL __m256i _mm256_mask_broadcast_i64x2(__m256i __w, __mmask8 __u, __m128i __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_broadcast_i64x2(__a), (__v4di)__w); }
__NPKCEE_DQVL __m256i _mm256_maskz_broadcast_i64x2(__mmask8 __u, __m128i __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_broadcast_i64x2(__a), (__v4di){ 0 }); }
__NPKCEE_DQ __m512 _mm512_broadcast_f32x2(__m128 __a) { __NPKCEE_1(__m512, "vbroadcastf32x2 ") }
__NPKCEE_DQ __m512 _mm512_mask_broadcast_f32x2(__m512 __w, __mmask16 __u, __m128 __a) { __NPKCEE_1M("vbroadcastf32x2 ") }
__NPKCEE_DQ __m512 _mm512_maskz_broadcast_f32x2(__mmask16 __u, __m128 __a) { __NPKCEE_1Z(__m512, "vbroadcastf32x2 ") }
__NPKCEE_DQVL __m256 _mm256_broadcast_f32x2(__m128 __a) { __NPKCEE_1(__m256, "vbroadcastf32x2 ") }
__NPKCEE_DQVL __m256 _mm256_mask_broadcast_f32x2(__m256 __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vbroadcastf32x2 ") }
__NPKCEE_DQVL __m256 _mm256_maskz_broadcast_f32x2(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m256, "vbroadcastf32x2 ") }
__NPKCEE_DQ __m512i _mm512_broadcast_i32x2(__m128i __a) { __NPKCEE_1(__m512i, "vbroadcasti32x2 ") }
__NPKCEE_DQ __m512i _mm512_mask_broadcast_i32x2(__m512i __w, __mmask16 __u, __m128i __a) { __NPKCEE_1M("vbroadcasti32x2 ") }
__NPKCEE_DQ __m512i _mm512_maskz_broadcast_i32x2(__mmask16 __u, __m128i __a) { __NPKCEE_1Z(__m512i, "vbroadcasti32x2 ") }
__NPKCEE_DQVL __m256i _mm256_broadcast_i32x2(__m128i __a) { __NPKCEE_1(__m256i, "vbroadcasti32x2 ") }
__NPKCEE_DQVL __m256i _mm256_mask_broadcast_i32x2(__m256i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vbroadcasti32x2 ") }
__NPKCEE_DQVL __m256i _mm256_maskz_broadcast_i32x2(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vbroadcasti32x2 ") }
__NPKCEE_DQVL __m128i _mm_broadcast_i32x2(__m128i __a) { __NPKCEE_1(__m128i, "vbroadcasti32x2 ") }
__NPKCEE_DQVL __m128i _mm_mask_broadcast_i32x2(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vbroadcasti32x2 ") }
__NPKCEE_DQVL __m128i _mm_maskz_broadcast_i32x2(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vbroadcasti32x2 ") }

// --- other kinds of numbers ---------------------------------------------------------------------------------------
__NPKCEE_DQ __m512i _mm512_cvtps_epi64(__m256 __a) { __NPKCEE_1(__m512i, "vcvtps2qq ") }
__NPKCEE_DQ __m512i _mm512_mask_cvtps_epi64(__m512i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvtps2qq ") }
__NPKCEE_DQ __m512i _mm512_maskz_cvtps_epi64(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m512i, "vcvtps2qq ") }
__NPKCEE_DQVL __m256i _mm256_cvtps_epi64(__m128 __a) { __NPKCEE_1(__m256i, "vcvtps2qq ") }
__NPKCEE_DQVL __m256i _mm256_mask_cvtps_epi64(__m256i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvtps2qq ") }
__NPKCEE_DQVL __m256i _mm256_maskz_cvtps_epi64(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m256i, "vcvtps2qq ") }
__NPKCEE_DQVL __m128i _mm_cvtps_epi64(__m128 __a) { __NPKCEE_1(__m128i, "vcvtps2qq ") }
__NPKCEE_DQVL __m128i _mm_mask_cvtps_epi64(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvtps2qq ") }
__NPKCEE_DQVL __m128i _mm_maskz_cvtps_epi64(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvtps2qq ") }
__NPKCEE_DQ __m512i _mm512_cvttps_epi64(__m256 __a) { __NPKCEE_1(__m512i, "vcvttps2qq ") }
__NPKCEE_DQ __m512i _mm512_mask_cvttps_epi64(__m512i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvttps2qq ") }
__NPKCEE_DQ __m512i _mm512_maskz_cvttps_epi64(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m512i, "vcvttps2qq ") }
__NPKCEE_DQVL __m256i _mm256_cvttps_epi64(__m128 __a) { __NPKCEE_1(__m256i, "vcvttps2qq ") }
__NPKCEE_DQVL __m256i _mm256_mask_cvttps_epi64(__m256i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2qq ") }
__NPKCEE_DQVL __m256i _mm256_maskz_cvttps_epi64(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m256i, "vcvttps2qq ") }
__NPKCEE_DQVL __m128i _mm_cvttps_epi64(__m128 __a) { __NPKCEE_1(__m128i, "vcvttps2qq ") }
__NPKCEE_DQVL __m128i _mm_mask_cvttps_epi64(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2qq ") }
__NPKCEE_DQVL __m128i _mm_maskz_cvttps_epi64(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvttps2qq ") }
__NPKCEE_DQ __m256 _mm512_cvtepi64_ps(__m512i __a) { __NPKCEE_1(__m256, "vcvtqq2ps ") }
__NPKCEE_DQ __m256 _mm512_mask_cvtepi64_ps(__m256 __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vcvtqq2ps ") }
__NPKCEE_DQ __m256 _mm512_maskz_cvtepi64_ps(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m256, "vcvtqq2ps ") }
__NPKCEE_DQVL __m128 _mm256_cvtepi64_ps(__m256i __a) { __NPKCEE_1(__m128, "vcvtqq2ps ") }
__NPKCEE_DQVL __m128 _mm256_mask_cvtepi64_ps(__m128 __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vcvtqq2ps ") }
__NPKCEE_DQVL __m128 _mm256_maskz_cvtepi64_ps(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128, "vcvtqq2ps ") }
__NPKCEE_DQVL __m128 _mm_cvtepi64_ps(__m128i __a) { __NPKCEE_1(__m128, "vcvtqq2ps ") }
__NPKCEE_DQVL __m128 _mm_mask_cvtepi64_ps(__m128 __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtqq2ps ") }
__NPKCEE_DQVL __m128 _mm_maskz_cvtepi64_ps(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128, "vcvtqq2ps ") }
#define _mm512_cvt_roundps_epi64(__a, __n) __NPKCEE_1N(__m512i, "vcvtps2qq %R[n]", (__m256)(__a), (__n))
#define _mm512_mask_cvt_roundps_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtps2qq %R[n]", (__m512i)(__w), (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm512_maskz_cvt_roundps_epi64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtps2qq %R[n]", (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm512_cvtt_roundps_epi64(__a, __n) __NPKCEE_1N(__m512i, "vcvttps2qq %r[n]", (__m256)(__a), (__n))
#define _mm512_mask_cvtt_roundps_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttps2qq %r[n]", (__m512i)(__w), (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm512_maskz_cvtt_roundps_epi64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttps2qq %r[n]", (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm512_cvt_roundepi64_ps(__a, __n) __NPKCEE_1N(__m256, "vcvtqq2ps %R[n]", (__m512i)(__a), (__n))
#define _mm512_mask_cvt_roundepi64_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m256, "vcvtqq2ps %R[n]", (__m256)(__w), (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_cvt_roundepi64_ps(__u, __a, __n) __NPKCEE_1NZ(__m256, "vcvtqq2ps %R[n]", (__mmask8)(__u), (__m512i)(__a), (__n))
__NPKCEE_DQ __m512i _mm512_cvtps_epu64(__m256 __a) { __NPKCEE_1(__m512i, "vcvtps2uqq ") }
__NPKCEE_DQ __m512i _mm512_mask_cvtps_epu64(__m512i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvtps2uqq ") }
__NPKCEE_DQ __m512i _mm512_maskz_cvtps_epu64(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m512i, "vcvtps2uqq ") }
__NPKCEE_DQVL __m256i _mm256_cvtps_epu64(__m128 __a) { __NPKCEE_1(__m256i, "vcvtps2uqq ") }
__NPKCEE_DQVL __m256i _mm256_mask_cvtps_epu64(__m256i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvtps2uqq ") }
__NPKCEE_DQVL __m256i _mm256_maskz_cvtps_epu64(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m256i, "vcvtps2uqq ") }
__NPKCEE_DQVL __m128i _mm_cvtps_epu64(__m128 __a) { __NPKCEE_1(__m128i, "vcvtps2uqq ") }
__NPKCEE_DQVL __m128i _mm_mask_cvtps_epu64(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvtps2uqq ") }
__NPKCEE_DQVL __m128i _mm_maskz_cvtps_epu64(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvtps2uqq ") }
__NPKCEE_DQ __m512i _mm512_cvttps_epu64(__m256 __a) { __NPKCEE_1(__m512i, "vcvttps2uqq ") }
__NPKCEE_DQ __m512i _mm512_mask_cvttps_epu64(__m512i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvttps2uqq ") }
__NPKCEE_DQ __m512i _mm512_maskz_cvttps_epu64(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m512i, "vcvttps2uqq ") }
__NPKCEE_DQVL __m256i _mm256_cvttps_epu64(__m128 __a) { __NPKCEE_1(__m256i, "vcvttps2uqq ") }
__NPKCEE_DQVL __m256i _mm256_mask_cvttps_epu64(__m256i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2uqq ") }
__NPKCEE_DQVL __m256i _mm256_maskz_cvttps_epu64(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m256i, "vcvttps2uqq ") }
__NPKCEE_DQVL __m128i _mm_cvttps_epu64(__m128 __a) { __NPKCEE_1(__m128i, "vcvttps2uqq ") }
__NPKCEE_DQVL __m128i _mm_mask_cvttps_epu64(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2uqq ") }
__NPKCEE_DQVL __m128i _mm_maskz_cvttps_epu64(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvttps2uqq ") }
__NPKCEE_DQ __m256 _mm512_cvtepu64_ps(__m512i __a) { __NPKCEE_1(__m256, "vcvtuqq2ps ") }
__NPKCEE_DQ __m256 _mm512_mask_cvtepu64_ps(__m256 __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vcvtuqq2ps ") }
__NPKCEE_DQ __m256 _mm512_maskz_cvtepu64_ps(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m256, "vcvtuqq2ps ") }
__NPKCEE_DQVL __m128 _mm256_cvtepu64_ps(__m256i __a) { __NPKCEE_1(__m128, "vcvtuqq2ps ") }
__NPKCEE_DQVL __m128 _mm256_mask_cvtepu64_ps(__m128 __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vcvtuqq2ps ") }
__NPKCEE_DQVL __m128 _mm256_maskz_cvtepu64_ps(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128, "vcvtuqq2ps ") }
__NPKCEE_DQVL __m128 _mm_cvtepu64_ps(__m128i __a) { __NPKCEE_1(__m128, "vcvtuqq2ps ") }
__NPKCEE_DQVL __m128 _mm_mask_cvtepu64_ps(__m128 __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtuqq2ps ") }
__NPKCEE_DQVL __m128 _mm_maskz_cvtepu64_ps(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128, "vcvtuqq2ps ") }
#define _mm512_cvt_roundps_epu64(__a, __n) __NPKCEE_1N(__m512i, "vcvtps2uqq %R[n]", (__m256)(__a), (__n))
#define _mm512_mask_cvt_roundps_epu64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtps2uqq %R[n]", (__m512i)(__w), (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm512_maskz_cvt_roundps_epu64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtps2uqq %R[n]", (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm512_cvtt_roundps_epu64(__a, __n) __NPKCEE_1N(__m512i, "vcvttps2uqq %r[n]", (__m256)(__a), (__n))
#define _mm512_mask_cvtt_roundps_epu64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttps2uqq %r[n]", (__m512i)(__w), (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm512_maskz_cvtt_roundps_epu64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttps2uqq %r[n]", (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm512_cvt_roundepu64_ps(__a, __n) __NPKCEE_1N(__m256, "vcvtuqq2ps %R[n]", (__m512i)(__a), (__n))
#define _mm512_mask_cvt_roundepu64_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m256, "vcvtuqq2ps %R[n]", (__m256)(__w), (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_cvt_roundepu64_ps(__u, __a, __n) __NPKCEE_1NZ(__m256, "vcvtuqq2ps %R[n]", (__mmask8)(__u), (__m512i)(__a), (__n))
__NPKCEE_DQ __m512i _mm512_cvtpd_epi64(__m512d __a) { __NPKCEE_1(__m512i, "vcvtpd2qq ") }
__NPKCEE_DQ __m512i _mm512_mask_cvtpd_epi64(__m512i __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvtpd2qq ") }
__NPKCEE_DQ __m512i _mm512_maskz_cvtpd_epi64(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m512i, "vcvtpd2qq ") }
__NPKCEE_DQVL __m256i _mm256_cvtpd_epi64(__m256d __a) { __NPKCEE_1(__m256i, "vcvtpd2qq ") }
__NPKCEE_DQVL __m256i _mm256_mask_cvtpd_epi64(__m256i __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvtpd2qq ") }
__NPKCEE_DQVL __m256i _mm256_maskz_cvtpd_epi64(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m256i, "vcvtpd2qq ") }
__NPKCEE_DQVL __m128i _mm_cvtpd_epi64(__m128d __a) { __NPKCEE_1(__m128i, "vcvtpd2qq ") }
__NPKCEE_DQVL __m128i _mm_mask_cvtpd_epi64(__m128i __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvtpd2qq ") }
__NPKCEE_DQVL __m128i _mm_maskz_cvtpd_epi64(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128i, "vcvtpd2qq ") }
__NPKCEE_DQ __m512i _mm512_cvttpd_epi64(__m512d __a) { __NPKCEE_1(__m512i, "vcvttpd2qq ") }
__NPKCEE_DQ __m512i _mm512_mask_cvttpd_epi64(__m512i __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvttpd2qq ") }
__NPKCEE_DQ __m512i _mm512_maskz_cvttpd_epi64(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m512i, "vcvttpd2qq ") }
__NPKCEE_DQVL __m256i _mm256_cvttpd_epi64(__m256d __a) { __NPKCEE_1(__m256i, "vcvttpd2qq ") }
__NPKCEE_DQVL __m256i _mm256_mask_cvttpd_epi64(__m256i __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvttpd2qq ") }
__NPKCEE_DQVL __m256i _mm256_maskz_cvttpd_epi64(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m256i, "vcvttpd2qq ") }
__NPKCEE_DQVL __m128i _mm_cvttpd_epi64(__m128d __a) { __NPKCEE_1(__m128i, "vcvttpd2qq ") }
__NPKCEE_DQVL __m128i _mm_mask_cvttpd_epi64(__m128i __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvttpd2qq ") }
__NPKCEE_DQVL __m128i _mm_maskz_cvttpd_epi64(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128i, "vcvttpd2qq ") }
__NPKCEE_DQ __m512d _mm512_cvtepi64_pd(__m512i __a) { __NPKCEE_1(__m512d, "vcvtqq2pd ") }
__NPKCEE_DQ __m512d _mm512_mask_cvtepi64_pd(__m512d __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vcvtqq2pd ") }
__NPKCEE_DQ __m512d _mm512_maskz_cvtepi64_pd(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m512d, "vcvtqq2pd ") }
__NPKCEE_DQVL __m256d _mm256_cvtepi64_pd(__m256i __a) { __NPKCEE_1(__m256d, "vcvtqq2pd ") }
__NPKCEE_DQVL __m256d _mm256_mask_cvtepi64_pd(__m256d __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vcvtqq2pd ") }
__NPKCEE_DQVL __m256d _mm256_maskz_cvtepi64_pd(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256d, "vcvtqq2pd ") }
__NPKCEE_DQVL __m128d _mm_cvtepi64_pd(__m128i __a) { __NPKCEE_1(__m128d, "vcvtqq2pd ") }
__NPKCEE_DQVL __m128d _mm_mask_cvtepi64_pd(__m128d __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtqq2pd ") }
__NPKCEE_DQVL __m128d _mm_maskz_cvtepi64_pd(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128d, "vcvtqq2pd ") }
#define _mm512_cvt_roundpd_epi64(__a, __n) __NPKCEE_1N(__m512i, "vcvtpd2qq %R[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvt_roundpd_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtpd2qq %R[n]", (__m512i)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvt_roundpd_epi64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtpd2qq %R[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_cvtt_roundpd_epi64(__a, __n) __NPKCEE_1N(__m512i, "vcvttpd2qq %r[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvtt_roundpd_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttpd2qq %r[n]", (__m512i)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvtt_roundpd_epi64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttpd2qq %r[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_cvt_roundepi64_pd(__a, __n) __NPKCEE_1N(__m512d, "vcvtqq2pd %R[n]", (__m512i)(__a), (__n))
#define _mm512_mask_cvt_roundepi64_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m512d, "vcvtqq2pd %R[n]", (__m512d)(__w), (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_cvt_roundepi64_pd(__u, __a, __n) __NPKCEE_1NZ(__m512d, "vcvtqq2pd %R[n]", (__mmask8)(__u), (__m512i)(__a), (__n))
__NPKCEE_DQ __m512i _mm512_cvtpd_epu64(__m512d __a) { __NPKCEE_1(__m512i, "vcvtpd2uqq ") }
__NPKCEE_DQ __m512i _mm512_mask_cvtpd_epu64(__m512i __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvtpd2uqq ") }
__NPKCEE_DQ __m512i _mm512_maskz_cvtpd_epu64(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m512i, "vcvtpd2uqq ") }
__NPKCEE_DQVL __m256i _mm256_cvtpd_epu64(__m256d __a) { __NPKCEE_1(__m256i, "vcvtpd2uqq ") }
__NPKCEE_DQVL __m256i _mm256_mask_cvtpd_epu64(__m256i __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvtpd2uqq ") }
__NPKCEE_DQVL __m256i _mm256_maskz_cvtpd_epu64(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m256i, "vcvtpd2uqq ") }
__NPKCEE_DQVL __m128i _mm_cvtpd_epu64(__m128d __a) { __NPKCEE_1(__m128i, "vcvtpd2uqq ") }
__NPKCEE_DQVL __m128i _mm_mask_cvtpd_epu64(__m128i __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvtpd2uqq ") }
__NPKCEE_DQVL __m128i _mm_maskz_cvtpd_epu64(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128i, "vcvtpd2uqq ") }
__NPKCEE_DQ __m512i _mm512_cvttpd_epu64(__m512d __a) { __NPKCEE_1(__m512i, "vcvttpd2uqq ") }
__NPKCEE_DQ __m512i _mm512_mask_cvttpd_epu64(__m512i __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvttpd2uqq ") }
__NPKCEE_DQ __m512i _mm512_maskz_cvttpd_epu64(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m512i, "vcvttpd2uqq ") }
__NPKCEE_DQVL __m256i _mm256_cvttpd_epu64(__m256d __a) { __NPKCEE_1(__m256i, "vcvttpd2uqq ") }
__NPKCEE_DQVL __m256i _mm256_mask_cvttpd_epu64(__m256i __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvttpd2uqq ") }
__NPKCEE_DQVL __m256i _mm256_maskz_cvttpd_epu64(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m256i, "vcvttpd2uqq ") }
__NPKCEE_DQVL __m128i _mm_cvttpd_epu64(__m128d __a) { __NPKCEE_1(__m128i, "vcvttpd2uqq ") }
__NPKCEE_DQVL __m128i _mm_mask_cvttpd_epu64(__m128i __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvttpd2uqq ") }
__NPKCEE_DQVL __m128i _mm_maskz_cvttpd_epu64(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128i, "vcvttpd2uqq ") }
__NPKCEE_DQ __m512d _mm512_cvtepu64_pd(__m512i __a) { __NPKCEE_1(__m512d, "vcvtuqq2pd ") }
__NPKCEE_DQ __m512d _mm512_mask_cvtepu64_pd(__m512d __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vcvtuqq2pd ") }
__NPKCEE_DQ __m512d _mm512_maskz_cvtepu64_pd(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m512d, "vcvtuqq2pd ") }
__NPKCEE_DQVL __m256d _mm256_cvtepu64_pd(__m256i __a) { __NPKCEE_1(__m256d, "vcvtuqq2pd ") }
__NPKCEE_DQVL __m256d _mm256_mask_cvtepu64_pd(__m256d __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vcvtuqq2pd ") }
__NPKCEE_DQVL __m256d _mm256_maskz_cvtepu64_pd(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256d, "vcvtuqq2pd ") }
__NPKCEE_DQVL __m128d _mm_cvtepu64_pd(__m128i __a) { __NPKCEE_1(__m128d, "vcvtuqq2pd ") }
__NPKCEE_DQVL __m128d _mm_mask_cvtepu64_pd(__m128d __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtuqq2pd ") }
__NPKCEE_DQVL __m128d _mm_maskz_cvtepu64_pd(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128d, "vcvtuqq2pd ") }
#define _mm512_cvt_roundpd_epu64(__a, __n) __NPKCEE_1N(__m512i, "vcvtpd2uqq %R[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvt_roundpd_epu64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtpd2uqq %R[n]", (__m512i)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvt_roundpd_epu64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtpd2uqq %R[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_cvtt_roundpd_epu64(__a, __n) __NPKCEE_1N(__m512i, "vcvttpd2uqq %r[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvtt_roundpd_epu64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttpd2uqq %r[n]", (__m512i)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvtt_roundpd_epu64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttpd2uqq %r[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_cvt_roundepu64_pd(__a, __n) __NPKCEE_1N(__m512d, "vcvtuqq2pd %R[n]", (__m512i)(__a), (__n))
#define _mm512_mask_cvt_roundepu64_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m512d, "vcvtuqq2pd %R[n]", (__m512d)(__w), (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_cvt_roundepu64_pd(__u, __a, __n) __NPKCEE_1NZ(__m512d, "vcvtuqq2pd %R[n]", (__mmask8)(__u), (__m512i)(__a), (__n))

// --- masks themselves ---------------------------------------------------------------------------------------------
__NPKCEE_DQ __mmask16 _mm512_movepi32_mask(__m512i __a) { return __builtin_npkcee_mask((__v16si)__a); }
__NPKCEE_DQ __m512i _mm512_movm_epi32(__mmask16 __a) { return (__m512i)__builtin_npkcee_pick(__a, ~(__v16si){ 0 }, (__v16si){ 0 }); }
__NPKCEE_DQVL __mmask8 _mm256_movepi32_mask(__m256i __a) { return __builtin_npkcee_mask((__v8si)__a); }
__NPKCEE_DQVL __m256i _mm256_movm_epi32(__mmask8 __a) { return (__m256i)__builtin_npkcee_pick(__a, ~(__v8si){ 0 }, (__v8si){ 0 }); }
__NPKCEE_DQVL __mmask8 _mm_movepi32_mask(__m128i __a) { return __builtin_npkcee_mask((__v4si)__a); }
__NPKCEE_DQVL __m128i _mm_movm_epi32(__mmask8 __a) { return (__m128i)__builtin_npkcee_pick(__a, ~(__v4si){ 0 }, (__v4si){ 0 }); }
__NPKCEE_DQ __mmask8 _mm512_movepi64_mask(__m512i __a) { return __builtin_npkcee_mask((__v8di)__a); }
__NPKCEE_DQ __m512i _mm512_movm_epi64(__mmask8 __a) { return (__m512i)__builtin_npkcee_pick(__a, ~(__v8di){ 0 }, (__v8di){ 0 }); }
__NPKCEE_DQVL __mmask8 _mm256_movepi64_mask(__m256i __a) { return __builtin_npkcee_mask((__v4di)__a); }
__NPKCEE_DQVL __m256i _mm256_movm_epi64(__mmask8 __a) { return (__m256i)__builtin_npkcee_pick(__a, ~(__v4di){ 0 }, (__v4di){ 0 }); }
__NPKCEE_DQVL __mmask8 _mm_movepi64_mask(__m128i __a) { return __builtin_npkcee_mask((__v2di)__a); }
__NPKCEE_DQVL __m128i _mm_movm_epi64(__mmask8 __a) { return (__m128i)__builtin_npkcee_pick(__a, ~(__v2di){ 0 }, (__v2di){ 0 }); }
__NPKCEE_DQ __mmask8 _kand_mask8(__mmask8 __a, __mmask8 __b) { return (__mmask8)(__a & __b); }
__NPKCEE_DQ __mmask8 _kandn_mask8(__mmask8 __a, __mmask8 __b) { return (__mmask8)(~__a & __b); }
__NPKCEE_DQ __mmask8 _kor_mask8(__mmask8 __a, __mmask8 __b) { return (__mmask8)(__a | __b); }
__NPKCEE_DQ __mmask8 _kxnor_mask8(__mmask8 __a, __mmask8 __b) { return (__mmask8)(~(__a ^ __b)); }
__NPKCEE_DQ __mmask8 _kxor_mask8(__mmask8 __a, __mmask8 __b) { return (__mmask8)(__a ^ __b); }
__NPKCEE_DQ __mmask8 _knot_mask8(__mmask8 __a) { return (__mmask8)~__a; }
__NPKCEE_DQ unsigned char _kortestz_mask8_u8(__mmask8 __a, __mmask8 __b) { return (__a | __b) == 0; }
__NPKCEE_DQ unsigned char _kortestc_mask8_u8(__mmask8 __a, __mmask8 __b) { return (__a | __b) == 255; }
__NPKCEE_DQ unsigned char _kortest_mask8_u8(__mmask8 __a, __mmask8 __b, unsigned char *__c) { *__c = (__a | __b) == 255; return (__a | __b) == 0; }
__NPKCEE_DQ unsigned int _cvtmask8_u32(__mmask8 __a) { return __a; }
__NPKCEE_DQ __mmask8 _cvtu32_mask8(unsigned int __a) { return (__mmask8)__a; }
__NPKCEE_DQ __mmask8 _load_mask8(__mmask8 *__p) { return *__p; }
__NPKCEE_DQ void _store_mask8(__mmask8 *__p, __mmask8 __a) { *__p = __a; }
__NPKCEE_DQ __mmask8 _kshiftli_mask8(__mmask8 __a, unsigned int __n) { return __n > 7 ? 0 : (__mmask8)(__a << __n); }
__NPKCEE_DQ __mmask8 _kshiftri_mask8(__mmask8 __a, unsigned int __n) { return __n > 7 ? 0 : (__mmask8)(__a >> __n); }
__NPKCEE_DQ __mmask8 _kadd_mask8(__mmask8 __a, __mmask8 __b) { return (__mmask8)(__a + __b); }
__NPKCEE_DQ unsigned char _ktestz_mask8_u8(__mmask8 __a, __mmask8 __b) { return (__a & __b) == 0; }
__NPKCEE_DQ unsigned char _ktestc_mask8_u8(__mmask8 __a, __mmask8 __b) { return (~__a & __b) == 0; }
__NPKCEE_DQ unsigned char _ktest_mask8_u8(__mmask8 __a, __mmask8 __b, unsigned char *__c) { *__c = (~__a & __b) == 0; return (__a & __b) == 0; }
__NPKCEE_DQ __mmask16 _kadd_mask16(__mmask16 __a, __mmask16 __b) { return (__mmask16)(__a + __b); }
__NPKCEE_DQ unsigned char _ktestz_mask16_u8(__mmask16 __a, __mmask16 __b) { return (__a & __b) == 0; }
__NPKCEE_DQ unsigned char _ktestc_mask16_u8(__mmask16 __a, __mmask16 __b) { return (~__a & __b) == 0; }
__NPKCEE_DQ unsigned char _ktest_mask16_u8(__mmask16 __a, __mmask16 __b, unsigned char *__c) { *__c = (~__a & __b) == 0; return (__a & __b) == 0; }

#endif
