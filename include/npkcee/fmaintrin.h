// FMA: a product and a sum with one rounding at the end. See avxintrin.h.
#ifndef __NPKCEE_FMAINTRIN_H
#define __NPKCEE_FMAINTRIN_H
#pragma npkcee later

#include <avxintrin.h>

#define __NPKCEE_FMA static __inline__ __attribute__((__always_inline__, __unused__, __target__("fma")))

__NPKCEE_FMA __m128 _mm_fmadd_ps(__m128 __a, __m128 __b, __m128 __c) { __asm__("vfmadd213ps %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128d _mm_fmadd_pd(__m128d __a, __m128d __b, __m128d __c) { __asm__("vfmadd213pd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m256 _mm256_fmadd_ps(__m256 __a, __m256 __b, __m256 __c) { __asm__("vfmadd213ps %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m256d _mm256_fmadd_pd(__m256d __a, __m256d __b, __m256d __c) { __asm__("vfmadd213pd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128 _mm_fmadd_ss(__m128 __a, __m128 __b, __m128 __c) { __asm__("vfmadd213ss %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128d _mm_fmadd_sd(__m128d __a, __m128d __b, __m128d __c) { __asm__("vfmadd213sd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128 _mm_fmsub_ps(__m128 __a, __m128 __b, __m128 __c) { __asm__("vfmsub213ps %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128d _mm_fmsub_pd(__m128d __a, __m128d __b, __m128d __c) { __asm__("vfmsub213pd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m256 _mm256_fmsub_ps(__m256 __a, __m256 __b, __m256 __c) { __asm__("vfmsub213ps %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m256d _mm256_fmsub_pd(__m256d __a, __m256d __b, __m256d __c) { __asm__("vfmsub213pd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128 _mm_fmsub_ss(__m128 __a, __m128 __b, __m128 __c) { __asm__("vfmsub213ss %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128d _mm_fmsub_sd(__m128d __a, __m128d __b, __m128d __c) { __asm__("vfmsub213sd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128 _mm_fnmadd_ps(__m128 __a, __m128 __b, __m128 __c) { __asm__("vfnmadd213ps %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128d _mm_fnmadd_pd(__m128d __a, __m128d __b, __m128d __c) { __asm__("vfnmadd213pd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m256 _mm256_fnmadd_ps(__m256 __a, __m256 __b, __m256 __c) { __asm__("vfnmadd213ps %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m256d _mm256_fnmadd_pd(__m256d __a, __m256d __b, __m256d __c) { __asm__("vfnmadd213pd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128 _mm_fnmadd_ss(__m128 __a, __m128 __b, __m128 __c) { __asm__("vfnmadd213ss %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128d _mm_fnmadd_sd(__m128d __a, __m128d __b, __m128d __c) { __asm__("vfnmadd213sd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128 _mm_fnmsub_ps(__m128 __a, __m128 __b, __m128 __c) { __asm__("vfnmsub213ps %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128d _mm_fnmsub_pd(__m128d __a, __m128d __b, __m128d __c) { __asm__("vfnmsub213pd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m256 _mm256_fnmsub_ps(__m256 __a, __m256 __b, __m256 __c) { __asm__("vfnmsub213ps %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m256d _mm256_fnmsub_pd(__m256d __a, __m256d __b, __m256d __c) { __asm__("vfnmsub213pd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128 _mm_fnmsub_ss(__m128 __a, __m128 __b, __m128 __c) { __asm__("vfnmsub213ss %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128d _mm_fnmsub_sd(__m128d __a, __m128d __b, __m128d __c) { __asm__("vfnmsub213sd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128 _mm_fmaddsub_ps(__m128 __a, __m128 __b, __m128 __c) { __asm__("vfmaddsub213ps %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128d _mm_fmaddsub_pd(__m128d __a, __m128d __b, __m128d __c) { __asm__("vfmaddsub213pd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m256 _mm256_fmaddsub_ps(__m256 __a, __m256 __b, __m256 __c) { __asm__("vfmaddsub213ps %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m256d _mm256_fmaddsub_pd(__m256d __a, __m256d __b, __m256d __c) { __asm__("vfmaddsub213pd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128 _mm_fmsubadd_ps(__m128 __a, __m128 __b, __m128 __c) { __asm__("vfmsubadd213ps %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m128d _mm_fmsubadd_pd(__m128d __a, __m128d __b, __m128d __c) { __asm__("vfmsubadd213pd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m256 _mm256_fmsubadd_ps(__m256 __a, __m256 __b, __m256 __c) { __asm__("vfmsubadd213ps %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }
__NPKCEE_FMA __m256d _mm256_fmsubadd_pd(__m256d __a, __m256d __b, __m256d __c) { __asm__("vfmsubadd213pd %2, %1, %0" : "+x"(__a) : "x"(__b), "x"(__c)); return __a; }

#endif
