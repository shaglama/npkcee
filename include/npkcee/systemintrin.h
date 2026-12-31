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
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _ptwrite64(unsigned long long __a) { __asm__ __volatile__("ptwriteq %0" : : "r"(__a)); }
#endif
__NPKCEE_SYSTEM void _hreset(unsigned __a) { __asm__ __volatile__("hreset $0" : : "a"(__a)); }
// `urdmsr %rdi, %rax`: LLVM 20's assembler mixes up the two registers.
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM unsigned long long _urdmsr(unsigned long long __a) { unsigned long long __r; __asm__ __volatile__(".byte 0xf2, 0x0f, 0x38, 0xf8, 0xf8" : "=a"(__r) : "D"(__a)); return __r; }
__NPKCEE_SYSTEM void _uwrmsr(unsigned long long __a, unsigned long long __b) { __asm__ __volatile__("uwrmsr %1, %0" : : "r"(__a), "r"(__b)); }
#endif

// What one of these does is in eax, and rbx, rcx and rdx are for more, both ways.
#define __NPKCEE_LEAF(__what) \
    unsigned __r; __asm__ __volatile__(__what : "=a"(__r), "=b"(__d[0]), "=c"(__d[1]), "=d"(__d[2]) : "a"(__a), "b"(__d[0]), "c"(__d[1]), "d"(__d[2]) : "memory", "cc"); return __r;
__NPKCEE_SYSTEM unsigned _encls_u32(const unsigned __a, unsigned long __d[]) { __NPKCEE_LEAF("encls") }
__NPKCEE_SYSTEM unsigned _enclu_u32(const unsigned __a, unsigned long __d[]) { __NPKCEE_LEAF("enclu") }
__NPKCEE_SYSTEM unsigned _enclv_u32(const unsigned __a, unsigned long __d[]) { __NPKCEE_LEAF("enclv") }
__NPKCEE_SYSTEM unsigned _pconfig_u32(const unsigned __a, unsigned long __d[]) { __NPKCEE_LEAF("pconfig") }

// --- interrupts for a thread ----------------------------------------------------------------------------------------
struct __uintr_frame { unsigned long long rip, rflags, rsp; };
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _clui(void) { __asm__ __volatile__("clui" : : : "memory"); }
__NPKCEE_SYSTEM void _stui(void) { __asm__ __volatile__("stui" : : : "memory"); }
__NPKCEE_SYSTEM unsigned char _testui(void) { unsigned char __r; __asm__ __volatile__("testui" : "=@ccc"(__r)); return __r; }
__NPKCEE_SYSTEM void _senduipi(unsigned long long __a) { __asm__ __volatile__("senduipi %0" : : "r"(__a)); }
#endif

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
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _wrssq(unsigned long long __a, void *__p) { __asm__ __volatile__("wrssq %1, %0" : "=m"(*(unsigned long long *)__p) : "r"(__a)); }
#endif
__NPKCEE_SYSTEM void _wrussd(unsigned __a, void *__p) { __asm__ __volatile__("wrussd %1, %0" : "=m"(*(unsigned *)__p) : "r"(__a)); }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _wrussq(unsigned long long __a, void *__p) { __asm__ __volatile__("wrussq %1, %0" : "=m"(*(unsigned long long *)__p) : "r"(__a)); }
#endif
__NPKCEE_SYSTEM void _setssbsy(void) { __asm__ __volatile__("setssbsy" : : : "memory"); }
__NPKCEE_SYSTEM void _clrssbsy(void *__p) { __asm__ __volatile__("clrssbsy %0" : "+m"(*(unsigned long long *)__p)); }

// --- where a thread's own memory is ----------------------------------------------------------------------------------------
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM unsigned _readfsbase_u32(void) { unsigned __r; __asm__ __volatile__("rdfsbase %0" : "=r"(__r)); return __r; }
__NPKCEE_SYSTEM void _writefsbase_u32(unsigned __a) { __asm__ __volatile__("wrfsbase %0" : : "r"(__a) : "memory"); }
__NPKCEE_SYSTEM unsigned long long _readfsbase_u64(void) { unsigned long long __r; __asm__ __volatile__("rdfsbase %0" : "=r"(__r)); return __r; }
__NPKCEE_SYSTEM void _writefsbase_u64(unsigned long long __a) { __asm__ __volatile__("wrfsbase %0" : : "r"(__a) : "memory"); }
__NPKCEE_SYSTEM unsigned _readgsbase_u32(void) { unsigned __r; __asm__ __volatile__("rdgsbase %0" : "=r"(__r)); return __r; }
__NPKCEE_SYSTEM void _writegsbase_u32(unsigned __a) { __asm__ __volatile__("wrgsbase %0" : : "r"(__a) : "memory"); }
__NPKCEE_SYSTEM unsigned long long _readgsbase_u64(void) { unsigned long long __r; __asm__ __volatile__("rdgsbase %0" : "=r"(__r)); return __r; }
__NPKCEE_SYSTEM void _writegsbase_u64(unsigned long long __a) { __asm__ __volatile__("wrgsbase %0" : : "r"(__a) : "memory"); }
#endif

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

#ifdef __x86_64__          // a register of 64 bits
#define _m_prefetchit0(__p) __npkcee_ahead("prefetchit0", __p)
#define _m_prefetchit1(__p) __npkcee_ahead("prefetchit1", __p)
#endif
#define _m_prefetchrs(__p) __npkcee_ahead("prefetchrst2", __p)
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM char _movrs_i8(const void *__p) { char __r; __asm__ __volatile__("movrsb %1, %0" : "=r"(__r) : "m"(*(const char *)__p)); return __r; }
__NPKCEE_SYSTEM short _movrs_i16(const void *__p) { short __r; __asm__ __volatile__("movrsw %1, %0" : "=r"(__r) : "m"(*(const short *)__p)); return __r; }
__NPKCEE_SYSTEM int _movrs_i32(const void *__p) { int __r; __asm__ __volatile__("movrsl %1, %0" : "=r"(__r) : "m"(*(const int *)__p)); return __r; }
__NPKCEE_SYSTEM long long _movrs_i64(const void *__p) { long long __r; __asm__ __volatile__("movrsq %1, %0" : "=r"(__r) : "m"(*(const long long *)__p)); return __r; }
#endif

// --- past the caches ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM void _directstoreu_u32(void *__p, unsigned __a) { __asm__ __volatile__("movdiri %1, %0" : "=m"(*(unsigned *)__p) : "r"(__a)); }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _directstoreu_u64(void *__p, unsigned long long __a) { __asm__ __volatile__("movdiri %1, %0" : "=m"(*(unsigned long long *)__p) : "r"(__a)); }
#endif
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
#define _xabort(__n) (__extension__({ __asm__ __volatile__("xabort %0" : : "i"(__n) : "memory"); (void)0; }))
__NPKCEE_SYSTEM void _xsusldtrk(void) { __asm__ __volatile__("xsusldtrk"); }
__NPKCEE_SYSTEM void _xresldtrk(void) { __asm__ __volatile__("xresldtrk"); }

// --- changes that nobody can come between ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM void _aadd_i32(int *__p, int __a) { __asm__ __volatile__("aaddl %1, %0" : "+m"(*__p) : "r"(__a)); }
__NPKCEE_SYSTEM void _aand_i32(int *__p, int __a) { __asm__ __volatile__("aandl %1, %0" : "+m"(*__p) : "r"(__a)); }
__NPKCEE_SYSTEM void _aor_i32(int *__p, int __a) { __asm__ __volatile__("aorl %1, %0" : "+m"(*__p) : "r"(__a)); }
__NPKCEE_SYSTEM void _axor_i32(int *__p, int __a) { __asm__ __volatile__("axorl %1, %0" : "+m"(*__p) : "r"(__a)); }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _aadd_i64(long long *__p, long long __a) { __asm__ __volatile__("aaddq %1, %0" : "+m"(*__p) : "r"(__a)); }
__NPKCEE_SYSTEM void _aand_i64(long long *__p, long long __a) { __asm__ __volatile__("aandq %1, %0" : "+m"(*__p) : "r"(__a)); }
__NPKCEE_SYSTEM void _aor_i64(long long *__p, long long __a) { __asm__ __volatile__("aorq %1, %0" : "+m"(*__p) : "r"(__a)); }
__NPKCEE_SYSTEM void _axor_i64(long long *__p, long long __a) { __asm__ __volatile__("axorq %1, %0" : "+m"(*__p) : "r"(__a)); }
#endif

// *__p is compared with __b, and gets __c added to it if the condition holds. What it was before is what comes back.
typedef enum {
    _CMPCCX_O, _CMPCCX_NO, _CMPCCX_B, _CMPCCX_NB, _CMPCCX_Z, _CMPCCX_NZ, _CMPCCX_BE, _CMPCCX_NBE,
    _CMPCCX_S, _CMPCCX_NS, _CMPCCX_P, _CMPCCX_NP, _CMPCCX_L, _CMPCCX_NL, _CMPCCX_LE, _CMPCCX_NLE
} _CMPCCX_ENUM;
#define __NPKCEE_IF(__n, __c) case __n: __asm__ __volatile__("cmp" __c "xadd %2, %1, %0" : "+m"(*__p), "+r"(__b) : "r"(__d) : "cc"); break;
#define __NPKCEE_CMPCCXADD() \
    switch (__n) { \
        __NPKCEE_IF(0, "o") __NPKCEE_IF(1, "no") __NPKCEE_IF(2, "b") __NPKCEE_IF(3, "nb") __NPKCEE_IF(4, "z") __NPKCEE_IF(5, "nz") __NPKCEE_IF(6, "be") __NPKCEE_IF(7, "nbe") \
        __NPKCEE_IF(8, "s") __NPKCEE_IF(9, "ns") __NPKCEE_IF(10, "p") __NPKCEE_IF(11, "np") __NPKCEE_IF(12, "l") __NPKCEE_IF(13, "nl") __NPKCEE_IF(14, "le") __NPKCEE_IF(15, "nle") \
    } \
    return __b;
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM int _cmpccxadd_epi32(int *__p, int __b, int __d, const _CMPCCX_ENUM __n) { __NPKCEE_CMPCCXADD() }
__NPKCEE_SYSTEM long long _cmpccxadd_epi64(long long *__p, long long __b, long long __d, const _CMPCCX_ENUM __n) { __NPKCEE_CMPCCXADD() }
#endif

// --- all registers, kept and brought back ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM void _fxsave(void *__p) { __asm__ __volatile__("fxsave %0" : "=m"(*(char (*)[512])__p)); }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _fxsave64(void *__p) { __asm__ __volatile__("fxsave64 %0" : "=m"(*(char (*)[512])__p)); }
#endif
__NPKCEE_SYSTEM void _fxrstor(void *__p) { __asm__ __volatile__("fxrstor %0" : : "m"(*(const char (*)[512])__p) : "memory"); }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _fxrstor64(void *__p) { __asm__ __volatile__("fxrstor64 %0" : : "m"(*(const char (*)[512])__p) : "memory"); }
#endif
#define __NPKCEE_SAVE(__what) __asm__ __volatile__(__what " (%0)" : : "r"(__p), "a"((unsigned)__m), "d"((unsigned)(__m >> 32)) : "memory");
__NPKCEE_SYSTEM void _xsave(void *__p, long long __m) { __NPKCEE_SAVE("xsave") }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _xsave64(void *__p, long long __m) { __NPKCEE_SAVE("xsave64") }
#endif
__NPKCEE_SYSTEM void _xsaveopt(void *__p, long long __m) { __NPKCEE_SAVE("xsaveopt") }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _xsaveopt64(void *__p, long long __m) { __NPKCEE_SAVE("xsaveopt64") }
#endif
__NPKCEE_SYSTEM void _xsavec(void *__p, long long __m) { __NPKCEE_SAVE("xsavec") }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _xsavec64(void *__p, long long __m) { __NPKCEE_SAVE("xsavec64") }
#endif
__NPKCEE_SYSTEM void _xsaves(void *__p, long long __m) { __NPKCEE_SAVE("xsaves") }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _xsaves64(void *__p, long long __m) { __NPKCEE_SAVE("xsaves64") }
#endif
__NPKCEE_SYSTEM void _xrstor(void *__p, long long __m) { __NPKCEE_SAVE("xrstor") }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _xrstor64(void *__p, long long __m) { __NPKCEE_SAVE("xrstor64") }
#endif
__NPKCEE_SYSTEM void _xrstors(void *__p, long long __m) { __NPKCEE_SAVE("xrstors") }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_SYSTEM void _xrstors64(void *__p, long long __m) { __NPKCEE_SAVE("xrstors64") }
#endif
__NPKCEE_SYSTEM long long _xgetbv(unsigned __a) { unsigned __l, __h; __asm__ __volatile__("xgetbv" : "=a"(__l), "=d"(__h) : "c"(__a)); return (long long)((unsigned long long)__h << 32 | __l); }
__NPKCEE_SYSTEM void _xsetbv(unsigned __a, long long __b) { __asm__ __volatile__("xsetbv" : : "c"(__a), "a"((unsigned)__b), "d"((unsigned)(__b >> 32)) : "memory"); }

// --- who may use which memory ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM unsigned _rdpkru_u32(void) { unsigned __r, __d; __asm__ __volatile__("rdpkru" : "=a"(__r), "=d"(__d) : "c"(0)); return __r; }
__NPKCEE_SYSTEM void _wrpkru(unsigned __a) { __asm__ __volatile__("wrpkru" : : "a"(__a), "c"(0), "d"(0) : "memory"); }
__NPKCEE_SYSTEM void _invpcid(unsigned __a, void *__p) { __asm__ __volatile__("invpcid %1, %0" : : "r"((unsigned long long)__a), "m"(*(const char (*)[16])__p) : "memory"); }

// --- keys that a program only has in a wrapped form ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM void _mm_loadiwkey(unsigned __a, __m128i __b, __m128i __c, __m128i __d) { __asm__ __volatile__("loadiwkey %1, %2" : : "Yz"(__b), "x"(__c), "x"(__d), "a"(__a) : "cc"); }
__NPKCEE_SYSTEM unsigned _mm_encodekey128_u32(unsigned __a, __m128i __b, void *__p) {
    register __m128i __r0 __asm__("xmm0") = __b; register __m128i __r1 __asm__("xmm1"); register __m128i __r2 __asm__("xmm2"); unsigned __r;
    __asm__ __volatile__("encodekey128 %4, %0" : "=r"(__r), "+x"(__r0), "=x"(__r1), "=x"(__r2) : "r"(__a) : "xmm4", "xmm5", "xmm6", "cc");
    _mm_storeu_si128((__m128i *)__p, __r0); _mm_storeu_si128((__m128i *)__p + 1, __r1); _mm_storeu_si128((__m128i *)__p + 2, __r2);
    return __r;
}
__NPKCEE_SYSTEM unsigned _mm_encodekey256_u32(unsigned __a, __m128i __b, __m128i __c, void *__p) {
    register __m128i __r0 __asm__("xmm0") = __b; register __m128i __r1 __asm__("xmm1") = __c; register __m128i __r2 __asm__("xmm2"); register __m128i __r3 __asm__("xmm3"); unsigned __r;
    __asm__ __volatile__("encodekey256 %5, %0" : "=r"(__r), "+x"(__r0), "+x"(__r1), "=x"(__r2), "=x"(__r3) : "r"(__a) : "xmm4", "xmm5", "xmm6", "cc");
    _mm_storeu_si128((__m128i *)__p, __r0); _mm_storeu_si128((__m128i *)__p + 1, __r1); _mm_storeu_si128((__m128i *)__p + 2, __r2); _mm_storeu_si128((__m128i *)__p + 3, __r3);
    return __r;
}
#define __NPKCEE_KEY(__what, __size) \
    unsigned char __r; __asm__ __volatile__(__what " %2, %1" : "=@ccz"(__r), "+x"(__a) : "m"(*(const char (*)[__size])__p)); \
    _mm_storeu_si128(__q, __r ? (__m128i){ 0, 0 } : __a); \
    return __r;
__NPKCEE_SYSTEM unsigned char _mm_aesenc128kl_u8(__m128i *__q, __m128i __a, const void *__p) { __NPKCEE_KEY("aesenc128kl", 48) }
__NPKCEE_SYSTEM unsigned char _mm_aesdec128kl_u8(__m128i *__q, __m128i __a, const void *__p) { __NPKCEE_KEY("aesdec128kl", 48) }
__NPKCEE_SYSTEM unsigned char _mm_aesenc256kl_u8(__m128i *__q, __m128i __a, const void *__p) { __NPKCEE_KEY("aesenc256kl", 64) }
__NPKCEE_SYSTEM unsigned char _mm_aesdec256kl_u8(__m128i *__q, __m128i __a, const void *__p) { __NPKCEE_KEY("aesdec256kl", 64) }
#define __NPKCEE_WIDE_KEY(__what, __size) \
    register __m128i __r0 __asm__("xmm0") = _mm_loadu_si128(__a); register __m128i __r1 __asm__("xmm1") = _mm_loadu_si128(__a + 1); register __m128i __r2 __asm__("xmm2") = _mm_loadu_si128(__a + 2); \
    register __m128i __r3 __asm__("xmm3") = _mm_loadu_si128(__a + 3); register __m128i __r4 __asm__("xmm4") = _mm_loadu_si128(__a + 4); register __m128i __r5 __asm__("xmm5") = _mm_loadu_si128(__a + 5); \
    register __m128i __r6 __asm__("xmm6") = _mm_loadu_si128(__a + 6); register __m128i __r7 __asm__("xmm7") = _mm_loadu_si128(__a + 7); \
    unsigned char __r; \
    __asm__ __volatile__(__what " %9" : "=@ccz"(__r), "+x"(__r0), "+x"(__r1), "+x"(__r2), "+x"(__r3), "+x"(__r4), "+x"(__r5), "+x"(__r6), "+x"(__r7) : "m"(*(const char (*)[__size])__p)); \
    __m128i __all = __r ? (__m128i){ 0, 0 } : (__m128i){ -1, -1 }; \
    _mm_storeu_si128(__q, __r0 & __all); _mm_storeu_si128(__q + 1, __r1 & __all); _mm_storeu_si128(__q + 2, __r2 & __all); _mm_storeu_si128(__q + 3, __r3 & __all); \
    _mm_storeu_si128(__q + 4, __r4 & __all); _mm_storeu_si128(__q + 5, __r5 & __all); _mm_storeu_si128(__q + 6, __r6 & __all); _mm_storeu_si128(__q + 7, __r7 & __all); \
    return __r;
__NPKCEE_SYSTEM unsigned char _mm_aesencwide128kl_u8(__m128i __q[8], const __m128i __a[8], const void *__p) { __NPKCEE_WIDE_KEY("aesencwide128kl", 48) }
__NPKCEE_SYSTEM unsigned char _mm_aesdecwide128kl_u8(__m128i __q[8], const __m128i __a[8], const void *__p) { __NPKCEE_WIDE_KEY("aesdecwide128kl", 48) }
__NPKCEE_SYSTEM unsigned char _mm_aesencwide256kl_u8(__m128i __q[8], const __m128i __a[8], const void *__p) { __NPKCEE_WIDE_KEY("aesencwide256kl", 64) }
__NPKCEE_SYSTEM unsigned char _mm_aesdecwide256kl_u8(__m128i __q[8], const __m128i __a[8], const void *__p) { __NPKCEE_WIDE_KEY("aesdecwide256kl", 64) }

// --- SSE4a, which only AMD's processors have ----------------------------------------------------------------------------------------
__NPKCEE_SYSTEM void _mm_stream_ss(float *__p, __m128 __a) { __asm__ __volatile__("movntss %1, %0" : "=m"(*__p) : "x"(__a)); }
__NPKCEE_SYSTEM void _mm_stream_sd(double *__p, __m128d __a) { __asm__ __volatile__("movntsd %1, %0" : "=m"(*__p) : "x"(__a)); }
__NPKCEE_SYSTEM __m128i _mm_extract_si64(__m128i __a, __m128i __b) { __asm__("extrq %1, %0" : "+x"(__a) : "x"(__b)); return __a; }
__NPKCEE_SYSTEM __m128i _mm_insert_si64(__m128i __a, __m128i __b) { __asm__("insertq %1, %0" : "+x"(__a) : "x"(__b)); return __a; }
#define _mm_extracti_si64(__a, __n, __m) (__extension__({ __m128i __r = (__m128i)(__a); __asm__("extrq %2, %1, %0" : "+x"(__r) : "i"((__n) & 63), "i"((__m) & 63)); __r; }))
#define _mm_inserti_si64(__a, __b, __n, __m) \
    (__extension__({ __m128i __r = (__m128i)(__a); __asm__("insertq %3, %2, %1, %0" : "+x"(__r) : "x"((__m128i)(__b)), "i"((__n) & 63), "i"((__m) & 63)); __r; }))

#endif
