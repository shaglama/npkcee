// SSSE3. See xmmintrin.h on how this is written. What works in MMX's registers isn't here.
#ifndef __NPKCEE_TMMINTRIN_H
#define __NPKCEE_TMMINTRIN_H
#pragma npkcee later

#include <pmmintrin.h>

__NPKCEE_SSE __m128i _mm_hadd_epi16(__m128i __a, __m128i __b) { __asm__("%vphaddw %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_hadd_epi32(__m128i __a, __m128i __b) { __asm__("%vphaddd %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_hadds_epi16(__m128i __a, __m128i __b) { __asm__("%vphaddsw %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_hsub_epi16(__m128i __a, __m128i __b) { __asm__("%vphsubw %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_hsub_epi32(__m128i __a, __m128i __b) { __asm__("%vphsubd %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_hsubs_epi16(__m128i __a, __m128i __b) { __asm__("%vphsubsw %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_maddubs_epi16(__m128i __a, __m128i __b) { __asm__("%vpmaddubsw %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_mulhrs_epi16(__m128i __a, __m128i __b) { __asm__("%vpmulhrsw %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_shuffle_epi8(__m128i __a, __m128i __b) { __asm__("%vpshufb %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_sign_epi8(__m128i __a, __m128i __b) { __asm__("%vpsignb %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_sign_epi16(__m128i __a, __m128i __b) { __asm__("%vpsignw %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_sign_epi32(__m128i __a, __m128i __b) { __asm__("%vpsignd %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_abs_epi8(__m128i __a) { __m128i __r; __asm__("%vpabsb %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_SSE __m128i _mm_abs_epi16(__m128i __a) { __m128i __r; __asm__("%vpabsw %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
__NPKCEE_SSE __m128i _mm_abs_epi32(__m128i __a) { __m128i __r; __asm__("%vpabsd %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
#define _mm_alignr_epi8(__a, __b, __n) (__extension__({ __m128i __r = (__a); __asm__("%vpalignr %2, %1, %d0" : "+x"(__r) : "x"((__m128i)(__b)), "i"(__n)); __r; }))

// The same on MMX's eight bytes. For sums of neighbours the two come one after the other in one register.
#define __NPKCEE_BOTH(__a, __b) _mm_unpacklo_epi64(__npkcee_in(__a), __npkcee_in(__b))
__NPKCEE_SSE __m64 _mm_hadd_pi16(__m64 __a, __m64 __b) { __m128i __r = __NPKCEE_BOTH(__a, __b); return __npkcee_out(_mm_hadd_epi16(__r, __r)); }
__NPKCEE_SSE __m64 _mm_hadd_pi32(__m64 __a, __m64 __b) { __m128i __r = __NPKCEE_BOTH(__a, __b); return __npkcee_out(_mm_hadd_epi32(__r, __r)); }
__NPKCEE_SSE __m64 _mm_hadds_pi16(__m64 __a, __m64 __b) { __m128i __r = __NPKCEE_BOTH(__a, __b); return __npkcee_out(_mm_hadds_epi16(__r, __r)); }
__NPKCEE_SSE __m64 _mm_hsub_pi16(__m64 __a, __m64 __b) { __m128i __r = __NPKCEE_BOTH(__a, __b); return __npkcee_out(_mm_hsub_epi16(__r, __r)); }
__NPKCEE_SSE __m64 _mm_hsub_pi32(__m64 __a, __m64 __b) { __m128i __r = __NPKCEE_BOTH(__a, __b); return __npkcee_out(_mm_hsub_epi32(__r, __r)); }
__NPKCEE_SSE __m64 _mm_hsubs_pi16(__m64 __a, __m64 __b) { __m128i __r = __NPKCEE_BOTH(__a, __b); return __npkcee_out(_mm_hsubs_epi16(__r, __r)); }
__NPKCEE_SSE __m64 _mm_maddubs_pi16(__m64 __a, __m64 __b) { return __npkcee_out(_mm_maddubs_epi16(__npkcee_in(__a), __npkcee_in(__b))); }
__NPKCEE_SSE __m64 _mm_mulhrs_pi16(__m64 __a, __m64 __b) { return __npkcee_out(_mm_mulhrs_epi16(__npkcee_in(__a), __npkcee_in(__b))); }
__NPKCEE_SSE __m64 _mm_sign_pi8(__m64 __a, __m64 __b) { return __npkcee_out(_mm_sign_epi8(__npkcee_in(__a), __npkcee_in(__b))); }
__NPKCEE_SSE __m64 _mm_sign_pi16(__m64 __a, __m64 __b) { return __npkcee_out(_mm_sign_epi16(__npkcee_in(__a), __npkcee_in(__b))); }
__NPKCEE_SSE __m64 _mm_sign_pi32(__m64 __a, __m64 __b) { return __npkcee_out(_mm_sign_epi32(__npkcee_in(__a), __npkcee_in(__b))); }
__NPKCEE_SSE __m64 _mm_abs_pi8(__m64 __a) { return __npkcee_out(_mm_abs_epi8(__npkcee_in(__a))); }
__NPKCEE_SSE __m64 _mm_abs_pi16(__m64 __a) { return __npkcee_out(_mm_abs_epi16(__npkcee_in(__a))); }
__NPKCEE_SSE __m64 _mm_abs_pi32(__m64 __a) { return __npkcee_out(_mm_abs_epi32(__npkcee_in(__a))); }
__NPKCEE_SSE __m64 _mm_shuffle_pi8(__m64 __a, __m64 __b) { return __npkcee_out(_mm_shuffle_epi8(__npkcee_in(__a), _mm_and_si128(__npkcee_in(__b), _mm_set1_epi8((char)0x87)))); }
#define _mm_alignr_pi8(__a, __b, __n) __npkcee_out(_mm_srli_si128(__NPKCEE_BOTH((__b), (__a)), (__n)))

#endif
