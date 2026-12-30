// The processor's own instructions, as far as npkcee has them: MMX, SSE to SSE4.2, AES, AVX, AVX2, FMA, F16C, AVX-512, what came after
// that, and those for one number at a time.
#ifndef __NPKCEE_IMMINTRIN_H
#define __NPKCEE_IMMINTRIN_H
#pragma npkcee later

#include <smmintrin.h>
#include <wmmintrin.h>
#include <avx2intrin.h>
#include <fmaintrin.h>
#include <f16cintrin.h>
#include <avx512fintrin.h>
#include <avx512bwintrin.h>
#include <avx512dqintrin.h>
#include <avx512cdintrin.h>
#include <avx512moreintrin.h>
#include <avx512fp16intrin.h>
#include <laterintrin.h>
#include <systemintrin.h>

__NPKCEE_SSE unsigned long long __rdtsc(void) { unsigned __a, __d; __asm__ __volatile__("rdtsc" : "=a"(__a), "=d"(__d)); return (unsigned long long)__d << 32 | __a; }
__NPKCEE_SSE unsigned long long _rdtsc(void) { return __rdtsc(); }
__NPKCEE_SSE unsigned long long __rdtscp(unsigned *__p) {
    unsigned __a, __d; __asm__ __volatile__("rdtscp" : "=a"(__a), "=d"(__d), "=c"(*__p)); return (unsigned long long)__d << 32 | __a;
}
__NPKCEE_SSE int __bswapd(int __a) { return (int)__builtin_bswap32((unsigned)__a); }
__NPKCEE_SSE long long __bswapq(long long __a) { return (long long)__builtin_bswap64((unsigned long long)__a); }
__NPKCEE_SSE int __bsfd(int __a) { return __builtin_ctz((unsigned)__a); }
__NPKCEE_SSE int __bsrd(int __a) { return 31 - __builtin_clz((unsigned)__a); }
__NPKCEE_SSE int __bsfq(long long __a) { return __builtin_ctzll((unsigned long long)__a); }
__NPKCEE_SSE int __bsrq(long long __a) { return 63 - __builtin_clzll((unsigned long long)__a); }
__NPKCEE_SSE int __popcntd(unsigned __a) { return __builtin_popcount(__a); }
__NPKCEE_SSE long long __popcntq(unsigned long long __a) { return __builtin_popcountll(__a); }
__NPKCEE_SSE unsigned __rold(unsigned __a, int __n) { return __a << (__n & 31) | __a >> (-__n & 31); }
__NPKCEE_SSE unsigned __rord(unsigned __a, int __n) { return __a >> (__n & 31) | __a << (-__n & 31); }
__NPKCEE_SSE unsigned long long __rolq(unsigned long long __a, int __n) { return __a << (__n & 63) | __a >> (-__n & 63); }
__NPKCEE_SSE unsigned long long __rorq(unsigned long long __a, int __n) { return __a >> (__n & 63) | __a << (-__n & 63); }
#define _bswap(__a) __bswapd(__a)
#define _bswap64(__a) __bswapq(__a)
#define _popcnt32(__a) __popcntd(__a)
#define _popcnt64(__a) __popcntq(__a)
#define _bit_scan_forward(__a) __bsfd(__a)
#define _bit_scan_reverse(__a) __bsrd(__a)
#define _rotl(__a, __n) __rold((__a), (__n))
#define _rotr(__a, __n) __rord((__a), (__n))
#define _lrotl(__a, __n) __rolq((__a), (__n))
#define _lrotr(__a, __n) __rorq((__a), (__n))

// Sums and differences longer than a register.
__NPKCEE_SSE unsigned char _addcarry_u32(unsigned char __c, unsigned __a, unsigned __b, unsigned *__p) {
    unsigned long long __r = (unsigned long long)__a + __b + (__c != 0); *__p = (unsigned)__r; return (unsigned char)(__r >> 32);
}
__NPKCEE_SSE unsigned char _subborrow_u32(unsigned char __c, unsigned __a, unsigned __b, unsigned *__p) {
    unsigned long long __r = (unsigned long long)__a - __b - (__c != 0); *__p = (unsigned)__r; return (unsigned char)(__r >> 32 & 1);
}
__NPKCEE_SSE unsigned char _addcarry_u64(unsigned char __c, unsigned long long __a, unsigned long long __b, unsigned long long *__p) {
    unsigned __int128 __r = (unsigned __int128)__a + __b + (__c != 0); *__p = (unsigned long long)__r; return (unsigned char)(__r >> 64);
}
__NPKCEE_SSE unsigned char _subborrow_u64(unsigned char __c, unsigned long long __a, unsigned long long __b, unsigned long long *__p) {
    unsigned __int128 __r = (unsigned __int128)__a - __b - (__c != 0); *__p = (unsigned long long)__r; return (unsigned char)(__r >> 64 & 1);
}
#define _addcarryx_u32 _addcarry_u32
#define _addcarryx_u64 _addcarry_u64

// Random numbers: 0 when there's none just now.
#define __NPKCEE_RANDOM(__name, __what, __type) \
    __NPKCEE_SSE int __name(__type *__p) { unsigned char __c; __asm__ __volatile__(__what " %0; setc %1" : "=r"(*__p), "=qm"(__c) : : "cc"); return __c; }
__NPKCEE_RANDOM(_rdrand16_step, "rdrand", unsigned short)
__NPKCEE_RANDOM(_rdrand32_step, "rdrand", unsigned)
__NPKCEE_RANDOM(_rdrand64_step, "rdrand", unsigned long long)
__NPKCEE_RANDOM(_rdseed16_step, "rdseed", unsigned short)
__NPKCEE_RANDOM(_rdseed32_step, "rdseed", unsigned)
__NPKCEE_RANDOM(_rdseed64_step, "rdseed", unsigned long long)

// BMI, BMI2 and LZCNT.
#define __NPKCEE_BITS(__w, __type) \
    __NPKCEE_SSE __type __andn_u##__w(__type __a, __type __b) { return ~__a & __b; } \
    __NPKCEE_SSE __type __blsi_u##__w(__type __a) { return __a & -__a; } \
    __NPKCEE_SSE __type __blsr_u##__w(__type __a) { return __a & (__a - 1); } \
    __NPKCEE_SSE __type __blsmsk_u##__w(__type __a) { return __a ^ (__a - 1); } \
    __NPKCEE_SSE __type __tzcnt_u##__w(__type __a) { return __a ? (__type)__builtin_ctzll(__a) : __w; } \
    __NPKCEE_SSE __type __lzcnt##__w(__type __a) { return __a ? (__type)__builtin_clzll(__a) - (64 - __w) : __w; } \
    __NPKCEE_SSE __type __bextr_u##__w(__type __a, __type __how) { unsigned __from = __how & 255, __n = __how >> 8 & 255; \
        if (__from >= __w) return 0; __a >>= __from; return __n >= __w ? __a : __a & (((__type)1 << __n) - 1); } \
    __NPKCEE_SSE __type _bzhi_u##__w(__type __a, unsigned __n) { __n &= 255; return __n >= __w ? __a : __a & (((__type)1 << __n) - 1); } \
    __NPKCEE_SSE __type _pdep_u##__w(__type __a, __type __m) { __asm__("pdep %2, %1, %0" : "=r"(__a) : "r"(__a), "r"(__m)); return __a; } \
    __NPKCEE_SSE __type _pext_u##__w(__type __a, __type __m) { __asm__("pext %2, %1, %0" : "=r"(__a) : "r"(__a), "r"(__m)); return __a; }
__NPKCEE_BITS(32, unsigned)
__NPKCEE_BITS(64, unsigned long long)
__NPKCEE_SSE unsigned _mulx_u32(unsigned __a, unsigned __b, unsigned *__high) { unsigned long long __r = (unsigned long long)__a * __b; *__high = (unsigned)(__r >> 32); return (unsigned)__r; }
__NPKCEE_SSE unsigned long long _mulx_u64(unsigned long long __a, unsigned long long __b, unsigned long long *__high) {
    unsigned __int128 __r = (unsigned __int128)__a * __b; *__high = (unsigned long long)(__r >> 64); return (unsigned long long)__r;
}
__NPKCEE_SSE unsigned _bextr_u32(unsigned __a, unsigned __from, unsigned __n) { return __bextr_u32(__a, (__from & 255) | (__n & 255) << 8); }
__NPKCEE_SSE unsigned long long _bextr_u64(unsigned long long __a, unsigned __from, unsigned __n) { return __bextr_u64(__a, (__from & 255) | (__n & 255) << 8); }
#define _andn_u32 __andn_u32
#define _andn_u64 __andn_u64
#define _blsi_u32 __blsi_u32
#define _blsi_u64 __blsi_u64
#define _blsr_u32 __blsr_u32
#define _blsr_u64 __blsr_u64
#define _blsmsk_u32 __blsmsk_u32
#define _blsmsk_u64 __blsmsk_u64
#define _tzcnt_u32 __tzcnt_u32
#define _tzcnt_u64 __tzcnt_u64
#define _lzcnt_u32 __lzcnt32
#define _lzcnt_u64 __lzcnt64
__NPKCEE_SSE unsigned short __tzcnt_u16(unsigned short __a) { return __a ? (unsigned short)__builtin_ctz(__a) : 16; }
__NPKCEE_SSE unsigned short __lzcnt16(unsigned short __a) { return __a ? (unsigned short)(__builtin_clz(__a) - 16) : 16; }
#define _tzcnt_u16 __tzcnt_u16
#define _mm_tzcnt_32(__a) ((int)__tzcnt_u32(__a))
#define _mm_tzcnt_64(__a) ((long long)__tzcnt_u64(__a))
#define _bextr2_u32 __bextr_u32
#define _bextr2_u64 __bextr_u64
#define __crc32b _mm_crc32_u8
#define __crc32w _mm_crc32_u16
#define __crc32d _mm_crc32_u32
#define __crc32q _mm_crc32_u64

// Turned round, as other numbers, and with their bytes the other way round.
__NPKCEE_SSE unsigned char __rolb(unsigned char __a, int __n) { return (unsigned char)(__a << (__n & 7) | __a >> (-__n & 7)); }
__NPKCEE_SSE unsigned char __rorb(unsigned char __a, int __n) { return (unsigned char)(__a >> (__n & 7) | __a << (-__n & 7)); }
__NPKCEE_SSE unsigned short __rolw(unsigned short __a, int __n) { return (unsigned short)(__a << (__n & 15) | __a >> (-__n & 15)); }
__NPKCEE_SSE unsigned short __rorw(unsigned short __a, int __n) { return (unsigned short)(__a >> (__n & 15) | __a << (-__n & 15)); }
#define _rotwl(__a, __n) __rolw((__a), (__n))
#define _rotwr(__a, __n) __rorw((__a), (__n))
__NPKCEE_SSE unsigned _castf32_u32(float __a) { unsigned __r; __builtin_memcpy(&__r, &__a, 4); return __r; }
__NPKCEE_SSE unsigned long long _castf64_u64(double __a) { unsigned long long __r; __builtin_memcpy(&__r, &__a, 8); return __r; }
__NPKCEE_SSE float _castu32_f32(unsigned __a) { float __r; __builtin_memcpy(&__r, &__a, 4); return __r; }
__NPKCEE_SSE double _castu64_f64(unsigned long long __a) { double __r; __builtin_memcpy(&__r, &__a, 8); return __r; }
__NPKCEE_SSE short _loadbe_i16(const void *__p) { short __r; __builtin_memcpy(&__r, __p, 2); return (short)__builtin_bswap16((unsigned short)__r); }
__NPKCEE_SSE int _loadbe_i32(const void *__p) { int __r; __builtin_memcpy(&__r, __p, 4); return (int)__builtin_bswap32((unsigned)__r); }
__NPKCEE_SSE long long _loadbe_i64(const void *__p) { long long __r; __builtin_memcpy(&__r, __p, 8); return (long long)__builtin_bswap64((unsigned long long)__r); }
__NPKCEE_SSE void _storebe_i16(void *__p, short __a) { __a = (short)__builtin_bswap16((unsigned short)__a); __builtin_memcpy(__p, &__a, 2); }
__NPKCEE_SSE void _storebe_i32(void *__p, int __a) { __a = (int)__builtin_bswap32((unsigned)__a); __builtin_memcpy(__p, &__a, 4); }
__NPKCEE_SSE void _storebe_i64(void *__p, long long __a) { __a = (long long)__builtin_bswap64((unsigned long long)__a); __builtin_memcpy(__p, &__a, 8); }

#endif
