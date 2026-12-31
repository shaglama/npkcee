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

// Function 0x19, in ebx: Key Locker
#define bit_AESKLE (1 << 0)
#define bit_WIDEKL (1 << 2)

// Who made the processor: the twelve letters that function 0 gives, four in ebx, then edx, then ecx.
#define signature_AMD_ebx 0x68747541        // "AuthenticAMD"
#define signature_AMD_edx 0x69746e65
#define signature_AMD_ecx 0x444d4163
#define signature_CENTAUR_ebx 0x746e6543        // "CentaurHauls"
#define signature_CENTAUR_edx 0x48727561
#define signature_CENTAUR_ecx 0x736c7561
#define signature_CYRIX_ebx 0x69727943        // "CyrixInstead"
#define signature_CYRIX_edx 0x736e4978
#define signature_CYRIX_ecx 0x64616574
#define signature_INTEL_ebx 0x756e6547        // "GenuineIntel"
#define signature_INTEL_edx 0x49656e69
#define signature_INTEL_ecx 0x6c65746e
#define signature_TM1_ebx 0x6e617254        // "TransmetaCPU"
#define signature_TM1_edx 0x74656d73
#define signature_TM1_ecx 0x55504361
#define signature_TM2_ebx 0x756e6547        // "GenuineTMx86"
#define signature_TM2_edx 0x54656e69
#define signature_TM2_ecx 0x3638784d
#define signature_NSC_ebx 0x646f6547        // "Geode by NSC"
#define signature_NSC_edx 0x79622065
#define signature_NSC_ecx 0x43534e20
#define signature_NEXGEN_ebx 0x4778654e        // "NexGenDriven"
#define signature_NEXGEN_edx 0x72446e65
#define signature_NEXGEN_ecx 0x6e657669
#define signature_RISE_ebx 0x65736952        // "RiseRiseRise"
#define signature_RISE_edx 0x65736952
#define signature_RISE_ecx 0x65736952
#define signature_SIS_ebx 0x20536953        // "SiS SiS SiS "
#define signature_SIS_edx 0x20536953
#define signature_SIS_ecx 0x20536953
#define signature_UMC_ebx 0x20434d55        // "UMC UMC UMC "
#define signature_UMC_edx 0x20434d55
#define signature_UMC_ecx 0x20434d55
#define signature_VIA_ebx 0x20414956        // "VIA VIA VIA "
#define signature_VIA_edx 0x20414956
#define signature_VIA_ecx 0x20414956
#define signature_VORTEX_ebx 0x74726f56        // "Vortex86 SoC"
#define signature_VORTEX_edx 0x36387865
#define signature_VORTEX_ecx 0x436f5320
#define signature_SHANGHAI_ebx 0x68532020        // "  Shanghai  "
#define signature_SHANGHAI_edx 0x68676e61
#define signature_SHANGHAI_ecx 0x20206961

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
