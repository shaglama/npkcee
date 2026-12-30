// Instructions about the processor itself, memory's caches, transactions and what's kept of a thread. An operating system uses many of them, and a
// program some. Written from Intel's and AMD's manuals.
#ifndef __NPKCEE_SYSTEMINTRIN_H
#define __NPKCEE_SYSTEMINTRIN_H
#pragma npkcee later

#include <emmintrin.h>

#define __NPKCEE_SYSTEM __NPKCEE_SSE

// --- what the processor is doing ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM unsigned long long __rdpmc(int __a) { unsigned __l, __h; __asm__ __volatile__("rdpmc" : "=a"(__l), "=d"(__h) : "c"(__a)); return (unsigned long long)__h << 32 | __l; }
#define _rdpmc(__a) __rdpmc(__a)
#define _rdtscp(__p) __rdtscp(__p)
__NPKCEE_SYSTEM unsigned long long __readeflags(void) { unsigned long long __r; __asm__ __volatile__("lea -128(%%rsp), %%rsp; pushfq; popq %0; lea 128(%%rsp), %%rsp" : "=r"(__r) : : "memory"); return __r; }
__NPKCEE_SYSTEM void __writeeflags(unsigned long long __a) { __asm__ __volatile__("lea -128(%%rsp), %%rsp; pushq %0; popfq; lea 128(%%rsp), %%rsp" : : "r"(__a) : "memory", "cc"); }
__NPKCEE_SYSTEM unsigned _rdpid_u32(void) { unsigned long long __r; __asm__ __volatile__("rdpid %0" : "=r"(__r)); return (unsigned)__r; }
__NPKCEE_SYSTEM void __pause(void) { __asm__ __volatile__("pause"); }
__NPKCEE_SYSTEM void _serialize(void) { __asm__ __volatile__("serialize" : : : "memory"); }
__NPKCEE_SYSTEM void _ptwrite32(unsigned __a) { __asm__ __volatile__("ptwritel %0" : : "r"(__a)); }
__NPKCEE_SYSTEM void _ptwrite64(unsigned long long __a) { __asm__ __volatile__("ptwriteq %0" : : "r"(__a)); }
__NPKCEE_SYSTEM void _hreset(unsigned __a) { __asm__ __volatile__("hreset $0" : : "a"(__a)); }

// --- the stack of return addresses ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM unsigned long long _get_ssp(void) { unsigned long long __r = 0; __asm__ __volatile__("rdsspq %0" : "+r"(__r)); return __r; }
__NPKCEE_SYSTEM void _inc_ssp(unsigned __a) { __asm__ __volatile__("incsspq %0" : : "r"((unsigned long long)__a) : "memory"); }
#define _incsspd _inc_ssp
__NPKCEE_SYSTEM void _incsspq(unsigned long long __a) { __asm__ __volatile__("incsspq %0" : : "r"(__a) : "memory"); }
__NPKCEE_SYSTEM unsigned _rdsspd(unsigned __a) { __asm__ __volatile__("rdsspd %0" : "+r"(__a)); return __a; }
__NPKCEE_SYSTEM unsigned long long _rdsspq(unsigned long long __a) { __asm__ __volatile__("rdsspq %0" : "+r"(__a)); return __a; }
#define _rdsspd_i32() _rdsspd(0)
#define _rdsspq_i64() _rdsspq(0)
__NPKCEE_SYSTEM void _saveprevssp(void) { __asm__ __volatile__("saveprevssp" : : : "memory"); }
__NPKCEE_SYSTEM void _rstorssp(void *__p) { __asm__ __volatile__("rstorssp %0" : "+m"(*(unsigned long long *)__p) : : "memory"); }
__NPKCEE_SYSTEM void _wrssd(unsigned __a, void *__p) { __asm__ __volatile__("wrssd %1, %0" : "=m"(*(unsigned *)__p) : "r"(__a)); }
__NPKCEE_SYSTEM void _wrssq(unsigned long long __a, void *__p) { __asm__ __volatile__("wrssq %1, %0" : "=m"(*(unsigned long long *)__p) : "r"(__a)); }
__NPKCEE_SYSTEM void _wrussd(unsigned __a, void *__p) { __asm__ __volatile__("wrussd %1, %0" : "=m"(*(unsigned *)__p) : "r"(__a)); }
__NPKCEE_SYSTEM void _wrussq(unsigned long long __a, void *__p) { __asm__ __volatile__("wrussq %1, %0" : "=m"(*(unsigned long long *)__p) : "r"(__a)); }
__NPKCEE_SYSTEM void _setssbsy(void) { __asm__ __volatile__("setssbsy" : : : "memory"); }
__NPKCEE_SYSTEM void _clrssbsy(void *__p) { __asm__ __volatile__("clrssbsy %0" : "+m"(*(unsigned long long *)__p)); }

// --- where a thread's own memory is ----------------------------------------------------------------------------------------
#define __NPKCEE_BASE(__s) \
    __NPKCEE_SYSTEM unsigned _read##__s##base_u32(void) { unsigned __r; __asm__ __volatile__("rd" #__s "base %0" : "=r"(__r)); return __r; } \
    __NPKCEE_SYSTEM unsigned long long _read##__s##base_u64(void) { unsigned long long __r; __asm__ __volatile__("rd" #__s "base %0" : "=r"(__r)); return __r; } \
    __NPKCEE_SYSTEM void _write##__s##base_u32(unsigned __a) { __asm__ __volatile__("wr" #__s "base %0" : : "r"(__a) : "memory"); } \
    __NPKCEE_SYSTEM void _write##__s##base_u64(unsigned long long __a) { __asm__ __volatile__("wr" #__s "base %0" : : "r"(__a) : "memory"); }
__NPKCEE_BASE(fs)
__NPKCEE_BASE(gs)

// --- the caches ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM void _mm_clflushopt(void *__p) { __asm__ __volatile__("clflushopt %0" : "+m"(*(char *)__p)); }
__NPKCEE_SYSTEM void _mm_clwb(void *__p) { __asm__ __volatile__("clwb %0" : "+m"(*(char *)__p)); }
__NPKCEE_SYSTEM void _mm_cldemote(void *__p) { __asm__ __volatile__("cldemote %0" : "+m"(*(char *)__p)); }
#define _cldemote(__p) _mm_cldemote(__p)
__NPKCEE_SYSTEM void _mm_clzero(void *__p) { __asm__ __volatile__("clzero" : : "a"(__p) : "memory"); }
__NPKCEE_SYSTEM void _m_prefetchw(void *__p) { __asm__ __volatile__("prefetchw %0" : : "m"(*(const char *)__p)); }
__NPKCEE_SYSTEM void _m_prefetch(void *__p) { __asm__ __volatile__("prefetch %0" : : "m"(*(const char *)__p)); }
__NPKCEE_SYSTEM void _wbinvd(void) { __asm__ __volatile__("wbinvd" : : : "memory"); }
__NPKCEE_SYSTEM void _wbnoinvd(void) { __asm__ __volatile__("wbnoinvd" : : : "memory"); }

// --- past the caches ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM void _directstoreu_u32(void *__p, unsigned __a) { __asm__ __volatile__("movdiri %1, %0" : "=m"(*(unsigned *)__p) : "r"(__a)); }
__NPKCEE_SYSTEM void _directstoreu_u64(void *__p, unsigned long long __a) { __asm__ __volatile__("movdiri %1, %0" : "=m"(*(unsigned long long *)__p) : "r"(__a)); }
__NPKCEE_SYSTEM void _movdir64b(void *__p, const void *__q) { __asm__ __volatile__("movdir64b %1, %0" : : "r"(__p), "m"(*(const char (*)[64])__q) : "memory"); }
__NPKCEE_SYSTEM int _enqcmd(void *__p, const void *__q) { char __r; __asm__ __volatile__("enqcmd %2, %1" : "=@ccz"(__r) : "r"(__p), "m"(*(const char (*)[64])__q) : "memory"); return __r; }
__NPKCEE_SYSTEM int _enqcmds(void *__p, const void *__q) { char __r; __asm__ __volatile__("enqcmds %2, %1" : "=@ccz"(__r) : "r"(__p), "m"(*(const char (*)[64])__q) : "memory"); return __r; }

// --- waiting ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM void _umonitor(void *__p) { __asm__ __volatile__("umonitor %0" : : "r"(__p)); }
__NPKCEE_SYSTEM unsigned char _umwait(unsigned __a, unsigned long long __b) {
    unsigned char __r; __asm__ __volatile__("umwait %1" : "=@ccc"(__r) : "r"(__a), "a"((unsigned)__b), "d"((unsigned)(__b >> 32))); return __r;
}
__NPKCEE_SYSTEM unsigned char _tpause(unsigned __a, unsigned long long __b) {
    unsigned char __r; __asm__ __volatile__("tpause %1" : "=@ccc"(__r) : "r"(__a), "a"((unsigned)__b), "d"((unsigned)(__b >> 32))); return __r;
}
__NPKCEE_SYSTEM void _mm_monitorx(const void *__p, unsigned __a, unsigned __b) { __asm__ __volatile__("monitorx" : : "a"(__p), "c"(__a), "d"(__b)); }
__NPKCEE_SYSTEM void _mm_mwaitx(unsigned __a, unsigned __b, unsigned __c) { __asm__ __volatile__("mwaitx" : : "a"(__b), "b"(__c), "c"(__a)); }

// --- transactions ----------------------------------------------------------------------------------------
#define _XBEGIN_STARTED (~0u)
#define _XABORT_EXPLICIT (1 << 0)
#define _XABORT_RETRY (1 << 1)
#define _XABORT_CONFLICT (1 << 2)
#define _XABORT_CAPACITY (1 << 3)
#define _XABORT_DEBUG (1 << 4)
#define _XABORT_NESTED (1 << 5)
#define _XABORT_CODE(__a) ((__a) >> 24 & 255)
__NPKCEE_SYSTEM unsigned _xbegin(void) { unsigned __r = _XBEGIN_STARTED; __asm__ __volatile__("xbegin 1f; 1:" : "+a"(__r) : : "memory"); return __r; }
__NPKCEE_SYSTEM void _xend(void) { __asm__ __volatile__("xend" : : : "memory"); }
__NPKCEE_SYSTEM int _xtest(void) { char __r; __asm__ __volatile__("xtest" : "=@ccnz"(__r)); return __r; }
#define _xabort(__n) __asm__ __volatile__("xabort %0" : : "i"(__n) : "memory")
__NPKCEE_SYSTEM void _xsusldtrk(void) { __asm__ __volatile__("xsusldtrk"); }
__NPKCEE_SYSTEM void _xresldtrk(void) { __asm__ __volatile__("xresldtrk"); }

// --- all registers, kept and brought back ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM void _fxsave(void *__p) { __asm__ __volatile__("fxsave %0" : "=m"(*(char (*)[512])__p)); }
__NPKCEE_SYSTEM void _fxsave64(void *__p) { __asm__ __volatile__("fxsave64 %0" : "=m"(*(char (*)[512])__p)); }
__NPKCEE_SYSTEM void _fxrstor(void *__p) { __asm__ __volatile__("fxrstor %0" : : "m"(*(const char (*)[512])__p) : "memory"); }
__NPKCEE_SYSTEM void _fxrstor64(void *__p) { __asm__ __volatile__("fxrstor64 %0" : : "m"(*(const char (*)[512])__p) : "memory"); }
#define __NPKCEE_SAVE(__name, __what) \
    __NPKCEE_SYSTEM void __name(void *__p, long long __m) { __asm__ __volatile__(__what " (%0)" : : "r"(__p), "a"((unsigned)__m), "d"((unsigned)(__m >> 32)) : "memory"); }
__NPKCEE_SAVE(_xsave, "xsave")
__NPKCEE_SAVE(_xsave64, "xsave64")
__NPKCEE_SAVE(_xsaveopt, "xsaveopt")
__NPKCEE_SAVE(_xsaveopt64, "xsaveopt64")
__NPKCEE_SAVE(_xsavec, "xsavec")
__NPKCEE_SAVE(_xsavec64, "xsavec64")
__NPKCEE_SAVE(_xsaves, "xsaves")
__NPKCEE_SAVE(_xsaves64, "xsaves64")
__NPKCEE_SAVE(_xrstor, "xrstor")
__NPKCEE_SAVE(_xrstor64, "xrstor64")
__NPKCEE_SAVE(_xrstors, "xrstors")
__NPKCEE_SAVE(_xrstors64, "xrstors64")
__NPKCEE_SYSTEM long long _xgetbv(unsigned __a) { unsigned __l, __h; __asm__ __volatile__("xgetbv" : "=a"(__l), "=d"(__h) : "c"(__a)); return (long long)((unsigned long long)__h << 32 | __l); }
__NPKCEE_SYSTEM void _xsetbv(unsigned __a, long long __b) { __asm__ __volatile__("xsetbv" : : "c"(__a), "a"((unsigned)__b), "d"((unsigned)(__b >> 32)) : "memory"); }

// --- who may use which memory ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM unsigned _rdpkru_u32(void) { unsigned __r, __d; __asm__ __volatile__("rdpkru" : "=a"(__r), "=d"(__d) : "c"(0)); return __r; }
__NPKCEE_SYSTEM void _wrpkru(unsigned __a) { __asm__ __volatile__("wrpkru" : : "a"(__a), "c"(0), "d"(0) : "memory"); }
__NPKCEE_SYSTEM void _invpcid(unsigned __a, void *__p) { __asm__ __volatile__("invpcid %1, %0" : : "r"((unsigned long long)__a), "m"(*(const char (*)[16])__p) : "memory"); }

// --- SSE4a, which only AMD's processors have ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM void _mm_stream_ss(float *__p, __m128 __a) { __asm__ __volatile__("movntss %1, %0" : "=m"(*__p) : "x"(__a)); }
__NPKCEE_SYSTEM void _mm_stream_sd(double *__p, __m128d __a) { __asm__ __volatile__("movntsd %1, %0" : "=m"(*__p) : "x"(__a)); }
__NPKCEE_SYSTEM __m128i _mm_extract_si64(__m128i __a, __m128i __b) { __asm__("extrq %1, %0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SYSTEM __m128i _mm_insert_si64(__m128i __a, __m128i __b) { __asm__("insertq %1, %0" : "+x"(__a) : "x"(__b)); return __a; }
#define _mm_extracti_si64(__a, __n, __m) (__extension__({ __m128i __r = (__m128i)(__a); __asm__("extrq %2, %1, %0" : "+x"(__r) : "i"((__n) & 63), "i"((__m) & 63)); __r; }))
#define _mm_inserti_si64(__a, __b, __n, __m) \
    (__extension__({ __m128i __r = (__m128i)(__a); __asm__("insertq %3, %2, %1, %0" : "+x"(__r) : "x"((__m128i)(__b)), "i"((__n) & 63), "i"((__m) & 63)); __r; }))

#endif
