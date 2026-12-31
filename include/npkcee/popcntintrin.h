// POPCNT, which SSE4.2 brought with it.
#ifndef __NPKCEE_POPCNTINTRIN_H
#define __NPKCEE_POPCNTINTRIN_H
#pragma npkcee later

#include <emmintrin.h>

__NPKCEE_SSE int _mm_popcnt_u32(unsigned __a) { __asm__("popcntl %0, %0" : "+r"(__a) : : "cc"); return (int)__a; }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SSE long long _mm_popcnt_u64(unsigned long long __a) { __asm__("popcntq %0, %0" : "+r"(__a) : : "cc"); return (long long)__a; }
#endif

#endif
