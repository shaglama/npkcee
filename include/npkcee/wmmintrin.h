// AES, and products without carries. See xmmintrin.h on how this is written.
#ifndef __NPKCEE_WMMINTRIN_H
#define __NPKCEE_WMMINTRIN_H
#pragma npkcee later

#include <emmintrin.h>

__NPKCEE_SSE __m128i _mm_aesenc_si128(__m128i __a, __m128i __b) { __asm__("%vaesenc %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_aesenclast_si128(__m128i __a, __m128i __b) { __asm__("%vaesenclast %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_aesdec_si128(__m128i __a, __m128i __b) { __asm__("%vaesdec %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_aesdeclast_si128(__m128i __a, __m128i __b) { __asm__("%vaesdeclast %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128i _mm_aesimc_si128(__m128i __a) { __m128i __r; __asm__("%vaesimc %1, %0" : "=x"(__r) : "x"(__a)); return __r; }
#define _mm_aeskeygenassist_si128(__a, __n) (__extension__({ __m128i __r; __asm__("%vaeskeygenassist %2, %1, %0" : "=x"(__r) : "x"((__m128i)(__a)), "i"(__n)); __r; }))
#define _mm_clmulepi64_si128(__a, __b, __n) (__extension__({ __m128i __r = (__a); __asm__("%vpclmulqdq %2, %1, %d0" : "+x"(__r) : "x"((__m128i)(__b)), "i"(__n)); __r; }))

#endif
