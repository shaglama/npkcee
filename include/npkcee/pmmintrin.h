// SSE3. See xmmintrin.h on how this is written.
#ifndef __NPKCEE_PMMINTRIN_H
#define __NPKCEE_PMMINTRIN_H
#pragma npkcee later

#include <emmintrin.h>

// Numbers too small for all their digits count as 0 when they're read, by bit 6 of the control register.
#define _MM_DENORMALS_ZERO_MASK 0x0040
#define _MM_DENORMALS_ZERO_ON 0x0040
#define _MM_DENORMALS_ZERO_OFF 0x0000
#define _MM_GET_DENORMALS_ZERO_MODE() (_mm_getcsr() & _MM_DENORMALS_ZERO_MASK)
#define _MM_SET_DENORMALS_ZERO_MODE(__mode) _mm_setcsr((_mm_getcsr() & ~_MM_DENORMALS_ZERO_MASK) | (__mode))

__NPKCEE_SSE __m128 _mm_addsub_ps(__m128 __a, __m128 __b) { __asm__("%vaddsubps %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128 _mm_hadd_ps(__m128 __a, __m128 __b) { __asm__("%vhaddps %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128 _mm_hsub_ps(__m128 __a, __m128 __b) { __asm__("%vhsubps %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128d _mm_addsub_pd(__m128d __a, __m128d __b) { __asm__("%vaddsubpd %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128d _mm_hadd_pd(__m128d __a, __m128d __b) { __asm__("%vhaddpd %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128d _mm_hsub_pd(__m128d __a, __m128d __b) { __asm__("%vhsubpd %1, %d0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SSE __m128 _mm_movehdup_ps(__m128 __a) { return (__m128)__builtin_shufflevector((__v4sf)__a, (__v4sf)__a, 1, 1, 3, 3); }
__NPKCEE_SSE __m128 _mm_moveldup_ps(__m128 __a) { return (__m128)__builtin_shufflevector((__v4sf)__a, (__v4sf)__a, 0, 0, 2, 2); }
__NPKCEE_SSE __m128d _mm_movedup_pd(__m128d __a) { return (__m128d)__builtin_shufflevector((__v2df)__a, (__v2df)__a, 0, 0); }
__NPKCEE_SSE __m128d _mm_loaddup_pd(const double *__p) { return _mm_load1_pd(__p); }
__NPKCEE_SSE __m128i _mm_lddqu_si128(const __m128i *__p) { return _mm_loadu_si128(__p); }

// Only a kernel may wait like this.
__NPKCEE_SSE void _mm_monitor(const void *__p, unsigned __more, unsigned __hints) { __asm__ __volatile__("monitor" : : "a"(__p), "c"(__more), "d"(__hints)); }
__NPKCEE_SSE void _mm_mwait(unsigned __more, unsigned __hints) { __asm__ __volatile__("mwait" : : "a"(__hints), "c"(__more)); }

#endif
