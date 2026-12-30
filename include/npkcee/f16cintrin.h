// F16C: floats of 16 bits, which are only for keeping. See avxintrin.h.
#ifndef __NPKCEE_F16CINTRIN_H
#define __NPKCEE_F16CINTRIN_H
#pragma npkcee later

#include <avxintrin.h>

#define __NPKCEE_F16C static __inline__ __attribute__((__always_inline__, __unused__, __target__("f16c")))

__NPKCEE_F16C __m128 _mm_cvtph_ps(__m128i __a) { __m128 __r; __asm__("vcvtph2ps %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_F16C __m256 _mm256_cvtph_ps(__m128i __a) { __m256 __r; __asm__("vcvtph2ps %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
#define _mm_cvtps_ph(__a, __n) (__extension__({ __m128i __r; __asm__("vcvtps2ph %2, %1, %0" : "=x"(__r) : "x"((__m128)(__a)), "i"(__n)); __r; }))
#define _mm256_cvtps_ph(__a, __n) (__extension__({ __m128i __r; __asm__("vcvtps2ph %2, %1, %0" : "=x"(__r) : "x"((__m256)(__a)), "i"(__n)); __r; }))
__NPKCEE_F16C float _cvtsh_ss(unsigned short __a) { return _mm_cvtph_ps(_mm_cvtsi32_si128(__a))[0]; }
#define _cvtss_sh(__a, __n) ((unsigned short)_mm_extract_epi16(_mm_cvtps_ph(_mm_set_ss(__a), (__n)), 0))

#endif
