// What the processor says of itself: the CPUID instruction.
#ifndef __NPKCEE_CPUID_H
#define __NPKCEE_CPUID_H

#define __cpuid(__leaf, __a, __b, __c, __d) \
    __asm__ __volatile__("cpuid" : "=a"(__a), "=b"(__b), "=c"(__c), "=d"(__d) : "0"(__leaf))
#define __cpuid_count(__leaf, __part, __a, __b, __c, __d) \
    __asm__ __volatile__("cpuid" : "=a"(__a), "=b"(__b), "=c"(__c), "=d"(__d) : "0"(__leaf), "2"(__part))

// What the bits are called, by the registers that they come in.
// Leaf 1, in ecx:
#define bit_SSE3 (1 << 0)
#define bit_PCLMUL (1 << 1)
#define bit_LZCNT (1 << 5)
#define bit_SSSE3 (1 << 9)
#define bit_FMA (1 << 12)
#define bit_CMPXCHG16B (1 << 13)
#define bit_SSE4_1 (1 << 19)
#define bit_SSE4_2 (1 << 20)
#define bit_MOVBE (1 << 22)
#define bit_POPCNT (1 << 23)
#define bit_AES (1 << 25)
#define bit_XSAVE (1 << 26)
#define bit_OSXSAVE (1 << 27)
#define bit_AVX (1 << 28)
#define bit_F16C (1 << 29)
#define bit_RDRND (1 << 30)
// Leaf 1, in edx:
#define bit_CMPXCHG8B (1 << 8)
#define bit_CMOV (1 << 15)
#define bit_MMX (1 << 23)
#define bit_FXSAVE (1 << 24)
#define bit_SSE (1 << 25)
#define bit_SSE2 (1 << 26)
// Leaf 0x80000001, in ecx:
#define bit_LAHF_LM (1 << 0)
#define bit_ABM (1 << 5)
#define bit_SSE4a (1 << 6)
#define bit_PRFCHW (1 << 8)
#define bit_XOP (1 << 11)
#define bit_LWP (1 << 15)
#define bit_FMA4 (1 << 16)
#define bit_TBM (1 << 21)
#define bit_MWAITX (1 << 29)
// and in edx:
#define bit_MMXEXT (1 << 22)
#define bit_LM (1 << 29)
#define bit_3DNOWP (1 << 30)
#define bit_3DNOW (1u << 31)
// Leaf 0x80000008, in ebx:
#define bit_CLZERO (1 << 0)
#define bit_WBNOINVD (1 << 9)
// Leaf 7, part 0, in ebx:
#define bit_FSGSBASE (1 << 0)
#define bit_SGX (1 << 2)
#define bit_BMI (1 << 3)
#define bit_HLE (1 << 4)
#define bit_AVX2 (1 << 5)
#define bit_BMI2 (1 << 8)
#define bit_ERMS (1 << 9)
#define bit_RTM (1 << 11)
#define bit_AVX512F (1 << 16)
#define bit_AVX512DQ (1 << 17)
#define bit_RDSEED (1 << 18)
#define bit_ADX (1 << 19)
#define bit_AVX512IFMA (1 << 21)
#define bit_CLFLUSHOPT (1 << 23)
#define bit_CLWB (1 << 24)
#define bit_AVX512CD (1 << 28)
#define bit_SHA (1 << 29)
#define bit_AVX512BW (1 << 30)
#define bit_AVX512VL (1u << 31)
// in ecx:
#define bit_AVX512VBMI (1 << 1)
#define bit_PKU (1 << 3)
#define bit_OSPKE (1 << 4)
#define bit_WAITPKG (1 << 5)
#define bit_AVX512VBMI2 (1 << 6)
#define bit_SHSTK (1 << 7)
#define bit_GFNI (1 << 8)
#define bit_VAES (1 << 9)
#define bit_VPCLMULQDQ (1 << 10)
#define bit_AVX512VNNI (1 << 11)
#define bit_AVX512BITALG (1 << 12)
#define bit_AVX512VPOPCNTDQ (1 << 14)
#define bit_RDPID (1 << 22)
#define bit_KL (1 << 23)
#define bit_CLDEMOTE (1 << 25)
#define bit_MOVDIRI (1 << 27)
#define bit_MOVDIR64B (1 << 28)
#define bit_ENQCMD (1 << 29)
// and in edx:
#define bit_UINTR (1 << 5)
#define bit_AVX512VP2INTERSECT (1 << 8)
#define bit_SERIALIZE (1 << 14)
#define bit_TSXLDTRK (1 << 16)
#define bit_PCONFIG (1 << 18)
#define bit_IBT (1 << 20)
#define bit_AMX_BF16 (1 << 22)
#define bit_AVX512FP16 (1 << 23)
#define bit_AMX_TILE (1 << 24)
#define bit_AMX_INT8 (1 << 25)
// Leaf 7, part 1, in eax:
#define bit_SHA512 (1 << 0)
#define bit_SM3 (1 << 1)
#define bit_SM4 (1 << 2)
#define bit_RAOINT (1 << 3)
#define bit_AVXVNNI (1 << 4)
#define bit_AVX512BF16 (1 << 5)
#define bit_CMPCCXADD (1 << 7)
#define bit_AMX_FP16 (1 << 21)
#define bit_HRESET (1 << 22)
#define bit_AVXIFMA (1 << 23)
#define bit_MOVRS (1u << 31)
// and in edx:
#define bit_AVXVNNIINT8 (1 << 4)
#define bit_AVXNECONVERT (1 << 5)
#define bit_AMX_COMPLEX (1 << 8)
#define bit_AVXVNNIINT16 (1 << 10)
#define bit_PREFETCHI (1 << 14)
#define bit_USER_MSR (1 << 15)
#define bit_AVX10 (1 << 19)
#define bit_APX_F (1 << 21)
// Leaf 0xd, part 1, in eax:
#define bit_XSAVEOPT (1 << 0)
#define bit_XSAVEC (1 << 1)
#define bit_XSAVES (1 << 3)
// Leaf 0x14, in ebx:
#define bit_PTWRITE (1 << 4)
// Leaf 0x1e, part 1, in eax:
#define bit_AMX_FP8 (1 << 4)
#define bit_AMX_TRANSPOSE (1 << 5)
#define bit_AMX_TF32 (1 << 6)
#define bit_AMX_AVX512 (1 << 7)
#define bit_AMX_MOVRS (1 << 8)

// The largest leaf there is, from `__from` on: 0, or 0x80000000.
static __inline__ __attribute__((__unused__)) unsigned int __get_cpuid_max(unsigned int __from, unsigned int *__maker) {
    unsigned int __a, __b, __c, __d;
    __cpuid(__from, __a, __b, __c, __d);
    if (__maker) *__maker = __b;
    return __a;
}
// 1, or 0 when there's no such leaf.
static __inline__ __attribute__((__unused__)) int __get_cpuid_count(unsigned int __leaf, unsigned int __part, unsigned int *__a, unsigned int *__b, unsigned int *__c, unsigned int *__d) {
    unsigned int __most = __get_cpuid_max(__leaf & 0x80000000, 0);
    if (__most == 0 || __most < __leaf) return 0;
    __cpuid_count(__leaf, __part, *__a, *__b, *__c, *__d);
    return 1;
}
static __inline__ __attribute__((__unused__)) int __get_cpuid(unsigned int __leaf, unsigned int *__a, unsigned int *__b, unsigned int *__c, unsigned int *__d) {
    return __get_cpuid_count(__leaf, 0, __a, __b, __c, __d);
}

static __inline__ __attribute__((__unused__)) void __cpuidex(int __info[4], int __leaf, int __subleaf) {
    __asm__ __volatile__("cpuid" : "=a"(__info[0]), "=b"(__info[1]), "=c"(__info[2]), "=d"(__info[3]) : "0"(__leaf), "2"(__subleaf));
}

#endif
