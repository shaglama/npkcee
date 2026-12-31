// AVX-512, its foundation: 64 bytes at a time, 32 registers, and masks that say which elements an instruction is about.
// scripts/avx512.py writes this file: change that, and not this.
#ifndef __NPKCEE_AVX512FINTRIN_H
#define __NPKCEE_AVX512FINTRIN_H
#pragma npkcee later

#include <avx2intrin.h>
#include <f16cintrin.h>
#include <fmaintrin.h>

typedef float __m512 __attribute__((__vector_size__(64), __may_alias__));
typedef double __m512d __attribute__((__vector_size__(64), __may_alias__));
typedef long long __m512i __attribute__((__vector_size__(64), __may_alias__));
typedef __m512 __m512_u __attribute__((__aligned__(1)));
typedef __m512d __m512d_u __attribute__((__aligned__(1)));
typedef __m512i __m512i_u __attribute__((__aligned__(1)));
typedef float __v16sf __attribute__((__vector_size__(64)));
typedef double __v8df __attribute__((__vector_size__(64)));
typedef long long __v8di __attribute__((__vector_size__(64)));
typedef unsigned long long __v8du __attribute__((__vector_size__(64)));
typedef int __v16si __attribute__((__vector_size__(64)));
typedef unsigned int __v16su __attribute__((__vector_size__(64)));
typedef short __v32hi __attribute__((__vector_size__(64)));
typedef unsigned short __v32hu __attribute__((__vector_size__(64)));
typedef char __v64qi __attribute__((__vector_size__(64)));
typedef signed char __v64qs __attribute__((__vector_size__(64)));
typedef unsigned char __v64qu __attribute__((__vector_size__(64)));
typedef unsigned char __mmask8;
typedef unsigned short __mmask16;
typedef unsigned int __mmask32;
typedef unsigned long long __mmask64;

typedef enum { _MM_CMPINT_EQ, _MM_CMPINT_LT, _MM_CMPINT_LE, _MM_CMPINT_UNUSED, _MM_CMPINT_NE, _MM_CMPINT_NLT, _MM_CMPINT_GE = 5, _MM_CMPINT_NLE, _MM_CMPINT_GT = 6 } _MM_CMPINT_ENUM;
typedef enum { _MM_MANT_NORM_1_2, _MM_MANT_NORM_p5_2, _MM_MANT_NORM_p5_1, _MM_MANT_NORM_p75_1p5 } _MM_MANTISSA_NORM_ENUM;
typedef enum { _MM_MANT_SIGN_src, _MM_MANT_SIGN_zero, _MM_MANT_SIGN_nan } _MM_MANTISSA_SIGN_ENUM;
typedef enum { _MM_TERNLOG_A = 0xF0, _MM_TERNLOG_B = 0xCC, _MM_TERNLOG_C = 0xAA } _MM_TERNLOG_ENUM;

typedef enum {
    _MM_PERM_AAAA, _MM_PERM_AAAB, _MM_PERM_AAAC, _MM_PERM_AAAD, _MM_PERM_AABA, _MM_PERM_AABB, _MM_PERM_AABC, _MM_PERM_AABD, _MM_PERM_AACA, _MM_PERM_AACB, _MM_PERM_AACC, _MM_PERM_AACD,
    _MM_PERM_AADA, _MM_PERM_AADB, _MM_PERM_AADC, _MM_PERM_AADD, _MM_PERM_ABAA, _MM_PERM_ABAB, _MM_PERM_ABAC, _MM_PERM_ABAD, _MM_PERM_ABBA, _MM_PERM_ABBB, _MM_PERM_ABBC, _MM_PERM_ABBD,
    _MM_PERM_ABCA, _MM_PERM_ABCB, _MM_PERM_ABCC, _MM_PERM_ABCD, _MM_PERM_ABDA, _MM_PERM_ABDB, _MM_PERM_ABDC, _MM_PERM_ABDD, _MM_PERM_ACAA, _MM_PERM_ACAB, _MM_PERM_ACAC, _MM_PERM_ACAD,
    _MM_PERM_ACBA, _MM_PERM_ACBB, _MM_PERM_ACBC, _MM_PERM_ACBD, _MM_PERM_ACCA, _MM_PERM_ACCB, _MM_PERM_ACCC, _MM_PERM_ACCD, _MM_PERM_ACDA, _MM_PERM_ACDB, _MM_PERM_ACDC, _MM_PERM_ACDD,
    _MM_PERM_ADAA, _MM_PERM_ADAB, _MM_PERM_ADAC, _MM_PERM_ADAD, _MM_PERM_ADBA, _MM_PERM_ADBB, _MM_PERM_ADBC, _MM_PERM_ADBD, _MM_PERM_ADCA, _MM_PERM_ADCB, _MM_PERM_ADCC, _MM_PERM_ADCD,
    _MM_PERM_ADDA, _MM_PERM_ADDB, _MM_PERM_ADDC, _MM_PERM_ADDD, _MM_PERM_BAAA, _MM_PERM_BAAB, _MM_PERM_BAAC, _MM_PERM_BAAD, _MM_PERM_BABA, _MM_PERM_BABB, _MM_PERM_BABC, _MM_PERM_BABD,
    _MM_PERM_BACA, _MM_PERM_BACB, _MM_PERM_BACC, _MM_PERM_BACD, _MM_PERM_BADA, _MM_PERM_BADB, _MM_PERM_BADC, _MM_PERM_BADD, _MM_PERM_BBAA, _MM_PERM_BBAB, _MM_PERM_BBAC, _MM_PERM_BBAD,
    _MM_PERM_BBBA, _MM_PERM_BBBB, _MM_PERM_BBBC, _MM_PERM_BBBD, _MM_PERM_BBCA, _MM_PERM_BBCB, _MM_PERM_BBCC, _MM_PERM_BBCD, _MM_PERM_BBDA, _MM_PERM_BBDB, _MM_PERM_BBDC, _MM_PERM_BBDD,
    _MM_PERM_BCAA, _MM_PERM_BCAB, _MM_PERM_BCAC, _MM_PERM_BCAD, _MM_PERM_BCBA, _MM_PERM_BCBB, _MM_PERM_BCBC, _MM_PERM_BCBD, _MM_PERM_BCCA, _MM_PERM_BCCB, _MM_PERM_BCCC, _MM_PERM_BCCD,
    _MM_PERM_BCDA, _MM_PERM_BCDB, _MM_PERM_BCDC, _MM_PERM_BCDD, _MM_PERM_BDAA, _MM_PERM_BDAB, _MM_PERM_BDAC, _MM_PERM_BDAD, _MM_PERM_BDBA, _MM_PERM_BDBB, _MM_PERM_BDBC, _MM_PERM_BDBD,
    _MM_PERM_BDCA, _MM_PERM_BDCB, _MM_PERM_BDCC, _MM_PERM_BDCD, _MM_PERM_BDDA, _MM_PERM_BDDB, _MM_PERM_BDDC, _MM_PERM_BDDD, _MM_PERM_CAAA, _MM_PERM_CAAB, _MM_PERM_CAAC, _MM_PERM_CAAD,
    _MM_PERM_CABA, _MM_PERM_CABB, _MM_PERM_CABC, _MM_PERM_CABD, _MM_PERM_CACA, _MM_PERM_CACB, _MM_PERM_CACC, _MM_PERM_CACD, _MM_PERM_CADA, _MM_PERM_CADB, _MM_PERM_CADC, _MM_PERM_CADD,
    _MM_PERM_CBAA, _MM_PERM_CBAB, _MM_PERM_CBAC, _MM_PERM_CBAD, _MM_PERM_CBBA, _MM_PERM_CBBB, _MM_PERM_CBBC, _MM_PERM_CBBD, _MM_PERM_CBCA, _MM_PERM_CBCB, _MM_PERM_CBCC, _MM_PERM_CBCD,
    _MM_PERM_CBDA, _MM_PERM_CBDB, _MM_PERM_CBDC, _MM_PERM_CBDD, _MM_PERM_CCAA, _MM_PERM_CCAB, _MM_PERM_CCAC, _MM_PERM_CCAD, _MM_PERM_CCBA, _MM_PERM_CCBB, _MM_PERM_CCBC, _MM_PERM_CCBD,
    _MM_PERM_CCCA, _MM_PERM_CCCB, _MM_PERM_CCCC, _MM_PERM_CCCD, _MM_PERM_CCDA, _MM_PERM_CCDB, _MM_PERM_CCDC, _MM_PERM_CCDD, _MM_PERM_CDAA, _MM_PERM_CDAB, _MM_PERM_CDAC, _MM_PERM_CDAD,
    _MM_PERM_CDBA, _MM_PERM_CDBB, _MM_PERM_CDBC, _MM_PERM_CDBD, _MM_PERM_CDCA, _MM_PERM_CDCB, _MM_PERM_CDCC, _MM_PERM_CDCD, _MM_PERM_CDDA, _MM_PERM_CDDB, _MM_PERM_CDDC, _MM_PERM_CDDD,
    _MM_PERM_DAAA, _MM_PERM_DAAB, _MM_PERM_DAAC, _MM_PERM_DAAD, _MM_PERM_DABA, _MM_PERM_DABB, _MM_PERM_DABC, _MM_PERM_DABD, _MM_PERM_DACA, _MM_PERM_DACB, _MM_PERM_DACC, _MM_PERM_DACD,
    _MM_PERM_DADA, _MM_PERM_DADB, _MM_PERM_DADC, _MM_PERM_DADD, _MM_PERM_DBAA, _MM_PERM_DBAB, _MM_PERM_DBAC, _MM_PERM_DBAD, _MM_PERM_DBBA, _MM_PERM_DBBB, _MM_PERM_DBBC, _MM_PERM_DBBD,
    _MM_PERM_DBCA, _MM_PERM_DBCB, _MM_PERM_DBCC, _MM_PERM_DBCD, _MM_PERM_DBDA, _MM_PERM_DBDB, _MM_PERM_DBDC, _MM_PERM_DBDD, _MM_PERM_DCAA, _MM_PERM_DCAB, _MM_PERM_DCAC, _MM_PERM_DCAD,
    _MM_PERM_DCBA, _MM_PERM_DCBB, _MM_PERM_DCBC, _MM_PERM_DCBD, _MM_PERM_DCCA, _MM_PERM_DCCB, _MM_PERM_DCCC, _MM_PERM_DCCD, _MM_PERM_DCDA, _MM_PERM_DCDB, _MM_PERM_DCDC, _MM_PERM_DCDD,
    _MM_PERM_DDAA, _MM_PERM_DDAB, _MM_PERM_DDAC, _MM_PERM_DDAD, _MM_PERM_DDBA, _MM_PERM_DDBB, _MM_PERM_DDBC, _MM_PERM_DDBD, _MM_PERM_DDCA, _MM_PERM_DDCB, _MM_PERM_DDCC, _MM_PERM_DDCD,
    _MM_PERM_DDDA, _MM_PERM_DDDB, _MM_PERM_DDDC, _MM_PERM_DDDD
} _MM_PERM_ENUM;

#define __NPKCEE_TARGET(__sets) static __inline__ __attribute__((__always_inline__, __unused__, __target__(__sets)))
#define __NPKCEE_F __NPKCEE_TARGET("avx512f")
#define __NPKCEE_VL __NPKCEE_TARGET("avx512vl")

// An instruction in its forms: 1, 2 for as many registers as it takes, and D where the first of three is also where the result goes. M is
// with a mask, Z with one that makes zeros, and 3 with one that leaves what's in the third. K gives a mask itself. An N is for each constant.
#define __NPKCEE_1(__t, __i) __t __r; __asm__(__i "%1, %0" : "=v"(__r) : "v"(__a)); return __r;
#define __NPKCEE_1M(__i) __asm__(__i "%2, %0%{%1%}" : "+v"(__w) : "Yk"(__u), "v"(__a)); return __w;
#define __NPKCEE_1Z(__t, __i) __t __r; __asm__(__i "%2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "v"(__a)); return __r;
#define __NPKCEE_2(__t, __i) __t __r; __asm__(__i "%2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b)); return __r;
#define __NPKCEE_2M(__i) __asm__(__i "%3, %2, %0%{%1%}" : "+v"(__w) : "Yk"(__u), "v"(__a), "v"(__b)); return __w;
#define __NPKCEE_2Z(__t, __i) __t __r; __asm__(__i "%3, %2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "v"(__a), "v"(__b)); return __r;
#define __NPKCEE_D(__i) __asm__(__i "%2, %1, %0" : "+v"(__a) : "v"(__b), "v"(__c)); return __a;
#define __NPKCEE_DM(__i) __asm__(__i "%3, %2, %0%{%1%}" : "+v"(__a) : "Yk"(__u), "v"(__b), "v"(__c)); return __a;
#define __NPKCEE_DZ(__i) __asm__(__i "%3, %2, %0%{%1%}%{z%}" : "+v"(__a) : "Yk"(__u), "v"(__b), "v"(__c)); return __a;
#define __NPKCEE_D3(__i) __asm__(__i "%2, %1, %0%{%3%}" : "+v"(__c) : "v"(__a), "v"(__b), "Yk"(__u)); return __c;
#define __NPKCEE_K2(__t, __i) __t __r; __asm__(__i "%2, %1, %0" : "=k"(__r) : "v"(__a), "v"(__b)); return __r;
#define __NPKCEE_K2M(__t, __i) __t __r; __asm__(__i "%3, %2, %0%{%1%}" : "=k"(__r) : "Yk"(__u), "v"(__a), "v"(__b)); return __r;

#define __NPKCEE_1N(__t, __i, __a, __n) (__extension__({ __t __r; __asm__(__i "%1, %0" : "=v"(__r) : "v"(__a), [n] "i"(__n)); __r; }))
#define __NPKCEE_1NM(__t, __i, __w, __u, __a, __n) (__extension__({ __t __r = __w; __asm__(__i "%2, %0%{%1%}" : "+v"(__r) : "Yk"(__u), "v"(__a), [n] "i"(__n)); __r; }))
#define __NPKCEE_1NZ(__t, __i, __u, __a, __n) (__extension__({ __t __r; __asm__(__i "%2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "v"(__a), [n] "i"(__n)); __r; }))
#define __NPKCEE_2N(__t, __i, __a, __b, __n) (__extension__({ __t __r; __asm__(__i "%2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b), [n] "i"(__n)); __r; }))
#define __NPKCEE_2NM(__t, __i, __w, __u, __a, __b, __n) \
    (__extension__({ __t __r = __w; __asm__(__i "%3, %2, %0%{%1%}" : "+v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), [n] "i"(__n)); __r; }))
#define __NPKCEE_2NZ(__t, __i, __u, __a, __b, __n) \
    (__extension__({ __t __r; __asm__(__i "%3, %2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), [n] "i"(__n)); __r; }))
#define __NPKCEE_DN(__t, __i, __a, __b, __c, __n) (__extension__({ __t __r = __a; __asm__(__i "%2, %1, %0" : "+v"(__r) : "v"(__b), "v"(__c), [n] "i"(__n)); __r; }))
#define __NPKCEE_DNM(__t, __i, __a, __u, __b, __c, __n) \
    (__extension__({ __t __r = __a; __asm__(__i "%3, %2, %0%{%1%}" : "+v"(__r) : "Yk"(__u), "v"(__b), "v"(__c), [n] "i"(__n)); __r; }))
#define __NPKCEE_DNZ(__t, __i, __u, __a, __b, __c, __n) \
    (__extension__({ __t __r = __a; __asm__(__i "%3, %2, %0%{%1%}%{z%}" : "+v"(__r) : "Yk"(__u), "v"(__b), "v"(__c), [n] "i"(__n)); __r; }))
#define __NPKCEE_DN3(__t, __i, __a, __b, __c, __u, __n) \
    (__extension__({ __t __r = __c; __asm__(__i "%2, %1, %0%{%3%}" : "+v"(__r) : "v"(__a), "v"(__b), "Yk"(__u), [n] "i"(__n)); __r; }))
#define __NPKCEE_K1N(__t, __i, __a, __n) (__extension__({ __t __r; __asm__(__i "%1, %0" : "=k"(__r) : "v"(__a), [n] "i"(__n)); __r; }))
#define __NPKCEE_K1NM(__t, __i, __u, __a, __n) (__extension__({ __t __r; __asm__(__i "%2, %0%{%1%}" : "=k"(__r) : "Yk"(__u), "v"(__a), [n] "i"(__n)); __r; }))
#define __NPKCEE_K2N(__t, __i, __a, __b, __n) (__extension__({ __t __r; __asm__(__i "%2, %1, %0" : "=k"(__r) : "v"(__a), "v"(__b), [n] "i"(__n)); __r; }))
#define __NPKCEE_K2NM(__t, __i, __u, __a, __b, __n) \
    (__extension__({ __t __r; __asm__(__i "%3, %2, %0%{%1%}" : "=k"(__r) : "Yk"(__u), "v"(__a), "v"(__b), [n] "i"(__n)); __r; }))

#define __NPKCEE_1NN(__t, __i, __a, __m, __n) (__extension__({ __t __r; __asm__(__i "%1, %0" : "=v"(__r) : "v"(__a), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_1NNM(__t, __i, __w, __u, __a, __m, __n) \
    (__extension__({ __t __r = __w; __asm__(__i "%2, %0%{%1%}" : "+v"(__r) : "Yk"(__u), "v"(__a), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_1NNZ(__t, __i, __u, __a, __m, __n) \
    (__extension__({ __t __r; __asm__(__i "%2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "v"(__a), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_2NN(__t, __i, __a, __b, __m, __n) \
    (__extension__({ __t __r; __asm__(__i "%2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_2NNM(__t, __i, __w, __u, __a, __b, __m, __n) \
    (__extension__({ __t __r = __w; __asm__(__i "%3, %2, %0%{%1%}" : "+v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_2NNZ(__t, __i, __u, __a, __b, __m, __n) \
    (__extension__({ __t __r; __asm__(__i "%3, %2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "v"(__a), "v"(__b), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_DNN(__t, __i, __a, __b, __c, __m, __n) \
    (__extension__({ __t __r = __a; __asm__(__i "%2, %1, %0" : "+v"(__r) : "v"(__b), "v"(__c), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_DNNM(__t, __i, __a, __u, __b, __c, __m, __n) \
    (__extension__({ __t __r = __a; __asm__(__i "%3, %2, %0%{%1%}" : "+v"(__r) : "Yk"(__u), "v"(__b), "v"(__c), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_DNNZ(__t, __i, __u, __a, __b, __c, __m, __n) \
    (__extension__({ __t __r = __a; __asm__(__i "%3, %2, %0%{%1%}%{z%}" : "+v"(__r) : "Yk"(__u), "v"(__b), "v"(__c), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_K2NN(__t, __i, __a, __b, __m, __n) \
    (__extension__({ __t __r; __asm__(__i "%2, %1, %0" : "=k"(__r) : "v"(__a), "v"(__b), [i] "i"(__m), [n] "i"(__n)); __r; }))
#define __NPKCEE_K2NNM(__t, __i, __u, __a, __b, __m, __n) \
    (__extension__({ __t __r; __asm__(__i "%3, %2, %0%{%1%}" : "=k"(__r) : "Yk"(__u), "v"(__a), "v"(__b), [i] "i"(__m), [n] "i"(__n)); __r; }))

// From memory and to it.
#define __NPKCEE_LM(__t, __i) __asm__(__i "%2, %0%{%1%}" : "+v"(__w) : "Yk"(__u), "m"(*(const __t *)__p)); return __w;
#define __NPKCEE_LZ(__t, __i, __v) __t __r; __asm__(__i "%2, %0%{%1%}%{z%}" : "=v"(__r) : "Yk"(__u), "m"(*(const __v *)__p)); return __r;
#define __NPKCEE_SM(__t, __i) __asm__(__i "%2, %0%{%1%}" : "+m"(*(__t *)__p) : "Yk"(__u), "v"(__a));


// --- numbers put together -----------------------------------------------------------------------------------------
__NPKCEE_F __m512 _mm512_setzero_ps(void) { return (__m512){ 0 }; }
__NPKCEE_F __m512 _mm512_undefined_ps(void) { return (__m512){ 0 }; }
__NPKCEE_F __m512d _mm512_setzero_pd(void) { return (__m512d){ 0 }; }
__NPKCEE_F __m512d _mm512_undefined_pd(void) { return (__m512d){ 0 }; }
__NPKCEE_F __m512i _mm512_setzero_si512(void) { return (__m512i){ 0 }; }
__NPKCEE_F __m512i _mm512_undefined_si512(void) { return (__m512i){ 0 }; }
__NPKCEE_F __m512i _mm512_setzero_epi32(void) { return (__m512i){ 0 }; }
__NPKCEE_F __m512i _mm512_undefined_epi32(void) { return (__m512i){ 0 }; }
__NPKCEE_F __m512 _mm512_setzero(void) { return (__m512){ 0 }; }
__NPKCEE_F __m512 _mm512_undefined(void) { return (__m512){ 0 }; }
__NPKCEE_F __m512i _mm512_set1_epi8(char __a) { return (__m512i)(__v64qi){ __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a }; }
__NPKCEE_F __m512i _mm512_set_epi8(char __e63, char __e62, char __e61, char __e60, char __e59, char __e58, char __e57, char __e56, char __e55, char __e54, char __e53, char __e52, char __e51, char __e50, char __e49, char __e48, char __e47, char __e46, char __e45, char __e44, char __e43, char __e42, char __e41, char __e40, char __e39, char __e38, char __e37, char __e36, char __e35, char __e34, char __e33, char __e32, char __e31, char __e30, char __e29, char __e28, char __e27, char __e26, char __e25, char __e24, char __e23, char __e22, char __e21, char __e20, char __e19, char __e18, char __e17, char __e16, char __e15, char __e14, char __e13, char __e12, char __e11, char __e10, char __e9, char __e8, char __e7, char __e6, char __e5, char __e4, char __e3, char __e2, char __e1, char __e0) { return (__m512i)(__v64qi){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7, __e8, __e9, __e10, __e11, __e12, __e13, __e14, __e15, __e16, __e17, __e18, __e19, __e20, __e21, __e22, __e23, __e24, __e25, __e26, __e27, __e28, __e29, __e30, __e31, __e32, __e33, __e34, __e35, __e36, __e37, __e38, __e39, __e40, __e41, __e42, __e43, __e44, __e45, __e46, __e47, __e48, __e49, __e50, __e51, __e52, __e53, __e54, __e55, __e56, __e57, __e58, __e59, __e60, __e61, __e62, __e63 }; }
__NPKCEE_F __m512i _mm512_set1_epi16(short __a) { return (__m512i)(__v32hi){ __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a }; }
__NPKCEE_F __m512i _mm512_set_epi16(short __e31, short __e30, short __e29, short __e28, short __e27, short __e26, short __e25, short __e24, short __e23, short __e22, short __e21, short __e20, short __e19, short __e18, short __e17, short __e16, short __e15, short __e14, short __e13, short __e12, short __e11, short __e10, short __e9, short __e8, short __e7, short __e6, short __e5, short __e4, short __e3, short __e2, short __e1, short __e0) { return (__m512i)(__v32hi){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7, __e8, __e9, __e10, __e11, __e12, __e13, __e14, __e15, __e16, __e17, __e18, __e19, __e20, __e21, __e22, __e23, __e24, __e25, __e26, __e27, __e28, __e29, __e30, __e31 }; }
__NPKCEE_F __m512i _mm512_set1_epi32(int __a) { return (__m512i)(__v16si){ __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a }; }
__NPKCEE_F __m512i _mm512_set_epi32(int __e15, int __e14, int __e13, int __e12, int __e11, int __e10, int __e9, int __e8, int __e7, int __e6, int __e5, int __e4, int __e3, int __e2, int __e1, int __e0) { return (__m512i)(__v16si){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7, __e8, __e9, __e10, __e11, __e12, __e13, __e14, __e15 }; }
__NPKCEE_F __m512i _mm512_setr_epi32(int __e0, int __e1, int __e2, int __e3, int __e4, int __e5, int __e6, int __e7, int __e8, int __e9, int __e10, int __e11, int __e12, int __e13, int __e14, int __e15) { return (__m512i)(__v16si){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7, __e8, __e9, __e10, __e11, __e12, __e13, __e14, __e15 }; }
__NPKCEE_F __m512i _mm512_set4_epi32(int __e3, int __e2, int __e1, int __e0) { return (__m512i)(__v16si){ __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3 }; }
__NPKCEE_F __m512i _mm512_setr4_epi32(int __e0, int __e1, int __e2, int __e3) { return (__m512i)(__v16si){ __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3 }; }
__NPKCEE_F __m512i _mm512_set1_epi64(long long __a) { return (__m512i)(__v8di){ __a, __a, __a, __a, __a, __a, __a, __a }; }
__NPKCEE_F __m512i _mm512_set_epi64(long long __e7, long long __e6, long long __e5, long long __e4, long long __e3, long long __e2, long long __e1, long long __e0) { return (__m512i)(__v8di){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7 }; }
__NPKCEE_F __m512i _mm512_setr_epi64(long long __e0, long long __e1, long long __e2, long long __e3, long long __e4, long long __e5, long long __e6, long long __e7) { return (__m512i)(__v8di){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7 }; }
__NPKCEE_F __m512i _mm512_set4_epi64(long long __e3, long long __e2, long long __e1, long long __e0) { return (__m512i)(__v8di){ __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3 }; }
__NPKCEE_F __m512i _mm512_setr4_epi64(long long __e0, long long __e1, long long __e2, long long __e3) { return (__m512i)(__v8di){ __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3 }; }
__NPKCEE_F __m512 _mm512_set1_ps(float __a) { return (__m512)(__v16sf){ __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a, __a }; }
__NPKCEE_F __m512 _mm512_set_ps(float __e15, float __e14, float __e13, float __e12, float __e11, float __e10, float __e9, float __e8, float __e7, float __e6, float __e5, float __e4, float __e3, float __e2, float __e1, float __e0) { return (__m512)(__v16sf){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7, __e8, __e9, __e10, __e11, __e12, __e13, __e14, __e15 }; }
__NPKCEE_F __m512 _mm512_setr_ps(float __e0, float __e1, float __e2, float __e3, float __e4, float __e5, float __e6, float __e7, float __e8, float __e9, float __e10, float __e11, float __e12, float __e13, float __e14, float __e15) { return (__m512)(__v16sf){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7, __e8, __e9, __e10, __e11, __e12, __e13, __e14, __e15 }; }
__NPKCEE_F __m512 _mm512_set4_ps(float __e3, float __e2, float __e1, float __e0) { return (__m512)(__v16sf){ __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3 }; }
__NPKCEE_F __m512 _mm512_setr4_ps(float __e0, float __e1, float __e2, float __e3) { return (__m512)(__v16sf){ __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3 }; }
__NPKCEE_F __m512d _mm512_set1_pd(double __a) { return (__m512d)(__v8df){ __a, __a, __a, __a, __a, __a, __a, __a }; }
__NPKCEE_F __m512d _mm512_set_pd(double __e7, double __e6, double __e5, double __e4, double __e3, double __e2, double __e1, double __e0) { return (__m512d)(__v8df){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7 }; }
__NPKCEE_F __m512d _mm512_setr_pd(double __e0, double __e1, double __e2, double __e3, double __e4, double __e5, double __e6, double __e7) { return (__m512d)(__v8df){ __e0, __e1, __e2, __e3, __e4, __e5, __e6, __e7 }; }
__NPKCEE_F __m512d _mm512_set4_pd(double __e3, double __e2, double __e1, double __e0) { return (__m512d)(__v8df){ __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3 }; }
__NPKCEE_F __m512d _mm512_setr4_pd(double __e0, double __e1, double __e2, double __e3) { return (__m512d)(__v8df){ __e0, __e1, __e2, __e3, __e0, __e1, __e2, __e3 }; }
__NPKCEE_F __m512i _mm512_mask_set1_epi32(__m512i __w, __mmask16 __u, int __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_set1_epi32(__a), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_set1_epi32(__mmask16 __u, int __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_set1_epi32(__a), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_set1_epi32(__m256i __w, __mmask8 __u, int __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_set1_epi32(__a), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_set1_epi32(__mmask8 __u, int __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_set1_epi32(__a), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_set1_epi32(__m128i __w, __mmask8 __u, int __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_set1_epi32(__a), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_set1_epi32(__mmask8 __u, int __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_set1_epi32(__a), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_mask_set1_epi64(__m512i __w, __mmask8 __u, long long __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_set1_epi64(__a), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_set1_epi64(__mmask8 __u, long long __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_set1_epi64(__a), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_set1_epi64(__m256i __w, __mmask8 __u, long long __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_set1_epi64x(__a), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_set1_epi64(__mmask8 __u, long long __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_set1_epi64x(__a), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_set1_epi64(__m128i __w, __mmask8 __u, long long __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_set1_epi64x(__a), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_set1_epi64(__mmask8 __u, long long __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_set1_epi64x(__a), (__v2di){ 0 }); }

// --- the same bits as another type --------------------------------------------------------------------------------
__NPKCEE_F __m512d _mm512_castps_pd(__m512 __a) { return (__m512d)__a; }
__NPKCEE_F __m512i _mm512_castps_si512(__m512 __a) { return (__m512i)__a; }
__NPKCEE_F __m512 _mm512_castpd_ps(__m512d __a) { return (__m512)__a; }
__NPKCEE_F __m512i _mm512_castpd_si512(__m512d __a) { return (__m512i)__a; }
__NPKCEE_F __m512 _mm512_castsi512_ps(__m512i __a) { return (__m512)__a; }
__NPKCEE_F __m512d _mm512_castsi512_pd(__m512i __a) { return (__m512d)__a; }
__NPKCEE_F __m512 _mm512_castps128_ps512(__m128 __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1); }
__NPKCEE_F __m512 _mm512_zextps128_ps512(__m128 __a) { return __builtin_shufflevector(__a, (__m128){ 0 }, 0, 1, 2, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4); }
__NPKCEE_F __m128 _mm512_castps512_ps128(__m512 __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3); }
__NPKCEE_F __m512 _mm512_castps256_ps512(__m256 __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 4, 5, 6, 7, -1, -1, -1, -1, -1, -1, -1, -1); }
__NPKCEE_F __m512 _mm512_zextps256_ps512(__m256 __a) { return __builtin_shufflevector(__a, (__m256){ 0 }, 0, 1, 2, 3, 4, 5, 6, 7, 8, 8, 8, 8, 8, 8, 8, 8); }
__NPKCEE_F __m256 _mm512_castps512_ps256(__m512 __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 4, 5, 6, 7); }
__NPKCEE_F __m512d _mm512_castpd128_pd512(__m128d __a) { return __builtin_shufflevector(__a, __a, 0, 1, -1, -1, -1, -1, -1, -1); }
__NPKCEE_F __m512d _mm512_zextpd128_pd512(__m128d __a) { return __builtin_shufflevector(__a, (__m128d){ 0 }, 0, 1, 2, 2, 2, 2, 2, 2); }
__NPKCEE_F __m128d _mm512_castpd512_pd128(__m512d __a) { return __builtin_shufflevector(__a, __a, 0, 1); }
__NPKCEE_F __m512d _mm512_castpd256_pd512(__m256d __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, -1, -1, -1, -1); }
__NPKCEE_F __m512d _mm512_zextpd256_pd512(__m256d __a) { return __builtin_shufflevector(__a, (__m256d){ 0 }, 0, 1, 2, 3, 4, 4, 4, 4); }
__NPKCEE_F __m256d _mm512_castpd512_pd256(__m512d __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3); }
__NPKCEE_F __m512i _mm512_castsi128_si512(__m128i __a) { return __builtin_shufflevector(__a, __a, 0, 1, -1, -1, -1, -1, -1, -1); }
__NPKCEE_F __m512i _mm512_zextsi128_si512(__m128i __a) { return __builtin_shufflevector(__a, (__m128i){ 0 }, 0, 1, 2, 2, 2, 2, 2, 2); }
__NPKCEE_F __m128i _mm512_castsi512_si128(__m512i __a) { return __builtin_shufflevector(__a, __a, 0, 1); }
__NPKCEE_F __m512i _mm512_castsi256_si512(__m256i __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, -1, -1, -1, -1); }
__NPKCEE_F __m512i _mm512_zextsi256_si512(__m256i __a) { return __builtin_shufflevector(__a, (__m256i){ 0 }, 0, 1, 2, 3, 4, 4, 4, 4); }
__NPKCEE_F __m256i _mm512_castsi512_si256(__m512i __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3); }

// --- from memory and to it ----------------------------------------------------------------------------------------
__NPKCEE_F __m512i _mm512_load_si512(const void *__p) { return *(const __m512i *)__p; }
__NPKCEE_F __m512i _mm512_loadu_si512(const void *__p) { return *(const __m512i_u *)__p; }
__NPKCEE_F void _mm512_store_si512(void *__p, __m512i __a) { *(__m512i *)__p = __a; }
__NPKCEE_F void _mm512_storeu_si512(void *__p, __m512i __a) { *(__m512i_u *)__p = __a; }
__NPKCEE_F __m512 _mm512_load_ps(const void *__p) { return *(const __m512 *)__p; }
__NPKCEE_F __m512 _mm512_mask_load_ps(__m512 __w, __mmask16 __u, const void *__p) { __NPKCEE_LM(__m512, "vmovaps ") }
__NPKCEE_F __m512 _mm512_maskz_load_ps(__mmask16 __u, const void *__p) { __NPKCEE_LZ(__m512, "vmovaps ", __m512) }
__NPKCEE_F __m512 _mm512_loadu_ps(const void *__p) { return *(const __m512_u *)__p; }
__NPKCEE_F __m512 _mm512_mask_loadu_ps(__m512 __w, __mmask16 __u, const void *__p) { __NPKCEE_LM(__m512_u, "vmovups ") }
__NPKCEE_F __m512 _mm512_maskz_loadu_ps(__mmask16 __u, const void *__p) { __NPKCEE_LZ(__m512, "vmovups ", __m512_u) }
__NPKCEE_F void _mm512_store_ps(void *__p, __m512 __a) { *(__m512 *)__p = __a; }
__NPKCEE_F void _mm512_mask_store_ps(void *__p, __mmask16 __u, __m512 __a) { __NPKCEE_SM(__m512, "vmovaps ") }
__NPKCEE_F void _mm512_storeu_ps(void *__p, __m512 __a) { *(__m512_u *)__p = __a; }
__NPKCEE_F void _mm512_mask_storeu_ps(void *__p, __mmask16 __u, __m512 __a) { __NPKCEE_SM(__m512_u, "vmovups ") }
__NPKCEE_VL __m256 _mm256_mask_load_ps(__m256 __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256, "vmovaps ") }
__NPKCEE_VL __m256 _mm256_maskz_load_ps(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256, "vmovaps ", __m256) }
__NPKCEE_VL __m256 _mm256_mask_loadu_ps(__m256 __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256_u, "vmovups ") }
__NPKCEE_VL __m256 _mm256_maskz_loadu_ps(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256, "vmovups ", __m256_u) }
__NPKCEE_VL void _mm256_mask_store_ps(void *__p, __mmask8 __u, __m256 __a) { __NPKCEE_SM(__m256, "vmovaps ") }
__NPKCEE_VL void _mm256_mask_storeu_ps(void *__p, __mmask8 __u, __m256 __a) { __NPKCEE_SM(__m256_u, "vmovups ") }
__NPKCEE_VL __m128 _mm_mask_load_ps(__m128 __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128, "vmovaps ") }
__NPKCEE_VL __m128 _mm_maskz_load_ps(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128, "vmovaps ", __m128) }
__NPKCEE_VL __m128 _mm_mask_loadu_ps(__m128 __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128_u, "vmovups ") }
__NPKCEE_VL __m128 _mm_maskz_loadu_ps(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128, "vmovups ", __m128_u) }
__NPKCEE_VL void _mm_mask_store_ps(void *__p, __mmask8 __u, __m128 __a) { __NPKCEE_SM(__m128, "vmovaps ") }
__NPKCEE_VL void _mm_mask_storeu_ps(void *__p, __mmask8 __u, __m128 __a) { __NPKCEE_SM(__m128_u, "vmovups ") }
__NPKCEE_F __m512d _mm512_load_pd(const void *__p) { return *(const __m512d *)__p; }
__NPKCEE_F __m512d _mm512_mask_load_pd(__m512d __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m512d, "vmovapd ") }
__NPKCEE_F __m512d _mm512_maskz_load_pd(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m512d, "vmovapd ", __m512d) }
__NPKCEE_F __m512d _mm512_loadu_pd(const void *__p) { return *(const __m512d_u *)__p; }
__NPKCEE_F __m512d _mm512_mask_loadu_pd(__m512d __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m512d_u, "vmovupd ") }
__NPKCEE_F __m512d _mm512_maskz_loadu_pd(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m512d, "vmovupd ", __m512d_u) }
__NPKCEE_F void _mm512_store_pd(void *__p, __m512d __a) { *(__m512d *)__p = __a; }
__NPKCEE_F void _mm512_mask_store_pd(void *__p, __mmask8 __u, __m512d __a) { __NPKCEE_SM(__m512d, "vmovapd ") }
__NPKCEE_F void _mm512_storeu_pd(void *__p, __m512d __a) { *(__m512d_u *)__p = __a; }
__NPKCEE_F void _mm512_mask_storeu_pd(void *__p, __mmask8 __u, __m512d __a) { __NPKCEE_SM(__m512d_u, "vmovupd ") }
__NPKCEE_VL __m256d _mm256_mask_load_pd(__m256d __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256d, "vmovapd ") }
__NPKCEE_VL __m256d _mm256_maskz_load_pd(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256d, "vmovapd ", __m256d) }
__NPKCEE_VL __m256d _mm256_mask_loadu_pd(__m256d __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256d_u, "vmovupd ") }
__NPKCEE_VL __m256d _mm256_maskz_loadu_pd(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256d, "vmovupd ", __m256d_u) }
__NPKCEE_VL void _mm256_mask_store_pd(void *__p, __mmask8 __u, __m256d __a) { __NPKCEE_SM(__m256d, "vmovapd ") }
__NPKCEE_VL void _mm256_mask_storeu_pd(void *__p, __mmask8 __u, __m256d __a) { __NPKCEE_SM(__m256d_u, "vmovupd ") }
__NPKCEE_VL __m128d _mm_mask_load_pd(__m128d __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128d, "vmovapd ") }
__NPKCEE_VL __m128d _mm_maskz_load_pd(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128d, "vmovapd ", __m128d) }
__NPKCEE_VL __m128d _mm_mask_loadu_pd(__m128d __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128d_u, "vmovupd ") }
__NPKCEE_VL __m128d _mm_maskz_loadu_pd(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128d, "vmovupd ", __m128d_u) }
__NPKCEE_VL void _mm_mask_store_pd(void *__p, __mmask8 __u, __m128d __a) { __NPKCEE_SM(__m128d, "vmovapd ") }
__NPKCEE_VL void _mm_mask_storeu_pd(void *__p, __mmask8 __u, __m128d __a) { __NPKCEE_SM(__m128d_u, "vmovupd ") }
__NPKCEE_F __m512i _mm512_load_epi32(const void *__p) { return *(const __m512i *)__p; }
__NPKCEE_F __m512i _mm512_mask_load_epi32(__m512i __w, __mmask16 __u, const void *__p) { __NPKCEE_LM(__m512i, "vmovdqa32 ") }
__NPKCEE_F __m512i _mm512_maskz_load_epi32(__mmask16 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vmovdqa32 ", __m512i) }
__NPKCEE_F __m512i _mm512_loadu_epi32(const void *__p) { return *(const __m512i_u *)__p; }
__NPKCEE_F __m512i _mm512_mask_loadu_epi32(__m512i __w, __mmask16 __u, const void *__p) { __NPKCEE_LM(__m512i_u, "vmovdqu32 ") }
__NPKCEE_F __m512i _mm512_maskz_loadu_epi32(__mmask16 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vmovdqu32 ", __m512i_u) }
__NPKCEE_F void _mm512_store_epi32(void *__p, __m512i __a) { *(__m512i *)__p = __a; }
__NPKCEE_F void _mm512_mask_store_epi32(void *__p, __mmask16 __u, __m512i __a) { __NPKCEE_SM(__m512i, "vmovdqa32 ") }
__NPKCEE_F void _mm512_storeu_epi32(void *__p, __m512i __a) { *(__m512i_u *)__p = __a; }
__NPKCEE_F void _mm512_mask_storeu_epi32(void *__p, __mmask16 __u, __m512i __a) { __NPKCEE_SM(__m512i_u, "vmovdqu32 ") }
__NPKCEE_VL __m256i _mm256_load_epi32(const void *__p) { return *(const __m256i *)__p; }
__NPKCEE_VL __m256i _mm256_mask_load_epi32(__m256i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256i, "vmovdqa32 ") }
__NPKCEE_VL __m256i _mm256_maskz_load_epi32(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vmovdqa32 ", __m256i) }
__NPKCEE_VL __m256i _mm256_loadu_epi32(const void *__p) { return *(const __m256i_u *)__p; }
__NPKCEE_VL __m256i _mm256_mask_loadu_epi32(__m256i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256i_u, "vmovdqu32 ") }
__NPKCEE_VL __m256i _mm256_maskz_loadu_epi32(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vmovdqu32 ", __m256i_u) }
__NPKCEE_VL void _mm256_store_epi32(void *__p, __m256i __a) { *(__m256i *)__p = __a; }
__NPKCEE_VL void _mm256_mask_store_epi32(void *__p, __mmask8 __u, __m256i __a) { __NPKCEE_SM(__m256i, "vmovdqa32 ") }
__NPKCEE_VL void _mm256_storeu_epi32(void *__p, __m256i __a) { *(__m256i_u *)__p = __a; }
__NPKCEE_VL void _mm256_mask_storeu_epi32(void *__p, __mmask8 __u, __m256i __a) { __NPKCEE_SM(__m256i_u, "vmovdqu32 ") }
__NPKCEE_VL __m128i _mm_load_epi32(const void *__p) { return *(const __m128i *)__p; }
__NPKCEE_VL __m128i _mm_mask_load_epi32(__m128i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128i, "vmovdqa32 ") }
__NPKCEE_VL __m128i _mm_maskz_load_epi32(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vmovdqa32 ", __m128i) }
__NPKCEE_VL __m128i _mm_loadu_epi32(const void *__p) { return *(const __m128i_u *)__p; }
__NPKCEE_VL __m128i _mm_mask_loadu_epi32(__m128i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128i_u, "vmovdqu32 ") }
__NPKCEE_VL __m128i _mm_maskz_loadu_epi32(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vmovdqu32 ", __m128i_u) }
__NPKCEE_VL void _mm_store_epi32(void *__p, __m128i __a) { *(__m128i *)__p = __a; }
__NPKCEE_VL void _mm_mask_store_epi32(void *__p, __mmask8 __u, __m128i __a) { __NPKCEE_SM(__m128i, "vmovdqa32 ") }
__NPKCEE_VL void _mm_storeu_epi32(void *__p, __m128i __a) { *(__m128i_u *)__p = __a; }
__NPKCEE_VL void _mm_mask_storeu_epi32(void *__p, __mmask8 __u, __m128i __a) { __NPKCEE_SM(__m128i_u, "vmovdqu32 ") }
__NPKCEE_F __m512i _mm512_load_epi64(const void *__p) { return *(const __m512i *)__p; }
__NPKCEE_F __m512i _mm512_mask_load_epi64(__m512i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m512i, "vmovdqa64 ") }
__NPKCEE_F __m512i _mm512_maskz_load_epi64(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vmovdqa64 ", __m512i) }
__NPKCEE_F __m512i _mm512_loadu_epi64(const void *__p) { return *(const __m512i_u *)__p; }
__NPKCEE_F __m512i _mm512_mask_loadu_epi64(__m512i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m512i_u, "vmovdqu64 ") }
__NPKCEE_F __m512i _mm512_maskz_loadu_epi64(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vmovdqu64 ", __m512i_u) }
__NPKCEE_F void _mm512_store_epi64(void *__p, __m512i __a) { *(__m512i *)__p = __a; }
__NPKCEE_F void _mm512_mask_store_epi64(void *__p, __mmask8 __u, __m512i __a) { __NPKCEE_SM(__m512i, "vmovdqa64 ") }
__NPKCEE_F void _mm512_storeu_epi64(void *__p, __m512i __a) { *(__m512i_u *)__p = __a; }
__NPKCEE_F void _mm512_mask_storeu_epi64(void *__p, __mmask8 __u, __m512i __a) { __NPKCEE_SM(__m512i_u, "vmovdqu64 ") }
__NPKCEE_VL __m256i _mm256_load_epi64(const void *__p) { return *(const __m256i *)__p; }
__NPKCEE_VL __m256i _mm256_mask_load_epi64(__m256i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256i, "vmovdqa64 ") }
__NPKCEE_VL __m256i _mm256_maskz_load_epi64(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vmovdqa64 ", __m256i) }
__NPKCEE_VL __m256i _mm256_loadu_epi64(const void *__p) { return *(const __m256i_u *)__p; }
__NPKCEE_VL __m256i _mm256_mask_loadu_epi64(__m256i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256i_u, "vmovdqu64 ") }
__NPKCEE_VL __m256i _mm256_maskz_loadu_epi64(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vmovdqu64 ", __m256i_u) }
__NPKCEE_VL void _mm256_store_epi64(void *__p, __m256i __a) { *(__m256i *)__p = __a; }
__NPKCEE_VL void _mm256_mask_store_epi64(void *__p, __mmask8 __u, __m256i __a) { __NPKCEE_SM(__m256i, "vmovdqa64 ") }
__NPKCEE_VL void _mm256_storeu_epi64(void *__p, __m256i __a) { *(__m256i_u *)__p = __a; }
__NPKCEE_VL void _mm256_mask_storeu_epi64(void *__p, __mmask8 __u, __m256i __a) { __NPKCEE_SM(__m256i_u, "vmovdqu64 ") }
__NPKCEE_VL __m128i _mm_load_epi64(const void *__p) { return *(const __m128i *)__p; }
__NPKCEE_VL __m128i _mm_mask_load_epi64(__m128i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128i, "vmovdqa64 ") }
__NPKCEE_VL __m128i _mm_maskz_load_epi64(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vmovdqa64 ", __m128i) }
__NPKCEE_VL __m128i _mm_loadu_epi64(const void *__p) { return *(const __m128i_u *)__p; }
__NPKCEE_VL __m128i _mm_mask_loadu_epi64(__m128i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128i_u, "vmovdqu64 ") }
__NPKCEE_VL __m128i _mm_maskz_loadu_epi64(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vmovdqu64 ", __m128i_u) }
__NPKCEE_VL void _mm_store_epi64(void *__p, __m128i __a) { *(__m128i *)__p = __a; }
__NPKCEE_VL void _mm_mask_store_epi64(void *__p, __mmask8 __u, __m128i __a) { __NPKCEE_SM(__m128i, "vmovdqa64 ") }
__NPKCEE_VL void _mm_storeu_epi64(void *__p, __m128i __a) { *(__m128i_u *)__p = __a; }
__NPKCEE_VL void _mm_mask_storeu_epi64(void *__p, __mmask8 __u, __m128i __a) { __NPKCEE_SM(__m128i_u, "vmovdqu64 ") }
__NPKCEE_F void _mm512_stream_ps(float *__p, __m512 __a) { __asm__ __volatile__("vmovntps %1, %0" : "=m"(*(__m512 *)__p) : "v"(__a)); }
__NPKCEE_F void _mm512_stream_pd(double *__p, __m512d __a) { __asm__ __volatile__("vmovntpd %1, %0" : "=m"(*(__m512d *)__p) : "v"(__a)); }
__NPKCEE_F void _mm512_stream_si512(__m512i *__p, __m512i __a) { __asm__ __volatile__("vmovntdq %1, %0" : "=m"(*__p) : "v"(__a)); }
__NPKCEE_F __m512i _mm512_stream_load_si512(void *__p) { __m512i __r; __asm__("vmovntdqa %1, %0" : "=v"(__r) : "m"(*(__m512i *)__p)); return __r; }
__NPKCEE_F __m512i _mm512_mask_compress_epi32(__m512i __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vpcompressd ") }
__NPKCEE_F __m512i _mm512_maskz_compress_epi32(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpcompressd ") }
__NPKCEE_F __m512i _mm512_mask_expand_epi32(__m512i __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vpexpandd ") }
__NPKCEE_F __m512i _mm512_maskz_expand_epi32(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpexpandd ") }
__NPKCEE_F void _mm512_mask_compressstoreu_epi32(void *__p, __mmask16 __u, __m512i __a) { __NPKCEE_SM(__m512i_u, "vpcompressd ") }
__NPKCEE_F __m512i _mm512_mask_expandloadu_epi32(__m512i __w, __mmask16 __u, const void *__p) { __NPKCEE_LM(__m512i_u, "vpexpandd ") }
__NPKCEE_F __m512i _mm512_maskz_expandloadu_epi32(__mmask16 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vpexpandd ", __m512i_u) }
__NPKCEE_VL __m256i _mm256_mask_compress_epi32(__m256i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpcompressd ") }
__NPKCEE_VL __m256i _mm256_maskz_compress_epi32(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpcompressd ") }
__NPKCEE_VL __m256i _mm256_mask_expand_epi32(__m256i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpexpandd ") }
__NPKCEE_VL __m256i _mm256_maskz_expand_epi32(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpexpandd ") }
__NPKCEE_VL void _mm256_mask_compressstoreu_epi32(void *__p, __mmask8 __u, __m256i __a) { __NPKCEE_SM(__m256i_u, "vpcompressd ") }
__NPKCEE_VL __m256i _mm256_mask_expandloadu_epi32(__m256i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256i_u, "vpexpandd ") }
__NPKCEE_VL __m256i _mm256_maskz_expandloadu_epi32(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vpexpandd ", __m256i_u) }
__NPKCEE_VL __m128i _mm_mask_compress_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpcompressd ") }
__NPKCEE_VL __m128i _mm_maskz_compress_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpcompressd ") }
__NPKCEE_VL __m128i _mm_mask_expand_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpexpandd ") }
__NPKCEE_VL __m128i _mm_maskz_expand_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpexpandd ") }
__NPKCEE_VL void _mm_mask_compressstoreu_epi32(void *__p, __mmask8 __u, __m128i __a) { __NPKCEE_SM(__m128i_u, "vpcompressd ") }
__NPKCEE_VL __m128i _mm_mask_expandloadu_epi32(__m128i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128i_u, "vpexpandd ") }
__NPKCEE_VL __m128i _mm_maskz_expandloadu_epi32(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vpexpandd ", __m128i_u) }
__NPKCEE_F __m512i _mm512_mask_compress_epi64(__m512i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpcompressq ") }
__NPKCEE_F __m512i _mm512_maskz_compress_epi64(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpcompressq ") }
__NPKCEE_F __m512i _mm512_mask_expand_epi64(__m512i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpexpandq ") }
__NPKCEE_F __m512i _mm512_maskz_expand_epi64(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpexpandq ") }
__NPKCEE_F void _mm512_mask_compressstoreu_epi64(void *__p, __mmask8 __u, __m512i __a) { __NPKCEE_SM(__m512i_u, "vpcompressq ") }
__NPKCEE_F __m512i _mm512_mask_expandloadu_epi64(__m512i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m512i_u, "vpexpandq ") }
__NPKCEE_F __m512i _mm512_maskz_expandloadu_epi64(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m512i, "vpexpandq ", __m512i_u) }
__NPKCEE_VL __m256i _mm256_mask_compress_epi64(__m256i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpcompressq ") }
__NPKCEE_VL __m256i _mm256_maskz_compress_epi64(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpcompressq ") }
__NPKCEE_VL __m256i _mm256_mask_expand_epi64(__m256i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpexpandq ") }
__NPKCEE_VL __m256i _mm256_maskz_expand_epi64(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpexpandq ") }
__NPKCEE_VL void _mm256_mask_compressstoreu_epi64(void *__p, __mmask8 __u, __m256i __a) { __NPKCEE_SM(__m256i_u, "vpcompressq ") }
__NPKCEE_VL __m256i _mm256_mask_expandloadu_epi64(__m256i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256i_u, "vpexpandq ") }
__NPKCEE_VL __m256i _mm256_maskz_expandloadu_epi64(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256i, "vpexpandq ", __m256i_u) }
__NPKCEE_VL __m128i _mm_mask_compress_epi64(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpcompressq ") }
__NPKCEE_VL __m128i _mm_maskz_compress_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpcompressq ") }
__NPKCEE_VL __m128i _mm_mask_expand_epi64(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpexpandq ") }
__NPKCEE_VL __m128i _mm_maskz_expand_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpexpandq ") }
__NPKCEE_VL void _mm_mask_compressstoreu_epi64(void *__p, __mmask8 __u, __m128i __a) { __NPKCEE_SM(__m128i_u, "vpcompressq ") }
__NPKCEE_VL __m128i _mm_mask_expandloadu_epi64(__m128i __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128i_u, "vpexpandq ") }
__NPKCEE_VL __m128i _mm_maskz_expandloadu_epi64(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128i, "vpexpandq ", __m128i_u) }
__NPKCEE_F __m512 _mm512_mask_compress_ps(__m512 __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vcompressps ") }
__NPKCEE_F __m512 _mm512_maskz_compress_ps(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512, "vcompressps ") }
__NPKCEE_F __m512 _mm512_mask_expand_ps(__m512 __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vexpandps ") }
__NPKCEE_F __m512 _mm512_maskz_expand_ps(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512, "vexpandps ") }
__NPKCEE_F void _mm512_mask_compressstoreu_ps(void *__p, __mmask16 __u, __m512 __a) { __NPKCEE_SM(__m512_u, "vcompressps ") }
__NPKCEE_F __m512 _mm512_mask_expandloadu_ps(__m512 __w, __mmask16 __u, const void *__p) { __NPKCEE_LM(__m512_u, "vexpandps ") }
__NPKCEE_F __m512 _mm512_maskz_expandloadu_ps(__mmask16 __u, const void *__p) { __NPKCEE_LZ(__m512, "vexpandps ", __m512_u) }
__NPKCEE_VL __m256 _mm256_mask_compress_ps(__m256 __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcompressps ") }
__NPKCEE_VL __m256 _mm256_maskz_compress_ps(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256, "vcompressps ") }
__NPKCEE_VL __m256 _mm256_mask_expand_ps(__m256 __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vexpandps ") }
__NPKCEE_VL __m256 _mm256_maskz_expand_ps(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256, "vexpandps ") }
__NPKCEE_VL void _mm256_mask_compressstoreu_ps(void *__p, __mmask8 __u, __m256 __a) { __NPKCEE_SM(__m256_u, "vcompressps ") }
__NPKCEE_VL __m256 _mm256_mask_expandloadu_ps(__m256 __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256_u, "vexpandps ") }
__NPKCEE_VL __m256 _mm256_maskz_expandloadu_ps(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256, "vexpandps ", __m256_u) }
__NPKCEE_VL __m128 _mm_mask_compress_ps(__m128 __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcompressps ") }
__NPKCEE_VL __m128 _mm_maskz_compress_ps(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128, "vcompressps ") }
__NPKCEE_VL __m128 _mm_mask_expand_ps(__m128 __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vexpandps ") }
__NPKCEE_VL __m128 _mm_maskz_expand_ps(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128, "vexpandps ") }
__NPKCEE_VL void _mm_mask_compressstoreu_ps(void *__p, __mmask8 __u, __m128 __a) { __NPKCEE_SM(__m128_u, "vcompressps ") }
__NPKCEE_VL __m128 _mm_mask_expandloadu_ps(__m128 __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128_u, "vexpandps ") }
__NPKCEE_VL __m128 _mm_maskz_expandloadu_ps(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128, "vexpandps ", __m128_u) }
__NPKCEE_F __m512d _mm512_mask_compress_pd(__m512d __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcompresspd ") }
__NPKCEE_F __m512d _mm512_maskz_compress_pd(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m512d, "vcompresspd ") }
__NPKCEE_F __m512d _mm512_mask_expand_pd(__m512d __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vexpandpd ") }
__NPKCEE_F __m512d _mm512_maskz_expand_pd(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m512d, "vexpandpd ") }
__NPKCEE_F void _mm512_mask_compressstoreu_pd(void *__p, __mmask8 __u, __m512d __a) { __NPKCEE_SM(__m512d_u, "vcompresspd ") }
__NPKCEE_F __m512d _mm512_mask_expandloadu_pd(__m512d __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m512d_u, "vexpandpd ") }
__NPKCEE_F __m512d _mm512_maskz_expandloadu_pd(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m512d, "vexpandpd ", __m512d_u) }
__NPKCEE_VL __m256d _mm256_mask_compress_pd(__m256d __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcompresspd ") }
__NPKCEE_VL __m256d _mm256_maskz_compress_pd(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m256d, "vcompresspd ") }
__NPKCEE_VL __m256d _mm256_mask_expand_pd(__m256d __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vexpandpd ") }
__NPKCEE_VL __m256d _mm256_maskz_expand_pd(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m256d, "vexpandpd ") }
__NPKCEE_VL void _mm256_mask_compressstoreu_pd(void *__p, __mmask8 __u, __m256d __a) { __NPKCEE_SM(__m256d_u, "vcompresspd ") }
__NPKCEE_VL __m256d _mm256_mask_expandloadu_pd(__m256d __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m256d_u, "vexpandpd ") }
__NPKCEE_VL __m256d _mm256_maskz_expandloadu_pd(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m256d, "vexpandpd ", __m256d_u) }
__NPKCEE_VL __m128d _mm_mask_compress_pd(__m128d __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcompresspd ") }
__NPKCEE_VL __m128d _mm_maskz_compress_pd(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128d, "vcompresspd ") }
__NPKCEE_VL __m128d _mm_mask_expand_pd(__m128d __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vexpandpd ") }
__NPKCEE_VL __m128d _mm_maskz_expand_pd(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128d, "vexpandpd ") }
__NPKCEE_VL void _mm_mask_compressstoreu_pd(void *__p, __mmask8 __u, __m128d __a) { __NPKCEE_SM(__m128d_u, "vcompresspd ") }
__NPKCEE_VL __m128d _mm_mask_expandloadu_pd(__m128d __w, __mmask8 __u, const void *__p) { __NPKCEE_LM(__m128d_u, "vexpandpd ") }
__NPKCEE_VL __m128d _mm_maskz_expandloadu_pd(__mmask8 __u, const void *__p) { __NPKCEE_LZ(__m128d, "vexpandpd ", __m128d_u) }
// What the numbers in __i say, __n bytes for each, from __p on. The mask is empty after it.
#define __NPKCEE_GATHER512(__t, __name, __w, __u, __i, __p, __n) (__extension__({ __t __r = __w; unsigned short __k = __u; \
    __asm__(__name " (%2,%3,%c4), %0%{%1%}" : "+&v"(__r), "+&Yk"(__k) : "r"((const void *)__p), "v"(__i), "i"(__n) : "memory"); __r; }))
#define __NPKCEE_SCATTER(__name, __u, __p, __i, __a, __n) (__extension__({ unsigned short __k = __u; \
    __asm__ __volatile__(__name " %3, (%1,%2,%c4)%{%0%}" : "+&Yk"(__k) : "r"((void *)__p), "v"(__i), "v"(__a), "i"(__n) : "memory"); (void)0; }))
#define _mm512_i32gather_epi32(__i, __p, __n) __NPKCEE_GATHER512(__m512i, "vpgatherdd", (__m512i){ 0 }, (__mmask16)-1, (__m512i)(__i), (__p), (__n))
#define _mm512_mask_i32gather_epi32(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m512i, "vpgatherdd", (__m512i)(__w), (__mmask16)(__u), (__m512i)(__i), (__p), (__n))
#define _mm512_i32scatter_epi32(__p, __i, __a, __n) __NPKCEE_SCATTER("vpscatterdd", (__mmask16)-1, (__p), (__m512i)(__i), (__m512i)(__a), (__n))
#define _mm512_mask_i32scatter_epi32(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vpscatterdd", (__mmask16)(__u), (__p), (__m512i)(__i), (__m512i)(__a), (__n))
#define _mm256_mmask_i32gather_epi32(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m256i, "vpgatherdd", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__i), (__p), (__n))
#define _mm256_i32scatter_epi32(__p, __i, __a, __n) __NPKCEE_SCATTER("vpscatterdd", (__mmask8)-1, (__p), (__m256i)(__i), (__m256i)(__a), (__n))
#define _mm256_mask_i32scatter_epi32(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vpscatterdd", (__mmask8)(__u), (__p), (__m256i)(__i), (__m256i)(__a), (__n))
#define _mm_mmask_i32gather_epi32(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m128i, "vpgatherdd", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__i), (__p), (__n))
#define _mm_i32scatter_epi32(__p, __i, __a, __n) __NPKCEE_SCATTER("vpscatterdd", (__mmask8)-1, (__p), (__m128i)(__i), (__m128i)(__a), (__n))
#define _mm_mask_i32scatter_epi32(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vpscatterdd", (__mmask8)(__u), (__p), (__m128i)(__i), (__m128i)(__a), (__n))
#define _mm512_i32gather_epi64(__i, __p, __n) __NPKCEE_GATHER512(__m512i, "vpgatherdq", (__m512i){ 0 }, (__mmask8)-1, (__m256i)(__i), (__p), (__n))
#define _mm512_mask_i32gather_epi64(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m512i, "vpgatherdq", (__m512i)(__w), (__mmask8)(__u), (__m256i)(__i), (__p), (__n))
#define _mm512_i32scatter_epi64(__p, __i, __a, __n) __NPKCEE_SCATTER("vpscatterdq", (__mmask8)-1, (__p), (__m256i)(__i), (__m512i)(__a), (__n))
#define _mm512_mask_i32scatter_epi64(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vpscatterdq", (__mmask8)(__u), (__p), (__m256i)(__i), (__m512i)(__a), (__n))
#define _mm256_mmask_i32gather_epi64(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m256i, "vpgatherdq", (__m256i)(__w), (__mmask8)(__u), (__m128i)(__i), (__p), (__n))
#define _mm256_i32scatter_epi64(__p, __i, __a, __n) __NPKCEE_SCATTER("vpscatterdq", (__mmask8)-1, (__p), (__m128i)(__i), (__m256i)(__a), (__n))
#define _mm256_mask_i32scatter_epi64(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vpscatterdq", (__mmask8)(__u), (__p), (__m128i)(__i), (__m256i)(__a), (__n))
#define _mm_mmask_i32gather_epi64(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m128i, "vpgatherdq", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__i), (__p), (__n))
#define _mm_i32scatter_epi64(__p, __i, __a, __n) __NPKCEE_SCATTER("vpscatterdq", (__mmask8)-1, (__p), (__m128i)(__i), (__m128i)(__a), (__n))
#define _mm_mask_i32scatter_epi64(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vpscatterdq", (__mmask8)(__u), (__p), (__m128i)(__i), (__m128i)(__a), (__n))
#define _mm512_i32gather_ps(__i, __p, __n) __NPKCEE_GATHER512(__m512, "vgatherdps", (__m512){ 0 }, (__mmask16)-1, (__m512i)(__i), (__p), (__n))
#define _mm512_mask_i32gather_ps(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m512, "vgatherdps", (__m512)(__w), (__mmask16)(__u), (__m512i)(__i), (__p), (__n))
#define _mm512_i32scatter_ps(__p, __i, __a, __n) __NPKCEE_SCATTER("vscatterdps", (__mmask16)-1, (__p), (__m512i)(__i), (__m512)(__a), (__n))
#define _mm512_mask_i32scatter_ps(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vscatterdps", (__mmask16)(__u), (__p), (__m512i)(__i), (__m512)(__a), (__n))
#define _mm256_mmask_i32gather_ps(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m256, "vgatherdps", (__m256)(__w), (__mmask8)(__u), (__m256i)(__i), (__p), (__n))
#define _mm256_i32scatter_ps(__p, __i, __a, __n) __NPKCEE_SCATTER("vscatterdps", (__mmask8)-1, (__p), (__m256i)(__i), (__m256)(__a), (__n))
#define _mm256_mask_i32scatter_ps(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vscatterdps", (__mmask8)(__u), (__p), (__m256i)(__i), (__m256)(__a), (__n))
#define _mm_mmask_i32gather_ps(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m128, "vgatherdps", (__m128)(__w), (__mmask8)(__u), (__m128i)(__i), (__p), (__n))
#define _mm_i32scatter_ps(__p, __i, __a, __n) __NPKCEE_SCATTER("vscatterdps", (__mmask8)-1, (__p), (__m128i)(__i), (__m128)(__a), (__n))
#define _mm_mask_i32scatter_ps(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vscatterdps", (__mmask8)(__u), (__p), (__m128i)(__i), (__m128)(__a), (__n))
#define _mm512_i32gather_pd(__i, __p, __n) __NPKCEE_GATHER512(__m512d, "vgatherdpd", (__m512d){ 0 }, (__mmask8)-1, (__m256i)(__i), (__p), (__n))
#define _mm512_mask_i32gather_pd(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m512d, "vgatherdpd", (__m512d)(__w), (__mmask8)(__u), (__m256i)(__i), (__p), (__n))
#define _mm512_i32scatter_pd(__p, __i, __a, __n) __NPKCEE_SCATTER("vscatterdpd", (__mmask8)-1, (__p), (__m256i)(__i), (__m512d)(__a), (__n))
#define _mm512_mask_i32scatter_pd(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vscatterdpd", (__mmask8)(__u), (__p), (__m256i)(__i), (__m512d)(__a), (__n))
#define _mm256_mmask_i32gather_pd(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m256d, "vgatherdpd", (__m256d)(__w), (__mmask8)(__u), (__m128i)(__i), (__p), (__n))
#define _mm256_i32scatter_pd(__p, __i, __a, __n) __NPKCEE_SCATTER("vscatterdpd", (__mmask8)-1, (__p), (__m128i)(__i), (__m256d)(__a), (__n))
#define _mm256_mask_i32scatter_pd(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vscatterdpd", (__mmask8)(__u), (__p), (__m128i)(__i), (__m256d)(__a), (__n))
#define _mm_mmask_i32gather_pd(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m128d, "vgatherdpd", (__m128d)(__w), (__mmask8)(__u), (__m128i)(__i), (__p), (__n))
#define _mm_i32scatter_pd(__p, __i, __a, __n) __NPKCEE_SCATTER("vscatterdpd", (__mmask8)-1, (__p), (__m128i)(__i), (__m128d)(__a), (__n))
#define _mm_mask_i32scatter_pd(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vscatterdpd", (__mmask8)(__u), (__p), (__m128i)(__i), (__m128d)(__a), (__n))
#define _mm512_i64gather_epi32(__i, __p, __n) __NPKCEE_GATHER512(__m256i, "vpgatherqd", (__m256i){ 0 }, (__mmask8)-1, (__m512i)(__i), (__p), (__n))
#define _mm512_mask_i64gather_epi32(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m256i, "vpgatherqd", (__m256i)(__w), (__mmask8)(__u), (__m512i)(__i), (__p), (__n))
#define _mm512_i64scatter_epi32(__p, __i, __a, __n) __NPKCEE_SCATTER("vpscatterqd", (__mmask8)-1, (__p), (__m512i)(__i), (__m256i)(__a), (__n))
#define _mm512_mask_i64scatter_epi32(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vpscatterqd", (__mmask8)(__u), (__p), (__m512i)(__i), (__m256i)(__a), (__n))
#define _mm256_mmask_i64gather_epi32(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m128i, "vpgatherqd", (__m128i)(__w), (__mmask8)(__u), (__m256i)(__i), (__p), (__n))
#define _mm256_i64scatter_epi32(__p, __i, __a, __n) __NPKCEE_SCATTER("vpscatterqd", (__mmask8)-1, (__p), (__m256i)(__i), (__m128i)(__a), (__n))
#define _mm256_mask_i64scatter_epi32(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vpscatterqd", (__mmask8)(__u), (__p), (__m256i)(__i), (__m128i)(__a), (__n))
#define _mm_mmask_i64gather_epi32(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m128i, "vpgatherqd", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__i), (__p), (__n))
#define _mm_i64scatter_epi32(__p, __i, __a, __n) __NPKCEE_SCATTER("vpscatterqd", (__mmask8)-1, (__p), (__m128i)(__i), (__m128i)(__a), (__n))
#define _mm_mask_i64scatter_epi32(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vpscatterqd", (__mmask8)(__u), (__p), (__m128i)(__i), (__m128i)(__a), (__n))
#define _mm512_i64gather_epi64(__i, __p, __n) __NPKCEE_GATHER512(__m512i, "vpgatherqq", (__m512i){ 0 }, (__mmask8)-1, (__m512i)(__i), (__p), (__n))
#define _mm512_mask_i64gather_epi64(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m512i, "vpgatherqq", (__m512i)(__w), (__mmask8)(__u), (__m512i)(__i), (__p), (__n))
#define _mm512_i64scatter_epi64(__p, __i, __a, __n) __NPKCEE_SCATTER("vpscatterqq", (__mmask8)-1, (__p), (__m512i)(__i), (__m512i)(__a), (__n))
#define _mm512_mask_i64scatter_epi64(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vpscatterqq", (__mmask8)(__u), (__p), (__m512i)(__i), (__m512i)(__a), (__n))
#define _mm256_mmask_i64gather_epi64(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m256i, "vpgatherqq", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__i), (__p), (__n))
#define _mm256_i64scatter_epi64(__p, __i, __a, __n) __NPKCEE_SCATTER("vpscatterqq", (__mmask8)-1, (__p), (__m256i)(__i), (__m256i)(__a), (__n))
#define _mm256_mask_i64scatter_epi64(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vpscatterqq", (__mmask8)(__u), (__p), (__m256i)(__i), (__m256i)(__a), (__n))
#define _mm_mmask_i64gather_epi64(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m128i, "vpgatherqq", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__i), (__p), (__n))
#define _mm_i64scatter_epi64(__p, __i, __a, __n) __NPKCEE_SCATTER("vpscatterqq", (__mmask8)-1, (__p), (__m128i)(__i), (__m128i)(__a), (__n))
#define _mm_mask_i64scatter_epi64(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vpscatterqq", (__mmask8)(__u), (__p), (__m128i)(__i), (__m128i)(__a), (__n))
#define _mm512_i64gather_ps(__i, __p, __n) __NPKCEE_GATHER512(__m256, "vgatherqps", (__m256){ 0 }, (__mmask8)-1, (__m512i)(__i), (__p), (__n))
#define _mm512_mask_i64gather_ps(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m256, "vgatherqps", (__m256)(__w), (__mmask8)(__u), (__m512i)(__i), (__p), (__n))
#define _mm512_i64scatter_ps(__p, __i, __a, __n) __NPKCEE_SCATTER("vscatterqps", (__mmask8)-1, (__p), (__m512i)(__i), (__m256)(__a), (__n))
#define _mm512_mask_i64scatter_ps(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vscatterqps", (__mmask8)(__u), (__p), (__m512i)(__i), (__m256)(__a), (__n))
#define _mm256_mmask_i64gather_ps(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m128, "vgatherqps", (__m128)(__w), (__mmask8)(__u), (__m256i)(__i), (__p), (__n))
#define _mm256_i64scatter_ps(__p, __i, __a, __n) __NPKCEE_SCATTER("vscatterqps", (__mmask8)-1, (__p), (__m256i)(__i), (__m128)(__a), (__n))
#define _mm256_mask_i64scatter_ps(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vscatterqps", (__mmask8)(__u), (__p), (__m256i)(__i), (__m128)(__a), (__n))
#define _mm_mmask_i64gather_ps(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m128, "vgatherqps", (__m128)(__w), (__mmask8)(__u), (__m128i)(__i), (__p), (__n))
#define _mm_i64scatter_ps(__p, __i, __a, __n) __NPKCEE_SCATTER("vscatterqps", (__mmask8)-1, (__p), (__m128i)(__i), (__m128)(__a), (__n))
#define _mm_mask_i64scatter_ps(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vscatterqps", (__mmask8)(__u), (__p), (__m128i)(__i), (__m128)(__a), (__n))
#define _mm512_i64gather_pd(__i, __p, __n) __NPKCEE_GATHER512(__m512d, "vgatherqpd", (__m512d){ 0 }, (__mmask8)-1, (__m512i)(__i), (__p), (__n))
#define _mm512_mask_i64gather_pd(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m512d, "vgatherqpd", (__m512d)(__w), (__mmask8)(__u), (__m512i)(__i), (__p), (__n))
#define _mm512_i64scatter_pd(__p, __i, __a, __n) __NPKCEE_SCATTER("vscatterqpd", (__mmask8)-1, (__p), (__m512i)(__i), (__m512d)(__a), (__n))
#define _mm512_mask_i64scatter_pd(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vscatterqpd", (__mmask8)(__u), (__p), (__m512i)(__i), (__m512d)(__a), (__n))
#define _mm256_mmask_i64gather_pd(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m256d, "vgatherqpd", (__m256d)(__w), (__mmask8)(__u), (__m256i)(__i), (__p), (__n))
#define _mm256_i64scatter_pd(__p, __i, __a, __n) __NPKCEE_SCATTER("vscatterqpd", (__mmask8)-1, (__p), (__m256i)(__i), (__m256d)(__a), (__n))
#define _mm256_mask_i64scatter_pd(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vscatterqpd", (__mmask8)(__u), (__p), (__m256i)(__i), (__m256d)(__a), (__n))
#define _mm_mmask_i64gather_pd(__w, __u, __i, __p, __n) __NPKCEE_GATHER512(__m128d, "vgatherqpd", (__m128d)(__w), (__mmask8)(__u), (__m128i)(__i), (__p), (__n))
#define _mm_i64scatter_pd(__p, __i, __a, __n) __NPKCEE_SCATTER("vscatterqpd", (__mmask8)-1, (__p), (__m128i)(__i), (__m128d)(__a), (__n))
#define _mm_mask_i64scatter_pd(__p, __u, __i, __a, __n) __NPKCEE_SCATTER("vscatterqpd", (__mmask8)(__u), (__p), (__m128i)(__i), (__m128d)(__a), (__n))

// --- what a mask picks --------------------------------------------------------------------------------------------
__NPKCEE_F __m512 _mm512_mask_mov_ps(__m512 __w, __mmask16 __u, __m512 __a) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)__a, (__v16sf)__w); }
__NPKCEE_F __m512 _mm512_maskz_mov_ps(__mmask16 __u, __m512 __a) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)__a, (__v16sf){ 0 }); }
__NPKCEE_F __m512 _mm512_mask_blend_ps(__mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)__b, (__v16sf)__a); }
__NPKCEE_VL __m256 _mm256_mask_mov_ps(__m256 __w, __mmask8 __u, __m256 __a) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)__a, (__v8sf)__w); }
__NPKCEE_VL __m256 _mm256_maskz_mov_ps(__mmask8 __u, __m256 __a) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)__a, (__v8sf){ 0 }); }
__NPKCEE_VL __m256 _mm256_mask_blend_ps(__mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)__b, (__v8sf)__a); }
__NPKCEE_VL __m128 _mm_mask_mov_ps(__m128 __w, __mmask8 __u, __m128 __a) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)__a, (__v4sf)__w); }
__NPKCEE_VL __m128 _mm_maskz_mov_ps(__mmask8 __u, __m128 __a) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)__a, (__v4sf){ 0 }); }
__NPKCEE_VL __m128 _mm_mask_blend_ps(__mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)__b, (__v4sf)__a); }
__NPKCEE_F __m512d _mm512_mask_mov_pd(__m512d __w, __mmask8 __u, __m512d __a) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)__a, (__v8df)__w); }
__NPKCEE_F __m512d _mm512_maskz_mov_pd(__mmask8 __u, __m512d __a) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)__a, (__v8df){ 0 }); }
__NPKCEE_F __m512d _mm512_mask_blend_pd(__mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)__b, (__v8df)__a); }
__NPKCEE_VL __m256d _mm256_mask_mov_pd(__m256d __w, __mmask8 __u, __m256d __a) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)__a, (__v4df)__w); }
__NPKCEE_VL __m256d _mm256_maskz_mov_pd(__mmask8 __u, __m256d __a) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)__a, (__v4df){ 0 }); }
__NPKCEE_VL __m256d _mm256_mask_blend_pd(__mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)__b, (__v4df)__a); }
__NPKCEE_VL __m128d _mm_mask_mov_pd(__m128d __w, __mmask8 __u, __m128d __a) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)__a, (__v2df)__w); }
__NPKCEE_VL __m128d _mm_maskz_mov_pd(__mmask8 __u, __m128d __a) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)__a, (__v2df){ 0 }); }
__NPKCEE_VL __m128d _mm_mask_blend_pd(__mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)__b, (__v2df)__a); }
__NPKCEE_F __m512i _mm512_mask_mov_epi32(__m512i __w, __mmask16 __u, __m512i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)__a, (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_mov_epi32(__mmask16 __u, __m512i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)__a, (__v16si){ 0 }); }
__NPKCEE_F __m512i _mm512_mask_blend_epi32(__mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)__b, (__v16si)__a); }
__NPKCEE_VL __m256i _mm256_mask_mov_epi32(__m256i __w, __mmask8 __u, __m256i __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)__a, (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_mov_epi32(__mmask8 __u, __m256i __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)__a, (__v8si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_blend_epi32(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)__b, (__v8si)__a); }
__NPKCEE_VL __m128i _mm_mask_mov_epi32(__m128i __w, __mmask8 __u, __m128i __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)__a, (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_mov_epi32(__mmask8 __u, __m128i __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)__a, (__v4si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_blend_epi32(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)__b, (__v4si)__a); }
__NPKCEE_F __m512i _mm512_mask_mov_epi64(__m512i __w, __mmask8 __u, __m512i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)__a, (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_mov_epi64(__mmask8 __u, __m512i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)__a, (__v8di){ 0 }); }
__NPKCEE_F __m512i _mm512_mask_blend_epi64(__mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)__b, (__v8di)__a); }
__NPKCEE_VL __m256i _mm256_mask_mov_epi64(__m256i __w, __mmask8 __u, __m256i __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)__a, (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_mov_epi64(__mmask8 __u, __m256i __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)__a, (__v4di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_blend_epi64(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)__b, (__v4di)__a); }
__NPKCEE_VL __m128i _mm_mask_mov_epi64(__m128i __w, __mmask8 __u, __m128i __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)__a, (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_mov_epi64(__mmask8 __u, __m128i __a) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)__a, (__v2di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_blend_epi64(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)__b, (__v2di)__a); }

// --- arithmetic with floating-point numbers -----------------------------------------------------------------------
__NPKCEE_F __m512 _mm512_add_ps(__m512 __a, __m512 __b) { return __a + __b; }
__NPKCEE_F __m512 _mm512_mask_add_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_add_ps(__a, __b), (__v16sf)__w); }
__NPKCEE_F __m512 _mm512_maskz_add_ps(__mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_add_ps(__a, __b), (__v16sf){ 0 }); }
__NPKCEE_VL __m256 _mm256_mask_add_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_add_ps(__a, __b), (__v8sf)__w); }
__NPKCEE_VL __m256 _mm256_maskz_add_ps(__mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_add_ps(__a, __b), (__v8sf){ 0 }); }
__NPKCEE_VL __m128 _mm_mask_add_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_add_ps(__a, __b), (__v4sf)__w); }
__NPKCEE_VL __m128 _mm_maskz_add_ps(__mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_add_ps(__a, __b), (__v4sf){ 0 }); }
#define _mm512_add_round_ps(__a, __b, __n) __NPKCEE_2N(__m512, "vaddps %R[n]", (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_mask_add_round_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512, "vaddps %R[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_maskz_add_round_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m512, "vaddps %R[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
__NPKCEE_F __m512 _mm512_sub_ps(__m512 __a, __m512 __b) { return __a - __b; }
__NPKCEE_F __m512 _mm512_mask_sub_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_sub_ps(__a, __b), (__v16sf)__w); }
__NPKCEE_F __m512 _mm512_maskz_sub_ps(__mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_sub_ps(__a, __b), (__v16sf){ 0 }); }
__NPKCEE_VL __m256 _mm256_mask_sub_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_sub_ps(__a, __b), (__v8sf)__w); }
__NPKCEE_VL __m256 _mm256_maskz_sub_ps(__mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_sub_ps(__a, __b), (__v8sf){ 0 }); }
__NPKCEE_VL __m128 _mm_mask_sub_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_sub_ps(__a, __b), (__v4sf)__w); }
__NPKCEE_VL __m128 _mm_maskz_sub_ps(__mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_sub_ps(__a, __b), (__v4sf){ 0 }); }
#define _mm512_sub_round_ps(__a, __b, __n) __NPKCEE_2N(__m512, "vsubps %R[n]", (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_mask_sub_round_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512, "vsubps %R[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_maskz_sub_round_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m512, "vsubps %R[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
__NPKCEE_F __m512 _mm512_mul_ps(__m512 __a, __m512 __b) { return __a * __b; }
__NPKCEE_F __m512 _mm512_mask_mul_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_mul_ps(__a, __b), (__v16sf)__w); }
__NPKCEE_F __m512 _mm512_maskz_mul_ps(__mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_mul_ps(__a, __b), (__v16sf){ 0 }); }
__NPKCEE_VL __m256 _mm256_mask_mul_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_mul_ps(__a, __b), (__v8sf)__w); }
__NPKCEE_VL __m256 _mm256_maskz_mul_ps(__mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_mul_ps(__a, __b), (__v8sf){ 0 }); }
__NPKCEE_VL __m128 _mm_mask_mul_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_mul_ps(__a, __b), (__v4sf)__w); }
__NPKCEE_VL __m128 _mm_maskz_mul_ps(__mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_mul_ps(__a, __b), (__v4sf){ 0 }); }
#define _mm512_mul_round_ps(__a, __b, __n) __NPKCEE_2N(__m512, "vmulps %R[n]", (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_mask_mul_round_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512, "vmulps %R[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_maskz_mul_round_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m512, "vmulps %R[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
__NPKCEE_F __m512 _mm512_div_ps(__m512 __a, __m512 __b) { return __a / __b; }
__NPKCEE_F __m512 _mm512_mask_div_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_div_ps(__a, __b), (__v16sf)__w); }
__NPKCEE_F __m512 _mm512_maskz_div_ps(__mmask16 __u, __m512 __a, __m512 __b) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_div_ps(__a, __b), (__v16sf){ 0 }); }
__NPKCEE_VL __m256 _mm256_mask_div_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_div_ps(__a, __b), (__v8sf)__w); }
__NPKCEE_VL __m256 _mm256_maskz_div_ps(__mmask8 __u, __m256 __a, __m256 __b) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_div_ps(__a, __b), (__v8sf){ 0 }); }
__NPKCEE_VL __m128 _mm_mask_div_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_div_ps(__a, __b), (__v4sf)__w); }
__NPKCEE_VL __m128 _mm_maskz_div_ps(__mmask8 __u, __m128 __a, __m128 __b) { return (__m128)__builtin_npkcee_pick(__u, (__v4sf)_mm_div_ps(__a, __b), (__v4sf){ 0 }); }
#define _mm512_div_round_ps(__a, __b, __n) __NPKCEE_2N(__m512, "vdivps %R[n]", (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_mask_div_round_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512, "vdivps %R[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_maskz_div_round_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m512, "vdivps %R[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
__NPKCEE_F __m512 _mm512_max_ps(__m512 __a, __m512 __b) { __NPKCEE_2(__m512, "vmaxps ") }
__NPKCEE_F __m512 _mm512_mask_max_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_2M("vmaxps ") }
__NPKCEE_F __m512 _mm512_maskz_max_ps(__mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_2Z(__m512, "vmaxps ") }
__NPKCEE_VL __m256 _mm256_mask_max_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256 __b) { __NPKCEE_2M("vmaxps ") }
__NPKCEE_VL __m256 _mm256_maskz_max_ps(__mmask8 __u, __m256 __a, __m256 __b) { __NPKCEE_2Z(__m256, "vmaxps ") }
__NPKCEE_VL __m128 _mm_mask_max_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vmaxps ") }
__NPKCEE_VL __m128 _mm_maskz_max_ps(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vmaxps ") }
#define _mm512_max_round_ps(__a, __b, __n) __NPKCEE_2N(__m512, "vmaxps %r[n]", (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_mask_max_round_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512, "vmaxps %r[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_maskz_max_round_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m512, "vmaxps %r[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
__NPKCEE_F __m512 _mm512_min_ps(__m512 __a, __m512 __b) { __NPKCEE_2(__m512, "vminps ") }
__NPKCEE_F __m512 _mm512_mask_min_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_2M("vminps ") }
__NPKCEE_F __m512 _mm512_maskz_min_ps(__mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_2Z(__m512, "vminps ") }
__NPKCEE_VL __m256 _mm256_mask_min_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256 __b) { __NPKCEE_2M("vminps ") }
__NPKCEE_VL __m256 _mm256_maskz_min_ps(__mmask8 __u, __m256 __a, __m256 __b) { __NPKCEE_2Z(__m256, "vminps ") }
__NPKCEE_VL __m128 _mm_mask_min_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vminps ") }
__NPKCEE_VL __m128 _mm_maskz_min_ps(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vminps ") }
#define _mm512_min_round_ps(__a, __b, __n) __NPKCEE_2N(__m512, "vminps %r[n]", (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_mask_min_round_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512, "vminps %r[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_maskz_min_round_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m512, "vminps %r[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
__NPKCEE_F __m512 _mm512_sqrt_ps(__m512 __a) { __NPKCEE_1(__m512, "vsqrtps ") }
__NPKCEE_F __m512 _mm512_mask_sqrt_ps(__m512 __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vsqrtps ") }
__NPKCEE_F __m512 _mm512_maskz_sqrt_ps(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512, "vsqrtps ") }
__NPKCEE_VL __m256 _mm256_mask_sqrt_ps(__m256 __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vsqrtps ") }
__NPKCEE_VL __m256 _mm256_maskz_sqrt_ps(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256, "vsqrtps ") }
__NPKCEE_VL __m128 _mm_mask_sqrt_ps(__m128 __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vsqrtps ") }
__NPKCEE_VL __m128 _mm_maskz_sqrt_ps(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128, "vsqrtps ") }
#define _mm512_sqrt_round_ps(__a, __n) __NPKCEE_1N(__m512, "vsqrtps %R[n]", (__m512)(__a), (__n))
#define _mm512_mask_sqrt_round_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m512, "vsqrtps %R[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_sqrt_round_ps(__u, __a, __n) __NPKCEE_1NZ(__m512, "vsqrtps %R[n]", (__mmask16)(__u), (__m512)(__a), (__n))
__NPKCEE_F __m512 _mm512_scalef_ps(__m512 __a, __m512 __b) { __NPKCEE_2(__m512, "vscalefps ") }
__NPKCEE_F __m512 _mm512_mask_scalef_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_2M("vscalefps ") }
__NPKCEE_F __m512 _mm512_maskz_scalef_ps(__mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_2Z(__m512, "vscalefps ") }
__NPKCEE_VL __m256 _mm256_scalef_ps(__m256 __a, __m256 __b) { __NPKCEE_2(__m256, "vscalefps ") }
__NPKCEE_VL __m256 _mm256_mask_scalef_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256 __b) { __NPKCEE_2M("vscalefps ") }
__NPKCEE_VL __m256 _mm256_maskz_scalef_ps(__mmask8 __u, __m256 __a, __m256 __b) { __NPKCEE_2Z(__m256, "vscalefps ") }
__NPKCEE_VL __m128 _mm_scalef_ps(__m128 __a, __m128 __b) { __NPKCEE_2(__m128, "vscalefps ") }
__NPKCEE_VL __m128 _mm_mask_scalef_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vscalefps ") }
__NPKCEE_VL __m128 _mm_maskz_scalef_ps(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vscalefps ") }
#define _mm512_scalef_round_ps(__a, __b, __n) __NPKCEE_2N(__m512, "vscalefps %R[n]", (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_mask_scalef_round_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512, "vscalefps %R[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_maskz_scalef_round_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m512, "vscalefps %R[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
__NPKCEE_F __m512 _mm512_getexp_ps(__m512 __a) { __NPKCEE_1(__m512, "vgetexpps ") }
__NPKCEE_F __m512 _mm512_mask_getexp_ps(__m512 __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vgetexpps ") }
__NPKCEE_F __m512 _mm512_maskz_getexp_ps(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512, "vgetexpps ") }
__NPKCEE_VL __m256 _mm256_getexp_ps(__m256 __a) { __NPKCEE_1(__m256, "vgetexpps ") }
__NPKCEE_VL __m256 _mm256_mask_getexp_ps(__m256 __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vgetexpps ") }
__NPKCEE_VL __m256 _mm256_maskz_getexp_ps(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256, "vgetexpps ") }
__NPKCEE_VL __m128 _mm_getexp_ps(__m128 __a) { __NPKCEE_1(__m128, "vgetexpps ") }
__NPKCEE_VL __m128 _mm_mask_getexp_ps(__m128 __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vgetexpps ") }
__NPKCEE_VL __m128 _mm_maskz_getexp_ps(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128, "vgetexpps ") }
#define _mm512_getexp_round_ps(__a, __n) __NPKCEE_1N(__m512, "vgetexpps %r[n]", (__m512)(__a), (__n))
#define _mm512_mask_getexp_round_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m512, "vgetexpps %r[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_getexp_round_ps(__u, __a, __n) __NPKCEE_1NZ(__m512, "vgetexpps %r[n]", (__mmask16)(__u), (__m512)(__a), (__n))
__NPKCEE_F __m512 _mm512_abs_ps(__m512 __a) { return (__m512)((__m512i)__a & 0x7fffffff7fffffffLL); }
__NPKCEE_F __m512 _mm512_mask_abs_ps(__m512 __w, __mmask16 __u, __m512 __a) { return _mm512_mask_mov_ps(__w, __u, _mm512_abs_ps(__a)); }
__NPKCEE_F __m512 _mm512_rcp14_ps(__m512 __a) { __NPKCEE_1(__m512, "vrcp14ps ") }
__NPKCEE_F __m512 _mm512_mask_rcp14_ps(__m512 __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vrcp14ps ") }
__NPKCEE_F __m512 _mm512_maskz_rcp14_ps(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512, "vrcp14ps ") }
__NPKCEE_VL __m256 _mm256_rcp14_ps(__m256 __a) { __NPKCEE_1(__m256, "vrcp14ps ") }
__NPKCEE_VL __m256 _mm256_mask_rcp14_ps(__m256 __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vrcp14ps ") }
__NPKCEE_VL __m256 _mm256_maskz_rcp14_ps(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256, "vrcp14ps ") }
__NPKCEE_VL __m128 _mm_rcp14_ps(__m128 __a) { __NPKCEE_1(__m128, "vrcp14ps ") }
__NPKCEE_VL __m128 _mm_mask_rcp14_ps(__m128 __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vrcp14ps ") }
__NPKCEE_VL __m128 _mm_maskz_rcp14_ps(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128, "vrcp14ps ") }
__NPKCEE_F __m512 _mm512_rsqrt14_ps(__m512 __a) { __NPKCEE_1(__m512, "vrsqrt14ps ") }
__NPKCEE_F __m512 _mm512_mask_rsqrt14_ps(__m512 __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vrsqrt14ps ") }
__NPKCEE_F __m512 _mm512_maskz_rsqrt14_ps(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512, "vrsqrt14ps ") }
__NPKCEE_VL __m256 _mm256_rsqrt14_ps(__m256 __a) { __NPKCEE_1(__m256, "vrsqrt14ps ") }
__NPKCEE_VL __m256 _mm256_mask_rsqrt14_ps(__m256 __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vrsqrt14ps ") }
__NPKCEE_VL __m256 _mm256_maskz_rsqrt14_ps(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256, "vrsqrt14ps ") }
__NPKCEE_VL __m128 _mm_rsqrt14_ps(__m128 __a) { __NPKCEE_1(__m128, "vrsqrt14ps ") }
__NPKCEE_VL __m128 _mm_mask_rsqrt14_ps(__m128 __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vrsqrt14ps ") }
__NPKCEE_VL __m128 _mm_maskz_rsqrt14_ps(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128, "vrsqrt14ps ") }
#define _mm512_roundscale_ps(__a, __n) __NPKCEE_1N(__m512, "vrndscaleps %[n], ", (__m512)(__a), (__n))
#define _mm512_mask_roundscale_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m512, "vrndscaleps %[n], ", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_roundscale_ps(__u, __a, __n) __NPKCEE_1NZ(__m512, "vrndscaleps %[n], ", (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm256_roundscale_ps(__a, __n) __NPKCEE_1N(__m256, "vrndscaleps %[n], ", (__m256)(__a), (__n))
#define _mm256_mask_roundscale_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m256, "vrndscaleps %[n], ", (__m256)(__w), (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm256_maskz_roundscale_ps(__u, __a, __n) __NPKCEE_1NZ(__m256, "vrndscaleps %[n], ", (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm_roundscale_ps(__a, __n) __NPKCEE_1N(__m128, "vrndscaleps %[n], ", (__m128)(__a), (__n))
#define _mm_mask_roundscale_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m128, "vrndscaleps %[n], ", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__n))
#define _mm_maskz_roundscale_ps(__u, __a, __n) __NPKCEE_1NZ(__m128, "vrndscaleps %[n], ", (__mmask8)(__u), (__m128)(__a), (__n))
#define _mm512_roundscale_round_ps(__a, __m, __n) __NPKCEE_1NN(__m512, "vrndscaleps %[i], %r[n]", (__m512)(__a), (__m), (__n))
#define _mm512_mask_roundscale_round_ps(__w, __u, __a, __m, __n) __NPKCEE_1NNM(__m512, "vrndscaleps %[i], %r[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m), (__n))
#define _mm512_maskz_roundscale_round_ps(__u, __a, __m, __n) __NPKCEE_1NNZ(__m512, "vrndscaleps %[i], %r[n]", (__mmask16)(__u), (__m512)(__a), (__m), (__n))
#define _mm512_floor_ps(__a) _mm512_roundscale_ps((__a), _MM_FROUND_TO_NEG_INF)
#define _mm512_mask_floor_ps(__w, __u, __a) _mm512_mask_roundscale_ps((__w), (__u), (__a), _MM_FROUND_TO_NEG_INF)
#define _mm512_ceil_ps(__a) _mm512_roundscale_ps((__a), _MM_FROUND_TO_POS_INF)
#define _mm512_mask_ceil_ps(__w, __u, __a) _mm512_mask_roundscale_ps((__w), (__u), (__a), _MM_FROUND_TO_POS_INF)
#define _mm512_getmant_ps(__a, __m, __s) __NPKCEE_1N(__m512, "vgetmantps %[n], ", (__m512)(__a), ((__s) << 2 | (__m)))
#define _mm512_mask_getmant_ps(__w, __u, __a, __m, __s) __NPKCEE_1NM(__m512, "vgetmantps %[n], ", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), ((__s) << 2 | (__m)))
#define _mm512_maskz_getmant_ps(__u, __a, __m, __s) __NPKCEE_1NZ(__m512, "vgetmantps %[n], ", (__mmask16)(__u), (__m512)(__a), ((__s) << 2 | (__m)))
#define _mm512_getmant_round_ps(__a, __m, __s, __n) __NPKCEE_1NN(__m512, "vgetmantps %[i], %r[n]", (__m512)(__a), ((__s) << 2 | (__m)), (__n))
#define _mm512_mask_getmant_round_ps(__w, __u, __a, __m, __s, __n) __NPKCEE_1NNM(__m512, "vgetmantps %[i], %r[n]", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), ((__s) << 2 | (__m)), (__n))
#define _mm512_maskz_getmant_round_ps(__u, __a, __m, __s, __n) __NPKCEE_1NNZ(__m512, "vgetmantps %[i], %r[n]", (__mmask16)(__u), (__m512)(__a), ((__s) << 2 | (__m)), (__n))
#define _mm256_getmant_ps(__a, __m, __s) __NPKCEE_1N(__m256, "vgetmantps %[n], ", (__m256)(__a), ((__s) << 2 | (__m)))
#define _mm256_mask_getmant_ps(__w, __u, __a, __m, __s) __NPKCEE_1NM(__m256, "vgetmantps %[n], ", (__m256)(__w), (__mmask8)(__u), (__m256)(__a), ((__s) << 2 | (__m)))
#define _mm256_maskz_getmant_ps(__u, __a, __m, __s) __NPKCEE_1NZ(__m256, "vgetmantps %[n], ", (__mmask8)(__u), (__m256)(__a), ((__s) << 2 | (__m)))
#define _mm_getmant_ps(__a, __m, __s) __NPKCEE_1N(__m128, "vgetmantps %[n], ", (__m128)(__a), ((__s) << 2 | (__m)))
#define _mm_mask_getmant_ps(__w, __u, __a, __m, __s) __NPKCEE_1NM(__m128, "vgetmantps %[n], ", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), ((__s) << 2 | (__m)))
#define _mm_maskz_getmant_ps(__u, __a, __m, __s) __NPKCEE_1NZ(__m128, "vgetmantps %[n], ", (__mmask8)(__u), (__m128)(__a), ((__s) << 2 | (__m)))
#define _mm512_fixupimm_ps(__a, __b, __c, __n) __NPKCEE_DN(__m512, "vfixupimmps %[n], ", (__m512)(__a), (__m512)(__b), (__m512i)(__c), (__n))
#define _mm512_mask_fixupimm_ps(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512, "vfixupimmps %[n], ", (__m512)(__a), (__mmask16)(__u), (__m512)(__b), (__m512i)(__c), (__n))
#define _mm512_maskz_fixupimm_ps(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512, "vfixupimmps %[n], ", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__m512i)(__c), (__n))
#define _mm256_fixupimm_ps(__a, __b, __c, __n) __NPKCEE_DN(__m256, "vfixupimmps %[n], ", (__m256)(__a), (__m256)(__b), (__m256i)(__c), (__n))
#define _mm256_mask_fixupimm_ps(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m256, "vfixupimmps %[n], ", (__m256)(__a), (__mmask8)(__u), (__m256)(__b), (__m256i)(__c), (__n))
#define _mm256_maskz_fixupimm_ps(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m256, "vfixupimmps %[n], ", (__mmask8)(__u), (__m256)(__a), (__m256)(__b), (__m256i)(__c), (__n))
#define _mm_fixupimm_ps(__a, __b, __c, __n) __NPKCEE_DN(__m128, "vfixupimmps %[n], ", (__m128)(__a), (__m128)(__b), (__m128i)(__c), (__n))
#define _mm_mask_fixupimm_ps(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128, "vfixupimmps %[n], ", (__m128)(__a), (__mmask8)(__u), (__m128)(__b), (__m128i)(__c), (__n))
#define _mm_maskz_fixupimm_ps(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128, "vfixupimmps %[n], ", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m128i)(__c), (__n))
#define _mm512_fixupimm_round_ps(__a, __b, __c, __m, __n) __NPKCEE_DNN(__m512, "vfixupimmps %[i], %r[n]", (__m512)(__a), (__m512)(__b), (__m512i)(__c), (__m), (__n))
#define _mm512_mask_fixupimm_round_ps(__a, __u, __b, __c, __m, __n) __NPKCEE_DNNM(__m512, "vfixupimmps %[i], %r[n]", (__m512)(__a), (__mmask16)(__u), (__m512)(__b), (__m512i)(__c), (__m), (__n))
#define _mm512_maskz_fixupimm_round_ps(__u, __a, __b, __c, __m, __n) __NPKCEE_DNNZ(__m512, "vfixupimmps %[i], %r[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__m512i)(__c), (__m), (__n))
__NPKCEE_F __m512 _mm512_fmadd_ps(__m512 __a, __m512 __b, __m512 __c) { __NPKCEE_D("vfmadd213ps ") }
__NPKCEE_F __m512 _mm512_mask_fmadd_ps(__m512 __a, __mmask16 __u, __m512 __b, __m512 __c) { __NPKCEE_DM("vfmadd213ps ") }
__NPKCEE_F __m512 _mm512_maskz_fmadd_ps(__mmask16 __u, __m512 __a, __m512 __b, __m512 __c) { __NPKCEE_DZ("vfmadd213ps ") }
__NPKCEE_F __m512 _mm512_mask3_fmadd_ps(__m512 __a, __m512 __b, __m512 __c, __mmask16 __u) { __NPKCEE_D3("vfmadd231ps ") }
__NPKCEE_VL __m256 _mm256_mask_fmadd_ps(__m256 __a, __mmask8 __u, __m256 __b, __m256 __c) { __NPKCEE_DM("vfmadd213ps ") }
__NPKCEE_VL __m256 _mm256_maskz_fmadd_ps(__mmask8 __u, __m256 __a, __m256 __b, __m256 __c) { __NPKCEE_DZ("vfmadd213ps ") }
__NPKCEE_VL __m256 _mm256_mask3_fmadd_ps(__m256 __a, __m256 __b, __m256 __c, __mmask8 __u) { __NPKCEE_D3("vfmadd231ps ") }
__NPKCEE_VL __m128 _mm_mask_fmadd_ps(__m128 __a, __mmask8 __u, __m128 __b, __m128 __c) { __NPKCEE_DM("vfmadd213ps ") }
__NPKCEE_VL __m128 _mm_maskz_fmadd_ps(__mmask8 __u, __m128 __a, __m128 __b, __m128 __c) { __NPKCEE_DZ("vfmadd213ps ") }
__NPKCEE_VL __m128 _mm_mask3_fmadd_ps(__m128 __a, __m128 __b, __m128 __c, __mmask8 __u) { __NPKCEE_D3("vfmadd231ps ") }
#define _mm512_fmadd_round_ps(__a, __b, __c, __n) __NPKCEE_DN(__m512, "vfmadd213ps %R[n]", (__m512)(__a), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_mask_fmadd_round_ps(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512, "vfmadd213ps %R[n]", (__m512)(__a), (__mmask16)(__u), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_maskz_fmadd_round_ps(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512, "vfmadd213ps %R[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_mask3_fmadd_round_ps(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512, "vfmadd231ps %R[n]", (__m512)(__a), (__m512)(__b), (__m512)(__c), (__mmask16)(__u), (__n))
__NPKCEE_F __m512 _mm512_fmsub_ps(__m512 __a, __m512 __b, __m512 __c) { __NPKCEE_D("vfmsub213ps ") }
__NPKCEE_F __m512 _mm512_mask_fmsub_ps(__m512 __a, __mmask16 __u, __m512 __b, __m512 __c) { __NPKCEE_DM("vfmsub213ps ") }
__NPKCEE_F __m512 _mm512_maskz_fmsub_ps(__mmask16 __u, __m512 __a, __m512 __b, __m512 __c) { __NPKCEE_DZ("vfmsub213ps ") }
__NPKCEE_F __m512 _mm512_mask3_fmsub_ps(__m512 __a, __m512 __b, __m512 __c, __mmask16 __u) { __NPKCEE_D3("vfmsub231ps ") }
__NPKCEE_VL __m256 _mm256_mask_fmsub_ps(__m256 __a, __mmask8 __u, __m256 __b, __m256 __c) { __NPKCEE_DM("vfmsub213ps ") }
__NPKCEE_VL __m256 _mm256_maskz_fmsub_ps(__mmask8 __u, __m256 __a, __m256 __b, __m256 __c) { __NPKCEE_DZ("vfmsub213ps ") }
__NPKCEE_VL __m256 _mm256_mask3_fmsub_ps(__m256 __a, __m256 __b, __m256 __c, __mmask8 __u) { __NPKCEE_D3("vfmsub231ps ") }
__NPKCEE_VL __m128 _mm_mask_fmsub_ps(__m128 __a, __mmask8 __u, __m128 __b, __m128 __c) { __NPKCEE_DM("vfmsub213ps ") }
__NPKCEE_VL __m128 _mm_maskz_fmsub_ps(__mmask8 __u, __m128 __a, __m128 __b, __m128 __c) { __NPKCEE_DZ("vfmsub213ps ") }
__NPKCEE_VL __m128 _mm_mask3_fmsub_ps(__m128 __a, __m128 __b, __m128 __c, __mmask8 __u) { __NPKCEE_D3("vfmsub231ps ") }
#define _mm512_fmsub_round_ps(__a, __b, __c, __n) __NPKCEE_DN(__m512, "vfmsub213ps %R[n]", (__m512)(__a), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_mask_fmsub_round_ps(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512, "vfmsub213ps %R[n]", (__m512)(__a), (__mmask16)(__u), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_maskz_fmsub_round_ps(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512, "vfmsub213ps %R[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_mask3_fmsub_round_ps(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512, "vfmsub231ps %R[n]", (__m512)(__a), (__m512)(__b), (__m512)(__c), (__mmask16)(__u), (__n))
__NPKCEE_F __m512 _mm512_fnmadd_ps(__m512 __a, __m512 __b, __m512 __c) { __NPKCEE_D("vfnmadd213ps ") }
__NPKCEE_F __m512 _mm512_mask_fnmadd_ps(__m512 __a, __mmask16 __u, __m512 __b, __m512 __c) { __NPKCEE_DM("vfnmadd213ps ") }
__NPKCEE_F __m512 _mm512_maskz_fnmadd_ps(__mmask16 __u, __m512 __a, __m512 __b, __m512 __c) { __NPKCEE_DZ("vfnmadd213ps ") }
__NPKCEE_F __m512 _mm512_mask3_fnmadd_ps(__m512 __a, __m512 __b, __m512 __c, __mmask16 __u) { __NPKCEE_D3("vfnmadd231ps ") }
__NPKCEE_VL __m256 _mm256_mask_fnmadd_ps(__m256 __a, __mmask8 __u, __m256 __b, __m256 __c) { __NPKCEE_DM("vfnmadd213ps ") }
__NPKCEE_VL __m256 _mm256_maskz_fnmadd_ps(__mmask8 __u, __m256 __a, __m256 __b, __m256 __c) { __NPKCEE_DZ("vfnmadd213ps ") }
__NPKCEE_VL __m256 _mm256_mask3_fnmadd_ps(__m256 __a, __m256 __b, __m256 __c, __mmask8 __u) { __NPKCEE_D3("vfnmadd231ps ") }
__NPKCEE_VL __m128 _mm_mask_fnmadd_ps(__m128 __a, __mmask8 __u, __m128 __b, __m128 __c) { __NPKCEE_DM("vfnmadd213ps ") }
__NPKCEE_VL __m128 _mm_maskz_fnmadd_ps(__mmask8 __u, __m128 __a, __m128 __b, __m128 __c) { __NPKCEE_DZ("vfnmadd213ps ") }
__NPKCEE_VL __m128 _mm_mask3_fnmadd_ps(__m128 __a, __m128 __b, __m128 __c, __mmask8 __u) { __NPKCEE_D3("vfnmadd231ps ") }
#define _mm512_fnmadd_round_ps(__a, __b, __c, __n) __NPKCEE_DN(__m512, "vfnmadd213ps %R[n]", (__m512)(__a), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_mask_fnmadd_round_ps(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512, "vfnmadd213ps %R[n]", (__m512)(__a), (__mmask16)(__u), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_maskz_fnmadd_round_ps(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512, "vfnmadd213ps %R[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_mask3_fnmadd_round_ps(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512, "vfnmadd231ps %R[n]", (__m512)(__a), (__m512)(__b), (__m512)(__c), (__mmask16)(__u), (__n))
__NPKCEE_F __m512 _mm512_fnmsub_ps(__m512 __a, __m512 __b, __m512 __c) { __NPKCEE_D("vfnmsub213ps ") }
__NPKCEE_F __m512 _mm512_mask_fnmsub_ps(__m512 __a, __mmask16 __u, __m512 __b, __m512 __c) { __NPKCEE_DM("vfnmsub213ps ") }
__NPKCEE_F __m512 _mm512_maskz_fnmsub_ps(__mmask16 __u, __m512 __a, __m512 __b, __m512 __c) { __NPKCEE_DZ("vfnmsub213ps ") }
__NPKCEE_F __m512 _mm512_mask3_fnmsub_ps(__m512 __a, __m512 __b, __m512 __c, __mmask16 __u) { __NPKCEE_D3("vfnmsub231ps ") }
__NPKCEE_VL __m256 _mm256_mask_fnmsub_ps(__m256 __a, __mmask8 __u, __m256 __b, __m256 __c) { __NPKCEE_DM("vfnmsub213ps ") }
__NPKCEE_VL __m256 _mm256_maskz_fnmsub_ps(__mmask8 __u, __m256 __a, __m256 __b, __m256 __c) { __NPKCEE_DZ("vfnmsub213ps ") }
__NPKCEE_VL __m256 _mm256_mask3_fnmsub_ps(__m256 __a, __m256 __b, __m256 __c, __mmask8 __u) { __NPKCEE_D3("vfnmsub231ps ") }
__NPKCEE_VL __m128 _mm_mask_fnmsub_ps(__m128 __a, __mmask8 __u, __m128 __b, __m128 __c) { __NPKCEE_DM("vfnmsub213ps ") }
__NPKCEE_VL __m128 _mm_maskz_fnmsub_ps(__mmask8 __u, __m128 __a, __m128 __b, __m128 __c) { __NPKCEE_DZ("vfnmsub213ps ") }
__NPKCEE_VL __m128 _mm_mask3_fnmsub_ps(__m128 __a, __m128 __b, __m128 __c, __mmask8 __u) { __NPKCEE_D3("vfnmsub231ps ") }
#define _mm512_fnmsub_round_ps(__a, __b, __c, __n) __NPKCEE_DN(__m512, "vfnmsub213ps %R[n]", (__m512)(__a), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_mask_fnmsub_round_ps(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512, "vfnmsub213ps %R[n]", (__m512)(__a), (__mmask16)(__u), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_maskz_fnmsub_round_ps(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512, "vfnmsub213ps %R[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_mask3_fnmsub_round_ps(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512, "vfnmsub231ps %R[n]", (__m512)(__a), (__m512)(__b), (__m512)(__c), (__mmask16)(__u), (__n))
__NPKCEE_F __m512 _mm512_fmaddsub_ps(__m512 __a, __m512 __b, __m512 __c) { __NPKCEE_D("vfmaddsub213ps ") }
__NPKCEE_F __m512 _mm512_mask_fmaddsub_ps(__m512 __a, __mmask16 __u, __m512 __b, __m512 __c) { __NPKCEE_DM("vfmaddsub213ps ") }
__NPKCEE_F __m512 _mm512_maskz_fmaddsub_ps(__mmask16 __u, __m512 __a, __m512 __b, __m512 __c) { __NPKCEE_DZ("vfmaddsub213ps ") }
__NPKCEE_F __m512 _mm512_mask3_fmaddsub_ps(__m512 __a, __m512 __b, __m512 __c, __mmask16 __u) { __NPKCEE_D3("vfmaddsub231ps ") }
__NPKCEE_VL __m256 _mm256_mask_fmaddsub_ps(__m256 __a, __mmask8 __u, __m256 __b, __m256 __c) { __NPKCEE_DM("vfmaddsub213ps ") }
__NPKCEE_VL __m256 _mm256_maskz_fmaddsub_ps(__mmask8 __u, __m256 __a, __m256 __b, __m256 __c) { __NPKCEE_DZ("vfmaddsub213ps ") }
__NPKCEE_VL __m256 _mm256_mask3_fmaddsub_ps(__m256 __a, __m256 __b, __m256 __c, __mmask8 __u) { __NPKCEE_D3("vfmaddsub231ps ") }
__NPKCEE_VL __m128 _mm_mask_fmaddsub_ps(__m128 __a, __mmask8 __u, __m128 __b, __m128 __c) { __NPKCEE_DM("vfmaddsub213ps ") }
__NPKCEE_VL __m128 _mm_maskz_fmaddsub_ps(__mmask8 __u, __m128 __a, __m128 __b, __m128 __c) { __NPKCEE_DZ("vfmaddsub213ps ") }
__NPKCEE_VL __m128 _mm_mask3_fmaddsub_ps(__m128 __a, __m128 __b, __m128 __c, __mmask8 __u) { __NPKCEE_D3("vfmaddsub231ps ") }
#define _mm512_fmaddsub_round_ps(__a, __b, __c, __n) __NPKCEE_DN(__m512, "vfmaddsub213ps %R[n]", (__m512)(__a), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_mask_fmaddsub_round_ps(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512, "vfmaddsub213ps %R[n]", (__m512)(__a), (__mmask16)(__u), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_maskz_fmaddsub_round_ps(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512, "vfmaddsub213ps %R[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_mask3_fmaddsub_round_ps(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512, "vfmaddsub231ps %R[n]", (__m512)(__a), (__m512)(__b), (__m512)(__c), (__mmask16)(__u), (__n))
__NPKCEE_F __m512 _mm512_fmsubadd_ps(__m512 __a, __m512 __b, __m512 __c) { __NPKCEE_D("vfmsubadd213ps ") }
__NPKCEE_F __m512 _mm512_mask_fmsubadd_ps(__m512 __a, __mmask16 __u, __m512 __b, __m512 __c) { __NPKCEE_DM("vfmsubadd213ps ") }
__NPKCEE_F __m512 _mm512_maskz_fmsubadd_ps(__mmask16 __u, __m512 __a, __m512 __b, __m512 __c) { __NPKCEE_DZ("vfmsubadd213ps ") }
__NPKCEE_F __m512 _mm512_mask3_fmsubadd_ps(__m512 __a, __m512 __b, __m512 __c, __mmask16 __u) { __NPKCEE_D3("vfmsubadd231ps ") }
__NPKCEE_VL __m256 _mm256_mask_fmsubadd_ps(__m256 __a, __mmask8 __u, __m256 __b, __m256 __c) { __NPKCEE_DM("vfmsubadd213ps ") }
__NPKCEE_VL __m256 _mm256_maskz_fmsubadd_ps(__mmask8 __u, __m256 __a, __m256 __b, __m256 __c) { __NPKCEE_DZ("vfmsubadd213ps ") }
__NPKCEE_VL __m256 _mm256_mask3_fmsubadd_ps(__m256 __a, __m256 __b, __m256 __c, __mmask8 __u) { __NPKCEE_D3("vfmsubadd231ps ") }
__NPKCEE_VL __m128 _mm_mask_fmsubadd_ps(__m128 __a, __mmask8 __u, __m128 __b, __m128 __c) { __NPKCEE_DM("vfmsubadd213ps ") }
__NPKCEE_VL __m128 _mm_maskz_fmsubadd_ps(__mmask8 __u, __m128 __a, __m128 __b, __m128 __c) { __NPKCEE_DZ("vfmsubadd213ps ") }
__NPKCEE_VL __m128 _mm_mask3_fmsubadd_ps(__m128 __a, __m128 __b, __m128 __c, __mmask8 __u) { __NPKCEE_D3("vfmsubadd231ps ") }
#define _mm512_fmsubadd_round_ps(__a, __b, __c, __n) __NPKCEE_DN(__m512, "vfmsubadd213ps %R[n]", (__m512)(__a), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_mask_fmsubadd_round_ps(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512, "vfmsubadd213ps %R[n]", (__m512)(__a), (__mmask16)(__u), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_maskz_fmsubadd_round_ps(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512, "vfmsubadd213ps %R[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__m512)(__c), (__n))
#define _mm512_mask3_fmsubadd_round_ps(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512, "vfmsubadd231ps %R[n]", (__m512)(__a), (__m512)(__b), (__m512)(__c), (__mmask16)(__u), (__n))
__NPKCEE_F __m512d _mm512_add_pd(__m512d __a, __m512d __b) { return __a + __b; }
__NPKCEE_F __m512d _mm512_mask_add_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_add_pd(__a, __b), (__v8df)__w); }
__NPKCEE_F __m512d _mm512_maskz_add_pd(__mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_add_pd(__a, __b), (__v8df){ 0 }); }
__NPKCEE_VL __m256d _mm256_mask_add_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_add_pd(__a, __b), (__v4df)__w); }
__NPKCEE_VL __m256d _mm256_maskz_add_pd(__mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_add_pd(__a, __b), (__v4df){ 0 }); }
__NPKCEE_VL __m128d _mm_mask_add_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_add_pd(__a, __b), (__v2df)__w); }
__NPKCEE_VL __m128d _mm_maskz_add_pd(__mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_add_pd(__a, __b), (__v2df){ 0 }); }
#define _mm512_add_round_pd(__a, __b, __n) __NPKCEE_2N(__m512d, "vaddpd %R[n]", (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_mask_add_round_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512d, "vaddpd %R[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_maskz_add_round_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m512d, "vaddpd %R[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
__NPKCEE_F __m512d _mm512_sub_pd(__m512d __a, __m512d __b) { return __a - __b; }
__NPKCEE_F __m512d _mm512_mask_sub_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_sub_pd(__a, __b), (__v8df)__w); }
__NPKCEE_F __m512d _mm512_maskz_sub_pd(__mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_sub_pd(__a, __b), (__v8df){ 0 }); }
__NPKCEE_VL __m256d _mm256_mask_sub_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_sub_pd(__a, __b), (__v4df)__w); }
__NPKCEE_VL __m256d _mm256_maskz_sub_pd(__mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_sub_pd(__a, __b), (__v4df){ 0 }); }
__NPKCEE_VL __m128d _mm_mask_sub_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_sub_pd(__a, __b), (__v2df)__w); }
__NPKCEE_VL __m128d _mm_maskz_sub_pd(__mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_sub_pd(__a, __b), (__v2df){ 0 }); }
#define _mm512_sub_round_pd(__a, __b, __n) __NPKCEE_2N(__m512d, "vsubpd %R[n]", (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_mask_sub_round_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512d, "vsubpd %R[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_maskz_sub_round_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m512d, "vsubpd %R[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
__NPKCEE_F __m512d _mm512_mul_pd(__m512d __a, __m512d __b) { return __a * __b; }
__NPKCEE_F __m512d _mm512_mask_mul_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_mul_pd(__a, __b), (__v8df)__w); }
__NPKCEE_F __m512d _mm512_maskz_mul_pd(__mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_mul_pd(__a, __b), (__v8df){ 0 }); }
__NPKCEE_VL __m256d _mm256_mask_mul_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_mul_pd(__a, __b), (__v4df)__w); }
__NPKCEE_VL __m256d _mm256_maskz_mul_pd(__mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_mul_pd(__a, __b), (__v4df){ 0 }); }
__NPKCEE_VL __m128d _mm_mask_mul_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_mul_pd(__a, __b), (__v2df)__w); }
__NPKCEE_VL __m128d _mm_maskz_mul_pd(__mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_mul_pd(__a, __b), (__v2df){ 0 }); }
#define _mm512_mul_round_pd(__a, __b, __n) __NPKCEE_2N(__m512d, "vmulpd %R[n]", (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_mask_mul_round_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512d, "vmulpd %R[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_maskz_mul_round_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m512d, "vmulpd %R[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
__NPKCEE_F __m512d _mm512_div_pd(__m512d __a, __m512d __b) { return __a / __b; }
__NPKCEE_F __m512d _mm512_mask_div_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_div_pd(__a, __b), (__v8df)__w); }
__NPKCEE_F __m512d _mm512_maskz_div_pd(__mmask8 __u, __m512d __a, __m512d __b) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_div_pd(__a, __b), (__v8df){ 0 }); }
__NPKCEE_VL __m256d _mm256_mask_div_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_div_pd(__a, __b), (__v4df)__w); }
__NPKCEE_VL __m256d _mm256_maskz_div_pd(__mmask8 __u, __m256d __a, __m256d __b) { return (__m256d)__builtin_npkcee_pick(__u, (__v4df)_mm256_div_pd(__a, __b), (__v4df){ 0 }); }
__NPKCEE_VL __m128d _mm_mask_div_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_div_pd(__a, __b), (__v2df)__w); }
__NPKCEE_VL __m128d _mm_maskz_div_pd(__mmask8 __u, __m128d __a, __m128d __b) { return (__m128d)__builtin_npkcee_pick(__u, (__v2df)_mm_div_pd(__a, __b), (__v2df){ 0 }); }
#define _mm512_div_round_pd(__a, __b, __n) __NPKCEE_2N(__m512d, "vdivpd %R[n]", (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_mask_div_round_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512d, "vdivpd %R[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_maskz_div_round_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m512d, "vdivpd %R[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
__NPKCEE_F __m512d _mm512_max_pd(__m512d __a, __m512d __b) { __NPKCEE_2(__m512d, "vmaxpd ") }
__NPKCEE_F __m512d _mm512_mask_max_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_2M("vmaxpd ") }
__NPKCEE_F __m512d _mm512_maskz_max_pd(__mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_2Z(__m512d, "vmaxpd ") }
__NPKCEE_VL __m256d _mm256_mask_max_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256d __b) { __NPKCEE_2M("vmaxpd ") }
__NPKCEE_VL __m256d _mm256_maskz_max_pd(__mmask8 __u, __m256d __a, __m256d __b) { __NPKCEE_2Z(__m256d, "vmaxpd ") }
__NPKCEE_VL __m128d _mm_mask_max_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vmaxpd ") }
__NPKCEE_VL __m128d _mm_maskz_max_pd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vmaxpd ") }
#define _mm512_max_round_pd(__a, __b, __n) __NPKCEE_2N(__m512d, "vmaxpd %r[n]", (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_mask_max_round_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512d, "vmaxpd %r[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_maskz_max_round_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m512d, "vmaxpd %r[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
__NPKCEE_F __m512d _mm512_min_pd(__m512d __a, __m512d __b) { __NPKCEE_2(__m512d, "vminpd ") }
__NPKCEE_F __m512d _mm512_mask_min_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_2M("vminpd ") }
__NPKCEE_F __m512d _mm512_maskz_min_pd(__mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_2Z(__m512d, "vminpd ") }
__NPKCEE_VL __m256d _mm256_mask_min_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256d __b) { __NPKCEE_2M("vminpd ") }
__NPKCEE_VL __m256d _mm256_maskz_min_pd(__mmask8 __u, __m256d __a, __m256d __b) { __NPKCEE_2Z(__m256d, "vminpd ") }
__NPKCEE_VL __m128d _mm_mask_min_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vminpd ") }
__NPKCEE_VL __m128d _mm_maskz_min_pd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vminpd ") }
#define _mm512_min_round_pd(__a, __b, __n) __NPKCEE_2N(__m512d, "vminpd %r[n]", (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_mask_min_round_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512d, "vminpd %r[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_maskz_min_round_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m512d, "vminpd %r[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
__NPKCEE_F __m512d _mm512_sqrt_pd(__m512d __a) { __NPKCEE_1(__m512d, "vsqrtpd ") }
__NPKCEE_F __m512d _mm512_mask_sqrt_pd(__m512d __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vsqrtpd ") }
__NPKCEE_F __m512d _mm512_maskz_sqrt_pd(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m512d, "vsqrtpd ") }
__NPKCEE_VL __m256d _mm256_mask_sqrt_pd(__m256d __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vsqrtpd ") }
__NPKCEE_VL __m256d _mm256_maskz_sqrt_pd(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m256d, "vsqrtpd ") }
__NPKCEE_VL __m128d _mm_mask_sqrt_pd(__m128d __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vsqrtpd ") }
__NPKCEE_VL __m128d _mm_maskz_sqrt_pd(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128d, "vsqrtpd ") }
#define _mm512_sqrt_round_pd(__a, __n) __NPKCEE_1N(__m512d, "vsqrtpd %R[n]", (__m512d)(__a), (__n))
#define _mm512_mask_sqrt_round_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m512d, "vsqrtpd %R[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_sqrt_round_pd(__u, __a, __n) __NPKCEE_1NZ(__m512d, "vsqrtpd %R[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
__NPKCEE_F __m512d _mm512_scalef_pd(__m512d __a, __m512d __b) { __NPKCEE_2(__m512d, "vscalefpd ") }
__NPKCEE_F __m512d _mm512_mask_scalef_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_2M("vscalefpd ") }
__NPKCEE_F __m512d _mm512_maskz_scalef_pd(__mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_2Z(__m512d, "vscalefpd ") }
__NPKCEE_VL __m256d _mm256_scalef_pd(__m256d __a, __m256d __b) { __NPKCEE_2(__m256d, "vscalefpd ") }
__NPKCEE_VL __m256d _mm256_mask_scalef_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256d __b) { __NPKCEE_2M("vscalefpd ") }
__NPKCEE_VL __m256d _mm256_maskz_scalef_pd(__mmask8 __u, __m256d __a, __m256d __b) { __NPKCEE_2Z(__m256d, "vscalefpd ") }
__NPKCEE_VL __m128d _mm_scalef_pd(__m128d __a, __m128d __b) { __NPKCEE_2(__m128d, "vscalefpd ") }
__NPKCEE_VL __m128d _mm_mask_scalef_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vscalefpd ") }
__NPKCEE_VL __m128d _mm_maskz_scalef_pd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vscalefpd ") }
#define _mm512_scalef_round_pd(__a, __b, __n) __NPKCEE_2N(__m512d, "vscalefpd %R[n]", (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_mask_scalef_round_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512d, "vscalefpd %R[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_maskz_scalef_round_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m512d, "vscalefpd %R[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
__NPKCEE_F __m512d _mm512_getexp_pd(__m512d __a) { __NPKCEE_1(__m512d, "vgetexppd ") }
__NPKCEE_F __m512d _mm512_mask_getexp_pd(__m512d __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vgetexppd ") }
__NPKCEE_F __m512d _mm512_maskz_getexp_pd(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m512d, "vgetexppd ") }
__NPKCEE_VL __m256d _mm256_getexp_pd(__m256d __a) { __NPKCEE_1(__m256d, "vgetexppd ") }
__NPKCEE_VL __m256d _mm256_mask_getexp_pd(__m256d __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vgetexppd ") }
__NPKCEE_VL __m256d _mm256_maskz_getexp_pd(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m256d, "vgetexppd ") }
__NPKCEE_VL __m128d _mm_getexp_pd(__m128d __a) { __NPKCEE_1(__m128d, "vgetexppd ") }
__NPKCEE_VL __m128d _mm_mask_getexp_pd(__m128d __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vgetexppd ") }
__NPKCEE_VL __m128d _mm_maskz_getexp_pd(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128d, "vgetexppd ") }
#define _mm512_getexp_round_pd(__a, __n) __NPKCEE_1N(__m512d, "vgetexppd %r[n]", (__m512d)(__a), (__n))
#define _mm512_mask_getexp_round_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m512d, "vgetexppd %r[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_getexp_round_pd(__u, __a, __n) __NPKCEE_1NZ(__m512d, "vgetexppd %r[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
__NPKCEE_F __m512d _mm512_abs_pd(__m512d __a) { return (__m512d)((__m512i)__a & 0x7fffffffffffffffLL); }
__NPKCEE_F __m512d _mm512_mask_abs_pd(__m512d __w, __mmask8 __u, __m512d __a) { return _mm512_mask_mov_pd(__w, __u, _mm512_abs_pd(__a)); }
__NPKCEE_F __m512d _mm512_rcp14_pd(__m512d __a) { __NPKCEE_1(__m512d, "vrcp14pd ") }
__NPKCEE_F __m512d _mm512_mask_rcp14_pd(__m512d __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vrcp14pd ") }
__NPKCEE_F __m512d _mm512_maskz_rcp14_pd(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m512d, "vrcp14pd ") }
__NPKCEE_VL __m256d _mm256_rcp14_pd(__m256d __a) { __NPKCEE_1(__m256d, "vrcp14pd ") }
__NPKCEE_VL __m256d _mm256_mask_rcp14_pd(__m256d __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vrcp14pd ") }
__NPKCEE_VL __m256d _mm256_maskz_rcp14_pd(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m256d, "vrcp14pd ") }
__NPKCEE_VL __m128d _mm_rcp14_pd(__m128d __a) { __NPKCEE_1(__m128d, "vrcp14pd ") }
__NPKCEE_VL __m128d _mm_mask_rcp14_pd(__m128d __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vrcp14pd ") }
__NPKCEE_VL __m128d _mm_maskz_rcp14_pd(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128d, "vrcp14pd ") }
__NPKCEE_F __m512d _mm512_rsqrt14_pd(__m512d __a) { __NPKCEE_1(__m512d, "vrsqrt14pd ") }
__NPKCEE_F __m512d _mm512_mask_rsqrt14_pd(__m512d __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vrsqrt14pd ") }
__NPKCEE_F __m512d _mm512_maskz_rsqrt14_pd(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m512d, "vrsqrt14pd ") }
__NPKCEE_VL __m256d _mm256_rsqrt14_pd(__m256d __a) { __NPKCEE_1(__m256d, "vrsqrt14pd ") }
__NPKCEE_VL __m256d _mm256_mask_rsqrt14_pd(__m256d __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vrsqrt14pd ") }
__NPKCEE_VL __m256d _mm256_maskz_rsqrt14_pd(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m256d, "vrsqrt14pd ") }
__NPKCEE_VL __m128d _mm_rsqrt14_pd(__m128d __a) { __NPKCEE_1(__m128d, "vrsqrt14pd ") }
__NPKCEE_VL __m128d _mm_mask_rsqrt14_pd(__m128d __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vrsqrt14pd ") }
__NPKCEE_VL __m128d _mm_maskz_rsqrt14_pd(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128d, "vrsqrt14pd ") }
#define _mm512_roundscale_pd(__a, __n) __NPKCEE_1N(__m512d, "vrndscalepd %[n], ", (__m512d)(__a), (__n))
#define _mm512_mask_roundscale_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m512d, "vrndscalepd %[n], ", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_roundscale_pd(__u, __a, __n) __NPKCEE_1NZ(__m512d, "vrndscalepd %[n], ", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm256_roundscale_pd(__a, __n) __NPKCEE_1N(__m256d, "vrndscalepd %[n], ", (__m256d)(__a), (__n))
#define _mm256_mask_roundscale_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m256d, "vrndscalepd %[n], ", (__m256d)(__w), (__mmask8)(__u), (__m256d)(__a), (__n))
#define _mm256_maskz_roundscale_pd(__u, __a, __n) __NPKCEE_1NZ(__m256d, "vrndscalepd %[n], ", (__mmask8)(__u), (__m256d)(__a), (__n))
#define _mm_roundscale_pd(__a, __n) __NPKCEE_1N(__m128d, "vrndscalepd %[n], ", (__m128d)(__a), (__n))
#define _mm_mask_roundscale_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m128d, "vrndscalepd %[n], ", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__n))
#define _mm_maskz_roundscale_pd(__u, __a, __n) __NPKCEE_1NZ(__m128d, "vrndscalepd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__n))
#define _mm512_roundscale_round_pd(__a, __m, __n) __NPKCEE_1NN(__m512d, "vrndscalepd %[i], %r[n]", (__m512d)(__a), (__m), (__n))
#define _mm512_mask_roundscale_round_pd(__w, __u, __a, __m, __n) __NPKCEE_1NNM(__m512d, "vrndscalepd %[i], %r[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m), (__n))
#define _mm512_maskz_roundscale_round_pd(__u, __a, __m, __n) __NPKCEE_1NNZ(__m512d, "vrndscalepd %[i], %r[n]", (__mmask8)(__u), (__m512d)(__a), (__m), (__n))
#define _mm512_floor_pd(__a) _mm512_roundscale_pd((__a), _MM_FROUND_TO_NEG_INF)
#define _mm512_mask_floor_pd(__w, __u, __a) _mm512_mask_roundscale_pd((__w), (__u), (__a), _MM_FROUND_TO_NEG_INF)
#define _mm512_ceil_pd(__a) _mm512_roundscale_pd((__a), _MM_FROUND_TO_POS_INF)
#define _mm512_mask_ceil_pd(__w, __u, __a) _mm512_mask_roundscale_pd((__w), (__u), (__a), _MM_FROUND_TO_POS_INF)
#define _mm512_getmant_pd(__a, __m, __s) __NPKCEE_1N(__m512d, "vgetmantpd %[n], ", (__m512d)(__a), ((__s) << 2 | (__m)))
#define _mm512_mask_getmant_pd(__w, __u, __a, __m, __s) __NPKCEE_1NM(__m512d, "vgetmantpd %[n], ", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), ((__s) << 2 | (__m)))
#define _mm512_maskz_getmant_pd(__u, __a, __m, __s) __NPKCEE_1NZ(__m512d, "vgetmantpd %[n], ", (__mmask8)(__u), (__m512d)(__a), ((__s) << 2 | (__m)))
#define _mm512_getmant_round_pd(__a, __m, __s, __n) __NPKCEE_1NN(__m512d, "vgetmantpd %[i], %r[n]", (__m512d)(__a), ((__s) << 2 | (__m)), (__n))
#define _mm512_mask_getmant_round_pd(__w, __u, __a, __m, __s, __n) __NPKCEE_1NNM(__m512d, "vgetmantpd %[i], %r[n]", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), ((__s) << 2 | (__m)), (__n))
#define _mm512_maskz_getmant_round_pd(__u, __a, __m, __s, __n) __NPKCEE_1NNZ(__m512d, "vgetmantpd %[i], %r[n]", (__mmask8)(__u), (__m512d)(__a), ((__s) << 2 | (__m)), (__n))
#define _mm256_getmant_pd(__a, __m, __s) __NPKCEE_1N(__m256d, "vgetmantpd %[n], ", (__m256d)(__a), ((__s) << 2 | (__m)))
#define _mm256_mask_getmant_pd(__w, __u, __a, __m, __s) __NPKCEE_1NM(__m256d, "vgetmantpd %[n], ", (__m256d)(__w), (__mmask8)(__u), (__m256d)(__a), ((__s) << 2 | (__m)))
#define _mm256_maskz_getmant_pd(__u, __a, __m, __s) __NPKCEE_1NZ(__m256d, "vgetmantpd %[n], ", (__mmask8)(__u), (__m256d)(__a), ((__s) << 2 | (__m)))
#define _mm_getmant_pd(__a, __m, __s) __NPKCEE_1N(__m128d, "vgetmantpd %[n], ", (__m128d)(__a), ((__s) << 2 | (__m)))
#define _mm_mask_getmant_pd(__w, __u, __a, __m, __s) __NPKCEE_1NM(__m128d, "vgetmantpd %[n], ", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), ((__s) << 2 | (__m)))
#define _mm_maskz_getmant_pd(__u, __a, __m, __s) __NPKCEE_1NZ(__m128d, "vgetmantpd %[n], ", (__mmask8)(__u), (__m128d)(__a), ((__s) << 2 | (__m)))
#define _mm512_fixupimm_pd(__a, __b, __c, __n) __NPKCEE_DN(__m512d, "vfixupimmpd %[n], ", (__m512d)(__a), (__m512d)(__b), (__m512i)(__c), (__n))
#define _mm512_mask_fixupimm_pd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512d, "vfixupimmpd %[n], ", (__m512d)(__a), (__mmask8)(__u), (__m512d)(__b), (__m512i)(__c), (__n))
#define _mm512_maskz_fixupimm_pd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512d, "vfixupimmpd %[n], ", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__m512i)(__c), (__n))
#define _mm256_fixupimm_pd(__a, __b, __c, __n) __NPKCEE_DN(__m256d, "vfixupimmpd %[n], ", (__m256d)(__a), (__m256d)(__b), (__m256i)(__c), (__n))
#define _mm256_mask_fixupimm_pd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m256d, "vfixupimmpd %[n], ", (__m256d)(__a), (__mmask8)(__u), (__m256d)(__b), (__m256i)(__c), (__n))
#define _mm256_maskz_fixupimm_pd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m256d, "vfixupimmpd %[n], ", (__mmask8)(__u), (__m256d)(__a), (__m256d)(__b), (__m256i)(__c), (__n))
#define _mm_fixupimm_pd(__a, __b, __c, __n) __NPKCEE_DN(__m128d, "vfixupimmpd %[n], ", (__m128d)(__a), (__m128d)(__b), (__m128i)(__c), (__n))
#define _mm_mask_fixupimm_pd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128d, "vfixupimmpd %[n], ", (__m128d)(__a), (__mmask8)(__u), (__m128d)(__b), (__m128i)(__c), (__n))
#define _mm_maskz_fixupimm_pd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128d, "vfixupimmpd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m128i)(__c), (__n))
#define _mm512_fixupimm_round_pd(__a, __b, __c, __m, __n) __NPKCEE_DNN(__m512d, "vfixupimmpd %[i], %r[n]", (__m512d)(__a), (__m512d)(__b), (__m512i)(__c), (__m), (__n))
#define _mm512_mask_fixupimm_round_pd(__a, __u, __b, __c, __m, __n) __NPKCEE_DNNM(__m512d, "vfixupimmpd %[i], %r[n]", (__m512d)(__a), (__mmask8)(__u), (__m512d)(__b), (__m512i)(__c), (__m), (__n))
#define _mm512_maskz_fixupimm_round_pd(__u, __a, __b, __c, __m, __n) __NPKCEE_DNNZ(__m512d, "vfixupimmpd %[i], %r[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__m512i)(__c), (__m), (__n))
__NPKCEE_F __m512d _mm512_fmadd_pd(__m512d __a, __m512d __b, __m512d __c) { __NPKCEE_D("vfmadd213pd ") }
__NPKCEE_F __m512d _mm512_mask_fmadd_pd(__m512d __a, __mmask8 __u, __m512d __b, __m512d __c) { __NPKCEE_DM("vfmadd213pd ") }
__NPKCEE_F __m512d _mm512_maskz_fmadd_pd(__mmask8 __u, __m512d __a, __m512d __b, __m512d __c) { __NPKCEE_DZ("vfmadd213pd ") }
__NPKCEE_F __m512d _mm512_mask3_fmadd_pd(__m512d __a, __m512d __b, __m512d __c, __mmask8 __u) { __NPKCEE_D3("vfmadd231pd ") }
__NPKCEE_VL __m256d _mm256_mask_fmadd_pd(__m256d __a, __mmask8 __u, __m256d __b, __m256d __c) { __NPKCEE_DM("vfmadd213pd ") }
__NPKCEE_VL __m256d _mm256_maskz_fmadd_pd(__mmask8 __u, __m256d __a, __m256d __b, __m256d __c) { __NPKCEE_DZ("vfmadd213pd ") }
__NPKCEE_VL __m256d _mm256_mask3_fmadd_pd(__m256d __a, __m256d __b, __m256d __c, __mmask8 __u) { __NPKCEE_D3("vfmadd231pd ") }
__NPKCEE_VL __m128d _mm_mask_fmadd_pd(__m128d __a, __mmask8 __u, __m128d __b, __m128d __c) { __NPKCEE_DM("vfmadd213pd ") }
__NPKCEE_VL __m128d _mm_maskz_fmadd_pd(__mmask8 __u, __m128d __a, __m128d __b, __m128d __c) { __NPKCEE_DZ("vfmadd213pd ") }
__NPKCEE_VL __m128d _mm_mask3_fmadd_pd(__m128d __a, __m128d __b, __m128d __c, __mmask8 __u) { __NPKCEE_D3("vfmadd231pd ") }
#define _mm512_fmadd_round_pd(__a, __b, __c, __n) __NPKCEE_DN(__m512d, "vfmadd213pd %R[n]", (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_mask_fmadd_round_pd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512d, "vfmadd213pd %R[n]", (__m512d)(__a), (__mmask8)(__u), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_maskz_fmadd_round_pd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512d, "vfmadd213pd %R[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_mask3_fmadd_round_pd(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512d, "vfmadd231pd %R[n]", (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__mmask8)(__u), (__n))
__NPKCEE_F __m512d _mm512_fmsub_pd(__m512d __a, __m512d __b, __m512d __c) { __NPKCEE_D("vfmsub213pd ") }
__NPKCEE_F __m512d _mm512_mask_fmsub_pd(__m512d __a, __mmask8 __u, __m512d __b, __m512d __c) { __NPKCEE_DM("vfmsub213pd ") }
__NPKCEE_F __m512d _mm512_maskz_fmsub_pd(__mmask8 __u, __m512d __a, __m512d __b, __m512d __c) { __NPKCEE_DZ("vfmsub213pd ") }
__NPKCEE_F __m512d _mm512_mask3_fmsub_pd(__m512d __a, __m512d __b, __m512d __c, __mmask8 __u) { __NPKCEE_D3("vfmsub231pd ") }
__NPKCEE_VL __m256d _mm256_mask_fmsub_pd(__m256d __a, __mmask8 __u, __m256d __b, __m256d __c) { __NPKCEE_DM("vfmsub213pd ") }
__NPKCEE_VL __m256d _mm256_maskz_fmsub_pd(__mmask8 __u, __m256d __a, __m256d __b, __m256d __c) { __NPKCEE_DZ("vfmsub213pd ") }
__NPKCEE_VL __m256d _mm256_mask3_fmsub_pd(__m256d __a, __m256d __b, __m256d __c, __mmask8 __u) { __NPKCEE_D3("vfmsub231pd ") }
__NPKCEE_VL __m128d _mm_mask_fmsub_pd(__m128d __a, __mmask8 __u, __m128d __b, __m128d __c) { __NPKCEE_DM("vfmsub213pd ") }
__NPKCEE_VL __m128d _mm_maskz_fmsub_pd(__mmask8 __u, __m128d __a, __m128d __b, __m128d __c) { __NPKCEE_DZ("vfmsub213pd ") }
__NPKCEE_VL __m128d _mm_mask3_fmsub_pd(__m128d __a, __m128d __b, __m128d __c, __mmask8 __u) { __NPKCEE_D3("vfmsub231pd ") }
#define _mm512_fmsub_round_pd(__a, __b, __c, __n) __NPKCEE_DN(__m512d, "vfmsub213pd %R[n]", (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_mask_fmsub_round_pd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512d, "vfmsub213pd %R[n]", (__m512d)(__a), (__mmask8)(__u), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_maskz_fmsub_round_pd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512d, "vfmsub213pd %R[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_mask3_fmsub_round_pd(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512d, "vfmsub231pd %R[n]", (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__mmask8)(__u), (__n))
__NPKCEE_F __m512d _mm512_fnmadd_pd(__m512d __a, __m512d __b, __m512d __c) { __NPKCEE_D("vfnmadd213pd ") }
__NPKCEE_F __m512d _mm512_mask_fnmadd_pd(__m512d __a, __mmask8 __u, __m512d __b, __m512d __c) { __NPKCEE_DM("vfnmadd213pd ") }
__NPKCEE_F __m512d _mm512_maskz_fnmadd_pd(__mmask8 __u, __m512d __a, __m512d __b, __m512d __c) { __NPKCEE_DZ("vfnmadd213pd ") }
__NPKCEE_F __m512d _mm512_mask3_fnmadd_pd(__m512d __a, __m512d __b, __m512d __c, __mmask8 __u) { __NPKCEE_D3("vfnmadd231pd ") }
__NPKCEE_VL __m256d _mm256_mask_fnmadd_pd(__m256d __a, __mmask8 __u, __m256d __b, __m256d __c) { __NPKCEE_DM("vfnmadd213pd ") }
__NPKCEE_VL __m256d _mm256_maskz_fnmadd_pd(__mmask8 __u, __m256d __a, __m256d __b, __m256d __c) { __NPKCEE_DZ("vfnmadd213pd ") }
__NPKCEE_VL __m256d _mm256_mask3_fnmadd_pd(__m256d __a, __m256d __b, __m256d __c, __mmask8 __u) { __NPKCEE_D3("vfnmadd231pd ") }
__NPKCEE_VL __m128d _mm_mask_fnmadd_pd(__m128d __a, __mmask8 __u, __m128d __b, __m128d __c) { __NPKCEE_DM("vfnmadd213pd ") }
__NPKCEE_VL __m128d _mm_maskz_fnmadd_pd(__mmask8 __u, __m128d __a, __m128d __b, __m128d __c) { __NPKCEE_DZ("vfnmadd213pd ") }
__NPKCEE_VL __m128d _mm_mask3_fnmadd_pd(__m128d __a, __m128d __b, __m128d __c, __mmask8 __u) { __NPKCEE_D3("vfnmadd231pd ") }
#define _mm512_fnmadd_round_pd(__a, __b, __c, __n) __NPKCEE_DN(__m512d, "vfnmadd213pd %R[n]", (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_mask_fnmadd_round_pd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512d, "vfnmadd213pd %R[n]", (__m512d)(__a), (__mmask8)(__u), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_maskz_fnmadd_round_pd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512d, "vfnmadd213pd %R[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_mask3_fnmadd_round_pd(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512d, "vfnmadd231pd %R[n]", (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__mmask8)(__u), (__n))
__NPKCEE_F __m512d _mm512_fnmsub_pd(__m512d __a, __m512d __b, __m512d __c) { __NPKCEE_D("vfnmsub213pd ") }
__NPKCEE_F __m512d _mm512_mask_fnmsub_pd(__m512d __a, __mmask8 __u, __m512d __b, __m512d __c) { __NPKCEE_DM("vfnmsub213pd ") }
__NPKCEE_F __m512d _mm512_maskz_fnmsub_pd(__mmask8 __u, __m512d __a, __m512d __b, __m512d __c) { __NPKCEE_DZ("vfnmsub213pd ") }
__NPKCEE_F __m512d _mm512_mask3_fnmsub_pd(__m512d __a, __m512d __b, __m512d __c, __mmask8 __u) { __NPKCEE_D3("vfnmsub231pd ") }
__NPKCEE_VL __m256d _mm256_mask_fnmsub_pd(__m256d __a, __mmask8 __u, __m256d __b, __m256d __c) { __NPKCEE_DM("vfnmsub213pd ") }
__NPKCEE_VL __m256d _mm256_maskz_fnmsub_pd(__mmask8 __u, __m256d __a, __m256d __b, __m256d __c) { __NPKCEE_DZ("vfnmsub213pd ") }
__NPKCEE_VL __m256d _mm256_mask3_fnmsub_pd(__m256d __a, __m256d __b, __m256d __c, __mmask8 __u) { __NPKCEE_D3("vfnmsub231pd ") }
__NPKCEE_VL __m128d _mm_mask_fnmsub_pd(__m128d __a, __mmask8 __u, __m128d __b, __m128d __c) { __NPKCEE_DM("vfnmsub213pd ") }
__NPKCEE_VL __m128d _mm_maskz_fnmsub_pd(__mmask8 __u, __m128d __a, __m128d __b, __m128d __c) { __NPKCEE_DZ("vfnmsub213pd ") }
__NPKCEE_VL __m128d _mm_mask3_fnmsub_pd(__m128d __a, __m128d __b, __m128d __c, __mmask8 __u) { __NPKCEE_D3("vfnmsub231pd ") }
#define _mm512_fnmsub_round_pd(__a, __b, __c, __n) __NPKCEE_DN(__m512d, "vfnmsub213pd %R[n]", (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_mask_fnmsub_round_pd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512d, "vfnmsub213pd %R[n]", (__m512d)(__a), (__mmask8)(__u), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_maskz_fnmsub_round_pd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512d, "vfnmsub213pd %R[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_mask3_fnmsub_round_pd(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512d, "vfnmsub231pd %R[n]", (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__mmask8)(__u), (__n))
__NPKCEE_F __m512d _mm512_fmaddsub_pd(__m512d __a, __m512d __b, __m512d __c) { __NPKCEE_D("vfmaddsub213pd ") }
__NPKCEE_F __m512d _mm512_mask_fmaddsub_pd(__m512d __a, __mmask8 __u, __m512d __b, __m512d __c) { __NPKCEE_DM("vfmaddsub213pd ") }
__NPKCEE_F __m512d _mm512_maskz_fmaddsub_pd(__mmask8 __u, __m512d __a, __m512d __b, __m512d __c) { __NPKCEE_DZ("vfmaddsub213pd ") }
__NPKCEE_F __m512d _mm512_mask3_fmaddsub_pd(__m512d __a, __m512d __b, __m512d __c, __mmask8 __u) { __NPKCEE_D3("vfmaddsub231pd ") }
__NPKCEE_VL __m256d _mm256_mask_fmaddsub_pd(__m256d __a, __mmask8 __u, __m256d __b, __m256d __c) { __NPKCEE_DM("vfmaddsub213pd ") }
__NPKCEE_VL __m256d _mm256_maskz_fmaddsub_pd(__mmask8 __u, __m256d __a, __m256d __b, __m256d __c) { __NPKCEE_DZ("vfmaddsub213pd ") }
__NPKCEE_VL __m256d _mm256_mask3_fmaddsub_pd(__m256d __a, __m256d __b, __m256d __c, __mmask8 __u) { __NPKCEE_D3("vfmaddsub231pd ") }
__NPKCEE_VL __m128d _mm_mask_fmaddsub_pd(__m128d __a, __mmask8 __u, __m128d __b, __m128d __c) { __NPKCEE_DM("vfmaddsub213pd ") }
__NPKCEE_VL __m128d _mm_maskz_fmaddsub_pd(__mmask8 __u, __m128d __a, __m128d __b, __m128d __c) { __NPKCEE_DZ("vfmaddsub213pd ") }
__NPKCEE_VL __m128d _mm_mask3_fmaddsub_pd(__m128d __a, __m128d __b, __m128d __c, __mmask8 __u) { __NPKCEE_D3("vfmaddsub231pd ") }
#define _mm512_fmaddsub_round_pd(__a, __b, __c, __n) __NPKCEE_DN(__m512d, "vfmaddsub213pd %R[n]", (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_mask_fmaddsub_round_pd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512d, "vfmaddsub213pd %R[n]", (__m512d)(__a), (__mmask8)(__u), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_maskz_fmaddsub_round_pd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512d, "vfmaddsub213pd %R[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_mask3_fmaddsub_round_pd(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512d, "vfmaddsub231pd %R[n]", (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__mmask8)(__u), (__n))
__NPKCEE_F __m512d _mm512_fmsubadd_pd(__m512d __a, __m512d __b, __m512d __c) { __NPKCEE_D("vfmsubadd213pd ") }
__NPKCEE_F __m512d _mm512_mask_fmsubadd_pd(__m512d __a, __mmask8 __u, __m512d __b, __m512d __c) { __NPKCEE_DM("vfmsubadd213pd ") }
__NPKCEE_F __m512d _mm512_maskz_fmsubadd_pd(__mmask8 __u, __m512d __a, __m512d __b, __m512d __c) { __NPKCEE_DZ("vfmsubadd213pd ") }
__NPKCEE_F __m512d _mm512_mask3_fmsubadd_pd(__m512d __a, __m512d __b, __m512d __c, __mmask8 __u) { __NPKCEE_D3("vfmsubadd231pd ") }
__NPKCEE_VL __m256d _mm256_mask_fmsubadd_pd(__m256d __a, __mmask8 __u, __m256d __b, __m256d __c) { __NPKCEE_DM("vfmsubadd213pd ") }
__NPKCEE_VL __m256d _mm256_maskz_fmsubadd_pd(__mmask8 __u, __m256d __a, __m256d __b, __m256d __c) { __NPKCEE_DZ("vfmsubadd213pd ") }
__NPKCEE_VL __m256d _mm256_mask3_fmsubadd_pd(__m256d __a, __m256d __b, __m256d __c, __mmask8 __u) { __NPKCEE_D3("vfmsubadd231pd ") }
__NPKCEE_VL __m128d _mm_mask_fmsubadd_pd(__m128d __a, __mmask8 __u, __m128d __b, __m128d __c) { __NPKCEE_DM("vfmsubadd213pd ") }
__NPKCEE_VL __m128d _mm_maskz_fmsubadd_pd(__mmask8 __u, __m128d __a, __m128d __b, __m128d __c) { __NPKCEE_DZ("vfmsubadd213pd ") }
__NPKCEE_VL __m128d _mm_mask3_fmsubadd_pd(__m128d __a, __m128d __b, __m128d __c, __mmask8 __u) { __NPKCEE_D3("vfmsubadd231pd ") }
#define _mm512_fmsubadd_round_pd(__a, __b, __c, __n) __NPKCEE_DN(__m512d, "vfmsubadd213pd %R[n]", (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_mask_fmsubadd_round_pd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512d, "vfmsubadd213pd %R[n]", (__m512d)(__a), (__mmask8)(__u), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_maskz_fmsubadd_round_pd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512d, "vfmsubadd213pd %R[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__n))
#define _mm512_mask3_fmsubadd_round_pd(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m512d, "vfmsubadd231pd %R[n]", (__m512d)(__a), (__m512d)(__b), (__m512d)(__c), (__mmask8)(__u), (__n))

// --- one number at a time -----------------------------------------------------------------------------------------
__NPKCEE_F __m128 _mm_mask_add_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vaddss ") }
__NPKCEE_F __m128 _mm_maskz_add_ss(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vaddss ") }
#define _mm_add_round_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vaddss %R[n]", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_add_round_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vaddss %R[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_add_round_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vaddss %R[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
__NPKCEE_F __m128 _mm_mask_sub_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vsubss ") }
__NPKCEE_F __m128 _mm_maskz_sub_ss(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vsubss ") }
#define _mm_sub_round_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vsubss %R[n]", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_sub_round_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vsubss %R[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_sub_round_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vsubss %R[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
__NPKCEE_F __m128 _mm_mask_mul_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vmulss ") }
__NPKCEE_F __m128 _mm_maskz_mul_ss(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vmulss ") }
#define _mm_mul_round_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vmulss %R[n]", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_mul_round_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vmulss %R[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_mul_round_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vmulss %R[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
__NPKCEE_F __m128 _mm_mask_div_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vdivss ") }
__NPKCEE_F __m128 _mm_maskz_div_ss(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vdivss ") }
#define _mm_div_round_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vdivss %R[n]", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_div_round_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vdivss %R[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_div_round_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vdivss %R[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
__NPKCEE_F __m128 _mm_mask_max_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vmaxss ") }
__NPKCEE_F __m128 _mm_maskz_max_ss(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vmaxss ") }
#define _mm_max_round_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vmaxss %r[n]", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_max_round_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vmaxss %r[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_max_round_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vmaxss %r[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
__NPKCEE_F __m128 _mm_mask_min_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vminss ") }
__NPKCEE_F __m128 _mm_maskz_min_ss(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vminss ") }
#define _mm_min_round_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vminss %r[n]", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_min_round_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vminss %r[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_min_round_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vminss %r[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
__NPKCEE_F __m128 _mm_mask_sqrt_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vsqrtss ") }
__NPKCEE_F __m128 _mm_maskz_sqrt_ss(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vsqrtss ") }
#define _mm_sqrt_round_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vsqrtss %R[n]", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_sqrt_round_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vsqrtss %R[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_sqrt_round_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vsqrtss %R[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
__NPKCEE_F __m128 _mm_scalef_ss(__m128 __a, __m128 __b) { __NPKCEE_2(__m128, "vscalefss ") }
__NPKCEE_F __m128 _mm_mask_scalef_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vscalefss ") }
__NPKCEE_F __m128 _mm_maskz_scalef_ss(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vscalefss ") }
#define _mm_scalef_round_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vscalefss %R[n]", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_scalef_round_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vscalefss %R[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_scalef_round_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vscalefss %R[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
__NPKCEE_F __m128 _mm_getexp_ss(__m128 __a, __m128 __b) { __NPKCEE_2(__m128, "vgetexpss ") }
__NPKCEE_F __m128 _mm_mask_getexp_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vgetexpss ") }
__NPKCEE_F __m128 _mm_maskz_getexp_ss(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vgetexpss ") }
#define _mm_getexp_round_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vgetexpss %r[n]", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_getexp_round_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vgetexpss %r[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_getexp_round_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vgetexpss %r[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
__NPKCEE_F __m128 _mm_rcp14_ss(__m128 __a, __m128 __b) { __NPKCEE_2(__m128, "vrcp14ss ") }
__NPKCEE_F __m128 _mm_mask_rcp14_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vrcp14ss ") }
__NPKCEE_F __m128 _mm_maskz_rcp14_ss(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vrcp14ss ") }
__NPKCEE_F __m128 _mm_rsqrt14_ss(__m128 __a, __m128 __b) { __NPKCEE_2(__m128, "vrsqrt14ss ") }
__NPKCEE_F __m128 _mm_mask_rsqrt14_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vrsqrt14ss ") }
__NPKCEE_F __m128 _mm_maskz_rsqrt14_ss(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vrsqrt14ss ") }
#define _mm_roundscale_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vrndscaless %[n], ", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_roundscale_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vrndscaless %[n], ", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_roundscale_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vrndscaless %[n], ", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_roundscale_round_ss(__a, __b, __m, __n) __NPKCEE_2NN(__m128, "vrndscaless %[i], %r[n]", (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_mask_roundscale_round_ss(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m128, "vrndscaless %[i], %r[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_maskz_roundscale_round_ss(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m128, "vrndscaless %[i], %r[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_getmant_ss(__a, __b, __m, __s) __NPKCEE_2NN(__m128, "vgetmantss %[i], %r[n]", (__m128)(__a), (__m128)(__b), ((__s) << 2 | (__m)), 4)
#define _mm_mask_getmant_ss(__w, __u, __a, __b, __m, __s) __NPKCEE_2NNM(__m128, "vgetmantss %[i], %r[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), ((__s) << 2 | (__m)), 4)
#define _mm_maskz_getmant_ss(__u, __a, __b, __m, __s) __NPKCEE_2NNZ(__m128, "vgetmantss %[i], %r[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), ((__s) << 2 | (__m)), 4)
#define _mm_getmant_round_ss(__a, __b, __m, __s, __n) __NPKCEE_2NN(__m128, "vgetmantss %[i], %r[n]", (__m128)(__a), (__m128)(__b), ((__s) << 2 | (__m)), (__n))
#define _mm_mask_getmant_round_ss(__w, __u, __a, __b, __m, __s, __n) __NPKCEE_2NNM(__m128, "vgetmantss %[i], %r[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), ((__s) << 2 | (__m)), (__n))
#define _mm_maskz_getmant_round_ss(__u, __a, __b, __m, __s, __n) __NPKCEE_2NNZ(__m128, "vgetmantss %[i], %r[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), ((__s) << 2 | (__m)), (__n))
#define _mm_fixupimm_ss(__a, __b, __c, __n) __NPKCEE_DN(__m128, "vfixupimmss %[n], ", (__m128)(__a), (__m128)(__b), (__m128i)(__c), (__n))
#define _mm_mask_fixupimm_ss(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128, "vfixupimmss %[n], ", (__m128)(__a), (__mmask8)(__u), (__m128)(__b), (__m128i)(__c), (__n))
#define _mm_maskz_fixupimm_ss(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128, "vfixupimmss %[n], ", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m128i)(__c), (__n))
#define _mm_fixupimm_round_ss(__a, __b, __c, __m, __n) __NPKCEE_DNN(__m128, "vfixupimmss %[i], %r[n]", (__m128)(__a), (__m128)(__b), (__m128i)(__c), (__m), (__n))
#define _mm_mask_fixupimm_round_ss(__a, __u, __b, __c, __m, __n) __NPKCEE_DNNM(__m128, "vfixupimmss %[i], %r[n]", (__m128)(__a), (__mmask8)(__u), (__m128)(__b), (__m128i)(__c), (__m), (__n))
#define _mm_maskz_fixupimm_round_ss(__u, __a, __b, __c, __m, __n) __NPKCEE_DNNZ(__m128, "vfixupimmss %[i], %r[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m128i)(__c), (__m), (__n))
__NPKCEE_F __m128 _mm_mask_fmadd_ss(__m128 __a, __mmask8 __u, __m128 __b, __m128 __c) { __NPKCEE_DM("vfmadd213ss ") }
__NPKCEE_F __m128 _mm_maskz_fmadd_ss(__mmask8 __u, __m128 __a, __m128 __b, __m128 __c) { __NPKCEE_DZ("vfmadd213ss ") }
__NPKCEE_F __m128 _mm_mask3_fmadd_ss(__m128 __a, __m128 __b, __m128 __c, __mmask8 __u) { __NPKCEE_D3("vfmadd231ss ") }
#define _mm_fmadd_round_ss(__a, __b, __c, __n) __NPKCEE_DN(__m128, "vfmadd213ss %R[n]", (__m128)(__a), (__m128)(__b), (__m128)(__c), (__n))
#define _mm_mask_fmadd_round_ss(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128, "vfmadd213ss %R[n]", (__m128)(__a), (__mmask8)(__u), (__m128)(__b), (__m128)(__c), (__n))
#define _mm_maskz_fmadd_round_ss(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128, "vfmadd213ss %R[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m128)(__c), (__n))
#define _mm_mask3_fmadd_round_ss(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m128, "vfmadd231ss %R[n]", (__m128)(__a), (__m128)(__b), (__m128)(__c), (__mmask8)(__u), (__n))
__NPKCEE_F __m128 _mm_mask_fmsub_ss(__m128 __a, __mmask8 __u, __m128 __b, __m128 __c) { __NPKCEE_DM("vfmsub213ss ") }
__NPKCEE_F __m128 _mm_maskz_fmsub_ss(__mmask8 __u, __m128 __a, __m128 __b, __m128 __c) { __NPKCEE_DZ("vfmsub213ss ") }
__NPKCEE_F __m128 _mm_mask3_fmsub_ss(__m128 __a, __m128 __b, __m128 __c, __mmask8 __u) { __NPKCEE_D3("vfmsub231ss ") }
#define _mm_fmsub_round_ss(__a, __b, __c, __n) __NPKCEE_DN(__m128, "vfmsub213ss %R[n]", (__m128)(__a), (__m128)(__b), (__m128)(__c), (__n))
#define _mm_mask_fmsub_round_ss(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128, "vfmsub213ss %R[n]", (__m128)(__a), (__mmask8)(__u), (__m128)(__b), (__m128)(__c), (__n))
#define _mm_maskz_fmsub_round_ss(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128, "vfmsub213ss %R[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m128)(__c), (__n))
#define _mm_mask3_fmsub_round_ss(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m128, "vfmsub231ss %R[n]", (__m128)(__a), (__m128)(__b), (__m128)(__c), (__mmask8)(__u), (__n))
__NPKCEE_F __m128 _mm_mask_fnmadd_ss(__m128 __a, __mmask8 __u, __m128 __b, __m128 __c) { __NPKCEE_DM("vfnmadd213ss ") }
__NPKCEE_F __m128 _mm_maskz_fnmadd_ss(__mmask8 __u, __m128 __a, __m128 __b, __m128 __c) { __NPKCEE_DZ("vfnmadd213ss ") }
__NPKCEE_F __m128 _mm_mask3_fnmadd_ss(__m128 __a, __m128 __b, __m128 __c, __mmask8 __u) { __NPKCEE_D3("vfnmadd231ss ") }
#define _mm_fnmadd_round_ss(__a, __b, __c, __n) __NPKCEE_DN(__m128, "vfnmadd213ss %R[n]", (__m128)(__a), (__m128)(__b), (__m128)(__c), (__n))
#define _mm_mask_fnmadd_round_ss(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128, "vfnmadd213ss %R[n]", (__m128)(__a), (__mmask8)(__u), (__m128)(__b), (__m128)(__c), (__n))
#define _mm_maskz_fnmadd_round_ss(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128, "vfnmadd213ss %R[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m128)(__c), (__n))
#define _mm_mask3_fnmadd_round_ss(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m128, "vfnmadd231ss %R[n]", (__m128)(__a), (__m128)(__b), (__m128)(__c), (__mmask8)(__u), (__n))
__NPKCEE_F __m128 _mm_mask_fnmsub_ss(__m128 __a, __mmask8 __u, __m128 __b, __m128 __c) { __NPKCEE_DM("vfnmsub213ss ") }
__NPKCEE_F __m128 _mm_maskz_fnmsub_ss(__mmask8 __u, __m128 __a, __m128 __b, __m128 __c) { __NPKCEE_DZ("vfnmsub213ss ") }
__NPKCEE_F __m128 _mm_mask3_fnmsub_ss(__m128 __a, __m128 __b, __m128 __c, __mmask8 __u) { __NPKCEE_D3("vfnmsub231ss ") }
#define _mm_fnmsub_round_ss(__a, __b, __c, __n) __NPKCEE_DN(__m128, "vfnmsub213ss %R[n]", (__m128)(__a), (__m128)(__b), (__m128)(__c), (__n))
#define _mm_mask_fnmsub_round_ss(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128, "vfnmsub213ss %R[n]", (__m128)(__a), (__mmask8)(__u), (__m128)(__b), (__m128)(__c), (__n))
#define _mm_maskz_fnmsub_round_ss(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128, "vfnmsub213ss %R[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m128)(__c), (__n))
#define _mm_mask3_fnmsub_round_ss(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m128, "vfnmsub231ss %R[n]", (__m128)(__a), (__m128)(__b), (__m128)(__c), (__mmask8)(__u), (__n))
#define _mm_cmp_ss_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vcmpss %[n], ", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_cmp_ss_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vcmpss %[n], ", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_cmp_round_ss_mask(__a, __b, __m, __n) __NPKCEE_K2NN(__mmask8, "vcmpss %[i], %r[n]", (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_mask_cmp_round_ss_mask(__u, __a, __b, __m, __n) __NPKCEE_K2NNM(__mmask8, "vcmpss %[i], %r[n]", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__m), (__n))
#define _mm_comi_round_ss(__a, __b, __m, __n) ((int)_mm_cmp_round_ss_mask((__a), (__b), (__m), (__n)))
__NPKCEE_F __m128 _mm_mask_move_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vmovss ") }
__NPKCEE_F __m128 _mm_maskz_move_ss(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vmovss ") }
__NPKCEE_F __m128 _mm_mask_load_ss(__m128 __w, __mmask8 __u, const float *__p) { typedef float __t __attribute__((__aligned__(1))); __NPKCEE_LM(__t, "vmovss ") }
__NPKCEE_F __m128 _mm_maskz_load_ss(__mmask8 __u, const float *__p) { typedef float __t __attribute__((__aligned__(1))); __NPKCEE_LZ(__m128, "vmovss ", __t) }
__NPKCEE_F void _mm_mask_store_ss(float *__p, __mmask8 __u, __m128 __a) { typedef float __t __attribute__((__aligned__(1))); __NPKCEE_SM(__t, "vmovss ") }
__NPKCEE_F int _mm_cvtss_i32(__m128 __a) { int __r; __asm__("vcvtss2si %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvt_roundss_i32(__a, __n) (__extension__({ int __r; __asm__("vcvtss2si %R2%1, %0" : "=r"(__r) : "v"((__m128)(__a)), "i"(__n)); __r; }))
#define _mm_cvt_roundss_si32(__a, __n) (__extension__({ int __r; __asm__("vcvtss2si %R2%1, %0" : "=r"(__r) : "v"((__m128)(__a)), "i"(__n)); __r; }))
__NPKCEE_F unsigned int _mm_cvtss_u32(__m128 __a) { unsigned int __r; __asm__("vcvtss2usi %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvt_roundss_u32(__a, __n) (__extension__({ unsigned int __r; __asm__("vcvtss2usi %R2%1, %0" : "=r"(__r) : "v"((__m128)(__a)), "i"(__n)); __r; }))
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_F long long _mm_cvtss_i64(__m128 __a) { long long __r; __asm__("vcvtss2si %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvt_roundss_i64(__a, __n) (__extension__({ long long __r; __asm__("vcvtss2si %R2%1, %0" : "=r"(__r) : "v"((__m128)(__a)), "i"(__n)); __r; }))
#define _mm_cvt_roundss_si64(__a, __n) (__extension__({ long long __r; __asm__("vcvtss2si %R2%1, %0" : "=r"(__r) : "v"((__m128)(__a)), "i"(__n)); __r; }))
__NPKCEE_F unsigned long long _mm_cvtss_u64(__m128 __a) { unsigned long long __r; __asm__("vcvtss2usi %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvt_roundss_u64(__a, __n) (__extension__({ unsigned long long __r; __asm__("vcvtss2usi %R2%1, %0" : "=r"(__r) : "v"((__m128)(__a)), "i"(__n)); __r; }))
#endif
__NPKCEE_F int _mm_cvttss_i32(__m128 __a) { int __r; __asm__("vcvttss2si %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtt_roundss_i32(__a, __n) (__extension__({ int __r; __asm__("vcvttss2si %r2%1, %0" : "=r"(__r) : "v"((__m128)(__a)), "i"(__n)); __r; }))
#define _mm_cvtt_roundss_si32(__a, __n) (__extension__({ int __r; __asm__("vcvttss2si %r2%1, %0" : "=r"(__r) : "v"((__m128)(__a)), "i"(__n)); __r; }))
__NPKCEE_F unsigned int _mm_cvttss_u32(__m128 __a) { unsigned int __r; __asm__("vcvttss2usi %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtt_roundss_u32(__a, __n) (__extension__({ unsigned int __r; __asm__("vcvttss2usi %r2%1, %0" : "=r"(__r) : "v"((__m128)(__a)), "i"(__n)); __r; }))
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_F long long _mm_cvttss_i64(__m128 __a) { long long __r; __asm__("vcvttss2si %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtt_roundss_i64(__a, __n) (__extension__({ long long __r; __asm__("vcvttss2si %r2%1, %0" : "=r"(__r) : "v"((__m128)(__a)), "i"(__n)); __r; }))
#define _mm_cvtt_roundss_si64(__a, __n) (__extension__({ long long __r; __asm__("vcvttss2si %r2%1, %0" : "=r"(__r) : "v"((__m128)(__a)), "i"(__n)); __r; }))
__NPKCEE_F unsigned long long _mm_cvttss_u64(__m128 __a) { unsigned long long __r; __asm__("vcvttss2usi %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtt_roundss_u64(__a, __n) (__extension__({ unsigned long long __r; __asm__("vcvttss2usi %r2%1, %0" : "=r"(__r) : "v"((__m128)(__a)), "i"(__n)); __r; }))
#endif
__NPKCEE_F __m128 _mm_cvti32_ss(__m128 __a, int __b) { __m128 __r; __asm__("vcvtsi2ssl %2, %1, %0" : "=v"(__r) : "v"(__a), "r"(__b)); return __r; }
#define _mm_cvt_roundi32_ss(__a, __b, __n) (__extension__({ __m128 __r; __asm__("vcvtsi2ssl %2, %R3%1, %0" : "=v"(__r) : "v"((__m128)(__a)), "r"((int)(__b)), "i"(__n)); __r; }))
#define _mm_cvt_roundsi32_ss(__a, __b, __n) (__extension__({ __m128 __r; __asm__("vcvtsi2ssl %2, %R3%1, %0" : "=v"(__r) : "v"((__m128)(__a)), "r"((int)(__b)), "i"(__n)); __r; }))
__NPKCEE_F __m128 _mm_cvtu32_ss(__m128 __a, unsigned int __b) { __m128 __r; __asm__("vcvtusi2ssl %2, %1, %0" : "=v"(__r) : "v"(__a), "r"(__b)); return __r; }
#define _mm_cvt_roundu32_ss(__a, __b, __n) (__extension__({ __m128 __r; __asm__("vcvtusi2ssl %2, %R3%1, %0" : "=v"(__r) : "v"((__m128)(__a)), "r"((unsigned int)(__b)), "i"(__n)); __r; }))
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_F __m128 _mm_cvti64_ss(__m128 __a, long long __b) { __m128 __r; __asm__("vcvtsi2ssq %2, %1, %0" : "=v"(__r) : "v"(__a), "r"(__b)); return __r; }
#define _mm_cvt_roundi64_ss(__a, __b, __n) (__extension__({ __m128 __r; __asm__("vcvtsi2ssq %2, %R3%1, %0" : "=v"(__r) : "v"((__m128)(__a)), "r"((long long)(__b)), "i"(__n)); __r; }))
#define _mm_cvt_roundsi64_ss(__a, __b, __n) (__extension__({ __m128 __r; __asm__("vcvtsi2ssq %2, %R3%1, %0" : "=v"(__r) : "v"((__m128)(__a)), "r"((long long)(__b)), "i"(__n)); __r; }))
__NPKCEE_F __m128 _mm_cvtu64_ss(__m128 __a, unsigned long long __b) { __m128 __r; __asm__("vcvtusi2ssq %2, %1, %0" : "=v"(__r) : "v"(__a), "r"(__b)); return __r; }
#define _mm_cvt_roundu64_ss(__a, __b, __n) (__extension__({ __m128 __r; __asm__("vcvtusi2ssq %2, %R3%1, %0" : "=v"(__r) : "v"((__m128)(__a)), "r"((unsigned long long)(__b)), "i"(__n)); __r; }))
#endif
__NPKCEE_F __m128d _mm_mask_add_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vaddsd ") }
__NPKCEE_F __m128d _mm_maskz_add_sd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vaddsd ") }
#define _mm_add_round_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vaddsd %R[n]", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_add_round_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vaddsd %R[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_add_round_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vaddsd %R[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
__NPKCEE_F __m128d _mm_mask_sub_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vsubsd ") }
__NPKCEE_F __m128d _mm_maskz_sub_sd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vsubsd ") }
#define _mm_sub_round_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vsubsd %R[n]", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_sub_round_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vsubsd %R[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_sub_round_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vsubsd %R[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
__NPKCEE_F __m128d _mm_mask_mul_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vmulsd ") }
__NPKCEE_F __m128d _mm_maskz_mul_sd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vmulsd ") }
#define _mm_mul_round_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vmulsd %R[n]", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_mul_round_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vmulsd %R[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_mul_round_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vmulsd %R[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
__NPKCEE_F __m128d _mm_mask_div_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vdivsd ") }
__NPKCEE_F __m128d _mm_maskz_div_sd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vdivsd ") }
#define _mm_div_round_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vdivsd %R[n]", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_div_round_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vdivsd %R[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_div_round_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vdivsd %R[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
__NPKCEE_F __m128d _mm_mask_max_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vmaxsd ") }
__NPKCEE_F __m128d _mm_maskz_max_sd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vmaxsd ") }
#define _mm_max_round_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vmaxsd %r[n]", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_max_round_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vmaxsd %r[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_max_round_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vmaxsd %r[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
__NPKCEE_F __m128d _mm_mask_min_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vminsd ") }
__NPKCEE_F __m128d _mm_maskz_min_sd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vminsd ") }
#define _mm_min_round_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vminsd %r[n]", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_min_round_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vminsd %r[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_min_round_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vminsd %r[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
__NPKCEE_F __m128d _mm_mask_sqrt_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vsqrtsd ") }
__NPKCEE_F __m128d _mm_maskz_sqrt_sd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vsqrtsd ") }
#define _mm_sqrt_round_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vsqrtsd %R[n]", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_sqrt_round_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vsqrtsd %R[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_sqrt_round_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vsqrtsd %R[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
__NPKCEE_F __m128d _mm_scalef_sd(__m128d __a, __m128d __b) { __NPKCEE_2(__m128d, "vscalefsd ") }
__NPKCEE_F __m128d _mm_mask_scalef_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vscalefsd ") }
__NPKCEE_F __m128d _mm_maskz_scalef_sd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vscalefsd ") }
#define _mm_scalef_round_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vscalefsd %R[n]", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_scalef_round_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vscalefsd %R[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_scalef_round_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vscalefsd %R[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
__NPKCEE_F __m128d _mm_getexp_sd(__m128d __a, __m128d __b) { __NPKCEE_2(__m128d, "vgetexpsd ") }
__NPKCEE_F __m128d _mm_mask_getexp_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vgetexpsd ") }
__NPKCEE_F __m128d _mm_maskz_getexp_sd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vgetexpsd ") }
#define _mm_getexp_round_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vgetexpsd %r[n]", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_getexp_round_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vgetexpsd %r[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_getexp_round_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vgetexpsd %r[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
__NPKCEE_F __m128d _mm_rcp14_sd(__m128d __a, __m128d __b) { __NPKCEE_2(__m128d, "vrcp14sd ") }
__NPKCEE_F __m128d _mm_mask_rcp14_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vrcp14sd ") }
__NPKCEE_F __m128d _mm_maskz_rcp14_sd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vrcp14sd ") }
__NPKCEE_F __m128d _mm_rsqrt14_sd(__m128d __a, __m128d __b) { __NPKCEE_2(__m128d, "vrsqrt14sd ") }
__NPKCEE_F __m128d _mm_mask_rsqrt14_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vrsqrt14sd ") }
__NPKCEE_F __m128d _mm_maskz_rsqrt14_sd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vrsqrt14sd ") }
#define _mm_roundscale_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vrndscalesd %[n], ", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_roundscale_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vrndscalesd %[n], ", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_roundscale_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vrndscalesd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_roundscale_round_sd(__a, __b, __m, __n) __NPKCEE_2NN(__m128d, "vrndscalesd %[i], %r[n]", (__m128d)(__a), (__m128d)(__b), (__m), (__n))
#define _mm_mask_roundscale_round_sd(__w, __u, __a, __b, __m, __n) __NPKCEE_2NNM(__m128d, "vrndscalesd %[i], %r[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m), (__n))
#define _mm_maskz_roundscale_round_sd(__u, __a, __b, __m, __n) __NPKCEE_2NNZ(__m128d, "vrndscalesd %[i], %r[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m), (__n))
#define _mm_getmant_sd(__a, __b, __m, __s) __NPKCEE_2NN(__m128d, "vgetmantsd %[i], %r[n]", (__m128d)(__a), (__m128d)(__b), ((__s) << 2 | (__m)), 4)
#define _mm_mask_getmant_sd(__w, __u, __a, __b, __m, __s) __NPKCEE_2NNM(__m128d, "vgetmantsd %[i], %r[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), ((__s) << 2 | (__m)), 4)
#define _mm_maskz_getmant_sd(__u, __a, __b, __m, __s) __NPKCEE_2NNZ(__m128d, "vgetmantsd %[i], %r[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), ((__s) << 2 | (__m)), 4)
#define _mm_getmant_round_sd(__a, __b, __m, __s, __n) __NPKCEE_2NN(__m128d, "vgetmantsd %[i], %r[n]", (__m128d)(__a), (__m128d)(__b), ((__s) << 2 | (__m)), (__n))
#define _mm_mask_getmant_round_sd(__w, __u, __a, __b, __m, __s, __n) __NPKCEE_2NNM(__m128d, "vgetmantsd %[i], %r[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), ((__s) << 2 | (__m)), (__n))
#define _mm_maskz_getmant_round_sd(__u, __a, __b, __m, __s, __n) __NPKCEE_2NNZ(__m128d, "vgetmantsd %[i], %r[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), ((__s) << 2 | (__m)), (__n))
#define _mm_fixupimm_sd(__a, __b, __c, __n) __NPKCEE_DN(__m128d, "vfixupimmsd %[n], ", (__m128d)(__a), (__m128d)(__b), (__m128i)(__c), (__n))
#define _mm_mask_fixupimm_sd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128d, "vfixupimmsd %[n], ", (__m128d)(__a), (__mmask8)(__u), (__m128d)(__b), (__m128i)(__c), (__n))
#define _mm_maskz_fixupimm_sd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128d, "vfixupimmsd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m128i)(__c), (__n))
#define _mm_fixupimm_round_sd(__a, __b, __c, __m, __n) __NPKCEE_DNN(__m128d, "vfixupimmsd %[i], %r[n]", (__m128d)(__a), (__m128d)(__b), (__m128i)(__c), (__m), (__n))
#define _mm_mask_fixupimm_round_sd(__a, __u, __b, __c, __m, __n) __NPKCEE_DNNM(__m128d, "vfixupimmsd %[i], %r[n]", (__m128d)(__a), (__mmask8)(__u), (__m128d)(__b), (__m128i)(__c), (__m), (__n))
#define _mm_maskz_fixupimm_round_sd(__u, __a, __b, __c, __m, __n) __NPKCEE_DNNZ(__m128d, "vfixupimmsd %[i], %r[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m128i)(__c), (__m), (__n))
__NPKCEE_F __m128d _mm_mask_fmadd_sd(__m128d __a, __mmask8 __u, __m128d __b, __m128d __c) { __NPKCEE_DM("vfmadd213sd ") }
__NPKCEE_F __m128d _mm_maskz_fmadd_sd(__mmask8 __u, __m128d __a, __m128d __b, __m128d __c) { __NPKCEE_DZ("vfmadd213sd ") }
__NPKCEE_F __m128d _mm_mask3_fmadd_sd(__m128d __a, __m128d __b, __m128d __c, __mmask8 __u) { __NPKCEE_D3("vfmadd231sd ") }
#define _mm_fmadd_round_sd(__a, __b, __c, __n) __NPKCEE_DN(__m128d, "vfmadd213sd %R[n]", (__m128d)(__a), (__m128d)(__b), (__m128d)(__c), (__n))
#define _mm_mask_fmadd_round_sd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128d, "vfmadd213sd %R[n]", (__m128d)(__a), (__mmask8)(__u), (__m128d)(__b), (__m128d)(__c), (__n))
#define _mm_maskz_fmadd_round_sd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128d, "vfmadd213sd %R[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m128d)(__c), (__n))
#define _mm_mask3_fmadd_round_sd(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m128d, "vfmadd231sd %R[n]", (__m128d)(__a), (__m128d)(__b), (__m128d)(__c), (__mmask8)(__u), (__n))
__NPKCEE_F __m128d _mm_mask_fmsub_sd(__m128d __a, __mmask8 __u, __m128d __b, __m128d __c) { __NPKCEE_DM("vfmsub213sd ") }
__NPKCEE_F __m128d _mm_maskz_fmsub_sd(__mmask8 __u, __m128d __a, __m128d __b, __m128d __c) { __NPKCEE_DZ("vfmsub213sd ") }
__NPKCEE_F __m128d _mm_mask3_fmsub_sd(__m128d __a, __m128d __b, __m128d __c, __mmask8 __u) { __NPKCEE_D3("vfmsub231sd ") }
#define _mm_fmsub_round_sd(__a, __b, __c, __n) __NPKCEE_DN(__m128d, "vfmsub213sd %R[n]", (__m128d)(__a), (__m128d)(__b), (__m128d)(__c), (__n))
#define _mm_mask_fmsub_round_sd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128d, "vfmsub213sd %R[n]", (__m128d)(__a), (__mmask8)(__u), (__m128d)(__b), (__m128d)(__c), (__n))
#define _mm_maskz_fmsub_round_sd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128d, "vfmsub213sd %R[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m128d)(__c), (__n))
#define _mm_mask3_fmsub_round_sd(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m128d, "vfmsub231sd %R[n]", (__m128d)(__a), (__m128d)(__b), (__m128d)(__c), (__mmask8)(__u), (__n))
__NPKCEE_F __m128d _mm_mask_fnmadd_sd(__m128d __a, __mmask8 __u, __m128d __b, __m128d __c) { __NPKCEE_DM("vfnmadd213sd ") }
__NPKCEE_F __m128d _mm_maskz_fnmadd_sd(__mmask8 __u, __m128d __a, __m128d __b, __m128d __c) { __NPKCEE_DZ("vfnmadd213sd ") }
__NPKCEE_F __m128d _mm_mask3_fnmadd_sd(__m128d __a, __m128d __b, __m128d __c, __mmask8 __u) { __NPKCEE_D3("vfnmadd231sd ") }
#define _mm_fnmadd_round_sd(__a, __b, __c, __n) __NPKCEE_DN(__m128d, "vfnmadd213sd %R[n]", (__m128d)(__a), (__m128d)(__b), (__m128d)(__c), (__n))
#define _mm_mask_fnmadd_round_sd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128d, "vfnmadd213sd %R[n]", (__m128d)(__a), (__mmask8)(__u), (__m128d)(__b), (__m128d)(__c), (__n))
#define _mm_maskz_fnmadd_round_sd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128d, "vfnmadd213sd %R[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m128d)(__c), (__n))
#define _mm_mask3_fnmadd_round_sd(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m128d, "vfnmadd231sd %R[n]", (__m128d)(__a), (__m128d)(__b), (__m128d)(__c), (__mmask8)(__u), (__n))
__NPKCEE_F __m128d _mm_mask_fnmsub_sd(__m128d __a, __mmask8 __u, __m128d __b, __m128d __c) { __NPKCEE_DM("vfnmsub213sd ") }
__NPKCEE_F __m128d _mm_maskz_fnmsub_sd(__mmask8 __u, __m128d __a, __m128d __b, __m128d __c) { __NPKCEE_DZ("vfnmsub213sd ") }
__NPKCEE_F __m128d _mm_mask3_fnmsub_sd(__m128d __a, __m128d __b, __m128d __c, __mmask8 __u) { __NPKCEE_D3("vfnmsub231sd ") }
#define _mm_fnmsub_round_sd(__a, __b, __c, __n) __NPKCEE_DN(__m128d, "vfnmsub213sd %R[n]", (__m128d)(__a), (__m128d)(__b), (__m128d)(__c), (__n))
#define _mm_mask_fnmsub_round_sd(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128d, "vfnmsub213sd %R[n]", (__m128d)(__a), (__mmask8)(__u), (__m128d)(__b), (__m128d)(__c), (__n))
#define _mm_maskz_fnmsub_round_sd(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128d, "vfnmsub213sd %R[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m128d)(__c), (__n))
#define _mm_mask3_fnmsub_round_sd(__a, __b, __c, __u, __n) __NPKCEE_DN3(__m128d, "vfnmsub231sd %R[n]", (__m128d)(__a), (__m128d)(__b), (__m128d)(__c), (__mmask8)(__u), (__n))
#define _mm_cmp_sd_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vcmpsd %[n], ", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_cmp_sd_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vcmpsd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_cmp_round_sd_mask(__a, __b, __m, __n) __NPKCEE_K2NN(__mmask8, "vcmpsd %[i], %r[n]", (__m128d)(__a), (__m128d)(__b), (__m), (__n))
#define _mm_mask_cmp_round_sd_mask(__u, __a, __b, __m, __n) __NPKCEE_K2NNM(__mmask8, "vcmpsd %[i], %r[n]", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__m), (__n))
#define _mm_comi_round_sd(__a, __b, __m, __n) ((int)_mm_cmp_round_sd_mask((__a), (__b), (__m), (__n)))
__NPKCEE_F __m128d _mm_mask_move_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vmovsd ") }
__NPKCEE_F __m128d _mm_maskz_move_sd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vmovsd ") }
__NPKCEE_F __m128d _mm_mask_load_sd(__m128d __w, __mmask8 __u, const double *__p) { typedef double __t __attribute__((__aligned__(1))); __NPKCEE_LM(__t, "vmovsd ") }
__NPKCEE_F __m128d _mm_maskz_load_sd(__mmask8 __u, const double *__p) { typedef double __t __attribute__((__aligned__(1))); __NPKCEE_LZ(__m128d, "vmovsd ", __t) }
__NPKCEE_F void _mm_mask_store_sd(double *__p, __mmask8 __u, __m128d __a) { typedef double __t __attribute__((__aligned__(1))); __NPKCEE_SM(__t, "vmovsd ") }
__NPKCEE_F int _mm_cvtsd_i32(__m128d __a) { int __r; __asm__("vcvtsd2si %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvt_roundsd_i32(__a, __n) (__extension__({ int __r; __asm__("vcvtsd2si %R2%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), "i"(__n)); __r; }))
#define _mm_cvt_roundsd_si32(__a, __n) (__extension__({ int __r; __asm__("vcvtsd2si %R2%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), "i"(__n)); __r; }))
__NPKCEE_F unsigned int _mm_cvtsd_u32(__m128d __a) { unsigned int __r; __asm__("vcvtsd2usi %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvt_roundsd_u32(__a, __n) (__extension__({ unsigned int __r; __asm__("vcvtsd2usi %R2%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), "i"(__n)); __r; }))
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_F long long _mm_cvtsd_i64(__m128d __a) { long long __r; __asm__("vcvtsd2si %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvt_roundsd_i64(__a, __n) (__extension__({ long long __r; __asm__("vcvtsd2si %R2%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), "i"(__n)); __r; }))
#define _mm_cvt_roundsd_si64(__a, __n) (__extension__({ long long __r; __asm__("vcvtsd2si %R2%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), "i"(__n)); __r; }))
__NPKCEE_F unsigned long long _mm_cvtsd_u64(__m128d __a) { unsigned long long __r; __asm__("vcvtsd2usi %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvt_roundsd_u64(__a, __n) (__extension__({ unsigned long long __r; __asm__("vcvtsd2usi %R2%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), "i"(__n)); __r; }))
#endif
__NPKCEE_F int _mm_cvttsd_i32(__m128d __a) { int __r; __asm__("vcvttsd2si %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtt_roundsd_i32(__a, __n) (__extension__({ int __r; __asm__("vcvttsd2si %r2%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), "i"(__n)); __r; }))
#define _mm_cvtt_roundsd_si32(__a, __n) (__extension__({ int __r; __asm__("vcvttsd2si %r2%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), "i"(__n)); __r; }))
__NPKCEE_F unsigned int _mm_cvttsd_u32(__m128d __a) { unsigned int __r; __asm__("vcvttsd2usi %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtt_roundsd_u32(__a, __n) (__extension__({ unsigned int __r; __asm__("vcvttsd2usi %r2%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), "i"(__n)); __r; }))
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_F long long _mm_cvttsd_i64(__m128d __a) { long long __r; __asm__("vcvttsd2si %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtt_roundsd_i64(__a, __n) (__extension__({ long long __r; __asm__("vcvttsd2si %r2%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), "i"(__n)); __r; }))
#define _mm_cvtt_roundsd_si64(__a, __n) (__extension__({ long long __r; __asm__("vcvttsd2si %r2%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), "i"(__n)); __r; }))
__NPKCEE_F unsigned long long _mm_cvttsd_u64(__m128d __a) { unsigned long long __r; __asm__("vcvttsd2usi %1, %0" : "=r"(__r) : "v"(__a)); return __r; }
#define _mm_cvtt_roundsd_u64(__a, __n) (__extension__({ unsigned long long __r; __asm__("vcvttsd2usi %r2%1, %0" : "=r"(__r) : "v"((__m128d)(__a)), "i"(__n)); __r; }))
#endif
__NPKCEE_F __m128d _mm_cvti32_sd(__m128d __a, int __b) { __m128d __r; __asm__("vcvtsi2sdl %2, %1, %0" : "=v"(__r) : "v"(__a), "r"(__b)); return __r; }
__NPKCEE_F __m128d _mm_cvtu32_sd(__m128d __a, unsigned int __b) { __m128d __r; __asm__("vcvtusi2sdl %2, %1, %0" : "=v"(__r) : "v"(__a), "r"(__b)); return __r; }
#ifdef __x86_64__          // a register of 64 bits
__NPKCEE_F __m128d _mm_cvti64_sd(__m128d __a, long long __b) { __m128d __r; __asm__("vcvtsi2sdq %2, %1, %0" : "=v"(__r) : "v"(__a), "r"(__b)); return __r; }
#define _mm_cvt_roundi64_sd(__a, __b, __n) (__extension__({ __m128d __r; __asm__("vcvtsi2sdq %2, %R3%1, %0" : "=v"(__r) : "v"((__m128d)(__a)), "r"((long long)(__b)), "i"(__n)); __r; }))
#define _mm_cvt_roundsi64_sd(__a, __b, __n) (__extension__({ __m128d __r; __asm__("vcvtsi2sdq %2, %R3%1, %0" : "=v"(__r) : "v"((__m128d)(__a)), "r"((long long)(__b)), "i"(__n)); __r; }))
__NPKCEE_F __m128d _mm_cvtu64_sd(__m128d __a, unsigned long long __b) { __m128d __r; __asm__("vcvtusi2sdq %2, %1, %0" : "=v"(__r) : "v"(__a), "r"(__b)); return __r; }
#define _mm_cvt_roundu64_sd(__a, __b, __n) (__extension__({ __m128d __r; __asm__("vcvtusi2sdq %2, %R3%1, %0" : "=v"(__r) : "v"((__m128d)(__a)), "r"((unsigned long long)(__b)), "i"(__n)); __r; }))
#endif
__NPKCEE_F __m128d _mm_mask_cvtss_sd(__m128d __w, __mmask8 __u, __m128d __a, __m128 __b) { __NPKCEE_2M("vcvtss2sd ") }
__NPKCEE_F __m128d _mm_maskz_cvtss_sd(__mmask8 __u, __m128d __a, __m128 __b) { __NPKCEE_2Z(__m128d, "vcvtss2sd ") }
__NPKCEE_F __m128 _mm_mask_cvtsd_ss(__m128 __w, __mmask8 __u, __m128 __a, __m128d __b) { __NPKCEE_2M("vcvtsd2ss ") }
__NPKCEE_F __m128 _mm_maskz_cvtsd_ss(__mmask8 __u, __m128 __a, __m128d __b) { __NPKCEE_2Z(__m128, "vcvtsd2ss ") }
#define _mm_cvt_roundss_sd(__a, __b, __n) __NPKCEE_2N(__m128d, "vcvtss2sd %r[n]", (__m128d)(__a), (__m128)(__b), (__n))
#define _mm_mask_cvt_roundss_sd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vcvtss2sd %r[n]", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128)(__b), (__n))
#define _mm_maskz_cvt_roundss_sd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vcvtss2sd %r[n]", (__mmask8)(__u), (__m128d)(__a), (__m128)(__b), (__n))
#define _mm_cvt_roundsd_ss(__a, __b, __n) __NPKCEE_2N(__m128, "vcvtsd2ss %R[n]", (__m128)(__a), (__m128d)(__b), (__n))
#define _mm_mask_cvt_roundsd_ss(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vcvtsd2ss %R[n]", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_cvt_roundsd_ss(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vcvtsd2ss %R[n]", (__mmask8)(__u), (__m128)(__a), (__m128d)(__b), (__n))
__NPKCEE_F float _mm512_cvtss_f32(__m512 __a) { return __a[0]; }
__NPKCEE_F double _mm512_cvtsd_f64(__m512d __a) { return __a[0]; }
__NPKCEE_F int _mm512_cvtsi512_si32(__m512i __a) { return ((__v16si)__a)[0]; }

// --- arithmetic with whole numbers --------------------------------------------------------------------------------
__NPKCEE_F __m512i _mm512_add_epi32(__m512i __a, __m512i __b) { return (__m512i)((__v16su)__a + (__v16su)__b); }
__NPKCEE_F __m512i _mm512_mask_add_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_add_epi32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_add_epi32(__mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_add_epi32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_add_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_add_epi32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_add_epi32(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_add_epi32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_add_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_add_epi32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_add_epi32(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_add_epi32(__a, __b), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_sub_epi32(__m512i __a, __m512i __b) { return (__m512i)((__v16su)__a - (__v16su)__b); }
__NPKCEE_F __m512i _mm512_mask_sub_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_sub_epi32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_sub_epi32(__mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_sub_epi32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_sub_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_sub_epi32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_sub_epi32(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_sub_epi32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_sub_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_sub_epi32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_sub_epi32(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_sub_epi32(__a, __b), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_add_epi64(__m512i __a, __m512i __b) { return (__m512i)((__v8du)__a + (__v8du)__b); }
__NPKCEE_F __m512i _mm512_mask_add_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_add_epi64(__a, __b), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_add_epi64(__mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_add_epi64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_add_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_add_epi64(__a, __b), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_add_epi64(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_add_epi64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_add_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_add_epi64(__a, __b), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_add_epi64(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_add_epi64(__a, __b), (__v2di){ 0 }); }
__NPKCEE_F __m512i _mm512_sub_epi64(__m512i __a, __m512i __b) { return (__m512i)((__v8du)__a - (__v8du)__b); }
__NPKCEE_F __m512i _mm512_mask_sub_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_sub_epi64(__a, __b), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_sub_epi64(__mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_sub_epi64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_sub_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_sub_epi64(__a, __b), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_sub_epi64(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_sub_epi64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_sub_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_sub_epi64(__a, __b), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_sub_epi64(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_sub_epi64(__a, __b), (__v2di){ 0 }); }
__NPKCEE_F __m512i _mm512_mullo_epi32(__m512i __a, __m512i __b) { return (__m512i)((__v16su)__a * (__v16su)__b); }
__NPKCEE_F __m512i _mm512_mask_mullo_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_mullo_epi32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_mullo_epi32(__mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_mullo_epi32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_mullo_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_mullo_epi32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_mullo_epi32(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_mullo_epi32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_mullo_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_mullo_epi32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_mullo_epi32(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_mullo_epi32(__a, __b), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_mullox_epi64(__m512i __a, __m512i __b) { return (__m512i)((__v8du)__a * (__v8du)__b); }
__NPKCEE_F __m512i _mm512_mask_mullox_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { return _mm512_mask_mov_epi64(__w, __u, _mm512_mullox_epi64(__a, __b)); }
__NPKCEE_F __m512i _mm512_mul_epi32(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpmuldq ") }
__NPKCEE_F __m512i _mm512_mask_mul_epi32(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpmuldq ") }
__NPKCEE_F __m512i _mm512_maskz_mul_epi32(__mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpmuldq ") }
__NPKCEE_VL __m256i _mm256_mask_mul_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpmuldq ") }
__NPKCEE_VL __m256i _mm256_maskz_mul_epi32(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpmuldq ") }
__NPKCEE_VL __m128i _mm_mask_mul_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpmuldq ") }
__NPKCEE_VL __m128i _mm_maskz_mul_epi32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpmuldq ") }
__NPKCEE_F __m512i _mm512_mul_epu32(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpmuludq ") }
__NPKCEE_F __m512i _mm512_mask_mul_epu32(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpmuludq ") }
__NPKCEE_F __m512i _mm512_maskz_mul_epu32(__mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpmuludq ") }
__NPKCEE_VL __m256i _mm256_mask_mul_epu32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpmuludq ") }
__NPKCEE_VL __m256i _mm256_maskz_mul_epu32(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpmuludq ") }
__NPKCEE_VL __m128i _mm_mask_mul_epu32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpmuludq ") }
__NPKCEE_VL __m128i _mm_maskz_mul_epu32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpmuludq ") }
__NPKCEE_F __m512i _mm512_max_epi32(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v16si)__a > (__v16si)__b), (__v16si)__a, (__v16si)__b); }
__NPKCEE_F __m512i _mm512_mask_max_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_max_epi32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_max_epi32(__mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_max_epi32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_max_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_max_epi32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_max_epi32(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_max_epi32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_max_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_max_epi32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_max_epi32(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_max_epi32(__a, __b), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_min_epi32(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v16si)__a < (__v16si)__b), (__v16si)__a, (__v16si)__b); }
__NPKCEE_F __m512i _mm512_mask_min_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_min_epi32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_min_epi32(__mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_min_epi32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_min_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_min_epi32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_min_epi32(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_min_epi32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_min_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_min_epi32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_min_epi32(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_min_epi32(__a, __b), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_max_epi64(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v8di)__a > (__v8di)__b), (__v8di)__a, (__v8di)__b); }
__NPKCEE_VL __m256i _mm256_max_epi64(__m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v4di)__a > (__v4di)__b), (__v4di)__a, (__v4di)__b); }
__NPKCEE_VL __m128i _mm_max_epi64(__m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v2di)__a > (__v2di)__b), (__v2di)__a, (__v2di)__b); }
__NPKCEE_F __m512i _mm512_mask_max_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_max_epi64(__a, __b), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_max_epi64(__mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_max_epi64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_max_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_max_epi64(__a, __b), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_max_epi64(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_max_epi64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_max_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_max_epi64(__a, __b), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_max_epi64(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_max_epi64(__a, __b), (__v2di){ 0 }); }
__NPKCEE_F __m512i _mm512_min_epi64(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v8di)__a < (__v8di)__b), (__v8di)__a, (__v8di)__b); }
__NPKCEE_VL __m256i _mm256_min_epi64(__m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v4di)__a < (__v4di)__b), (__v4di)__a, (__v4di)__b); }
__NPKCEE_VL __m128i _mm_min_epi64(__m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v2di)__a < (__v2di)__b), (__v2di)__a, (__v2di)__b); }
__NPKCEE_F __m512i _mm512_mask_min_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_min_epi64(__a, __b), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_min_epi64(__mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_min_epi64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_min_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_min_epi64(__a, __b), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_min_epi64(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_min_epi64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_min_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_min_epi64(__a, __b), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_min_epi64(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_min_epi64(__a, __b), (__v2di){ 0 }); }
__NPKCEE_F __m512i _mm512_max_epu32(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v16su)__a > (__v16su)__b), (__v16su)__a, (__v16su)__b); }
__NPKCEE_F __m512i _mm512_mask_max_epu32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_max_epu32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_max_epu32(__mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_max_epu32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_max_epu32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_max_epu32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_max_epu32(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_max_epu32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_max_epu32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_max_epu32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_max_epu32(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_max_epu32(__a, __b), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_min_epu32(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v16su)__a < (__v16su)__b), (__v16su)__a, (__v16su)__b); }
__NPKCEE_F __m512i _mm512_mask_min_epu32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_min_epu32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_min_epu32(__mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_min_epu32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_min_epu32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_min_epu32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_min_epu32(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_min_epu32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_min_epu32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_min_epu32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_min_epu32(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_min_epu32(__a, __b), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_max_epu64(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v8du)__a > (__v8du)__b), (__v8du)__a, (__v8du)__b); }
__NPKCEE_VL __m256i _mm256_max_epu64(__m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v4du)__a > (__v4du)__b), (__v4du)__a, (__v4du)__b); }
__NPKCEE_VL __m128i _mm_max_epu64(__m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v2du)__a > (__v2du)__b), (__v2du)__a, (__v2du)__b); }
__NPKCEE_F __m512i _mm512_mask_max_epu64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_max_epu64(__a, __b), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_max_epu64(__mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_max_epu64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_max_epu64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_max_epu64(__a, __b), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_max_epu64(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_max_epu64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_max_epu64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_max_epu64(__a, __b), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_max_epu64(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_max_epu64(__a, __b), (__v2di){ 0 }); }
__NPKCEE_F __m512i _mm512_min_epu64(__m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v8du)__a < (__v8du)__b), (__v8du)__a, (__v8du)__b); }
__NPKCEE_VL __m256i _mm256_min_epu64(__m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v4du)__a < (__v4du)__b), (__v4du)__a, (__v4du)__b); }
__NPKCEE_VL __m128i _mm_min_epu64(__m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__builtin_npkcee_mask((__v2du)__a < (__v2du)__b), (__v2du)__a, (__v2du)__b); }
__NPKCEE_F __m512i _mm512_mask_min_epu64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_min_epu64(__a, __b), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_min_epu64(__mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_min_epu64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_min_epu64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_min_epu64(__a, __b), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_min_epu64(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_min_epu64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_min_epu64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_min_epu64(__a, __b), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_min_epu64(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_min_epu64(__a, __b), (__v2di){ 0 }); }
__NPKCEE_F __m512i _mm512_abs_epi32(__m512i __a) { __NPKCEE_1(__m512i, "vpabsd ") }
__NPKCEE_F __m512i _mm512_mask_abs_epi32(__m512i __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vpabsd ") }
__NPKCEE_F __m512i _mm512_maskz_abs_epi32(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpabsd ") }
__NPKCEE_VL __m256i _mm256_mask_abs_epi32(__m256i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpabsd ") }
__NPKCEE_VL __m256i _mm256_maskz_abs_epi32(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpabsd ") }
__NPKCEE_VL __m128i _mm_mask_abs_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpabsd ") }
__NPKCEE_VL __m128i _mm_maskz_abs_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpabsd ") }
__NPKCEE_F __m512i _mm512_and_epi32(__m512i __a, __m512i __b) { return __a & __b; }
__NPKCEE_VL __m256i _mm256_and_epi32(__m256i __a, __m256i __b) { return __a & __b; }
__NPKCEE_VL __m128i _mm_and_epi32(__m128i __a, __m128i __b) { return __a & __b; }
__NPKCEE_F __m512i _mm512_mask_and_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_and_epi32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_and_epi32(__mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_and_epi32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_and_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_and_epi32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_and_epi32(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_and_epi32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_and_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_and_epi32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_and_epi32(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_and_epi32(__a, __b), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_or_epi32(__m512i __a, __m512i __b) { return __a | __b; }
__NPKCEE_VL __m256i _mm256_or_epi32(__m256i __a, __m256i __b) { return __a | __b; }
__NPKCEE_VL __m128i _mm_or_epi32(__m128i __a, __m128i __b) { return __a | __b; }
__NPKCEE_F __m512i _mm512_mask_or_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_or_epi32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_or_epi32(__mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_or_epi32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_or_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_or_epi32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_or_epi32(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_or_epi32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_or_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_or_epi32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_or_epi32(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_or_epi32(__a, __b), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_xor_epi32(__m512i __a, __m512i __b) { return __a ^ __b; }
__NPKCEE_VL __m256i _mm256_xor_epi32(__m256i __a, __m256i __b) { return __a ^ __b; }
__NPKCEE_VL __m128i _mm_xor_epi32(__m128i __a, __m128i __b) { return __a ^ __b; }
__NPKCEE_F __m512i _mm512_mask_xor_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_xor_epi32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_xor_epi32(__mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_xor_epi32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_xor_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_xor_epi32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_xor_epi32(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_xor_epi32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_xor_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_xor_epi32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_xor_epi32(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_xor_epi32(__a, __b), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_andnot_epi32(__m512i __a, __m512i __b) { return ~__a & __b; }
__NPKCEE_VL __m256i _mm256_andnot_epi32(__m256i __a, __m256i __b) { return ~__a & __b; }
__NPKCEE_VL __m128i _mm_andnot_epi32(__m128i __a, __m128i __b) { return ~__a & __b; }
__NPKCEE_F __m512i _mm512_mask_andnot_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_andnot_epi32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_andnot_epi32(__mmask16 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_andnot_epi32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_andnot_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_andnot_epi32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_andnot_epi32(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_andnot_epi32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_andnot_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_andnot_epi32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_andnot_epi32(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_andnot_epi32(__a, __b), (__v4si){ 0 }); }
#define _mm512_rol_epi32(__a, __n) __NPKCEE_1N(__m512i, "vprold %[n], ", (__m512i)(__a), (__n))
#define _mm512_mask_rol_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vprold %[n], ", (__m512i)(__w), (__mmask16)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_rol_epi32(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vprold %[n], ", (__mmask16)(__u), (__m512i)(__a), (__n))
#define _mm256_rol_epi32(__a, __n) __NPKCEE_1N(__m256i, "vprold %[n], ", (__m256i)(__a), (__n))
#define _mm256_mask_rol_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vprold %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm256_maskz_rol_epi32(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vprold %[n], ", (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm_rol_epi32(__a, __n) __NPKCEE_1N(__m128i, "vprold %[n], ", (__m128i)(__a), (__n))
#define _mm_mask_rol_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m128i, "vprold %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__n))
#define _mm_maskz_rol_epi32(__u, __a, __n) __NPKCEE_1NZ(__m128i, "vprold %[n], ", (__mmask8)(__u), (__m128i)(__a), (__n))
__NPKCEE_F __m512i _mm512_rolv_epi32(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vprolvd ") }
__NPKCEE_F __m512i _mm512_mask_rolv_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vprolvd ") }
__NPKCEE_F __m512i _mm512_maskz_rolv_epi32(__mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vprolvd ") }
__NPKCEE_VL __m256i _mm256_rolv_epi32(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vprolvd ") }
__NPKCEE_VL __m256i _mm256_mask_rolv_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vprolvd ") }
__NPKCEE_VL __m256i _mm256_maskz_rolv_epi32(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vprolvd ") }
__NPKCEE_VL __m128i _mm_rolv_epi32(__m128i __a, __m128i __b) { __NPKCEE_2(__m128i, "vprolvd ") }
__NPKCEE_VL __m128i _mm_mask_rolv_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vprolvd ") }
__NPKCEE_VL __m128i _mm_maskz_rolv_epi32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vprolvd ") }
#define _mm512_ror_epi32(__a, __n) __NPKCEE_1N(__m512i, "vprord %[n], ", (__m512i)(__a), (__n))
#define _mm512_mask_ror_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vprord %[n], ", (__m512i)(__w), (__mmask16)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_ror_epi32(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vprord %[n], ", (__mmask16)(__u), (__m512i)(__a), (__n))
#define _mm256_ror_epi32(__a, __n) __NPKCEE_1N(__m256i, "vprord %[n], ", (__m256i)(__a), (__n))
#define _mm256_mask_ror_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vprord %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm256_maskz_ror_epi32(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vprord %[n], ", (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm_ror_epi32(__a, __n) __NPKCEE_1N(__m128i, "vprord %[n], ", (__m128i)(__a), (__n))
#define _mm_mask_ror_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m128i, "vprord %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__n))
#define _mm_maskz_ror_epi32(__u, __a, __n) __NPKCEE_1NZ(__m128i, "vprord %[n], ", (__mmask8)(__u), (__m128i)(__a), (__n))
__NPKCEE_F __m512i _mm512_rorv_epi32(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vprorvd ") }
__NPKCEE_F __m512i _mm512_mask_rorv_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vprorvd ") }
__NPKCEE_F __m512i _mm512_maskz_rorv_epi32(__mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vprorvd ") }
__NPKCEE_VL __m256i _mm256_rorv_epi32(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vprorvd ") }
__NPKCEE_VL __m256i _mm256_mask_rorv_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vprorvd ") }
__NPKCEE_VL __m256i _mm256_maskz_rorv_epi32(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vprorvd ") }
__NPKCEE_VL __m128i _mm_rorv_epi32(__m128i __a, __m128i __b) { __NPKCEE_2(__m128i, "vprorvd ") }
__NPKCEE_VL __m128i _mm_mask_rorv_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vprorvd ") }
__NPKCEE_VL __m128i _mm_maskz_rorv_epi32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vprorvd ") }
__NPKCEE_F __m512i _mm512_sllv_epi32(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsllvd ") }
__NPKCEE_F __m512i _mm512_mask_sllv_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpsllvd ") }
__NPKCEE_F __m512i _mm512_maskz_sllv_epi32(__mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpsllvd ") }
__NPKCEE_VL __m256i _mm256_mask_sllv_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpsllvd ") }
__NPKCEE_VL __m256i _mm256_maskz_sllv_epi32(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpsllvd ") }
__NPKCEE_VL __m128i _mm_mask_sllv_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsllvd ") }
__NPKCEE_VL __m128i _mm_maskz_sllv_epi32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsllvd ") }
__NPKCEE_F __m512i _mm512_srlv_epi32(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsrlvd ") }
__NPKCEE_F __m512i _mm512_mask_srlv_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpsrlvd ") }
__NPKCEE_F __m512i _mm512_maskz_srlv_epi32(__mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpsrlvd ") }
__NPKCEE_VL __m256i _mm256_mask_srlv_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpsrlvd ") }
__NPKCEE_VL __m256i _mm256_maskz_srlv_epi32(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpsrlvd ") }
__NPKCEE_VL __m128i _mm_mask_srlv_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsrlvd ") }
__NPKCEE_VL __m128i _mm_maskz_srlv_epi32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsrlvd ") }
__NPKCEE_F __m512i _mm512_srav_epi32(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsravd ") }
__NPKCEE_F __m512i _mm512_mask_srav_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpsravd ") }
__NPKCEE_F __m512i _mm512_maskz_srav_epi32(__mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpsravd ") }
__NPKCEE_VL __m256i _mm256_mask_srav_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpsravd ") }
__NPKCEE_VL __m256i _mm256_maskz_srav_epi32(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpsravd ") }
__NPKCEE_VL __m128i _mm_mask_srav_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsravd ") }
__NPKCEE_VL __m128i _mm_maskz_srav_epi32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsravd ") }
#define _mm512_ternarylogic_epi32(__a, __b, __c, __n) __NPKCEE_DN(__m512i, "vpternlogd %[n], ", (__m512i)(__a), (__m512i)(__b), (__m512i)(__c), (__n))
#define _mm512_mask_ternarylogic_epi32(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512i, "vpternlogd %[n], ", (__m512i)(__a), (__mmask16)(__u), (__m512i)(__b), (__m512i)(__c), (__n))
#define _mm512_maskz_ternarylogic_epi32(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512i, "vpternlogd %[n], ", (__mmask16)(__u), (__m512i)(__a), (__m512i)(__b), (__m512i)(__c), (__n))
#define _mm256_ternarylogic_epi32(__a, __b, __c, __n) __NPKCEE_DN(__m256i, "vpternlogd %[n], ", (__m256i)(__a), (__m256i)(__b), (__m256i)(__c), (__n))
#define _mm256_mask_ternarylogic_epi32(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m256i, "vpternlogd %[n], ", (__m256i)(__a), (__mmask8)(__u), (__m256i)(__b), (__m256i)(__c), (__n))
#define _mm256_maskz_ternarylogic_epi32(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m256i, "vpternlogd %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__m256i)(__c), (__n))
#define _mm_ternarylogic_epi32(__a, __b, __c, __n) __NPKCEE_DN(__m128i, "vpternlogd %[n], ", (__m128i)(__a), (__m128i)(__b), (__m128i)(__c), (__n))
#define _mm_mask_ternarylogic_epi32(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128i, "vpternlogd %[n], ", (__m128i)(__a), (__mmask8)(__u), (__m128i)(__b), (__m128i)(__c), (__n))
#define _mm_maskz_ternarylogic_epi32(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128i, "vpternlogd %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__m128i)(__c), (__n))
__NPKCEE_F __m512i _mm512_abs_epi64(__m512i __a) { __NPKCEE_1(__m512i, "vpabsq ") }
__NPKCEE_F __m512i _mm512_mask_abs_epi64(__m512i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpabsq ") }
__NPKCEE_F __m512i _mm512_maskz_abs_epi64(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m512i, "vpabsq ") }
__NPKCEE_VL __m256i _mm256_abs_epi64(__m256i __a) { __NPKCEE_1(__m256i, "vpabsq ") }
__NPKCEE_VL __m256i _mm256_mask_abs_epi64(__m256i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpabsq ") }
__NPKCEE_VL __m256i _mm256_maskz_abs_epi64(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256i, "vpabsq ") }
__NPKCEE_VL __m128i _mm_abs_epi64(__m128i __a) { __NPKCEE_1(__m128i, "vpabsq ") }
__NPKCEE_VL __m128i _mm_mask_abs_epi64(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpabsq ") }
__NPKCEE_VL __m128i _mm_maskz_abs_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpabsq ") }
__NPKCEE_F __m512i _mm512_and_epi64(__m512i __a, __m512i __b) { return __a & __b; }
__NPKCEE_VL __m256i _mm256_and_epi64(__m256i __a, __m256i __b) { return __a & __b; }
__NPKCEE_VL __m128i _mm_and_epi64(__m128i __a, __m128i __b) { return __a & __b; }
__NPKCEE_F __m512i _mm512_mask_and_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_and_epi64(__a, __b), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_and_epi64(__mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_and_epi64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_and_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_and_epi64(__a, __b), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_and_epi64(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_and_epi64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_and_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_and_epi64(__a, __b), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_and_epi64(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_and_epi64(__a, __b), (__v2di){ 0 }); }
__NPKCEE_F __m512i _mm512_and_si512(__m512i __a, __m512i __b) { return __a & __b; }
__NPKCEE_F __m512i _mm512_or_epi64(__m512i __a, __m512i __b) { return __a | __b; }
__NPKCEE_VL __m256i _mm256_or_epi64(__m256i __a, __m256i __b) { return __a | __b; }
__NPKCEE_VL __m128i _mm_or_epi64(__m128i __a, __m128i __b) { return __a | __b; }
__NPKCEE_F __m512i _mm512_mask_or_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_or_epi64(__a, __b), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_or_epi64(__mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_or_epi64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_or_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_or_epi64(__a, __b), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_or_epi64(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_or_epi64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_or_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_or_epi64(__a, __b), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_or_epi64(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_or_epi64(__a, __b), (__v2di){ 0 }); }
__NPKCEE_F __m512i _mm512_or_si512(__m512i __a, __m512i __b) { return __a | __b; }
__NPKCEE_F __m512i _mm512_xor_epi64(__m512i __a, __m512i __b) { return __a ^ __b; }
__NPKCEE_VL __m256i _mm256_xor_epi64(__m256i __a, __m256i __b) { return __a ^ __b; }
__NPKCEE_VL __m128i _mm_xor_epi64(__m128i __a, __m128i __b) { return __a ^ __b; }
__NPKCEE_F __m512i _mm512_mask_xor_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_xor_epi64(__a, __b), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_xor_epi64(__mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_xor_epi64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_xor_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_xor_epi64(__a, __b), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_xor_epi64(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_xor_epi64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_xor_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_xor_epi64(__a, __b), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_xor_epi64(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_xor_epi64(__a, __b), (__v2di){ 0 }); }
__NPKCEE_F __m512i _mm512_xor_si512(__m512i __a, __m512i __b) { return __a ^ __b; }
__NPKCEE_F __m512i _mm512_andnot_epi64(__m512i __a, __m512i __b) { return ~__a & __b; }
__NPKCEE_VL __m256i _mm256_andnot_epi64(__m256i __a, __m256i __b) { return ~__a & __b; }
__NPKCEE_VL __m128i _mm_andnot_epi64(__m128i __a, __m128i __b) { return ~__a & __b; }
__NPKCEE_F __m512i _mm512_mask_andnot_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_andnot_epi64(__a, __b), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_andnot_epi64(__mmask8 __u, __m512i __a, __m512i __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_andnot_epi64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_andnot_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_andnot_epi64(__a, __b), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_andnot_epi64(__mmask8 __u, __m256i __a, __m256i __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_andnot_epi64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_andnot_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_andnot_epi64(__a, __b), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_andnot_epi64(__mmask8 __u, __m128i __a, __m128i __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_andnot_epi64(__a, __b), (__v2di){ 0 }); }
__NPKCEE_F __m512i _mm512_andnot_si512(__m512i __a, __m512i __b) { return ~__a & __b; }
#define _mm512_rol_epi64(__a, __n) __NPKCEE_1N(__m512i, "vprolq %[n], ", (__m512i)(__a), (__n))
#define _mm512_mask_rol_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vprolq %[n], ", (__m512i)(__w), (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_rol_epi64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vprolq %[n], ", (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm256_rol_epi64(__a, __n) __NPKCEE_1N(__m256i, "vprolq %[n], ", (__m256i)(__a), (__n))
#define _mm256_mask_rol_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vprolq %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm256_maskz_rol_epi64(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vprolq %[n], ", (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm_rol_epi64(__a, __n) __NPKCEE_1N(__m128i, "vprolq %[n], ", (__m128i)(__a), (__n))
#define _mm_mask_rol_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m128i, "vprolq %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__n))
#define _mm_maskz_rol_epi64(__u, __a, __n) __NPKCEE_1NZ(__m128i, "vprolq %[n], ", (__mmask8)(__u), (__m128i)(__a), (__n))
__NPKCEE_F __m512i _mm512_rolv_epi64(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vprolvq ") }
__NPKCEE_F __m512i _mm512_mask_rolv_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vprolvq ") }
__NPKCEE_F __m512i _mm512_maskz_rolv_epi64(__mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vprolvq ") }
__NPKCEE_VL __m256i _mm256_rolv_epi64(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vprolvq ") }
__NPKCEE_VL __m256i _mm256_mask_rolv_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vprolvq ") }
__NPKCEE_VL __m256i _mm256_maskz_rolv_epi64(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vprolvq ") }
__NPKCEE_VL __m128i _mm_rolv_epi64(__m128i __a, __m128i __b) { __NPKCEE_2(__m128i, "vprolvq ") }
__NPKCEE_VL __m128i _mm_mask_rolv_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vprolvq ") }
__NPKCEE_VL __m128i _mm_maskz_rolv_epi64(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vprolvq ") }
#define _mm512_ror_epi64(__a, __n) __NPKCEE_1N(__m512i, "vprorq %[n], ", (__m512i)(__a), (__n))
#define _mm512_mask_ror_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vprorq %[n], ", (__m512i)(__w), (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_ror_epi64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vprorq %[n], ", (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm256_ror_epi64(__a, __n) __NPKCEE_1N(__m256i, "vprorq %[n], ", (__m256i)(__a), (__n))
#define _mm256_mask_ror_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vprorq %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm256_maskz_ror_epi64(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vprorq %[n], ", (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm_ror_epi64(__a, __n) __NPKCEE_1N(__m128i, "vprorq %[n], ", (__m128i)(__a), (__n))
#define _mm_mask_ror_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m128i, "vprorq %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__n))
#define _mm_maskz_ror_epi64(__u, __a, __n) __NPKCEE_1NZ(__m128i, "vprorq %[n], ", (__mmask8)(__u), (__m128i)(__a), (__n))
__NPKCEE_F __m512i _mm512_rorv_epi64(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vprorvq ") }
__NPKCEE_F __m512i _mm512_mask_rorv_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vprorvq ") }
__NPKCEE_F __m512i _mm512_maskz_rorv_epi64(__mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vprorvq ") }
__NPKCEE_VL __m256i _mm256_rorv_epi64(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vprorvq ") }
__NPKCEE_VL __m256i _mm256_mask_rorv_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vprorvq ") }
__NPKCEE_VL __m256i _mm256_maskz_rorv_epi64(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vprorvq ") }
__NPKCEE_VL __m128i _mm_rorv_epi64(__m128i __a, __m128i __b) { __NPKCEE_2(__m128i, "vprorvq ") }
__NPKCEE_VL __m128i _mm_mask_rorv_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vprorvq ") }
__NPKCEE_VL __m128i _mm_maskz_rorv_epi64(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vprorvq ") }
__NPKCEE_F __m512i _mm512_sllv_epi64(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsllvq ") }
__NPKCEE_F __m512i _mm512_mask_sllv_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpsllvq ") }
__NPKCEE_F __m512i _mm512_maskz_sllv_epi64(__mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpsllvq ") }
__NPKCEE_VL __m256i _mm256_mask_sllv_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpsllvq ") }
__NPKCEE_VL __m256i _mm256_maskz_sllv_epi64(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpsllvq ") }
__NPKCEE_VL __m128i _mm_mask_sllv_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsllvq ") }
__NPKCEE_VL __m128i _mm_maskz_sllv_epi64(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsllvq ") }
__NPKCEE_F __m512i _mm512_srlv_epi64(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsrlvq ") }
__NPKCEE_F __m512i _mm512_mask_srlv_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpsrlvq ") }
__NPKCEE_F __m512i _mm512_maskz_srlv_epi64(__mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpsrlvq ") }
__NPKCEE_VL __m256i _mm256_mask_srlv_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpsrlvq ") }
__NPKCEE_VL __m256i _mm256_maskz_srlv_epi64(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpsrlvq ") }
__NPKCEE_VL __m128i _mm_mask_srlv_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsrlvq ") }
__NPKCEE_VL __m128i _mm_maskz_srlv_epi64(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsrlvq ") }
__NPKCEE_F __m512i _mm512_srav_epi64(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpsravq ") }
__NPKCEE_F __m512i _mm512_mask_srav_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpsravq ") }
__NPKCEE_F __m512i _mm512_maskz_srav_epi64(__mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpsravq ") }
__NPKCEE_VL __m256i _mm256_srav_epi64(__m256i __a, __m256i __b) { __NPKCEE_2(__m256i, "vpsravq ") }
__NPKCEE_VL __m256i _mm256_mask_srav_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpsravq ") }
__NPKCEE_VL __m256i _mm256_maskz_srav_epi64(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpsravq ") }
__NPKCEE_VL __m128i _mm_srav_epi64(__m128i __a, __m128i __b) { __NPKCEE_2(__m128i, "vpsravq ") }
__NPKCEE_VL __m128i _mm_mask_srav_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsravq ") }
__NPKCEE_VL __m128i _mm_maskz_srav_epi64(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsravq ") }
#define _mm512_ternarylogic_epi64(__a, __b, __c, __n) __NPKCEE_DN(__m512i, "vpternlogq %[n], ", (__m512i)(__a), (__m512i)(__b), (__m512i)(__c), (__n))
#define _mm512_mask_ternarylogic_epi64(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m512i, "vpternlogq %[n], ", (__m512i)(__a), (__mmask8)(__u), (__m512i)(__b), (__m512i)(__c), (__n))
#define _mm512_maskz_ternarylogic_epi64(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m512i, "vpternlogq %[n], ", (__mmask8)(__u), (__m512i)(__a), (__m512i)(__b), (__m512i)(__c), (__n))
#define _mm256_ternarylogic_epi64(__a, __b, __c, __n) __NPKCEE_DN(__m256i, "vpternlogq %[n], ", (__m256i)(__a), (__m256i)(__b), (__m256i)(__c), (__n))
#define _mm256_mask_ternarylogic_epi64(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m256i, "vpternlogq %[n], ", (__m256i)(__a), (__mmask8)(__u), (__m256i)(__b), (__m256i)(__c), (__n))
#define _mm256_maskz_ternarylogic_epi64(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m256i, "vpternlogq %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__m256i)(__c), (__n))
#define _mm_ternarylogic_epi64(__a, __b, __c, __n) __NPKCEE_DN(__m128i, "vpternlogq %[n], ", (__m128i)(__a), (__m128i)(__b), (__m128i)(__c), (__n))
#define _mm_mask_ternarylogic_epi64(__a, __u, __b, __c, __n) __NPKCEE_DNM(__m128i, "vpternlogq %[n], ", (__m128i)(__a), (__mmask8)(__u), (__m128i)(__b), (__m128i)(__c), (__n))
#define _mm_maskz_ternarylogic_epi64(__u, __a, __b, __c, __n) __NPKCEE_DNZ(__m128i, "vpternlogq %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__m128i)(__c), (__n))
__NPKCEE_F __m512i _mm512_sll_epi32(__m512i __a, __m128i __b) { __NPKCEE_2(__m512i, "vpslld ") }
__NPKCEE_F __m512i _mm512_mask_sll_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m128i __b) { __NPKCEE_2M("vpslld ") }
__NPKCEE_F __m512i _mm512_maskz_sll_epi32(__mmask16 __u, __m512i __a, __m128i __b) { __NPKCEE_2Z(__m512i, "vpslld ") }
__NPKCEE_VL __m256i _mm256_mask_sll_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m128i __b) { __NPKCEE_2M("vpslld ") }
__NPKCEE_VL __m256i _mm256_maskz_sll_epi32(__mmask8 __u, __m256i __a, __m128i __b) { __NPKCEE_2Z(__m256i, "vpslld ") }
__NPKCEE_VL __m128i _mm_mask_sll_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpslld ") }
__NPKCEE_VL __m128i _mm_maskz_sll_epi32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpslld ") }
__NPKCEE_F __m512i _mm512_slli_epi32(__m512i __a, unsigned int __n) { return __n > 31 ? (__m512i){ 0 } : (__m512i)((__v16su)__a << __n); }
__NPKCEE_F __m512i _mm512_mask_slli_epi32(__m512i __w, __mmask16 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_slli_epi32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_slli_epi32(__mmask16 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_slli_epi32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_slli_epi32(__m256i __w, __mmask8 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_slli_epi32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_slli_epi32(__mmask8 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_slli_epi32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_slli_epi32(__m128i __w, __mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_slli_epi32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_slli_epi32(__mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_slli_epi32(__a, __b), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_srl_epi32(__m512i __a, __m128i __b) { __NPKCEE_2(__m512i, "vpsrld ") }
__NPKCEE_F __m512i _mm512_mask_srl_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m128i __b) { __NPKCEE_2M("vpsrld ") }
__NPKCEE_F __m512i _mm512_maskz_srl_epi32(__mmask16 __u, __m512i __a, __m128i __b) { __NPKCEE_2Z(__m512i, "vpsrld ") }
__NPKCEE_VL __m256i _mm256_mask_srl_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m128i __b) { __NPKCEE_2M("vpsrld ") }
__NPKCEE_VL __m256i _mm256_maskz_srl_epi32(__mmask8 __u, __m256i __a, __m128i __b) { __NPKCEE_2Z(__m256i, "vpsrld ") }
__NPKCEE_VL __m128i _mm_mask_srl_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsrld ") }
__NPKCEE_VL __m128i _mm_maskz_srl_epi32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsrld ") }
__NPKCEE_F __m512i _mm512_srli_epi32(__m512i __a, unsigned int __n) { return __n > 31 ? (__m512i){ 0 } : (__m512i)((__v16su)__a >> __n); }
__NPKCEE_F __m512i _mm512_mask_srli_epi32(__m512i __w, __mmask16 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_srli_epi32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_srli_epi32(__mmask16 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_srli_epi32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_srli_epi32(__m256i __w, __mmask8 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_srli_epi32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_srli_epi32(__mmask8 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_srli_epi32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_srli_epi32(__m128i __w, __mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_srli_epi32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_srli_epi32(__mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_srli_epi32(__a, __b), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_sra_epi32(__m512i __a, __m128i __b) { __NPKCEE_2(__m512i, "vpsrad ") }
__NPKCEE_F __m512i _mm512_mask_sra_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m128i __b) { __NPKCEE_2M("vpsrad ") }
__NPKCEE_F __m512i _mm512_maskz_sra_epi32(__mmask16 __u, __m512i __a, __m128i __b) { __NPKCEE_2Z(__m512i, "vpsrad ") }
__NPKCEE_VL __m256i _mm256_mask_sra_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m128i __b) { __NPKCEE_2M("vpsrad ") }
__NPKCEE_VL __m256i _mm256_maskz_sra_epi32(__mmask8 __u, __m256i __a, __m128i __b) { __NPKCEE_2Z(__m256i, "vpsrad ") }
__NPKCEE_VL __m128i _mm_mask_sra_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsrad ") }
__NPKCEE_VL __m128i _mm_maskz_sra_epi32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsrad ") }
__NPKCEE_F __m512i _mm512_srai_epi32(__m512i __a, unsigned int __n) { return (__m512i)((__v16si)__a >> (__n > 31 ? 31 : __n)); }
__NPKCEE_F __m512i _mm512_mask_srai_epi32(__m512i __w, __mmask16 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_srai_epi32(__a, __b), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_srai_epi32(__mmask16 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_srai_epi32(__a, __b), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_srai_epi32(__m256i __w, __mmask8 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_srai_epi32(__a, __b), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_srai_epi32(__mmask8 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_srai_epi32(__a, __b), (__v8si){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_srai_epi32(__m128i __w, __mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_srai_epi32(__a, __b), (__v4si)__w); }
__NPKCEE_VL __m128i _mm_maskz_srai_epi32(__mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v4si)_mm_srai_epi32(__a, __b), (__v4si){ 0 }); }
__NPKCEE_F __m512i _mm512_sll_epi64(__m512i __a, __m128i __b) { __NPKCEE_2(__m512i, "vpsllq ") }
__NPKCEE_F __m512i _mm512_mask_sll_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m128i __b) { __NPKCEE_2M("vpsllq ") }
__NPKCEE_F __m512i _mm512_maskz_sll_epi64(__mmask8 __u, __m512i __a, __m128i __b) { __NPKCEE_2Z(__m512i, "vpsllq ") }
__NPKCEE_VL __m256i _mm256_mask_sll_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m128i __b) { __NPKCEE_2M("vpsllq ") }
__NPKCEE_VL __m256i _mm256_maskz_sll_epi64(__mmask8 __u, __m256i __a, __m128i __b) { __NPKCEE_2Z(__m256i, "vpsllq ") }
__NPKCEE_VL __m128i _mm_mask_sll_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsllq ") }
__NPKCEE_VL __m128i _mm_maskz_sll_epi64(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsllq ") }
__NPKCEE_F __m512i _mm512_slli_epi64(__m512i __a, unsigned int __n) { return __n > 63 ? (__m512i){ 0 } : (__m512i)((__v8du)__a << __n); }
__NPKCEE_F __m512i _mm512_mask_slli_epi64(__m512i __w, __mmask8 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_slli_epi64(__a, __b), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_slli_epi64(__mmask8 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_slli_epi64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_slli_epi64(__m256i __w, __mmask8 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_slli_epi64(__a, __b), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_slli_epi64(__mmask8 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_slli_epi64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_slli_epi64(__m128i __w, __mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_slli_epi64(__a, __b), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_slli_epi64(__mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_slli_epi64(__a, __b), (__v2di){ 0 }); }
__NPKCEE_F __m512i _mm512_srl_epi64(__m512i __a, __m128i __b) { __NPKCEE_2(__m512i, "vpsrlq ") }
__NPKCEE_F __m512i _mm512_mask_srl_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m128i __b) { __NPKCEE_2M("vpsrlq ") }
__NPKCEE_F __m512i _mm512_maskz_srl_epi64(__mmask8 __u, __m512i __a, __m128i __b) { __NPKCEE_2Z(__m512i, "vpsrlq ") }
__NPKCEE_VL __m256i _mm256_mask_srl_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m128i __b) { __NPKCEE_2M("vpsrlq ") }
__NPKCEE_VL __m256i _mm256_maskz_srl_epi64(__mmask8 __u, __m256i __a, __m128i __b) { __NPKCEE_2Z(__m256i, "vpsrlq ") }
__NPKCEE_VL __m128i _mm_mask_srl_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsrlq ") }
__NPKCEE_VL __m128i _mm_maskz_srl_epi64(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsrlq ") }
__NPKCEE_F __m512i _mm512_srli_epi64(__m512i __a, unsigned int __n) { return __n > 63 ? (__m512i){ 0 } : (__m512i)((__v8du)__a >> __n); }
__NPKCEE_F __m512i _mm512_mask_srli_epi64(__m512i __w, __mmask8 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_srli_epi64(__a, __b), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_srli_epi64(__mmask8 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_srli_epi64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_srli_epi64(__m256i __w, __mmask8 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_srli_epi64(__a, __b), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_srli_epi64(__mmask8 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_srli_epi64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_srli_epi64(__m128i __w, __mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_srli_epi64(__a, __b), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_srli_epi64(__mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_srli_epi64(__a, __b), (__v2di){ 0 }); }
__NPKCEE_F __m512i _mm512_sra_epi64(__m512i __a, __m128i __b) { __NPKCEE_2(__m512i, "vpsraq ") }
__NPKCEE_F __m512i _mm512_mask_sra_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m128i __b) { __NPKCEE_2M("vpsraq ") }
__NPKCEE_F __m512i _mm512_maskz_sra_epi64(__mmask8 __u, __m512i __a, __m128i __b) { __NPKCEE_2Z(__m512i, "vpsraq ") }
__NPKCEE_VL __m256i _mm256_sra_epi64(__m256i __a, __m128i __b) { __NPKCEE_2(__m256i, "vpsraq ") }
__NPKCEE_VL __m256i _mm256_mask_sra_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m128i __b) { __NPKCEE_2M("vpsraq ") }
__NPKCEE_VL __m256i _mm256_maskz_sra_epi64(__mmask8 __u, __m256i __a, __m128i __b) { __NPKCEE_2Z(__m256i, "vpsraq ") }
__NPKCEE_VL __m128i _mm_sra_epi64(__m128i __a, __m128i __b) { __NPKCEE_2(__m128i, "vpsraq ") }
__NPKCEE_VL __m128i _mm_mask_sra_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpsraq ") }
__NPKCEE_VL __m128i _mm_maskz_sra_epi64(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpsraq ") }
__NPKCEE_F __m512i _mm512_srai_epi64(__m512i __a, unsigned int __n) { return (__m512i)((__v8di)__a >> (__n > 63 ? 63 : __n)); }
__NPKCEE_VL __m256i _mm256_srai_epi64(__m256i __a, unsigned int __n) { return (__m256i)((__v4di)__a >> (__n > 63 ? 63 : __n)); }
__NPKCEE_VL __m128i _mm_srai_epi64(__m128i __a, unsigned int __n) { return (__m128i)((__v2di)__a >> (__n > 63 ? 63 : __n)); }
__NPKCEE_F __m512i _mm512_mask_srai_epi64(__m512i __w, __mmask8 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_srai_epi64(__a, __b), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_srai_epi64(__mmask8 __u, __m512i __a, unsigned int __b) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_srai_epi64(__a, __b), (__v8di){ 0 }); }
__NPKCEE_VL __m256i _mm256_mask_srai_epi64(__m256i __w, __mmask8 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_srai_epi64(__a, __b), (__v4di)__w); }
__NPKCEE_VL __m256i _mm256_maskz_srai_epi64(__mmask8 __u, __m256i __a, unsigned int __b) { return (__m256i)__builtin_npkcee_pick(__u, (__v4di)_mm256_srai_epi64(__a, __b), (__v4di){ 0 }); }
__NPKCEE_VL __m128i _mm_mask_srai_epi64(__m128i __w, __mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_srai_epi64(__a, __b), (__v2di)__w); }
__NPKCEE_VL __m128i _mm_maskz_srai_epi64(__mmask8 __u, __m128i __a, unsigned int __b) { return (__m128i)__builtin_npkcee_pick(__u, (__v2di)_mm_srai_epi64(__a, __b), (__v2di){ 0 }); }

// --- elements in other places -------------------------------------------------------------------------------------
__NPKCEE_F __m512 _mm512_unpacklo_ps(__m512 __a, __m512 __b) { __NPKCEE_2(__m512, "vunpcklps ") }
__NPKCEE_F __m512 _mm512_mask_unpacklo_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_2M("vunpcklps ") }
__NPKCEE_F __m512 _mm512_maskz_unpacklo_ps(__mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_2Z(__m512, "vunpcklps ") }
__NPKCEE_VL __m256 _mm256_mask_unpacklo_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256 __b) { __NPKCEE_2M("vunpcklps ") }
__NPKCEE_VL __m256 _mm256_maskz_unpacklo_ps(__mmask8 __u, __m256 __a, __m256 __b) { __NPKCEE_2Z(__m256, "vunpcklps ") }
__NPKCEE_VL __m128 _mm_mask_unpacklo_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vunpcklps ") }
__NPKCEE_VL __m128 _mm_maskz_unpacklo_ps(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vunpcklps ") }
__NPKCEE_F __m512 _mm512_unpackhi_ps(__m512 __a, __m512 __b) { __NPKCEE_2(__m512, "vunpckhps ") }
__NPKCEE_F __m512 _mm512_mask_unpackhi_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_2M("vunpckhps ") }
__NPKCEE_F __m512 _mm512_maskz_unpackhi_ps(__mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_2Z(__m512, "vunpckhps ") }
__NPKCEE_VL __m256 _mm256_mask_unpackhi_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256 __b) { __NPKCEE_2M("vunpckhps ") }
__NPKCEE_VL __m256 _mm256_maskz_unpackhi_ps(__mmask8 __u, __m256 __a, __m256 __b) { __NPKCEE_2Z(__m256, "vunpckhps ") }
__NPKCEE_VL __m128 _mm_mask_unpackhi_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2M("vunpckhps ") }
__NPKCEE_VL __m128 _mm_maskz_unpackhi_ps(__mmask8 __u, __m128 __a, __m128 __b) { __NPKCEE_2Z(__m128, "vunpckhps ") }
__NPKCEE_F __m512d _mm512_unpacklo_pd(__m512d __a, __m512d __b) { __NPKCEE_2(__m512d, "vunpcklpd ") }
__NPKCEE_F __m512d _mm512_mask_unpacklo_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_2M("vunpcklpd ") }
__NPKCEE_F __m512d _mm512_maskz_unpacklo_pd(__mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_2Z(__m512d, "vunpcklpd ") }
__NPKCEE_VL __m256d _mm256_mask_unpacklo_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256d __b) { __NPKCEE_2M("vunpcklpd ") }
__NPKCEE_VL __m256d _mm256_maskz_unpacklo_pd(__mmask8 __u, __m256d __a, __m256d __b) { __NPKCEE_2Z(__m256d, "vunpcklpd ") }
__NPKCEE_VL __m128d _mm_mask_unpacklo_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vunpcklpd ") }
__NPKCEE_VL __m128d _mm_maskz_unpacklo_pd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vunpcklpd ") }
__NPKCEE_F __m512d _mm512_unpackhi_pd(__m512d __a, __m512d __b) { __NPKCEE_2(__m512d, "vunpckhpd ") }
__NPKCEE_F __m512d _mm512_mask_unpackhi_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_2M("vunpckhpd ") }
__NPKCEE_F __m512d _mm512_maskz_unpackhi_pd(__mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_2Z(__m512d, "vunpckhpd ") }
__NPKCEE_VL __m256d _mm256_mask_unpackhi_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256d __b) { __NPKCEE_2M("vunpckhpd ") }
__NPKCEE_VL __m256d _mm256_maskz_unpackhi_pd(__mmask8 __u, __m256d __a, __m256d __b) { __NPKCEE_2Z(__m256d, "vunpckhpd ") }
__NPKCEE_VL __m128d _mm_mask_unpackhi_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2M("vunpckhpd ") }
__NPKCEE_VL __m128d _mm_maskz_unpackhi_pd(__mmask8 __u, __m128d __a, __m128d __b) { __NPKCEE_2Z(__m128d, "vunpckhpd ") }
__NPKCEE_F __m512i _mm512_unpacklo_epi32(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpunpckldq ") }
__NPKCEE_F __m512i _mm512_mask_unpacklo_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpunpckldq ") }
__NPKCEE_F __m512i _mm512_maskz_unpacklo_epi32(__mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpunpckldq ") }
__NPKCEE_VL __m256i _mm256_mask_unpacklo_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpunpckldq ") }
__NPKCEE_VL __m256i _mm256_maskz_unpacklo_epi32(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpunpckldq ") }
__NPKCEE_VL __m128i _mm_mask_unpacklo_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpunpckldq ") }
__NPKCEE_VL __m128i _mm_maskz_unpacklo_epi32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpunpckldq ") }
__NPKCEE_F __m512i _mm512_unpackhi_epi32(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpunpckhdq ") }
__NPKCEE_F __m512i _mm512_mask_unpackhi_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpunpckhdq ") }
__NPKCEE_F __m512i _mm512_maskz_unpackhi_epi32(__mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpunpckhdq ") }
__NPKCEE_VL __m256i _mm256_mask_unpackhi_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpunpckhdq ") }
__NPKCEE_VL __m256i _mm256_maskz_unpackhi_epi32(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpunpckhdq ") }
__NPKCEE_VL __m128i _mm_mask_unpackhi_epi32(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpunpckhdq ") }
__NPKCEE_VL __m128i _mm_maskz_unpackhi_epi32(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpunpckhdq ") }
__NPKCEE_F __m512i _mm512_unpacklo_epi64(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpunpcklqdq ") }
__NPKCEE_F __m512i _mm512_mask_unpacklo_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpunpcklqdq ") }
__NPKCEE_F __m512i _mm512_maskz_unpacklo_epi64(__mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpunpcklqdq ") }
__NPKCEE_VL __m256i _mm256_mask_unpacklo_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpunpcklqdq ") }
__NPKCEE_VL __m256i _mm256_maskz_unpacklo_epi64(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpunpcklqdq ") }
__NPKCEE_VL __m128i _mm_mask_unpacklo_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpunpcklqdq ") }
__NPKCEE_VL __m128i _mm_maskz_unpacklo_epi64(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpunpcklqdq ") }
__NPKCEE_F __m512i _mm512_unpackhi_epi64(__m512i __a, __m512i __b) { __NPKCEE_2(__m512i, "vpunpckhqdq ") }
__NPKCEE_F __m512i _mm512_mask_unpackhi_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpunpckhqdq ") }
__NPKCEE_F __m512i _mm512_maskz_unpackhi_epi64(__mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpunpckhqdq ") }
__NPKCEE_VL __m256i _mm256_mask_unpackhi_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpunpckhqdq ") }
__NPKCEE_VL __m256i _mm256_maskz_unpackhi_epi64(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpunpckhqdq ") }
__NPKCEE_VL __m128i _mm_mask_unpackhi_epi64(__m128i __w, __mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2M("vpunpckhqdq ") }
__NPKCEE_VL __m128i _mm_maskz_unpackhi_epi64(__mmask8 __u, __m128i __a, __m128i __b) { __NPKCEE_2Z(__m128i, "vpunpckhqdq ") }
__NPKCEE_F __m512 _mm512_movehdup_ps(__m512 __a) { __NPKCEE_1(__m512, "vmovshdup ") }
__NPKCEE_F __m512 _mm512_mask_movehdup_ps(__m512 __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vmovshdup ") }
__NPKCEE_F __m512 _mm512_maskz_movehdup_ps(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512, "vmovshdup ") }
__NPKCEE_VL __m256 _mm256_mask_movehdup_ps(__m256 __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vmovshdup ") }
__NPKCEE_VL __m256 _mm256_maskz_movehdup_ps(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256, "vmovshdup ") }
__NPKCEE_VL __m128 _mm_mask_movehdup_ps(__m128 __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vmovshdup ") }
__NPKCEE_VL __m128 _mm_maskz_movehdup_ps(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128, "vmovshdup ") }
__NPKCEE_F __m512 _mm512_moveldup_ps(__m512 __a) { __NPKCEE_1(__m512, "vmovsldup ") }
__NPKCEE_F __m512 _mm512_mask_moveldup_ps(__m512 __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vmovsldup ") }
__NPKCEE_F __m512 _mm512_maskz_moveldup_ps(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512, "vmovsldup ") }
__NPKCEE_VL __m256 _mm256_mask_moveldup_ps(__m256 __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vmovsldup ") }
__NPKCEE_VL __m256 _mm256_maskz_moveldup_ps(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256, "vmovsldup ") }
__NPKCEE_VL __m128 _mm_mask_moveldup_ps(__m128 __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vmovsldup ") }
__NPKCEE_VL __m128 _mm_maskz_moveldup_ps(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128, "vmovsldup ") }
__NPKCEE_F __m512d _mm512_movedup_pd(__m512d __a) { __NPKCEE_1(__m512d, "vmovddup ") }
__NPKCEE_F __m512d _mm512_mask_movedup_pd(__m512d __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vmovddup ") }
__NPKCEE_F __m512d _mm512_maskz_movedup_pd(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m512d, "vmovddup ") }
__NPKCEE_VL __m256d _mm256_mask_movedup_pd(__m256d __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vmovddup ") }
__NPKCEE_VL __m256d _mm256_maskz_movedup_pd(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m256d, "vmovddup ") }
__NPKCEE_VL __m128d _mm_mask_movedup_pd(__m128d __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vmovddup ") }
__NPKCEE_VL __m128d _mm_maskz_movedup_pd(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128d, "vmovddup ") }
#define _mm512_shuffle_epi32(__a, __n) __NPKCEE_1N(__m512i, "vpshufd %[n], ", (__m512i)(__a), (__n))
#define _mm512_mask_shuffle_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vpshufd %[n], ", (__m512i)(__w), (__mmask16)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_shuffle_epi32(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vpshufd %[n], ", (__mmask16)(__u), (__m512i)(__a), (__n))
#define _mm256_mask_shuffle_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vpshufd %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm256_maskz_shuffle_epi32(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vpshufd %[n], ", (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm_mask_shuffle_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m128i, "vpshufd %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__n))
#define _mm_maskz_shuffle_epi32(__u, __a, __n) __NPKCEE_1NZ(__m128i, "vpshufd %[n], ", (__mmask8)(__u), (__m128i)(__a), (__n))
#define _mm512_shuffle_ps(__a, __b, __n) __NPKCEE_2N(__m512, "vshufps %[n], ", (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_mask_shuffle_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512, "vshufps %[n], ", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_maskz_shuffle_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m512, "vshufps %[n], ", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm256_mask_shuffle_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256, "vshufps %[n], ", (__m256)(__w), (__mmask8)(__u), (__m256)(__a), (__m256)(__b), (__n))
#define _mm256_maskz_shuffle_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m256, "vshufps %[n], ", (__mmask8)(__u), (__m256)(__a), (__m256)(__b), (__n))
#define _mm_mask_shuffle_ps(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128, "vshufps %[n], ", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm_maskz_shuffle_ps(__u, __a, __b, __n) __NPKCEE_2NZ(__m128, "vshufps %[n], ", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm512_permute_ps(__a, __n) __NPKCEE_1N(__m512, "vpermilps %[n], ", (__m512)(__a), (__n))
#define _mm512_mask_permute_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m512, "vpermilps %[n], ", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_permute_ps(__u, __a, __n) __NPKCEE_1NZ(__m512, "vpermilps %[n], ", (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm256_mask_permute_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m256, "vpermilps %[n], ", (__m256)(__w), (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm256_maskz_permute_ps(__u, __a, __n) __NPKCEE_1NZ(__m256, "vpermilps %[n], ", (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm_mask_permute_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m128, "vpermilps %[n], ", (__m128)(__w), (__mmask8)(__u), (__m128)(__a), (__n))
#define _mm_maskz_permute_ps(__u, __a, __n) __NPKCEE_1NZ(__m128, "vpermilps %[n], ", (__mmask8)(__u), (__m128)(__a), (__n))
__NPKCEE_F __m512 _mm512_permutevar_ps(__m512 __a, __m512i __b) { __NPKCEE_2(__m512, "vpermilps ") }
__NPKCEE_F __m512 _mm512_mask_permutevar_ps(__m512 __w, __mmask16 __u, __m512 __a, __m512i __b) { __NPKCEE_2M("vpermilps ") }
__NPKCEE_F __m512 _mm512_maskz_permutevar_ps(__mmask16 __u, __m512 __a, __m512i __b) { __NPKCEE_2Z(__m512, "vpermilps ") }
__NPKCEE_VL __m256 _mm256_mask_permutevar_ps(__m256 __w, __mmask8 __u, __m256 __a, __m256i __b) { __NPKCEE_2M("vpermilps ") }
__NPKCEE_VL __m256 _mm256_maskz_permutevar_ps(__mmask8 __u, __m256 __a, __m256i __b) { __NPKCEE_2Z(__m256, "vpermilps ") }
__NPKCEE_VL __m128 _mm_mask_permutevar_ps(__m128 __w, __mmask8 __u, __m128 __a, __m128i __b) { __NPKCEE_2M("vpermilps ") }
__NPKCEE_VL __m128 _mm_maskz_permutevar_ps(__mmask8 __u, __m128 __a, __m128i __b) { __NPKCEE_2Z(__m128, "vpermilps ") }
#define _mm512_shuffle_pd(__a, __b, __n) __NPKCEE_2N(__m512d, "vshufpd %[n], ", (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_mask_shuffle_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512d, "vshufpd %[n], ", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_maskz_shuffle_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m512d, "vshufpd %[n], ", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm256_mask_shuffle_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256d, "vshufpd %[n], ", (__m256d)(__w), (__mmask8)(__u), (__m256d)(__a), (__m256d)(__b), (__n))
#define _mm256_maskz_shuffle_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m256d, "vshufpd %[n], ", (__mmask8)(__u), (__m256d)(__a), (__m256d)(__b), (__n))
#define _mm_mask_shuffle_pd(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128d, "vshufpd %[n], ", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_maskz_shuffle_pd(__u, __a, __b, __n) __NPKCEE_2NZ(__m128d, "vshufpd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm512_permute_pd(__a, __n) __NPKCEE_1N(__m512d, "vpermilpd %[n], ", (__m512d)(__a), (__n))
#define _mm512_mask_permute_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m512d, "vpermilpd %[n], ", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_permute_pd(__u, __a, __n) __NPKCEE_1NZ(__m512d, "vpermilpd %[n], ", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm256_mask_permute_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m256d, "vpermilpd %[n], ", (__m256d)(__w), (__mmask8)(__u), (__m256d)(__a), (__n))
#define _mm256_maskz_permute_pd(__u, __a, __n) __NPKCEE_1NZ(__m256d, "vpermilpd %[n], ", (__mmask8)(__u), (__m256d)(__a), (__n))
#define _mm_mask_permute_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m128d, "vpermilpd %[n], ", (__m128d)(__w), (__mmask8)(__u), (__m128d)(__a), (__n))
#define _mm_maskz_permute_pd(__u, __a, __n) __NPKCEE_1NZ(__m128d, "vpermilpd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__n))
__NPKCEE_F __m512d _mm512_permutevar_pd(__m512d __a, __m512i __b) { __NPKCEE_2(__m512d, "vpermilpd ") }
__NPKCEE_F __m512d _mm512_mask_permutevar_pd(__m512d __w, __mmask8 __u, __m512d __a, __m512i __b) { __NPKCEE_2M("vpermilpd ") }
__NPKCEE_F __m512d _mm512_maskz_permutevar_pd(__mmask8 __u, __m512d __a, __m512i __b) { __NPKCEE_2Z(__m512d, "vpermilpd ") }
__NPKCEE_VL __m256d _mm256_mask_permutevar_pd(__m256d __w, __mmask8 __u, __m256d __a, __m256i __b) { __NPKCEE_2M("vpermilpd ") }
__NPKCEE_VL __m256d _mm256_maskz_permutevar_pd(__mmask8 __u, __m256d __a, __m256i __b) { __NPKCEE_2Z(__m256d, "vpermilpd ") }
__NPKCEE_VL __m128d _mm_mask_permutevar_pd(__m128d __w, __mmask8 __u, __m128d __a, __m128i __b) { __NPKCEE_2M("vpermilpd ") }
__NPKCEE_VL __m128d _mm_maskz_permutevar_pd(__mmask8 __u, __m128d __a, __m128i __b) { __NPKCEE_2Z(__m128d, "vpermilpd ") }
#define _mm512_permutex_pd(__a, __n) __NPKCEE_1N(__m512d, "vpermpd %[n], ", (__m512d)(__a), (__n))
#define _mm512_mask_permutex_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m512d, "vpermpd %[n], ", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_permutex_pd(__u, __a, __n) __NPKCEE_1NZ(__m512d, "vpermpd %[n], ", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm256_permutex_pd(__a, __n) __NPKCEE_1N(__m256d, "vpermpd %[n], ", (__m256d)(__a), (__n))
#define _mm256_mask_permutex_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m256d, "vpermpd %[n], ", (__m256d)(__w), (__mmask8)(__u), (__m256d)(__a), (__n))
#define _mm256_maskz_permutex_pd(__u, __a, __n) __NPKCEE_1NZ(__m256d, "vpermpd %[n], ", (__mmask8)(__u), (__m256d)(__a), (__n))
#define _mm512_permutex_epi64(__a, __n) __NPKCEE_1N(__m512i, "vpermq %[n], ", (__m512i)(__a), (__n))
#define _mm512_mask_permutex_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vpermq %[n], ", (__m512i)(__w), (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_permutex_epi64(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vpermq %[n], ", (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm256_permutex_epi64(__a, __n) __NPKCEE_1N(__m256i, "vpermq %[n], ", (__m256i)(__a), (__n))
#define _mm256_mask_permutex_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vpermq %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm256_maskz_permutex_epi64(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vpermq %[n], ", (__mmask8)(__u), (__m256i)(__a), (__n))
__NPKCEE_F __m512i _mm512_permutexvar_epi32(__m512i __a, __m512i __b) { __m512i __r; __asm__("vpermd %2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b)); return __r; }
__NPKCEE_F __m512i _mm512_mask_permutexvar_epi32(__m512i __w, __mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpermd ") }
__NPKCEE_F __m512i _mm512_maskz_permutexvar_epi32(__mmask16 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpermd ") }
__NPKCEE_VL __m256i _mm256_permutexvar_epi32(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpermd %2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b)); return __r; }
__NPKCEE_VL __m256i _mm256_mask_permutexvar_epi32(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpermd ") }
__NPKCEE_VL __m256i _mm256_maskz_permutexvar_epi32(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpermd ") }
__NPKCEE_F __m512i _mm512_permutexvar_epi64(__m512i __a, __m512i __b) { __m512i __r; __asm__("vpermq %2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b)); return __r; }
__NPKCEE_F __m512i _mm512_mask_permutexvar_epi64(__m512i __w, __mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2M("vpermq ") }
__NPKCEE_F __m512i _mm512_maskz_permutexvar_epi64(__mmask8 __u, __m512i __a, __m512i __b) { __NPKCEE_2Z(__m512i, "vpermq ") }
__NPKCEE_VL __m256i _mm256_permutexvar_epi64(__m256i __a, __m256i __b) { __m256i __r; __asm__("vpermq %2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b)); return __r; }
__NPKCEE_VL __m256i _mm256_mask_permutexvar_epi64(__m256i __w, __mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2M("vpermq ") }
__NPKCEE_VL __m256i _mm256_maskz_permutexvar_epi64(__mmask8 __u, __m256i __a, __m256i __b) { __NPKCEE_2Z(__m256i, "vpermq ") }
__NPKCEE_F __m512 _mm512_permutexvar_ps(__m512i __a, __m512 __b) { __m512 __r; __asm__("vpermps %2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b)); return __r; }
__NPKCEE_F __m512 _mm512_mask_permutexvar_ps(__m512 __w, __mmask16 __u, __m512i __a, __m512 __b) { __NPKCEE_2M("vpermps ") }
__NPKCEE_F __m512 _mm512_maskz_permutexvar_ps(__mmask16 __u, __m512i __a, __m512 __b) { __NPKCEE_2Z(__m512, "vpermps ") }
__NPKCEE_VL __m256 _mm256_permutexvar_ps(__m256i __a, __m256 __b) { __m256 __r; __asm__("vpermps %2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b)); return __r; }
__NPKCEE_VL __m256 _mm256_mask_permutexvar_ps(__m256 __w, __mmask8 __u, __m256i __a, __m256 __b) { __NPKCEE_2M("vpermps ") }
__NPKCEE_VL __m256 _mm256_maskz_permutexvar_ps(__mmask8 __u, __m256i __a, __m256 __b) { __NPKCEE_2Z(__m256, "vpermps ") }
__NPKCEE_F __m512d _mm512_permutexvar_pd(__m512i __a, __m512d __b) { __m512d __r; __asm__("vpermpd %2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b)); return __r; }
__NPKCEE_F __m512d _mm512_mask_permutexvar_pd(__m512d __w, __mmask8 __u, __m512i __a, __m512d __b) { __NPKCEE_2M("vpermpd ") }
__NPKCEE_F __m512d _mm512_maskz_permutexvar_pd(__mmask8 __u, __m512i __a, __m512d __b) { __NPKCEE_2Z(__m512d, "vpermpd ") }
__NPKCEE_VL __m256d _mm256_permutexvar_pd(__m256i __a, __m256d __b) { __m256d __r; __asm__("vpermpd %2, %1, %0" : "=v"(__r) : "v"(__a), "v"(__b)); return __r; }
__NPKCEE_VL __m256d _mm256_mask_permutexvar_pd(__m256d __w, __mmask8 __u, __m256i __a, __m256d __b) { __NPKCEE_2M("vpermpd ") }
__NPKCEE_VL __m256d _mm256_maskz_permutexvar_pd(__mmask8 __u, __m256i __a, __m256d __b) { __NPKCEE_2Z(__m256d, "vpermpd ") }
__NPKCEE_F __m512i _mm512_permutex2var_epi32(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpermt2d ") }
__NPKCEE_F __m512i _mm512_mask_permutex2var_epi32(__m512i __a, __mmask16 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpermt2d ") }
__NPKCEE_F __m512i _mm512_maskz_permutex2var_epi32(__mmask16 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpermt2d ") }
__NPKCEE_F __m512i _mm512_mask2_permutex2var_epi32(__m512i __a, __m512i __b, __mmask16 __u, __m512i __c) { __asm__("vpermi2d %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return __b; }
__NPKCEE_VL __m256i _mm256_permutex2var_epi32(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpermt2d ") }
__NPKCEE_VL __m256i _mm256_mask_permutex2var_epi32(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpermt2d ") }
__NPKCEE_VL __m256i _mm256_maskz_permutex2var_epi32(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpermt2d ") }
__NPKCEE_VL __m256i _mm256_mask2_permutex2var_epi32(__m256i __a, __m256i __b, __mmask8 __u, __m256i __c) { __asm__("vpermi2d %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return __b; }
__NPKCEE_VL __m128i _mm_permutex2var_epi32(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpermt2d ") }
__NPKCEE_VL __m128i _mm_mask_permutex2var_epi32(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpermt2d ") }
__NPKCEE_VL __m128i _mm_maskz_permutex2var_epi32(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpermt2d ") }
__NPKCEE_VL __m128i _mm_mask2_permutex2var_epi32(__m128i __a, __m128i __b, __mmask8 __u, __m128i __c) { __asm__("vpermi2d %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return __b; }
__NPKCEE_F __m512i _mm512_permutex2var_epi64(__m512i __a, __m512i __b, __m512i __c) { __NPKCEE_D("vpermt2q ") }
__NPKCEE_F __m512i _mm512_mask_permutex2var_epi64(__m512i __a, __mmask8 __u, __m512i __b, __m512i __c) { __NPKCEE_DM("vpermt2q ") }
__NPKCEE_F __m512i _mm512_maskz_permutex2var_epi64(__mmask8 __u, __m512i __a, __m512i __b, __m512i __c) { __NPKCEE_DZ("vpermt2q ") }
__NPKCEE_F __m512i _mm512_mask2_permutex2var_epi64(__m512i __a, __m512i __b, __mmask8 __u, __m512i __c) { __asm__("vpermi2q %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return __b; }
__NPKCEE_VL __m256i _mm256_permutex2var_epi64(__m256i __a, __m256i __b, __m256i __c) { __NPKCEE_D("vpermt2q ") }
__NPKCEE_VL __m256i _mm256_mask_permutex2var_epi64(__m256i __a, __mmask8 __u, __m256i __b, __m256i __c) { __NPKCEE_DM("vpermt2q ") }
__NPKCEE_VL __m256i _mm256_maskz_permutex2var_epi64(__mmask8 __u, __m256i __a, __m256i __b, __m256i __c) { __NPKCEE_DZ("vpermt2q ") }
__NPKCEE_VL __m256i _mm256_mask2_permutex2var_epi64(__m256i __a, __m256i __b, __mmask8 __u, __m256i __c) { __asm__("vpermi2q %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return __b; }
__NPKCEE_VL __m128i _mm_permutex2var_epi64(__m128i __a, __m128i __b, __m128i __c) { __NPKCEE_D("vpermt2q ") }
__NPKCEE_VL __m128i _mm_mask_permutex2var_epi64(__m128i __a, __mmask8 __u, __m128i __b, __m128i __c) { __NPKCEE_DM("vpermt2q ") }
__NPKCEE_VL __m128i _mm_maskz_permutex2var_epi64(__mmask8 __u, __m128i __a, __m128i __b, __m128i __c) { __NPKCEE_DZ("vpermt2q ") }
__NPKCEE_VL __m128i _mm_mask2_permutex2var_epi64(__m128i __a, __m128i __b, __mmask8 __u, __m128i __c) { __asm__("vpermi2q %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return __b; }
__NPKCEE_F __m512 _mm512_permutex2var_ps(__m512 __a, __m512i __b, __m512 __c) { __NPKCEE_D("vpermt2ps ") }
__NPKCEE_F __m512 _mm512_mask_permutex2var_ps(__m512 __a, __mmask16 __u, __m512i __b, __m512 __c) { __NPKCEE_DM("vpermt2ps ") }
__NPKCEE_F __m512 _mm512_maskz_permutex2var_ps(__mmask16 __u, __m512 __a, __m512i __b, __m512 __c) { __NPKCEE_DZ("vpermt2ps ") }
__NPKCEE_F __m512 _mm512_mask2_permutex2var_ps(__m512 __a, __m512i __b, __mmask16 __u, __m512 __c) { __asm__("vpermi2ps %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return (__m512)__b; }
__NPKCEE_VL __m256 _mm256_permutex2var_ps(__m256 __a, __m256i __b, __m256 __c) { __NPKCEE_D("vpermt2ps ") }
__NPKCEE_VL __m256 _mm256_mask_permutex2var_ps(__m256 __a, __mmask8 __u, __m256i __b, __m256 __c) { __NPKCEE_DM("vpermt2ps ") }
__NPKCEE_VL __m256 _mm256_maskz_permutex2var_ps(__mmask8 __u, __m256 __a, __m256i __b, __m256 __c) { __NPKCEE_DZ("vpermt2ps ") }
__NPKCEE_VL __m256 _mm256_mask2_permutex2var_ps(__m256 __a, __m256i __b, __mmask8 __u, __m256 __c) { __asm__("vpermi2ps %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return (__m256)__b; }
__NPKCEE_VL __m128 _mm_permutex2var_ps(__m128 __a, __m128i __b, __m128 __c) { __NPKCEE_D("vpermt2ps ") }
__NPKCEE_VL __m128 _mm_mask_permutex2var_ps(__m128 __a, __mmask8 __u, __m128i __b, __m128 __c) { __NPKCEE_DM("vpermt2ps ") }
__NPKCEE_VL __m128 _mm_maskz_permutex2var_ps(__mmask8 __u, __m128 __a, __m128i __b, __m128 __c) { __NPKCEE_DZ("vpermt2ps ") }
__NPKCEE_VL __m128 _mm_mask2_permutex2var_ps(__m128 __a, __m128i __b, __mmask8 __u, __m128 __c) { __asm__("vpermi2ps %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return (__m128)__b; }
__NPKCEE_F __m512d _mm512_permutex2var_pd(__m512d __a, __m512i __b, __m512d __c) { __NPKCEE_D("vpermt2pd ") }
__NPKCEE_F __m512d _mm512_mask_permutex2var_pd(__m512d __a, __mmask8 __u, __m512i __b, __m512d __c) { __NPKCEE_DM("vpermt2pd ") }
__NPKCEE_F __m512d _mm512_maskz_permutex2var_pd(__mmask8 __u, __m512d __a, __m512i __b, __m512d __c) { __NPKCEE_DZ("vpermt2pd ") }
__NPKCEE_F __m512d _mm512_mask2_permutex2var_pd(__m512d __a, __m512i __b, __mmask8 __u, __m512d __c) { __asm__("vpermi2pd %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return (__m512d)__b; }
__NPKCEE_VL __m256d _mm256_permutex2var_pd(__m256d __a, __m256i __b, __m256d __c) { __NPKCEE_D("vpermt2pd ") }
__NPKCEE_VL __m256d _mm256_mask_permutex2var_pd(__m256d __a, __mmask8 __u, __m256i __b, __m256d __c) { __NPKCEE_DM("vpermt2pd ") }
__NPKCEE_VL __m256d _mm256_maskz_permutex2var_pd(__mmask8 __u, __m256d __a, __m256i __b, __m256d __c) { __NPKCEE_DZ("vpermt2pd ") }
__NPKCEE_VL __m256d _mm256_mask2_permutex2var_pd(__m256d __a, __m256i __b, __mmask8 __u, __m256d __c) { __asm__("vpermi2pd %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return (__m256d)__b; }
__NPKCEE_VL __m128d _mm_permutex2var_pd(__m128d __a, __m128i __b, __m128d __c) { __NPKCEE_D("vpermt2pd ") }
__NPKCEE_VL __m128d _mm_mask_permutex2var_pd(__m128d __a, __mmask8 __u, __m128i __b, __m128d __c) { __NPKCEE_DM("vpermt2pd ") }
__NPKCEE_VL __m128d _mm_maskz_permutex2var_pd(__mmask8 __u, __m128d __a, __m128i __b, __m128d __c) { __NPKCEE_DZ("vpermt2pd ") }
__NPKCEE_VL __m128d _mm_mask2_permutex2var_pd(__m128d __a, __m128i __b, __mmask8 __u, __m128d __c) { __asm__("vpermi2pd %3, %2, %0%{%1%}" : "+v"(__b) : "Yk"(__u), "v"(__a), "v"(__c)); return (__m128d)__b; }
#define _mm512_alignr_epi32(__a, __b, __n) __NPKCEE_2N(__m512i, "valignd %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_alignr_epi32(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "valignd %[n], ", (__m512i)(__w), (__mmask16)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_alignr_epi32(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "valignd %[n], ", (__mmask16)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm256_alignr_epi32(__a, __b, __n) __NPKCEE_2N(__m256i, "valignd %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_alignr_epi32(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "valignd %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_alignr_epi32(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "valignd %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm_alignr_epi32(__a, __b, __n) __NPKCEE_2N(__m128i, "valignd %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_alignr_epi32(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128i, "valignd %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_maskz_alignr_epi32(__u, __a, __b, __n) __NPKCEE_2NZ(__m128i, "valignd %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm512_alignr_epi64(__a, __b, __n) __NPKCEE_2N(__m512i, "valignq %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_alignr_epi64(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "valignq %[n], ", (__m512i)(__w), (__mmask8)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_alignr_epi64(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "valignq %[n], ", (__mmask8)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm256_alignr_epi64(__a, __b, __n) __NPKCEE_2N(__m256i, "valignq %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_alignr_epi64(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "valignq %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_alignr_epi64(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "valignq %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm_alignr_epi64(__a, __b, __n) __NPKCEE_2N(__m128i, "valignq %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_alignr_epi64(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m128i, "valignq %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_maskz_alignr_epi64(__u, __a, __b, __n) __NPKCEE_2NZ(__m128i, "valignq %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm512_shuffle_f32x4(__a, __b, __n) __NPKCEE_2N(__m512, "vshuff32x4 %[n], ", (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_mask_shuffle_f32x4(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512, "vshuff32x4 %[n], ", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_maskz_shuffle_f32x4(__u, __a, __b, __n) __NPKCEE_2NZ(__m512, "vshuff32x4 %[n], ", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm256_shuffle_f32x4(__a, __b, __n) __NPKCEE_2N(__m256, "vshuff32x4 %[n], ", (__m256)(__a), (__m256)(__b), (__n))
#define _mm256_mask_shuffle_f32x4(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256, "vshuff32x4 %[n], ", (__m256)(__w), (__mmask8)(__u), (__m256)(__a), (__m256)(__b), (__n))
#define _mm256_maskz_shuffle_f32x4(__u, __a, __b, __n) __NPKCEE_2NZ(__m256, "vshuff32x4 %[n], ", (__mmask8)(__u), (__m256)(__a), (__m256)(__b), (__n))
#define _mm512_shuffle_f64x2(__a, __b, __n) __NPKCEE_2N(__m512d, "vshuff64x2 %[n], ", (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_mask_shuffle_f64x2(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512d, "vshuff64x2 %[n], ", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_maskz_shuffle_f64x2(__u, __a, __b, __n) __NPKCEE_2NZ(__m512d, "vshuff64x2 %[n], ", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm256_shuffle_f64x2(__a, __b, __n) __NPKCEE_2N(__m256d, "vshuff64x2 %[n], ", (__m256d)(__a), (__m256d)(__b), (__n))
#define _mm256_mask_shuffle_f64x2(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256d, "vshuff64x2 %[n], ", (__m256d)(__w), (__mmask8)(__u), (__m256d)(__a), (__m256d)(__b), (__n))
#define _mm256_maskz_shuffle_f64x2(__u, __a, __b, __n) __NPKCEE_2NZ(__m256d, "vshuff64x2 %[n], ", (__mmask8)(__u), (__m256d)(__a), (__m256d)(__b), (__n))
#define _mm512_shuffle_i32x4(__a, __b, __n) __NPKCEE_2N(__m512i, "vshufi32x4 %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_shuffle_i32x4(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vshufi32x4 %[n], ", (__m512i)(__w), (__mmask16)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_shuffle_i32x4(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vshufi32x4 %[n], ", (__mmask16)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm256_shuffle_i32x4(__a, __b, __n) __NPKCEE_2N(__m256i, "vshufi32x4 %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_shuffle_i32x4(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vshufi32x4 %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_shuffle_i32x4(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vshufi32x4 %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm512_shuffle_i64x2(__a, __b, __n) __NPKCEE_2N(__m512i, "vshufi64x2 %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_shuffle_i64x2(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vshufi64x2 %[n], ", (__m512i)(__w), (__mmask8)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_maskz_shuffle_i64x2(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vshufi64x2 %[n], ", (__mmask8)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm256_shuffle_i64x2(__a, __b, __n) __NPKCEE_2N(__m256i, "vshufi64x2 %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_shuffle_i64x2(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vshufi64x2 %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_maskz_shuffle_i64x2(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vshufi64x2 %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm512_extractf32x4_ps(__a, __n) __NPKCEE_1N(__m128, "vextractf32x4 %[n], ", (__m512)(__a), (__n))
#define _mm512_mask_extractf32x4_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m128, "vextractf32x4 %[n], ", (__m128)(__w), (__mmask8)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_extractf32x4_ps(__u, __a, __n) __NPKCEE_1NZ(__m128, "vextractf32x4 %[n], ", (__mmask8)(__u), (__m512)(__a), (__n))
#define _mm512_insertf32x4(__a, __b, __n) __NPKCEE_2N(__m512, "vinsertf32x4 %[n], ", (__m512)(__a), (__m128)(__b), (__n))
#define _mm512_mask_insertf32x4(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512, "vinsertf32x4 %[n], ", (__m512)(__w), (__mmask16)(__u), (__m512)(__a), (__m128)(__b), (__n))
#define _mm512_maskz_insertf32x4(__u, __a, __b, __n) __NPKCEE_2NZ(__m512, "vinsertf32x4 %[n], ", (__mmask16)(__u), (__m512)(__a), (__m128)(__b), (__n))
#define _mm256_extractf32x4_ps(__a, __n) __NPKCEE_1N(__m128, "vextractf32x4 %[n], ", (__m256)(__a), (__n))
#define _mm256_mask_extractf32x4_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m128, "vextractf32x4 %[n], ", (__m128)(__w), (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm256_maskz_extractf32x4_ps(__u, __a, __n) __NPKCEE_1NZ(__m128, "vextractf32x4 %[n], ", (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm256_insertf32x4(__a, __b, __n) __NPKCEE_2N(__m256, "vinsertf32x4 %[n], ", (__m256)(__a), (__m128)(__b), (__n))
#define _mm256_mask_insertf32x4(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256, "vinsertf32x4 %[n], ", (__m256)(__w), (__mmask8)(__u), (__m256)(__a), (__m128)(__b), (__n))
#define _mm256_maskz_insertf32x4(__u, __a, __b, __n) __NPKCEE_2NZ(__m256, "vinsertf32x4 %[n], ", (__mmask8)(__u), (__m256)(__a), (__m128)(__b), (__n))
#define _mm512_extracti32x4_epi32(__a, __n) __NPKCEE_1N(__m128i, "vextracti32x4 %[n], ", (__m512i)(__a), (__n))
#define _mm512_mask_extracti32x4_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m128i, "vextracti32x4 %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_extracti32x4_epi32(__u, __a, __n) __NPKCEE_1NZ(__m128i, "vextracti32x4 %[n], ", (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_inserti32x4(__a, __b, __n) __NPKCEE_2N(__m512i, "vinserti32x4 %[n], ", (__m512i)(__a), (__m128i)(__b), (__n))
#define _mm512_mask_inserti32x4(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vinserti32x4 %[n], ", (__m512i)(__w), (__mmask16)(__u), (__m512i)(__a), (__m128i)(__b), (__n))
#define _mm512_maskz_inserti32x4(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vinserti32x4 %[n], ", (__mmask16)(__u), (__m512i)(__a), (__m128i)(__b), (__n))
#define _mm256_extracti32x4_epi32(__a, __n) __NPKCEE_1N(__m128i, "vextracti32x4 %[n], ", (__m256i)(__a), (__n))
#define _mm256_mask_extracti32x4_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m128i, "vextracti32x4 %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm256_maskz_extracti32x4_epi32(__u, __a, __n) __NPKCEE_1NZ(__m128i, "vextracti32x4 %[n], ", (__mmask8)(__u), (__m256i)(__a), (__n))
#define _mm256_inserti32x4(__a, __b, __n) __NPKCEE_2N(__m256i, "vinserti32x4 %[n], ", (__m256i)(__a), (__m128i)(__b), (__n))
#define _mm256_mask_inserti32x4(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m256i, "vinserti32x4 %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m256i)(__a), (__m128i)(__b), (__n))
#define _mm256_maskz_inserti32x4(__u, __a, __b, __n) __NPKCEE_2NZ(__m256i, "vinserti32x4 %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m128i)(__b), (__n))
#define _mm512_extractf64x4_pd(__a, __n) __NPKCEE_1N(__m256d, "vextractf64x4 %[n], ", (__m512d)(__a), (__n))
#define _mm512_mask_extractf64x4_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m256d, "vextractf64x4 %[n], ", (__m256d)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_extractf64x4_pd(__u, __a, __n) __NPKCEE_1NZ(__m256d, "vextractf64x4 %[n], ", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_insertf64x4(__a, __b, __n) __NPKCEE_2N(__m512d, "vinsertf64x4 %[n], ", (__m512d)(__a), (__m256d)(__b), (__n))
#define _mm512_mask_insertf64x4(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512d, "vinsertf64x4 %[n], ", (__m512d)(__w), (__mmask8)(__u), (__m512d)(__a), (__m256d)(__b), (__n))
#define _mm512_maskz_insertf64x4(__u, __a, __b, __n) __NPKCEE_2NZ(__m512d, "vinsertf64x4 %[n], ", (__mmask8)(__u), (__m512d)(__a), (__m256d)(__b), (__n))
#define _mm512_extracti64x4_epi64(__a, __n) __NPKCEE_1N(__m256i, "vextracti64x4 %[n], ", (__m512i)(__a), (__n))
#define _mm512_mask_extracti64x4_epi64(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vextracti64x4 %[n], ", (__m256i)(__w), (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_extracti64x4_epi64(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vextracti64x4 %[n], ", (__mmask8)(__u), (__m512i)(__a), (__n))
#define _mm512_inserti64x4(__a, __b, __n) __NPKCEE_2N(__m512i, "vinserti64x4 %[n], ", (__m512i)(__a), (__m256i)(__b), (__n))
#define _mm512_mask_inserti64x4(__w, __u, __a, __b, __n) __NPKCEE_2NM(__m512i, "vinserti64x4 %[n], ", (__m512i)(__w), (__mmask8)(__u), (__m512i)(__a), (__m256i)(__b), (__n))
#define _mm512_maskz_inserti64x4(__u, __a, __b, __n) __NPKCEE_2NZ(__m512i, "vinserti64x4 %[n], ", (__mmask8)(__u), (__m512i)(__a), (__m256i)(__b), (__n))
__NPKCEE_F __m512 _mm512_broadcastss_ps(__m128 __a) { __NPKCEE_1(__m512, "vbroadcastss ") }
__NPKCEE_F __m512 _mm512_mask_broadcastss_ps(__m512 __w, __mmask16 __u, __m128 __a) { __NPKCEE_1M("vbroadcastss ") }
__NPKCEE_F __m512 _mm512_maskz_broadcastss_ps(__mmask16 __u, __m128 __a) { __NPKCEE_1Z(__m512, "vbroadcastss ") }
__NPKCEE_VL __m256 _mm256_mask_broadcastss_ps(__m256 __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vbroadcastss ") }
__NPKCEE_VL __m256 _mm256_maskz_broadcastss_ps(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m256, "vbroadcastss ") }
__NPKCEE_VL __m128 _mm_mask_broadcastss_ps(__m128 __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vbroadcastss ") }
__NPKCEE_VL __m128 _mm_maskz_broadcastss_ps(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128, "vbroadcastss ") }
__NPKCEE_F __m512d _mm512_broadcastsd_pd(__m128d __a) { __NPKCEE_1(__m512d, "vbroadcastsd ") }
__NPKCEE_F __m512d _mm512_mask_broadcastsd_pd(__m512d __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vbroadcastsd ") }
__NPKCEE_F __m512d _mm512_maskz_broadcastsd_pd(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m512d, "vbroadcastsd ") }
__NPKCEE_VL __m256d _mm256_mask_broadcastsd_pd(__m256d __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vbroadcastsd ") }
__NPKCEE_VL __m256d _mm256_maskz_broadcastsd_pd(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m256d, "vbroadcastsd ") }
__NPKCEE_F __m512i _mm512_broadcastd_epi32(__m128i __a) { __NPKCEE_1(__m512i, "vpbroadcastd ") }
__NPKCEE_F __m512i _mm512_mask_broadcastd_epi32(__m512i __w, __mmask16 __u, __m128i __a) { __NPKCEE_1M("vpbroadcastd ") }
__NPKCEE_F __m512i _mm512_maskz_broadcastd_epi32(__mmask16 __u, __m128i __a) { __NPKCEE_1Z(__m512i, "vpbroadcastd ") }
__NPKCEE_VL __m256i _mm256_mask_broadcastd_epi32(__m256i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpbroadcastd ") }
__NPKCEE_VL __m256i _mm256_maskz_broadcastd_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpbroadcastd ") }
__NPKCEE_VL __m128i _mm_mask_broadcastd_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpbroadcastd ") }
__NPKCEE_VL __m128i _mm_maskz_broadcastd_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpbroadcastd ") }
__NPKCEE_F __m512i _mm512_broadcastq_epi64(__m128i __a) { __NPKCEE_1(__m512i, "vpbroadcastq ") }
__NPKCEE_F __m512i _mm512_mask_broadcastq_epi64(__m512i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpbroadcastq ") }
__NPKCEE_F __m512i _mm512_maskz_broadcastq_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m512i, "vpbroadcastq ") }
__NPKCEE_VL __m256i _mm256_mask_broadcastq_epi64(__m256i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpbroadcastq ") }
__NPKCEE_VL __m256i _mm256_maskz_broadcastq_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpbroadcastq ") }
__NPKCEE_VL __m128i _mm_mask_broadcastq_epi64(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpbroadcastq ") }
__NPKCEE_VL __m128i _mm_maskz_broadcastq_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpbroadcastq ") }
__NPKCEE_F __m512 _mm512_broadcast_f32x4(__m128 __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3); }
__NPKCEE_F __m512 _mm512_mask_broadcast_f32x4(__m512 __w, __mmask16 __u, __m128 __a) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_broadcast_f32x4(__a), (__v16sf)__w); }
__NPKCEE_F __m512 _mm512_maskz_broadcast_f32x4(__mmask16 __u, __m128 __a) { return (__m512)__builtin_npkcee_pick(__u, (__v16sf)_mm512_broadcast_f32x4(__a), (__v16sf){ 0 }); }
__NPKCEE_VL __m256 _mm256_broadcast_f32x4(__m128 __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 0, 1, 2, 3); }
__NPKCEE_VL __m256 _mm256_mask_broadcast_f32x4(__m256 __w, __mmask8 __u, __m128 __a) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_broadcast_f32x4(__a), (__v8sf)__w); }
__NPKCEE_VL __m256 _mm256_maskz_broadcast_f32x4(__mmask8 __u, __m128 __a) { return (__m256)__builtin_npkcee_pick(__u, (__v8sf)_mm256_broadcast_f32x4(__a), (__v8sf){ 0 }); }
__NPKCEE_F __m512i _mm512_broadcast_i32x4(__m128i __a) { return __builtin_shufflevector(__a, __a, 0, 1, 0, 1, 0, 1, 0, 1); }
__NPKCEE_F __m512i _mm512_mask_broadcast_i32x4(__m512i __w, __mmask16 __u, __m128i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_broadcast_i32x4(__a), (__v16si)__w); }
__NPKCEE_F __m512i _mm512_maskz_broadcast_i32x4(__mmask16 __u, __m128i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v16si)_mm512_broadcast_i32x4(__a), (__v16si){ 0 }); }
__NPKCEE_VL __m256i _mm256_broadcast_i32x4(__m128i __a) { return __builtin_shufflevector(__a, __a, 0, 1, 0, 1); }
__NPKCEE_VL __m256i _mm256_mask_broadcast_i32x4(__m256i __w, __mmask8 __u, __m128i __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_broadcast_i32x4(__a), (__v8si)__w); }
__NPKCEE_VL __m256i _mm256_maskz_broadcast_i32x4(__mmask8 __u, __m128i __a) { return (__m256i)__builtin_npkcee_pick(__u, (__v8si)_mm256_broadcast_i32x4(__a), (__v8si){ 0 }); }
__NPKCEE_F __m512d _mm512_broadcast_f64x4(__m256d __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 0, 1, 2, 3); }
__NPKCEE_F __m512d _mm512_mask_broadcast_f64x4(__m512d __w, __mmask8 __u, __m256d __a) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_broadcast_f64x4(__a), (__v8df)__w); }
__NPKCEE_F __m512d _mm512_maskz_broadcast_f64x4(__mmask8 __u, __m256d __a) { return (__m512d)__builtin_npkcee_pick(__u, (__v8df)_mm512_broadcast_f64x4(__a), (__v8df){ 0 }); }
__NPKCEE_F __m512i _mm512_broadcast_i64x4(__m256i __a) { return __builtin_shufflevector(__a, __a, 0, 1, 2, 3, 0, 1, 2, 3); }
__NPKCEE_F __m512i _mm512_mask_broadcast_i64x4(__m512i __w, __mmask8 __u, __m256i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_broadcast_i64x4(__a), (__v8di)__w); }
__NPKCEE_F __m512i _mm512_maskz_broadcast_i64x4(__mmask8 __u, __m256i __a) { return (__m512i)__builtin_npkcee_pick(__u, (__v8di)_mm512_broadcast_i64x4(__a), (__v8di){ 0 }); }

// --- other kinds of numbers ---------------------------------------------------------------------------------------
__NPKCEE_F __m512i _mm512_cvtepi8_epi32(__m128i __a) { __NPKCEE_1(__m512i, "vpmovsxbd ") }
__NPKCEE_F __m512i _mm512_mask_cvtepi8_epi32(__m512i __w, __mmask16 __u, __m128i __a) { __NPKCEE_1M("vpmovsxbd ") }
__NPKCEE_F __m512i _mm512_maskz_cvtepi8_epi32(__mmask16 __u, __m128i __a) { __NPKCEE_1Z(__m512i, "vpmovsxbd ") }
__NPKCEE_VL __m256i _mm256_mask_cvtepi8_epi32(__m256i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsxbd ") }
__NPKCEE_VL __m256i _mm256_maskz_cvtepi8_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpmovsxbd ") }
__NPKCEE_VL __m128i _mm_mask_cvtepi8_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsxbd ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepi8_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovsxbd ") }
__NPKCEE_F __m512i _mm512_cvtepi8_epi64(__m128i __a) { __NPKCEE_1(__m512i, "vpmovsxbq ") }
__NPKCEE_F __m512i _mm512_mask_cvtepi8_epi64(__m512i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsxbq ") }
__NPKCEE_F __m512i _mm512_maskz_cvtepi8_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m512i, "vpmovsxbq ") }
__NPKCEE_VL __m256i _mm256_mask_cvtepi8_epi64(__m256i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsxbq ") }
__NPKCEE_VL __m256i _mm256_maskz_cvtepi8_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpmovsxbq ") }
__NPKCEE_VL __m128i _mm_mask_cvtepi8_epi64(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsxbq ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepi8_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovsxbq ") }
__NPKCEE_F __m512i _mm512_cvtepi16_epi32(__m256i __a) { __NPKCEE_1(__m512i, "vpmovsxwd ") }
__NPKCEE_F __m512i _mm512_mask_cvtepi16_epi32(__m512i __w, __mmask16 __u, __m256i __a) { __NPKCEE_1M("vpmovsxwd ") }
__NPKCEE_F __m512i _mm512_maskz_cvtepi16_epi32(__mmask16 __u, __m256i __a) { __NPKCEE_1Z(__m512i, "vpmovsxwd ") }
__NPKCEE_VL __m256i _mm256_mask_cvtepi16_epi32(__m256i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsxwd ") }
__NPKCEE_VL __m256i _mm256_maskz_cvtepi16_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpmovsxwd ") }
__NPKCEE_VL __m128i _mm_mask_cvtepi16_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsxwd ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepi16_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovsxwd ") }
__NPKCEE_F __m512i _mm512_cvtepi16_epi64(__m128i __a) { __NPKCEE_1(__m512i, "vpmovsxwq ") }
__NPKCEE_F __m512i _mm512_mask_cvtepi16_epi64(__m512i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsxwq ") }
__NPKCEE_F __m512i _mm512_maskz_cvtepi16_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m512i, "vpmovsxwq ") }
__NPKCEE_VL __m256i _mm256_mask_cvtepi16_epi64(__m256i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsxwq ") }
__NPKCEE_VL __m256i _mm256_maskz_cvtepi16_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpmovsxwq ") }
__NPKCEE_VL __m128i _mm_mask_cvtepi16_epi64(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsxwq ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepi16_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovsxwq ") }
__NPKCEE_F __m512i _mm512_cvtepi32_epi64(__m256i __a) { __NPKCEE_1(__m512i, "vpmovsxdq ") }
__NPKCEE_F __m512i _mm512_mask_cvtepi32_epi64(__m512i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovsxdq ") }
__NPKCEE_F __m512i _mm512_maskz_cvtepi32_epi64(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m512i, "vpmovsxdq ") }
__NPKCEE_VL __m256i _mm256_mask_cvtepi32_epi64(__m256i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsxdq ") }
__NPKCEE_VL __m256i _mm256_maskz_cvtepi32_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpmovsxdq ") }
__NPKCEE_VL __m128i _mm_mask_cvtepi32_epi64(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsxdq ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepi32_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovsxdq ") }
__NPKCEE_F __m512i _mm512_cvtepu8_epi32(__m128i __a) { __NPKCEE_1(__m512i, "vpmovzxbd ") }
__NPKCEE_F __m512i _mm512_mask_cvtepu8_epi32(__m512i __w, __mmask16 __u, __m128i __a) { __NPKCEE_1M("vpmovzxbd ") }
__NPKCEE_F __m512i _mm512_maskz_cvtepu8_epi32(__mmask16 __u, __m128i __a) { __NPKCEE_1Z(__m512i, "vpmovzxbd ") }
__NPKCEE_VL __m256i _mm256_mask_cvtepu8_epi32(__m256i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovzxbd ") }
__NPKCEE_VL __m256i _mm256_maskz_cvtepu8_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpmovzxbd ") }
__NPKCEE_VL __m128i _mm_mask_cvtepu8_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovzxbd ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepu8_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovzxbd ") }
__NPKCEE_F __m512i _mm512_cvtepu8_epi64(__m128i __a) { __NPKCEE_1(__m512i, "vpmovzxbq ") }
__NPKCEE_F __m512i _mm512_mask_cvtepu8_epi64(__m512i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovzxbq ") }
__NPKCEE_F __m512i _mm512_maskz_cvtepu8_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m512i, "vpmovzxbq ") }
__NPKCEE_VL __m256i _mm256_mask_cvtepu8_epi64(__m256i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovzxbq ") }
__NPKCEE_VL __m256i _mm256_maskz_cvtepu8_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpmovzxbq ") }
__NPKCEE_VL __m128i _mm_mask_cvtepu8_epi64(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovzxbq ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepu8_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovzxbq ") }
__NPKCEE_F __m512i _mm512_cvtepu16_epi32(__m256i __a) { __NPKCEE_1(__m512i, "vpmovzxwd ") }
__NPKCEE_F __m512i _mm512_mask_cvtepu16_epi32(__m512i __w, __mmask16 __u, __m256i __a) { __NPKCEE_1M("vpmovzxwd ") }
__NPKCEE_F __m512i _mm512_maskz_cvtepu16_epi32(__mmask16 __u, __m256i __a) { __NPKCEE_1Z(__m512i, "vpmovzxwd ") }
__NPKCEE_VL __m256i _mm256_mask_cvtepu16_epi32(__m256i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovzxwd ") }
__NPKCEE_VL __m256i _mm256_maskz_cvtepu16_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpmovzxwd ") }
__NPKCEE_VL __m128i _mm_mask_cvtepu16_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovzxwd ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepu16_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovzxwd ") }
__NPKCEE_F __m512i _mm512_cvtepu16_epi64(__m128i __a) { __NPKCEE_1(__m512i, "vpmovzxwq ") }
__NPKCEE_F __m512i _mm512_mask_cvtepu16_epi64(__m512i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovzxwq ") }
__NPKCEE_F __m512i _mm512_maskz_cvtepu16_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m512i, "vpmovzxwq ") }
__NPKCEE_VL __m256i _mm256_mask_cvtepu16_epi64(__m256i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovzxwq ") }
__NPKCEE_VL __m256i _mm256_maskz_cvtepu16_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpmovzxwq ") }
__NPKCEE_VL __m128i _mm_mask_cvtepu16_epi64(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovzxwq ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepu16_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovzxwq ") }
__NPKCEE_F __m512i _mm512_cvtepu32_epi64(__m256i __a) { __NPKCEE_1(__m512i, "vpmovzxdq ") }
__NPKCEE_F __m512i _mm512_mask_cvtepu32_epi64(__m512i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovzxdq ") }
__NPKCEE_F __m512i _mm512_maskz_cvtepu32_epi64(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m512i, "vpmovzxdq ") }
__NPKCEE_VL __m256i _mm256_mask_cvtepu32_epi64(__m256i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovzxdq ") }
__NPKCEE_VL __m256i _mm256_maskz_cvtepu32_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256i, "vpmovzxdq ") }
__NPKCEE_VL __m128i _mm_mask_cvtepu32_epi64(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovzxdq ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepu32_epi64(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovzxdq ") }
__NPKCEE_F __m512 _mm512_cvtepi32_ps(__m512i __a) { __NPKCEE_1(__m512, "vcvtdq2ps ") }
__NPKCEE_F __m512 _mm512_mask_cvtepi32_ps(__m512 __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vcvtdq2ps ") }
__NPKCEE_F __m512 _mm512_maskz_cvtepi32_ps(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m512, "vcvtdq2ps ") }
__NPKCEE_VL __m256 _mm256_mask_cvtepi32_ps(__m256 __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vcvtdq2ps ") }
__NPKCEE_VL __m256 _mm256_maskz_cvtepi32_ps(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256, "vcvtdq2ps ") }
__NPKCEE_VL __m128 _mm_mask_cvtepi32_ps(__m128 __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtdq2ps ") }
__NPKCEE_VL __m128 _mm_maskz_cvtepi32_ps(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128, "vcvtdq2ps ") }
__NPKCEE_F __m512 _mm512_cvtepu32_ps(__m512i __a) { __NPKCEE_1(__m512, "vcvtudq2ps ") }
__NPKCEE_F __m512 _mm512_mask_cvtepu32_ps(__m512 __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vcvtudq2ps ") }
__NPKCEE_F __m512 _mm512_maskz_cvtepu32_ps(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m512, "vcvtudq2ps ") }
__NPKCEE_VL __m256 _mm256_cvtepu32_ps(__m256i __a) { __NPKCEE_1(__m256, "vcvtudq2ps ") }
__NPKCEE_VL __m256 _mm256_mask_cvtepu32_ps(__m256 __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vcvtudq2ps ") }
__NPKCEE_VL __m256 _mm256_maskz_cvtepu32_ps(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m256, "vcvtudq2ps ") }
__NPKCEE_VL __m128 _mm_cvtepu32_ps(__m128i __a) { __NPKCEE_1(__m128, "vcvtudq2ps ") }
__NPKCEE_VL __m128 _mm_mask_cvtepu32_ps(__m128 __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtudq2ps ") }
__NPKCEE_VL __m128 _mm_maskz_cvtepu32_ps(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128, "vcvtudq2ps ") }
__NPKCEE_F __m512d _mm512_cvtepi32_pd(__m256i __a) { __NPKCEE_1(__m512d, "vcvtdq2pd ") }
__NPKCEE_F __m512d _mm512_mask_cvtepi32_pd(__m512d __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vcvtdq2pd ") }
__NPKCEE_F __m512d _mm512_maskz_cvtepi32_pd(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m512d, "vcvtdq2pd ") }
__NPKCEE_VL __m256d _mm256_mask_cvtepi32_pd(__m256d __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtdq2pd ") }
__NPKCEE_VL __m256d _mm256_maskz_cvtepi32_pd(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256d, "vcvtdq2pd ") }
__NPKCEE_VL __m128d _mm_mask_cvtepi32_pd(__m128d __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtdq2pd ") }
__NPKCEE_VL __m128d _mm_maskz_cvtepi32_pd(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128d, "vcvtdq2pd ") }
__NPKCEE_F __m512d _mm512_cvtepu32_pd(__m256i __a) { __NPKCEE_1(__m512d, "vcvtudq2pd ") }
__NPKCEE_F __m512d _mm512_mask_cvtepu32_pd(__m512d __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vcvtudq2pd ") }
__NPKCEE_F __m512d _mm512_maskz_cvtepu32_pd(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m512d, "vcvtudq2pd ") }
__NPKCEE_VL __m256d _mm256_cvtepu32_pd(__m128i __a) { __NPKCEE_1(__m256d, "vcvtudq2pd ") }
__NPKCEE_VL __m256d _mm256_mask_cvtepu32_pd(__m256d __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtudq2pd ") }
__NPKCEE_VL __m256d _mm256_maskz_cvtepu32_pd(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256d, "vcvtudq2pd ") }
__NPKCEE_VL __m128d _mm_cvtepu32_pd(__m128i __a) { __NPKCEE_1(__m128d, "vcvtudq2pd ") }
__NPKCEE_VL __m128d _mm_mask_cvtepu32_pd(__m128d __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtudq2pd ") }
__NPKCEE_VL __m128d _mm_maskz_cvtepu32_pd(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128d, "vcvtudq2pd ") }
__NPKCEE_F __m512i _mm512_cvtps_epi32(__m512 __a) { __NPKCEE_1(__m512i, "vcvtps2dq ") }
__NPKCEE_F __m512i _mm512_mask_cvtps_epi32(__m512i __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vcvtps2dq ") }
__NPKCEE_F __m512i _mm512_maskz_cvtps_epi32(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512i, "vcvtps2dq ") }
__NPKCEE_VL __m256i _mm256_mask_cvtps_epi32(__m256i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvtps2dq ") }
__NPKCEE_VL __m256i _mm256_maskz_cvtps_epi32(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256i, "vcvtps2dq ") }
__NPKCEE_VL __m128i _mm_mask_cvtps_epi32(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvtps2dq ") }
__NPKCEE_VL __m128i _mm_maskz_cvtps_epi32(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvtps2dq ") }
__NPKCEE_F __m512i _mm512_cvtps_epu32(__m512 __a) { __NPKCEE_1(__m512i, "vcvtps2udq ") }
__NPKCEE_F __m512i _mm512_mask_cvtps_epu32(__m512i __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vcvtps2udq ") }
__NPKCEE_F __m512i _mm512_maskz_cvtps_epu32(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512i, "vcvtps2udq ") }
__NPKCEE_VL __m256i _mm256_cvtps_epu32(__m256 __a) { __NPKCEE_1(__m256i, "vcvtps2udq ") }
__NPKCEE_VL __m256i _mm256_mask_cvtps_epu32(__m256i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvtps2udq ") }
__NPKCEE_VL __m256i _mm256_maskz_cvtps_epu32(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256i, "vcvtps2udq ") }
__NPKCEE_VL __m128i _mm_cvtps_epu32(__m128 __a) { __NPKCEE_1(__m128i, "vcvtps2udq ") }
__NPKCEE_VL __m128i _mm_mask_cvtps_epu32(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvtps2udq ") }
__NPKCEE_VL __m128i _mm_maskz_cvtps_epu32(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvtps2udq ") }
__NPKCEE_F __m512i _mm512_cvttps_epi32(__m512 __a) { __NPKCEE_1(__m512i, "vcvttps2dq ") }
__NPKCEE_F __m512i _mm512_mask_cvttps_epi32(__m512i __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vcvttps2dq ") }
__NPKCEE_F __m512i _mm512_maskz_cvttps_epi32(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512i, "vcvttps2dq ") }
__NPKCEE_VL __m256i _mm256_mask_cvttps_epi32(__m256i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvttps2dq ") }
__NPKCEE_VL __m256i _mm256_maskz_cvttps_epi32(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256i, "vcvttps2dq ") }
__NPKCEE_VL __m128i _mm_mask_cvttps_epi32(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2dq ") }
__NPKCEE_VL __m128i _mm_maskz_cvttps_epi32(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvttps2dq ") }
__NPKCEE_F __m512i _mm512_cvttps_epu32(__m512 __a) { __NPKCEE_1(__m512i, "vcvttps2udq ") }
__NPKCEE_F __m512i _mm512_mask_cvttps_epu32(__m512i __w, __mmask16 __u, __m512 __a) { __NPKCEE_1M("vcvttps2udq ") }
__NPKCEE_F __m512i _mm512_maskz_cvttps_epu32(__mmask16 __u, __m512 __a) { __NPKCEE_1Z(__m512i, "vcvttps2udq ") }
__NPKCEE_VL __m256i _mm256_cvttps_epu32(__m256 __a) { __NPKCEE_1(__m256i, "vcvttps2udq ") }
__NPKCEE_VL __m256i _mm256_mask_cvttps_epu32(__m256i __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvttps2udq ") }
__NPKCEE_VL __m256i _mm256_maskz_cvttps_epu32(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m256i, "vcvttps2udq ") }
__NPKCEE_VL __m128i _mm_cvttps_epu32(__m128 __a) { __NPKCEE_1(__m128i, "vcvttps2udq ") }
__NPKCEE_VL __m128i _mm_mask_cvttps_epu32(__m128i __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvttps2udq ") }
__NPKCEE_VL __m128i _mm_maskz_cvttps_epu32(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128i, "vcvttps2udq ") }
__NPKCEE_F __m256i _mm512_cvtpd_epi32(__m512d __a) { __NPKCEE_1(__m256i, "vcvtpd2dq ") }
__NPKCEE_F __m256i _mm512_mask_cvtpd_epi32(__m256i __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvtpd2dq ") }
__NPKCEE_F __m256i _mm512_maskz_cvtpd_epi32(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m256i, "vcvtpd2dq ") }
__NPKCEE_VL __m128i _mm256_mask_cvtpd_epi32(__m128i __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvtpd2dq ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtpd_epi32(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m128i, "vcvtpd2dq ") }
__NPKCEE_VL __m128i _mm_mask_cvtpd_epi32(__m128i __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvtpd2dq ") }
__NPKCEE_VL __m128i _mm_maskz_cvtpd_epi32(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128i, "vcvtpd2dq ") }
__NPKCEE_F __m256i _mm512_cvtpd_epu32(__m512d __a) { __NPKCEE_1(__m256i, "vcvtpd2udq ") }
__NPKCEE_F __m256i _mm512_mask_cvtpd_epu32(__m256i __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvtpd2udq ") }
__NPKCEE_F __m256i _mm512_maskz_cvtpd_epu32(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m256i, "vcvtpd2udq ") }
__NPKCEE_VL __m128i _mm256_cvtpd_epu32(__m256d __a) { __NPKCEE_1(__m128i, "vcvtpd2udq ") }
__NPKCEE_VL __m128i _mm256_mask_cvtpd_epu32(__m128i __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvtpd2udq ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtpd_epu32(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m128i, "vcvtpd2udq ") }
__NPKCEE_VL __m128i _mm_cvtpd_epu32(__m128d __a) { __NPKCEE_1(__m128i, "vcvtpd2udq ") }
__NPKCEE_VL __m128i _mm_mask_cvtpd_epu32(__m128i __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvtpd2udq ") }
__NPKCEE_VL __m128i _mm_maskz_cvtpd_epu32(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128i, "vcvtpd2udq ") }
__NPKCEE_F __m256i _mm512_cvttpd_epi32(__m512d __a) { __NPKCEE_1(__m256i, "vcvttpd2dq ") }
__NPKCEE_F __m256i _mm512_mask_cvttpd_epi32(__m256i __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvttpd2dq ") }
__NPKCEE_F __m256i _mm512_maskz_cvttpd_epi32(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m256i, "vcvttpd2dq ") }
__NPKCEE_VL __m128i _mm256_mask_cvttpd_epi32(__m128i __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvttpd2dq ") }
__NPKCEE_VL __m128i _mm256_maskz_cvttpd_epi32(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m128i, "vcvttpd2dq ") }
__NPKCEE_VL __m128i _mm_mask_cvttpd_epi32(__m128i __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvttpd2dq ") }
__NPKCEE_VL __m128i _mm_maskz_cvttpd_epi32(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128i, "vcvttpd2dq ") }
__NPKCEE_F __m256i _mm512_cvttpd_epu32(__m512d __a) { __NPKCEE_1(__m256i, "vcvttpd2udq ") }
__NPKCEE_F __m256i _mm512_mask_cvttpd_epu32(__m256i __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvttpd2udq ") }
__NPKCEE_F __m256i _mm512_maskz_cvttpd_epu32(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m256i, "vcvttpd2udq ") }
__NPKCEE_VL __m128i _mm256_cvttpd_epu32(__m256d __a) { __NPKCEE_1(__m128i, "vcvttpd2udq ") }
__NPKCEE_VL __m128i _mm256_mask_cvttpd_epu32(__m128i __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvttpd2udq ") }
__NPKCEE_VL __m128i _mm256_maskz_cvttpd_epu32(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m128i, "vcvttpd2udq ") }
__NPKCEE_VL __m128i _mm_cvttpd_epu32(__m128d __a) { __NPKCEE_1(__m128i, "vcvttpd2udq ") }
__NPKCEE_VL __m128i _mm_mask_cvttpd_epu32(__m128i __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvttpd2udq ") }
__NPKCEE_VL __m128i _mm_maskz_cvttpd_epu32(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128i, "vcvttpd2udq ") }
__NPKCEE_F __m512d _mm512_cvtps_pd(__m256 __a) { __NPKCEE_1(__m512d, "vcvtps2pd ") }
__NPKCEE_F __m512d _mm512_mask_cvtps_pd(__m512d __w, __mmask8 __u, __m256 __a) { __NPKCEE_1M("vcvtps2pd ") }
__NPKCEE_F __m512d _mm512_maskz_cvtps_pd(__mmask8 __u, __m256 __a) { __NPKCEE_1Z(__m512d, "vcvtps2pd ") }
__NPKCEE_VL __m256d _mm256_mask_cvtps_pd(__m256d __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvtps2pd ") }
__NPKCEE_VL __m256d _mm256_maskz_cvtps_pd(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m256d, "vcvtps2pd ") }
__NPKCEE_VL __m128d _mm_mask_cvtps_pd(__m128d __w, __mmask8 __u, __m128 __a) { __NPKCEE_1M("vcvtps2pd ") }
__NPKCEE_VL __m128d _mm_maskz_cvtps_pd(__mmask8 __u, __m128 __a) { __NPKCEE_1Z(__m128d, "vcvtps2pd ") }
__NPKCEE_F __m256 _mm512_cvtpd_ps(__m512d __a) { __NPKCEE_1(__m256, "vcvtpd2ps ") }
__NPKCEE_F __m256 _mm512_mask_cvtpd_ps(__m256 __w, __mmask8 __u, __m512d __a) { __NPKCEE_1M("vcvtpd2ps ") }
__NPKCEE_F __m256 _mm512_maskz_cvtpd_ps(__mmask8 __u, __m512d __a) { __NPKCEE_1Z(__m256, "vcvtpd2ps ") }
__NPKCEE_VL __m128 _mm256_mask_cvtpd_ps(__m128 __w, __mmask8 __u, __m256d __a) { __NPKCEE_1M("vcvtpd2ps ") }
__NPKCEE_VL __m128 _mm256_maskz_cvtpd_ps(__mmask8 __u, __m256d __a) { __NPKCEE_1Z(__m128, "vcvtpd2ps ") }
__NPKCEE_VL __m128 _mm_mask_cvtpd_ps(__m128 __w, __mmask8 __u, __m128d __a) { __NPKCEE_1M("vcvtpd2ps ") }
__NPKCEE_VL __m128 _mm_maskz_cvtpd_ps(__mmask8 __u, __m128d __a) { __NPKCEE_1Z(__m128, "vcvtpd2ps ") }
__NPKCEE_F __m512 _mm512_cvtph_ps(__m256i __a) { __NPKCEE_1(__m512, "vcvtph2ps ") }
__NPKCEE_F __m512 _mm512_mask_cvtph_ps(__m512 __w, __mmask16 __u, __m256i __a) { __NPKCEE_1M("vcvtph2ps ") }
__NPKCEE_F __m512 _mm512_maskz_cvtph_ps(__mmask16 __u, __m256i __a) { __NPKCEE_1Z(__m512, "vcvtph2ps ") }
__NPKCEE_VL __m256 _mm256_mask_cvtph_ps(__m256 __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtph2ps ") }
__NPKCEE_VL __m256 _mm256_maskz_cvtph_ps(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m256, "vcvtph2ps ") }
__NPKCEE_VL __m128 _mm_mask_cvtph_ps(__m128 __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vcvtph2ps ") }
__NPKCEE_VL __m128 _mm_maskz_cvtph_ps(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128, "vcvtph2ps ") }
#define _mm512_cvt_roundepi32_ps(__a, __n) __NPKCEE_1N(__m512, "vcvtdq2ps %R[n]", (__m512i)(__a), (__n))
#define _mm512_mask_cvt_roundepi32_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m512, "vcvtdq2ps %R[n]", (__m512)(__w), (__mmask16)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_cvt_roundepi32_ps(__u, __a, __n) __NPKCEE_1NZ(__m512, "vcvtdq2ps %R[n]", (__mmask16)(__u), (__m512i)(__a), (__n))
#define _mm512_cvt_roundepu32_ps(__a, __n) __NPKCEE_1N(__m512, "vcvtudq2ps %R[n]", (__m512i)(__a), (__n))
#define _mm512_mask_cvt_roundepu32_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m512, "vcvtudq2ps %R[n]", (__m512)(__w), (__mmask16)(__u), (__m512i)(__a), (__n))
#define _mm512_maskz_cvt_roundepu32_ps(__u, __a, __n) __NPKCEE_1NZ(__m512, "vcvtudq2ps %R[n]", (__mmask16)(__u), (__m512i)(__a), (__n))
#define _mm512_cvt_roundps_epi32(__a, __n) __NPKCEE_1N(__m512i, "vcvtps2dq %R[n]", (__m512)(__a), (__n))
#define _mm512_mask_cvt_roundps_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtps2dq %R[n]", (__m512i)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_cvt_roundps_epi32(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtps2dq %R[n]", (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_cvt_roundps_epu32(__a, __n) __NPKCEE_1N(__m512i, "vcvtps2udq %R[n]", (__m512)(__a), (__n))
#define _mm512_mask_cvt_roundps_epu32(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvtps2udq %R[n]", (__m512i)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_cvt_roundps_epu32(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvtps2udq %R[n]", (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_cvtt_roundps_epi32(__a, __n) __NPKCEE_1N(__m512i, "vcvttps2dq %r[n]", (__m512)(__a), (__n))
#define _mm512_mask_cvtt_roundps_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttps2dq %r[n]", (__m512i)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_cvtt_roundps_epi32(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttps2dq %r[n]", (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_cvtt_roundps_epu32(__a, __n) __NPKCEE_1N(__m512i, "vcvttps2udq %r[n]", (__m512)(__a), (__n))
#define _mm512_mask_cvtt_roundps_epu32(__w, __u, __a, __n) __NPKCEE_1NM(__m512i, "vcvttps2udq %r[n]", (__m512i)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_cvtt_roundps_epu32(__u, __a, __n) __NPKCEE_1NZ(__m512i, "vcvttps2udq %r[n]", (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_cvt_roundpd_epi32(__a, __n) __NPKCEE_1N(__m256i, "vcvtpd2dq %R[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvt_roundpd_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vcvtpd2dq %R[n]", (__m256i)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvt_roundpd_epi32(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vcvtpd2dq %R[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_cvt_roundpd_epu32(__a, __n) __NPKCEE_1N(__m256i, "vcvtpd2udq %R[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvt_roundpd_epu32(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vcvtpd2udq %R[n]", (__m256i)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvt_roundpd_epu32(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vcvtpd2udq %R[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_cvtt_roundpd_epi32(__a, __n) __NPKCEE_1N(__m256i, "vcvttpd2dq %r[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvtt_roundpd_epi32(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vcvttpd2dq %r[n]", (__m256i)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvtt_roundpd_epi32(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vcvttpd2dq %r[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_cvtt_roundpd_epu32(__a, __n) __NPKCEE_1N(__m256i, "vcvttpd2udq %r[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvtt_roundpd_epu32(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vcvttpd2udq %r[n]", (__m256i)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvtt_roundpd_epu32(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vcvttpd2udq %r[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_cvt_roundps_pd(__a, __n) __NPKCEE_1N(__m512d, "vcvtps2pd %r[n]", (__m256)(__a), (__n))
#define _mm512_mask_cvt_roundps_pd(__w, __u, __a, __n) __NPKCEE_1NM(__m512d, "vcvtps2pd %r[n]", (__m512d)(__w), (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm512_maskz_cvt_roundps_pd(__u, __a, __n) __NPKCEE_1NZ(__m512d, "vcvtps2pd %r[n]", (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm512_cvt_roundpd_ps(__a, __n) __NPKCEE_1N(__m256, "vcvtpd2ps %R[n]", (__m512d)(__a), (__n))
#define _mm512_mask_cvt_roundpd_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m256, "vcvtpd2ps %R[n]", (__m256)(__w), (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_maskz_cvt_roundpd_ps(__u, __a, __n) __NPKCEE_1NZ(__m256, "vcvtpd2ps %R[n]", (__mmask8)(__u), (__m512d)(__a), (__n))
#define _mm512_cvt_roundph_ps(__a, __n) __NPKCEE_1N(__m512, "vcvtph2ps %r[n]", (__m256i)(__a), (__n))
#define _mm512_mask_cvt_roundph_ps(__w, __u, __a, __n) __NPKCEE_1NM(__m512, "vcvtph2ps %r[n]", (__m512)(__w), (__mmask16)(__u), (__m256i)(__a), (__n))
#define _mm512_maskz_cvt_roundph_ps(__u, __a, __n) __NPKCEE_1NZ(__m512, "vcvtph2ps %r[n]", (__mmask16)(__u), (__m256i)(__a), (__n))
#define _mm512_cvtps_ph(__a, __n) __NPKCEE_1N(__m256i, "vcvtps2ph %[n], ", (__m512)(__a), (__n))
#define _mm512_mask_cvtps_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m256i, "vcvtps2ph %[n], ", (__m256i)(__w), (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm512_maskz_cvtps_ph(__u, __a, __n) __NPKCEE_1NZ(__m256i, "vcvtps2ph %[n], ", (__mmask16)(__u), (__m512)(__a), (__n))
#define _mm256_mask_cvtps_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m128i, "vcvtps2ph %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm256_maskz_cvtps_ph(__u, __a, __n) __NPKCEE_1NZ(__m128i, "vcvtps2ph %[n], ", (__mmask8)(__u), (__m256)(__a), (__n))
#define _mm_mask_cvtps_ph(__w, __u, __a, __n) __NPKCEE_1NM(__m128i, "vcvtps2ph %[n], ", (__m128i)(__w), (__mmask8)(__u), (__m128)(__a), (__n))
#define _mm_maskz_cvtps_ph(__u, __a, __n) __NPKCEE_1NZ(__m128i, "vcvtps2ph %[n], ", (__mmask8)(__u), (__m128)(__a), (__n))
#define _mm512_cvt_roundps_ph(__a, __n) _mm512_cvtps_ph((__a), (__n))
#define _mm512_mask_cvt_roundps_ph(__w, __u, __a, __n) _mm512_mask_cvtps_ph((__w), (__u), (__a), (__n))
#define _mm256_mask_cvt_roundps_ph(__w, __u, __a, __n) _mm256_mask_cvtps_ph((__w), (__u), (__a), (__n))
#define _mm_mask_cvt_roundps_ph(__w, __u, __a, __n) _mm_mask_cvtps_ph((__w), (__u), (__a), (__n))
#define _mm512_maskz_cvt_roundps_ph(__u, __a, __n) _mm512_maskz_cvtps_ph((__u), (__a), (__n))
#define _mm256_maskz_cvt_roundps_ph(__u, __a, __n) _mm256_maskz_cvtps_ph((__u), (__a), (__n))
#define _mm_maskz_cvt_roundps_ph(__u, __a, __n) _mm_maskz_cvtps_ph((__u), (__a), (__n))
__NPKCEE_F __m512d _mm512_cvtepi32lo_pd(__m512i __a) { return _mm512_cvtepi32_pd(_mm512_castsi512_si256(__a)); }
__NPKCEE_F __m512d _mm512_mask_cvtepi32lo_pd(__m512d __w, __mmask8 __u, __m512i __a) { return _mm512_mask_cvtepi32_pd(__w, __u, _mm512_castsi512_si256(__a)); }
__NPKCEE_F __m512d _mm512_cvtepu32lo_pd(__m512i __a) { return _mm512_cvtepu32_pd(_mm512_castsi512_si256(__a)); }
__NPKCEE_F __m512d _mm512_mask_cvtepu32lo_pd(__m512d __w, __mmask8 __u, __m512i __a) { return _mm512_mask_cvtepu32_pd(__w, __u, _mm512_castsi512_si256(__a)); }
__NPKCEE_F __m512d _mm512_cvtpslo_pd(__m512 __a) { return _mm512_cvtps_pd(_mm512_castps512_ps256(__a)); }
__NPKCEE_F __m512d _mm512_mask_cvtpslo_pd(__m512d __w, __mmask8 __u, __m512 __a) { return _mm512_mask_cvtps_pd(__w, __u, _mm512_castps512_ps256(__a)); }
__NPKCEE_F __m512 _mm512_cvtpd_pslo(__m512d __a) { return _mm512_zextps256_ps512(_mm512_cvtpd_ps(__a)); }
__NPKCEE_F __m512 _mm512_mask_cvtpd_pslo(__m512 __w, __mmask8 __u, __m512d __a) { return _mm512_zextps256_ps512(_mm512_mask_cvtpd_ps(_mm512_castps512_ps256(__w), __u, __a)); }
__NPKCEE_F __m128i _mm512_cvtepi32_epi8(__m512i __a) { __NPKCEE_1(__m128i, "vpmovdb ") }
__NPKCEE_F __m128i _mm512_mask_cvtepi32_epi8(__m128i __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vpmovdb ") }
__NPKCEE_F __m128i _mm512_maskz_cvtepi32_epi8(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m128i, "vpmovdb ") }
__NPKCEE_VL __m128i _mm256_cvtepi32_epi8(__m256i __a) { __NPKCEE_1(__m128i, "vpmovdb ") }
__NPKCEE_VL __m128i _mm256_mask_cvtepi32_epi8(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovdb ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtepi32_epi8(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovdb ") }
__NPKCEE_VL __m128i _mm_cvtepi32_epi8(__m128i __a) { __NPKCEE_1(__m128i, "vpmovdb ") }
__NPKCEE_VL __m128i _mm_mask_cvtepi32_epi8(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovdb ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepi32_epi8(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovdb ") }
__NPKCEE_F void _mm512_mask_cvtepi32_storeu_epi8(void *__p, __mmask16 __u, __m512i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovdb ") }
__NPKCEE_VL void _mm256_mask_cvtepi32_storeu_epi8(void *__p, __mmask8 __u, __m256i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovdb ") }
__NPKCEE_VL void _mm_mask_cvtepi32_storeu_epi8(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned int __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovdb ") }
__NPKCEE_F __m128i _mm512_cvtsepi32_epi8(__m512i __a) { __NPKCEE_1(__m128i, "vpmovsdb ") }
__NPKCEE_F __m128i _mm512_mask_cvtsepi32_epi8(__m128i __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vpmovsdb ") }
__NPKCEE_F __m128i _mm512_maskz_cvtsepi32_epi8(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m128i, "vpmovsdb ") }
__NPKCEE_VL __m128i _mm256_cvtsepi32_epi8(__m256i __a) { __NPKCEE_1(__m128i, "vpmovsdb ") }
__NPKCEE_VL __m128i _mm256_mask_cvtsepi32_epi8(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovsdb ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtsepi32_epi8(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovsdb ") }
__NPKCEE_VL __m128i _mm_cvtsepi32_epi8(__m128i __a) { __NPKCEE_1(__m128i, "vpmovsdb ") }
__NPKCEE_VL __m128i _mm_mask_cvtsepi32_epi8(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsdb ") }
__NPKCEE_VL __m128i _mm_maskz_cvtsepi32_epi8(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovsdb ") }
__NPKCEE_F void _mm512_mask_cvtsepi32_storeu_epi8(void *__p, __mmask16 __u, __m512i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsdb ") }
__NPKCEE_VL void _mm256_mask_cvtsepi32_storeu_epi8(void *__p, __mmask8 __u, __m256i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsdb ") }
__NPKCEE_VL void _mm_mask_cvtsepi32_storeu_epi8(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned int __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsdb ") }
__NPKCEE_F __m128i _mm512_cvtusepi32_epi8(__m512i __a) { __NPKCEE_1(__m128i, "vpmovusdb ") }
__NPKCEE_F __m128i _mm512_mask_cvtusepi32_epi8(__m128i __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vpmovusdb ") }
__NPKCEE_F __m128i _mm512_maskz_cvtusepi32_epi8(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m128i, "vpmovusdb ") }
__NPKCEE_VL __m128i _mm256_cvtusepi32_epi8(__m256i __a) { __NPKCEE_1(__m128i, "vpmovusdb ") }
__NPKCEE_VL __m128i _mm256_mask_cvtusepi32_epi8(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovusdb ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtusepi32_epi8(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovusdb ") }
__NPKCEE_VL __m128i _mm_cvtusepi32_epi8(__m128i __a) { __NPKCEE_1(__m128i, "vpmovusdb ") }
__NPKCEE_VL __m128i _mm_mask_cvtusepi32_epi8(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovusdb ") }
__NPKCEE_VL __m128i _mm_maskz_cvtusepi32_epi8(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovusdb ") }
__NPKCEE_F void _mm512_mask_cvtusepi32_storeu_epi8(void *__p, __mmask16 __u, __m512i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusdb ") }
__NPKCEE_VL void _mm256_mask_cvtusepi32_storeu_epi8(void *__p, __mmask8 __u, __m256i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusdb ") }
__NPKCEE_VL void _mm_mask_cvtusepi32_storeu_epi8(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned int __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusdb ") }
__NPKCEE_F __m256i _mm512_cvtepi32_epi16(__m512i __a) { __NPKCEE_1(__m256i, "vpmovdw ") }
__NPKCEE_F __m256i _mm512_mask_cvtepi32_epi16(__m256i __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vpmovdw ") }
__NPKCEE_F __m256i _mm512_maskz_cvtepi32_epi16(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m256i, "vpmovdw ") }
__NPKCEE_VL __m128i _mm256_cvtepi32_epi16(__m256i __a) { __NPKCEE_1(__m128i, "vpmovdw ") }
__NPKCEE_VL __m128i _mm256_mask_cvtepi32_epi16(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovdw ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtepi32_epi16(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovdw ") }
__NPKCEE_VL __m128i _mm_cvtepi32_epi16(__m128i __a) { __NPKCEE_1(__m128i, "vpmovdw ") }
__NPKCEE_VL __m128i _mm_mask_cvtepi32_epi16(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovdw ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepi32_epi16(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovdw ") }
__NPKCEE_F void _mm512_mask_cvtepi32_storeu_epi16(void *__p, __mmask16 __u, __m512i __a) { typedef __m256i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovdw ") }
__NPKCEE_VL void _mm256_mask_cvtepi32_storeu_epi16(void *__p, __mmask8 __u, __m256i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovdw ") }
__NPKCEE_VL void _mm_mask_cvtepi32_storeu_epi16(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovdw ") }
__NPKCEE_F __m256i _mm512_cvtsepi32_epi16(__m512i __a) { __NPKCEE_1(__m256i, "vpmovsdw ") }
__NPKCEE_F __m256i _mm512_mask_cvtsepi32_epi16(__m256i __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vpmovsdw ") }
__NPKCEE_F __m256i _mm512_maskz_cvtsepi32_epi16(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m256i, "vpmovsdw ") }
__NPKCEE_VL __m128i _mm256_cvtsepi32_epi16(__m256i __a) { __NPKCEE_1(__m128i, "vpmovsdw ") }
__NPKCEE_VL __m128i _mm256_mask_cvtsepi32_epi16(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovsdw ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtsepi32_epi16(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovsdw ") }
__NPKCEE_VL __m128i _mm_cvtsepi32_epi16(__m128i __a) { __NPKCEE_1(__m128i, "vpmovsdw ") }
__NPKCEE_VL __m128i _mm_mask_cvtsepi32_epi16(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsdw ") }
__NPKCEE_VL __m128i _mm_maskz_cvtsepi32_epi16(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovsdw ") }
__NPKCEE_F void _mm512_mask_cvtsepi32_storeu_epi16(void *__p, __mmask16 __u, __m512i __a) { typedef __m256i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsdw ") }
__NPKCEE_VL void _mm256_mask_cvtsepi32_storeu_epi16(void *__p, __mmask8 __u, __m256i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsdw ") }
__NPKCEE_VL void _mm_mask_cvtsepi32_storeu_epi16(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsdw ") }
__NPKCEE_F __m256i _mm512_cvtusepi32_epi16(__m512i __a) { __NPKCEE_1(__m256i, "vpmovusdw ") }
__NPKCEE_F __m256i _mm512_mask_cvtusepi32_epi16(__m256i __w, __mmask16 __u, __m512i __a) { __NPKCEE_1M("vpmovusdw ") }
__NPKCEE_F __m256i _mm512_maskz_cvtusepi32_epi16(__mmask16 __u, __m512i __a) { __NPKCEE_1Z(__m256i, "vpmovusdw ") }
__NPKCEE_VL __m128i _mm256_cvtusepi32_epi16(__m256i __a) { __NPKCEE_1(__m128i, "vpmovusdw ") }
__NPKCEE_VL __m128i _mm256_mask_cvtusepi32_epi16(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovusdw ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtusepi32_epi16(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovusdw ") }
__NPKCEE_VL __m128i _mm_cvtusepi32_epi16(__m128i __a) { __NPKCEE_1(__m128i, "vpmovusdw ") }
__NPKCEE_VL __m128i _mm_mask_cvtusepi32_epi16(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovusdw ") }
__NPKCEE_VL __m128i _mm_maskz_cvtusepi32_epi16(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovusdw ") }
__NPKCEE_F void _mm512_mask_cvtusepi32_storeu_epi16(void *__p, __mmask16 __u, __m512i __a) { typedef __m256i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusdw ") }
__NPKCEE_VL void _mm256_mask_cvtusepi32_storeu_epi16(void *__p, __mmask8 __u, __m256i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusdw ") }
__NPKCEE_VL void _mm_mask_cvtusepi32_storeu_epi16(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusdw ") }
__NPKCEE_F __m128i _mm512_cvtepi64_epi8(__m512i __a) { __NPKCEE_1(__m128i, "vpmovqb ") }
__NPKCEE_F __m128i _mm512_mask_cvtepi64_epi8(__m128i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpmovqb ") }
__NPKCEE_F __m128i _mm512_maskz_cvtepi64_epi8(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m128i, "vpmovqb ") }
__NPKCEE_VL __m128i _mm256_cvtepi64_epi8(__m256i __a) { __NPKCEE_1(__m128i, "vpmovqb ") }
__NPKCEE_VL __m128i _mm256_mask_cvtepi64_epi8(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovqb ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtepi64_epi8(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovqb ") }
__NPKCEE_VL __m128i _mm_cvtepi64_epi8(__m128i __a) { __NPKCEE_1(__m128i, "vpmovqb ") }
__NPKCEE_VL __m128i _mm_mask_cvtepi64_epi8(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovqb ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepi64_epi8(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovqb ") }
__NPKCEE_F void _mm512_mask_cvtepi64_storeu_epi8(void *__p, __mmask8 __u, __m512i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovqb ") }
__NPKCEE_VL void _mm256_mask_cvtepi64_storeu_epi8(void *__p, __mmask8 __u, __m256i __a) { typedef unsigned int __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovqb ") }
__NPKCEE_VL void _mm_mask_cvtepi64_storeu_epi8(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned short __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovqb ") }
__NPKCEE_F __m128i _mm512_cvtsepi64_epi8(__m512i __a) { __NPKCEE_1(__m128i, "vpmovsqb ") }
__NPKCEE_F __m128i _mm512_mask_cvtsepi64_epi8(__m128i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpmovsqb ") }
__NPKCEE_F __m128i _mm512_maskz_cvtsepi64_epi8(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m128i, "vpmovsqb ") }
__NPKCEE_VL __m128i _mm256_cvtsepi64_epi8(__m256i __a) { __NPKCEE_1(__m128i, "vpmovsqb ") }
__NPKCEE_VL __m128i _mm256_mask_cvtsepi64_epi8(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovsqb ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtsepi64_epi8(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovsqb ") }
__NPKCEE_VL __m128i _mm_cvtsepi64_epi8(__m128i __a) { __NPKCEE_1(__m128i, "vpmovsqb ") }
__NPKCEE_VL __m128i _mm_mask_cvtsepi64_epi8(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsqb ") }
__NPKCEE_VL __m128i _mm_maskz_cvtsepi64_epi8(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovsqb ") }
__NPKCEE_F void _mm512_mask_cvtsepi64_storeu_epi8(void *__p, __mmask8 __u, __m512i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsqb ") }
__NPKCEE_VL void _mm256_mask_cvtsepi64_storeu_epi8(void *__p, __mmask8 __u, __m256i __a) { typedef unsigned int __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsqb ") }
__NPKCEE_VL void _mm_mask_cvtsepi64_storeu_epi8(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned short __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsqb ") }
__NPKCEE_F __m128i _mm512_cvtusepi64_epi8(__m512i __a) { __NPKCEE_1(__m128i, "vpmovusqb ") }
__NPKCEE_F __m128i _mm512_mask_cvtusepi64_epi8(__m128i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpmovusqb ") }
__NPKCEE_F __m128i _mm512_maskz_cvtusepi64_epi8(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m128i, "vpmovusqb ") }
__NPKCEE_VL __m128i _mm256_cvtusepi64_epi8(__m256i __a) { __NPKCEE_1(__m128i, "vpmovusqb ") }
__NPKCEE_VL __m128i _mm256_mask_cvtusepi64_epi8(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovusqb ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtusepi64_epi8(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovusqb ") }
__NPKCEE_VL __m128i _mm_cvtusepi64_epi8(__m128i __a) { __NPKCEE_1(__m128i, "vpmovusqb ") }
__NPKCEE_VL __m128i _mm_mask_cvtusepi64_epi8(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovusqb ") }
__NPKCEE_VL __m128i _mm_maskz_cvtusepi64_epi8(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovusqb ") }
__NPKCEE_F void _mm512_mask_cvtusepi64_storeu_epi8(void *__p, __mmask8 __u, __m512i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusqb ") }
__NPKCEE_VL void _mm256_mask_cvtusepi64_storeu_epi8(void *__p, __mmask8 __u, __m256i __a) { typedef unsigned int __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusqb ") }
__NPKCEE_VL void _mm_mask_cvtusepi64_storeu_epi8(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned short __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusqb ") }
__NPKCEE_F __m128i _mm512_cvtepi64_epi16(__m512i __a) { __NPKCEE_1(__m128i, "vpmovqw ") }
__NPKCEE_F __m128i _mm512_mask_cvtepi64_epi16(__m128i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpmovqw ") }
__NPKCEE_F __m128i _mm512_maskz_cvtepi64_epi16(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m128i, "vpmovqw ") }
__NPKCEE_VL __m128i _mm256_cvtepi64_epi16(__m256i __a) { __NPKCEE_1(__m128i, "vpmovqw ") }
__NPKCEE_VL __m128i _mm256_mask_cvtepi64_epi16(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovqw ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtepi64_epi16(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovqw ") }
__NPKCEE_VL __m128i _mm_cvtepi64_epi16(__m128i __a) { __NPKCEE_1(__m128i, "vpmovqw ") }
__NPKCEE_VL __m128i _mm_mask_cvtepi64_epi16(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovqw ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepi64_epi16(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovqw ") }
__NPKCEE_F void _mm512_mask_cvtepi64_storeu_epi16(void *__p, __mmask8 __u, __m512i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovqw ") }
__NPKCEE_VL void _mm256_mask_cvtepi64_storeu_epi16(void *__p, __mmask8 __u, __m256i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovqw ") }
__NPKCEE_VL void _mm_mask_cvtepi64_storeu_epi16(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned int __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovqw ") }
__NPKCEE_F __m128i _mm512_cvtsepi64_epi16(__m512i __a) { __NPKCEE_1(__m128i, "vpmovsqw ") }
__NPKCEE_F __m128i _mm512_mask_cvtsepi64_epi16(__m128i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpmovsqw ") }
__NPKCEE_F __m128i _mm512_maskz_cvtsepi64_epi16(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m128i, "vpmovsqw ") }
__NPKCEE_VL __m128i _mm256_cvtsepi64_epi16(__m256i __a) { __NPKCEE_1(__m128i, "vpmovsqw ") }
__NPKCEE_VL __m128i _mm256_mask_cvtsepi64_epi16(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovsqw ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtsepi64_epi16(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovsqw ") }
__NPKCEE_VL __m128i _mm_cvtsepi64_epi16(__m128i __a) { __NPKCEE_1(__m128i, "vpmovsqw ") }
__NPKCEE_VL __m128i _mm_mask_cvtsepi64_epi16(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsqw ") }
__NPKCEE_VL __m128i _mm_maskz_cvtsepi64_epi16(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovsqw ") }
__NPKCEE_F void _mm512_mask_cvtsepi64_storeu_epi16(void *__p, __mmask8 __u, __m512i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsqw ") }
__NPKCEE_VL void _mm256_mask_cvtsepi64_storeu_epi16(void *__p, __mmask8 __u, __m256i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsqw ") }
__NPKCEE_VL void _mm_mask_cvtsepi64_storeu_epi16(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned int __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsqw ") }
__NPKCEE_F __m128i _mm512_cvtusepi64_epi16(__m512i __a) { __NPKCEE_1(__m128i, "vpmovusqw ") }
__NPKCEE_F __m128i _mm512_mask_cvtusepi64_epi16(__m128i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpmovusqw ") }
__NPKCEE_F __m128i _mm512_maskz_cvtusepi64_epi16(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m128i, "vpmovusqw ") }
__NPKCEE_VL __m128i _mm256_cvtusepi64_epi16(__m256i __a) { __NPKCEE_1(__m128i, "vpmovusqw ") }
__NPKCEE_VL __m128i _mm256_mask_cvtusepi64_epi16(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovusqw ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtusepi64_epi16(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovusqw ") }
__NPKCEE_VL __m128i _mm_cvtusepi64_epi16(__m128i __a) { __NPKCEE_1(__m128i, "vpmovusqw ") }
__NPKCEE_VL __m128i _mm_mask_cvtusepi64_epi16(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovusqw ") }
__NPKCEE_VL __m128i _mm_maskz_cvtusepi64_epi16(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovusqw ") }
__NPKCEE_F void _mm512_mask_cvtusepi64_storeu_epi16(void *__p, __mmask8 __u, __m512i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusqw ") }
__NPKCEE_VL void _mm256_mask_cvtusepi64_storeu_epi16(void *__p, __mmask8 __u, __m256i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusqw ") }
__NPKCEE_VL void _mm_mask_cvtusepi64_storeu_epi16(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned int __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusqw ") }
__NPKCEE_F __m256i _mm512_cvtepi64_epi32(__m512i __a) { __NPKCEE_1(__m256i, "vpmovqd ") }
__NPKCEE_F __m256i _mm512_mask_cvtepi64_epi32(__m256i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpmovqd ") }
__NPKCEE_F __m256i _mm512_maskz_cvtepi64_epi32(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m256i, "vpmovqd ") }
__NPKCEE_VL __m128i _mm256_cvtepi64_epi32(__m256i __a) { __NPKCEE_1(__m128i, "vpmovqd ") }
__NPKCEE_VL __m128i _mm256_mask_cvtepi64_epi32(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovqd ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtepi64_epi32(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovqd ") }
__NPKCEE_VL __m128i _mm_cvtepi64_epi32(__m128i __a) { __NPKCEE_1(__m128i, "vpmovqd ") }
__NPKCEE_VL __m128i _mm_mask_cvtepi64_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovqd ") }
__NPKCEE_VL __m128i _mm_maskz_cvtepi64_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovqd ") }
__NPKCEE_F void _mm512_mask_cvtepi64_storeu_epi32(void *__p, __mmask8 __u, __m512i __a) { typedef __m256i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovqd ") }
__NPKCEE_VL void _mm256_mask_cvtepi64_storeu_epi32(void *__p, __mmask8 __u, __m256i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovqd ") }
__NPKCEE_VL void _mm_mask_cvtepi64_storeu_epi32(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovqd ") }
__NPKCEE_F __m256i _mm512_cvtsepi64_epi32(__m512i __a) { __NPKCEE_1(__m256i, "vpmovsqd ") }
__NPKCEE_F __m256i _mm512_mask_cvtsepi64_epi32(__m256i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpmovsqd ") }
__NPKCEE_F __m256i _mm512_maskz_cvtsepi64_epi32(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m256i, "vpmovsqd ") }
__NPKCEE_VL __m128i _mm256_cvtsepi64_epi32(__m256i __a) { __NPKCEE_1(__m128i, "vpmovsqd ") }
__NPKCEE_VL __m128i _mm256_mask_cvtsepi64_epi32(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovsqd ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtsepi64_epi32(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovsqd ") }
__NPKCEE_VL __m128i _mm_cvtsepi64_epi32(__m128i __a) { __NPKCEE_1(__m128i, "vpmovsqd ") }
__NPKCEE_VL __m128i _mm_mask_cvtsepi64_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovsqd ") }
__NPKCEE_VL __m128i _mm_maskz_cvtsepi64_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovsqd ") }
__NPKCEE_F void _mm512_mask_cvtsepi64_storeu_epi32(void *__p, __mmask8 __u, __m512i __a) { typedef __m256i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsqd ") }
__NPKCEE_VL void _mm256_mask_cvtsepi64_storeu_epi32(void *__p, __mmask8 __u, __m256i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsqd ") }
__NPKCEE_VL void _mm_mask_cvtsepi64_storeu_epi32(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovsqd ") }
__NPKCEE_F __m256i _mm512_cvtusepi64_epi32(__m512i __a) { __NPKCEE_1(__m256i, "vpmovusqd ") }
__NPKCEE_F __m256i _mm512_mask_cvtusepi64_epi32(__m256i __w, __mmask8 __u, __m512i __a) { __NPKCEE_1M("vpmovusqd ") }
__NPKCEE_F __m256i _mm512_maskz_cvtusepi64_epi32(__mmask8 __u, __m512i __a) { __NPKCEE_1Z(__m256i, "vpmovusqd ") }
__NPKCEE_VL __m128i _mm256_cvtusepi64_epi32(__m256i __a) { __NPKCEE_1(__m128i, "vpmovusqd ") }
__NPKCEE_VL __m128i _mm256_mask_cvtusepi64_epi32(__m128i __w, __mmask8 __u, __m256i __a) { __NPKCEE_1M("vpmovusqd ") }
__NPKCEE_VL __m128i _mm256_maskz_cvtusepi64_epi32(__mmask8 __u, __m256i __a) { __NPKCEE_1Z(__m128i, "vpmovusqd ") }
__NPKCEE_VL __m128i _mm_cvtusepi64_epi32(__m128i __a) { __NPKCEE_1(__m128i, "vpmovusqd ") }
__NPKCEE_VL __m128i _mm_mask_cvtusepi64_epi32(__m128i __w, __mmask8 __u, __m128i __a) { __NPKCEE_1M("vpmovusqd ") }
__NPKCEE_VL __m128i _mm_maskz_cvtusepi64_epi32(__mmask8 __u, __m128i __a) { __NPKCEE_1Z(__m128i, "vpmovusqd ") }
__NPKCEE_F void _mm512_mask_cvtusepi64_storeu_epi32(void *__p, __mmask8 __u, __m512i __a) { typedef __m256i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusqd ") }
__NPKCEE_VL void _mm256_mask_cvtusepi64_storeu_epi32(void *__p, __mmask8 __u, __m256i __a) { typedef __m128i_u __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusqd ") }
__NPKCEE_VL void _mm_mask_cvtusepi64_storeu_epi32(void *__p, __mmask8 __u, __m128i __a) { typedef unsigned long long __t __attribute__((__aligned__(1), __may_alias__)); __NPKCEE_SM(__t, "vpmovusqd ") }

// --- comparisons, which give a mask -------------------------------------------------------------------------------
#define _mm512_cmp_epi32_mask(__a, __b, __n) __NPKCEE_K2N(__mmask16, "vpcmpd %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_cmp_epi32_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask16, "vpcmpd %[n], ", (__mmask16)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
__NPKCEE_F __mmask16 _mm512_cmpeq_epi32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16si)__a == (__v16si)__b); }
__NPKCEE_F __mmask16 _mm512_mask_cmpeq_epi32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpeq_epi32_mask(__a, __b); }
__NPKCEE_F __mmask16 _mm512_cmplt_epi32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16si)__a < (__v16si)__b); }
__NPKCEE_F __mmask16 _mm512_mask_cmplt_epi32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmplt_epi32_mask(__a, __b); }
__NPKCEE_F __mmask16 _mm512_cmple_epi32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16si)__a <= (__v16si)__b); }
__NPKCEE_F __mmask16 _mm512_mask_cmple_epi32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmple_epi32_mask(__a, __b); }
__NPKCEE_F __mmask16 _mm512_cmpneq_epi32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16si)__a != (__v16si)__b); }
__NPKCEE_F __mmask16 _mm512_mask_cmpneq_epi32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpneq_epi32_mask(__a, __b); }
__NPKCEE_F __mmask16 _mm512_cmpge_epi32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16si)__a >= (__v16si)__b); }
__NPKCEE_F __mmask16 _mm512_mask_cmpge_epi32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpge_epi32_mask(__a, __b); }
__NPKCEE_F __mmask16 _mm512_cmpgt_epi32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16si)__a > (__v16si)__b); }
__NPKCEE_F __mmask16 _mm512_mask_cmpgt_epi32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpgt_epi32_mask(__a, __b); }
#define _mm256_cmp_epi32_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vpcmpd %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_cmp_epi32_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vpcmpd %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
__NPKCEE_VL __mmask8 _mm256_cmpeq_epi32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8si)__a == (__v8si)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpeq_epi32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpeq_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmplt_epi32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8si)__a < (__v8si)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmplt_epi32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmplt_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmple_epi32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8si)__a <= (__v8si)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmple_epi32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmple_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmpneq_epi32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8si)__a != (__v8si)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpneq_epi32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpneq_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmpge_epi32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8si)__a >= (__v8si)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpge_epi32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpge_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmpgt_epi32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8si)__a > (__v8si)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpgt_epi32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpgt_epi32_mask(__a, __b); }
#define _mm_cmp_epi32_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vpcmpd %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_cmp_epi32_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vpcmpd %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_VL __mmask8 _mm_cmpeq_epi32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4si)__a == (__v4si)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpeq_epi32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpeq_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmplt_epi32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4si)__a < (__v4si)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmplt_epi32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmplt_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmple_epi32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4si)__a <= (__v4si)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmple_epi32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmple_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmpneq_epi32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4si)__a != (__v4si)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpneq_epi32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpneq_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmpge_epi32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4si)__a >= (__v4si)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpge_epi32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpge_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmpgt_epi32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4si)__a > (__v4si)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpgt_epi32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpgt_epi32_mask(__a, __b); }
#define _mm512_cmp_epu32_mask(__a, __b, __n) __NPKCEE_K2N(__mmask16, "vpcmpud %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_cmp_epu32_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask16, "vpcmpud %[n], ", (__mmask16)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
__NPKCEE_F __mmask16 _mm512_cmpeq_epu32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16su)__a == (__v16su)__b); }
__NPKCEE_F __mmask16 _mm512_mask_cmpeq_epu32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpeq_epu32_mask(__a, __b); }
__NPKCEE_F __mmask16 _mm512_cmplt_epu32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16su)__a < (__v16su)__b); }
__NPKCEE_F __mmask16 _mm512_mask_cmplt_epu32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmplt_epu32_mask(__a, __b); }
__NPKCEE_F __mmask16 _mm512_cmple_epu32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16su)__a <= (__v16su)__b); }
__NPKCEE_F __mmask16 _mm512_mask_cmple_epu32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmple_epu32_mask(__a, __b); }
__NPKCEE_F __mmask16 _mm512_cmpneq_epu32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16su)__a != (__v16su)__b); }
__NPKCEE_F __mmask16 _mm512_mask_cmpneq_epu32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpneq_epu32_mask(__a, __b); }
__NPKCEE_F __mmask16 _mm512_cmpge_epu32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16su)__a >= (__v16su)__b); }
__NPKCEE_F __mmask16 _mm512_mask_cmpge_epu32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpge_epu32_mask(__a, __b); }
__NPKCEE_F __mmask16 _mm512_cmpgt_epu32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16su)__a > (__v16su)__b); }
__NPKCEE_F __mmask16 _mm512_mask_cmpgt_epu32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpgt_epu32_mask(__a, __b); }
#define _mm256_cmp_epu32_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vpcmpud %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_cmp_epu32_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vpcmpud %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
__NPKCEE_VL __mmask8 _mm256_cmpeq_epu32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8su)__a == (__v8su)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpeq_epu32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpeq_epu32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmplt_epu32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8su)__a < (__v8su)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmplt_epu32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmplt_epu32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmple_epu32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8su)__a <= (__v8su)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmple_epu32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmple_epu32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmpneq_epu32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8su)__a != (__v8su)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpneq_epu32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpneq_epu32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmpge_epu32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8su)__a >= (__v8su)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpge_epu32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpge_epu32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmpgt_epu32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8su)__a > (__v8su)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpgt_epu32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpgt_epu32_mask(__a, __b); }
#define _mm_cmp_epu32_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vpcmpud %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_cmp_epu32_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vpcmpud %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_VL __mmask8 _mm_cmpeq_epu32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4su)__a == (__v4su)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpeq_epu32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpeq_epu32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmplt_epu32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4su)__a < (__v4su)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmplt_epu32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmplt_epu32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmple_epu32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4su)__a <= (__v4su)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmple_epu32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmple_epu32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmpneq_epu32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4su)__a != (__v4su)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpneq_epu32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpneq_epu32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmpge_epu32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4su)__a >= (__v4su)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpge_epu32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpge_epu32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmpgt_epu32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4su)__a > (__v4su)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpgt_epu32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpgt_epu32_mask(__a, __b); }
#define _mm512_cmp_epi64_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vpcmpq %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_cmp_epi64_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vpcmpq %[n], ", (__mmask8)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
__NPKCEE_F __mmask8 _mm512_cmpeq_epi64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8di)__a == (__v8di)__b); }
__NPKCEE_F __mmask8 _mm512_mask_cmpeq_epi64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpeq_epi64_mask(__a, __b); }
__NPKCEE_F __mmask8 _mm512_cmplt_epi64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8di)__a < (__v8di)__b); }
__NPKCEE_F __mmask8 _mm512_mask_cmplt_epi64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmplt_epi64_mask(__a, __b); }
__NPKCEE_F __mmask8 _mm512_cmple_epi64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8di)__a <= (__v8di)__b); }
__NPKCEE_F __mmask8 _mm512_mask_cmple_epi64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmple_epi64_mask(__a, __b); }
__NPKCEE_F __mmask8 _mm512_cmpneq_epi64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8di)__a != (__v8di)__b); }
__NPKCEE_F __mmask8 _mm512_mask_cmpneq_epi64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpneq_epi64_mask(__a, __b); }
__NPKCEE_F __mmask8 _mm512_cmpge_epi64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8di)__a >= (__v8di)__b); }
__NPKCEE_F __mmask8 _mm512_mask_cmpge_epi64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpge_epi64_mask(__a, __b); }
__NPKCEE_F __mmask8 _mm512_cmpgt_epi64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8di)__a > (__v8di)__b); }
__NPKCEE_F __mmask8 _mm512_mask_cmpgt_epi64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpgt_epi64_mask(__a, __b); }
#define _mm256_cmp_epi64_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vpcmpq %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_cmp_epi64_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vpcmpq %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
__NPKCEE_VL __mmask8 _mm256_cmpeq_epi64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4di)__a == (__v4di)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpeq_epi64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpeq_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmplt_epi64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4di)__a < (__v4di)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmplt_epi64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmplt_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmple_epi64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4di)__a <= (__v4di)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmple_epi64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmple_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmpneq_epi64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4di)__a != (__v4di)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpneq_epi64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpneq_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmpge_epi64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4di)__a >= (__v4di)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpge_epi64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpge_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmpgt_epi64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4di)__a > (__v4di)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpgt_epi64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpgt_epi64_mask(__a, __b); }
#define _mm_cmp_epi64_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vpcmpq %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_cmp_epi64_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vpcmpq %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_VL __mmask8 _mm_cmpeq_epi64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2di)__a == (__v2di)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpeq_epi64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpeq_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmplt_epi64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2di)__a < (__v2di)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmplt_epi64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmplt_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmple_epi64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2di)__a <= (__v2di)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmple_epi64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmple_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmpneq_epi64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2di)__a != (__v2di)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpneq_epi64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpneq_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmpge_epi64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2di)__a >= (__v2di)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpge_epi64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpge_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmpgt_epi64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2di)__a > (__v2di)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpgt_epi64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpgt_epi64_mask(__a, __b); }
#define _mm512_cmp_epu64_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vpcmpuq %[n], ", (__m512i)(__a), (__m512i)(__b), (__n))
#define _mm512_mask_cmp_epu64_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vpcmpuq %[n], ", (__mmask8)(__u), (__m512i)(__a), (__m512i)(__b), (__n))
__NPKCEE_F __mmask8 _mm512_cmpeq_epu64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8du)__a == (__v8du)__b); }
__NPKCEE_F __mmask8 _mm512_mask_cmpeq_epu64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpeq_epu64_mask(__a, __b); }
__NPKCEE_F __mmask8 _mm512_cmplt_epu64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8du)__a < (__v8du)__b); }
__NPKCEE_F __mmask8 _mm512_mask_cmplt_epu64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmplt_epu64_mask(__a, __b); }
__NPKCEE_F __mmask8 _mm512_cmple_epu64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8du)__a <= (__v8du)__b); }
__NPKCEE_F __mmask8 _mm512_mask_cmple_epu64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmple_epu64_mask(__a, __b); }
__NPKCEE_F __mmask8 _mm512_cmpneq_epu64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8du)__a != (__v8du)__b); }
__NPKCEE_F __mmask8 _mm512_mask_cmpneq_epu64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpneq_epu64_mask(__a, __b); }
__NPKCEE_F __mmask8 _mm512_cmpge_epu64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8du)__a >= (__v8du)__b); }
__NPKCEE_F __mmask8 _mm512_mask_cmpge_epu64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpge_epu64_mask(__a, __b); }
__NPKCEE_F __mmask8 _mm512_cmpgt_epu64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8du)__a > (__v8du)__b); }
__NPKCEE_F __mmask8 _mm512_mask_cmpgt_epu64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_cmpgt_epu64_mask(__a, __b); }
#define _mm256_cmp_epu64_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vpcmpuq %[n], ", (__m256i)(__a), (__m256i)(__b), (__n))
#define _mm256_mask_cmp_epu64_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vpcmpuq %[n], ", (__mmask8)(__u), (__m256i)(__a), (__m256i)(__b), (__n))
__NPKCEE_VL __mmask8 _mm256_cmpeq_epu64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4du)__a == (__v4du)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpeq_epu64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpeq_epu64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmplt_epu64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4du)__a < (__v4du)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmplt_epu64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmplt_epu64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmple_epu64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4du)__a <= (__v4du)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmple_epu64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmple_epu64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmpneq_epu64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4du)__a != (__v4du)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpneq_epu64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpneq_epu64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmpge_epu64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4du)__a >= (__v4du)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpge_epu64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpge_epu64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_cmpgt_epu64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4du)__a > (__v4du)__b); }
__NPKCEE_VL __mmask8 _mm256_mask_cmpgt_epu64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_cmpgt_epu64_mask(__a, __b); }
#define _mm_cmp_epu64_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vpcmpuq %[n], ", (__m128i)(__a), (__m128i)(__b), (__n))
#define _mm_mask_cmp_epu64_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vpcmpuq %[n], ", (__mmask8)(__u), (__m128i)(__a), (__m128i)(__b), (__n))
__NPKCEE_VL __mmask8 _mm_cmpeq_epu64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2du)__a == (__v2du)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpeq_epu64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpeq_epu64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmplt_epu64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2du)__a < (__v2du)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmplt_epu64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmplt_epu64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmple_epu64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2du)__a <= (__v2du)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmple_epu64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmple_epu64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmpneq_epu64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2du)__a != (__v2du)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpneq_epu64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpneq_epu64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmpge_epu64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2du)__a >= (__v2du)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpge_epu64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpge_epu64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_cmpgt_epu64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2du)__a > (__v2du)__b); }
__NPKCEE_VL __mmask8 _mm_mask_cmpgt_epu64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_cmpgt_epu64_mask(__a, __b); }
#define _mm512_cmp_ps_mask(__a, __b, __n) __NPKCEE_K2N(__mmask16, "vcmpps %[n], ", (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_mask_cmp_ps_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask16, "vcmpps %[n], ", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__n))
#define _mm512_cmp_round_ps_mask(__a, __b, __m, __n) __NPKCEE_K2NN(__mmask16, "vcmpps %[i], %r[n]", (__m512)(__a), (__m512)(__b), (__m), (__n))
#define _mm512_mask_cmp_round_ps_mask(__u, __a, __b, __m, __n) __NPKCEE_K2NNM(__mmask16, "vcmpps %[i], %r[n]", (__mmask16)(__u), (__m512)(__a), (__m512)(__b), (__m), (__n))
__NPKCEE_F __mmask16 _mm512_cmpeq_ps_mask(__m512 __a, __m512 __b) { __NPKCEE_K2(__mmask16, "vcmpps $0, ") }
__NPKCEE_F __mmask16 _mm512_mask_cmpeq_ps_mask(__mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_K2M(__mmask16, "vcmpps $0, ") }
__NPKCEE_F __mmask16 _mm512_cmplt_ps_mask(__m512 __a, __m512 __b) { __NPKCEE_K2(__mmask16, "vcmpps $1, ") }
__NPKCEE_F __mmask16 _mm512_mask_cmplt_ps_mask(__mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_K2M(__mmask16, "vcmpps $1, ") }
__NPKCEE_F __mmask16 _mm512_cmple_ps_mask(__m512 __a, __m512 __b) { __NPKCEE_K2(__mmask16, "vcmpps $2, ") }
__NPKCEE_F __mmask16 _mm512_mask_cmple_ps_mask(__mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_K2M(__mmask16, "vcmpps $2, ") }
__NPKCEE_F __mmask16 _mm512_cmpunord_ps_mask(__m512 __a, __m512 __b) { __NPKCEE_K2(__mmask16, "vcmpps $3, ") }
__NPKCEE_F __mmask16 _mm512_mask_cmpunord_ps_mask(__mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_K2M(__mmask16, "vcmpps $3, ") }
__NPKCEE_F __mmask16 _mm512_cmpneq_ps_mask(__m512 __a, __m512 __b) { __NPKCEE_K2(__mmask16, "vcmpps $4, ") }
__NPKCEE_F __mmask16 _mm512_mask_cmpneq_ps_mask(__mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_K2M(__mmask16, "vcmpps $4, ") }
__NPKCEE_F __mmask16 _mm512_cmpnlt_ps_mask(__m512 __a, __m512 __b) { __NPKCEE_K2(__mmask16, "vcmpps $5, ") }
__NPKCEE_F __mmask16 _mm512_mask_cmpnlt_ps_mask(__mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_K2M(__mmask16, "vcmpps $5, ") }
__NPKCEE_F __mmask16 _mm512_cmpnle_ps_mask(__m512 __a, __m512 __b) { __NPKCEE_K2(__mmask16, "vcmpps $6, ") }
__NPKCEE_F __mmask16 _mm512_mask_cmpnle_ps_mask(__mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_K2M(__mmask16, "vcmpps $6, ") }
__NPKCEE_F __mmask16 _mm512_cmpord_ps_mask(__m512 __a, __m512 __b) { __NPKCEE_K2(__mmask16, "vcmpps $7, ") }
__NPKCEE_F __mmask16 _mm512_mask_cmpord_ps_mask(__mmask16 __u, __m512 __a, __m512 __b) { __NPKCEE_K2M(__mmask16, "vcmpps $7, ") }
#define _mm256_cmp_ps_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vcmpps %[n], ", (__m256)(__a), (__m256)(__b), (__n))
#define _mm256_mask_cmp_ps_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vcmpps %[n], ", (__mmask8)(__u), (__m256)(__a), (__m256)(__b), (__n))
#define _mm_cmp_ps_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vcmpps %[n], ", (__m128)(__a), (__m128)(__b), (__n))
#define _mm_mask_cmp_ps_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vcmpps %[n], ", (__mmask8)(__u), (__m128)(__a), (__m128)(__b), (__n))
#define _mm512_cmp_pd_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vcmppd %[n], ", (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_mask_cmp_pd_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vcmppd %[n], ", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__n))
#define _mm512_cmp_round_pd_mask(__a, __b, __m, __n) __NPKCEE_K2NN(__mmask8, "vcmppd %[i], %r[n]", (__m512d)(__a), (__m512d)(__b), (__m), (__n))
#define _mm512_mask_cmp_round_pd_mask(__u, __a, __b, __m, __n) __NPKCEE_K2NNM(__mmask8, "vcmppd %[i], %r[n]", (__mmask8)(__u), (__m512d)(__a), (__m512d)(__b), (__m), (__n))
__NPKCEE_F __mmask8 _mm512_cmpeq_pd_mask(__m512d __a, __m512d __b) { __NPKCEE_K2(__mmask8, "vcmppd $0, ") }
__NPKCEE_F __mmask8 _mm512_mask_cmpeq_pd_mask(__mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_K2M(__mmask8, "vcmppd $0, ") }
__NPKCEE_F __mmask8 _mm512_cmplt_pd_mask(__m512d __a, __m512d __b) { __NPKCEE_K2(__mmask8, "vcmppd $1, ") }
__NPKCEE_F __mmask8 _mm512_mask_cmplt_pd_mask(__mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_K2M(__mmask8, "vcmppd $1, ") }
__NPKCEE_F __mmask8 _mm512_cmple_pd_mask(__m512d __a, __m512d __b) { __NPKCEE_K2(__mmask8, "vcmppd $2, ") }
__NPKCEE_F __mmask8 _mm512_mask_cmple_pd_mask(__mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_K2M(__mmask8, "vcmppd $2, ") }
__NPKCEE_F __mmask8 _mm512_cmpunord_pd_mask(__m512d __a, __m512d __b) { __NPKCEE_K2(__mmask8, "vcmppd $3, ") }
__NPKCEE_F __mmask8 _mm512_mask_cmpunord_pd_mask(__mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_K2M(__mmask8, "vcmppd $3, ") }
__NPKCEE_F __mmask8 _mm512_cmpneq_pd_mask(__m512d __a, __m512d __b) { __NPKCEE_K2(__mmask8, "vcmppd $4, ") }
__NPKCEE_F __mmask8 _mm512_mask_cmpneq_pd_mask(__mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_K2M(__mmask8, "vcmppd $4, ") }
__NPKCEE_F __mmask8 _mm512_cmpnlt_pd_mask(__m512d __a, __m512d __b) { __NPKCEE_K2(__mmask8, "vcmppd $5, ") }
__NPKCEE_F __mmask8 _mm512_mask_cmpnlt_pd_mask(__mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_K2M(__mmask8, "vcmppd $5, ") }
__NPKCEE_F __mmask8 _mm512_cmpnle_pd_mask(__m512d __a, __m512d __b) { __NPKCEE_K2(__mmask8, "vcmppd $6, ") }
__NPKCEE_F __mmask8 _mm512_mask_cmpnle_pd_mask(__mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_K2M(__mmask8, "vcmppd $6, ") }
__NPKCEE_F __mmask8 _mm512_cmpord_pd_mask(__m512d __a, __m512d __b) { __NPKCEE_K2(__mmask8, "vcmppd $7, ") }
__NPKCEE_F __mmask8 _mm512_mask_cmpord_pd_mask(__mmask8 __u, __m512d __a, __m512d __b) { __NPKCEE_K2M(__mmask8, "vcmppd $7, ") }
#define _mm256_cmp_pd_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vcmppd %[n], ", (__m256d)(__a), (__m256d)(__b), (__n))
#define _mm256_mask_cmp_pd_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vcmppd %[n], ", (__mmask8)(__u), (__m256d)(__a), (__m256d)(__b), (__n))
#define _mm_cmp_pd_mask(__a, __b, __n) __NPKCEE_K2N(__mmask8, "vcmppd %[n], ", (__m128d)(__a), (__m128d)(__b), (__n))
#define _mm_mask_cmp_pd_mask(__u, __a, __b, __n) __NPKCEE_K2NM(__mmask8, "vcmppd %[n], ", (__mmask8)(__u), (__m128d)(__a), (__m128d)(__b), (__n))
__NPKCEE_F __mmask16 _mm512_test_epi32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16si)(__a & __b) != 0); }
__NPKCEE_F __mmask16 _mm512_mask_test_epi32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_test_epi32_mask(__a, __b); }
__NPKCEE_F __mmask16 _mm512_testn_epi32_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v16si)(__a & __b) == 0); }
__NPKCEE_F __mmask16 _mm512_mask_testn_epi32_mask(__mmask16 __u, __m512i __a, __m512i __b) { return __u & _mm512_testn_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_test_epi32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8si)(__a & __b) != 0); }
__NPKCEE_VL __mmask8 _mm256_mask_test_epi32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_test_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_testn_epi32_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v8si)(__a & __b) == 0); }
__NPKCEE_VL __mmask8 _mm256_mask_testn_epi32_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_testn_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_test_epi32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4si)(__a & __b) != 0); }
__NPKCEE_VL __mmask8 _mm_mask_test_epi32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_test_epi32_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_testn_epi32_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v4si)(__a & __b) == 0); }
__NPKCEE_VL __mmask8 _mm_mask_testn_epi32_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_testn_epi32_mask(__a, __b); }
__NPKCEE_F __mmask8 _mm512_test_epi64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8di)(__a & __b) != 0); }
__NPKCEE_F __mmask8 _mm512_mask_test_epi64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_test_epi64_mask(__a, __b); }
__NPKCEE_F __mmask8 _mm512_testn_epi64_mask(__m512i __a, __m512i __b) { return __builtin_npkcee_mask((__v8di)(__a & __b) == 0); }
__NPKCEE_F __mmask8 _mm512_mask_testn_epi64_mask(__mmask8 __u, __m512i __a, __m512i __b) { return __u & _mm512_testn_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_test_epi64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4di)(__a & __b) != 0); }
__NPKCEE_VL __mmask8 _mm256_mask_test_epi64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_test_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm256_testn_epi64_mask(__m256i __a, __m256i __b) { return __builtin_npkcee_mask((__v4di)(__a & __b) == 0); }
__NPKCEE_VL __mmask8 _mm256_mask_testn_epi64_mask(__mmask8 __u, __m256i __a, __m256i __b) { return __u & _mm256_testn_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_test_epi64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2di)(__a & __b) != 0); }
__NPKCEE_VL __mmask8 _mm_mask_test_epi64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_test_epi64_mask(__a, __b); }
__NPKCEE_VL __mmask8 _mm_testn_epi64_mask(__m128i __a, __m128i __b) { return __builtin_npkcee_mask((__v2di)(__a & __b) == 0); }
__NPKCEE_VL __mmask8 _mm_mask_testn_epi64_mask(__mmask8 __u, __m128i __a, __m128i __b) { return __u & _mm_testn_epi64_mask(__a, __b); }

// --- masks themselves ---------------------------------------------------------------------------------------------
__NPKCEE_F __mmask16 _kand_mask16(__mmask16 __a, __mmask16 __b) { return (__mmask16)(__a & __b); }
__NPKCEE_F __mmask16 _kandn_mask16(__mmask16 __a, __mmask16 __b) { return (__mmask16)(~__a & __b); }
__NPKCEE_F __mmask16 _kor_mask16(__mmask16 __a, __mmask16 __b) { return (__mmask16)(__a | __b); }
__NPKCEE_F __mmask16 _kxnor_mask16(__mmask16 __a, __mmask16 __b) { return (__mmask16)(~(__a ^ __b)); }
__NPKCEE_F __mmask16 _kxor_mask16(__mmask16 __a, __mmask16 __b) { return (__mmask16)(__a ^ __b); }
__NPKCEE_F __mmask16 _knot_mask16(__mmask16 __a) { return (__mmask16)~__a; }
__NPKCEE_F unsigned char _kortestz_mask16_u8(__mmask16 __a, __mmask16 __b) { return (__a | __b) == 0; }
__NPKCEE_F unsigned char _kortestc_mask16_u8(__mmask16 __a, __mmask16 __b) { return (__a | __b) == 65535; }
__NPKCEE_F unsigned char _kortest_mask16_u8(__mmask16 __a, __mmask16 __b, unsigned char *__c) { *__c = (__a | __b) == 65535; return (__a | __b) == 0; }
__NPKCEE_F unsigned int _cvtmask16_u32(__mmask16 __a) { return __a; }
__NPKCEE_F __mmask16 _cvtu32_mask16(unsigned int __a) { return (__mmask16)__a; }
__NPKCEE_F __mmask16 _load_mask16(__mmask16 *__p) { return *__p; }
__NPKCEE_F void _store_mask16(__mmask16 *__p, __mmask16 __a) { *__p = __a; }
__NPKCEE_F __mmask16 _kshiftli_mask16(__mmask16 __a, unsigned int __n) { return __n > 15 ? 0 : (__mmask16)(__a << __n); }
__NPKCEE_F __mmask16 _kshiftri_mask16(__mmask16 __a, unsigned int __n) { return __n > 15 ? 0 : (__mmask16)(__a >> __n); }
__NPKCEE_F __mmask16 _mm512_int2mask(int __a) { return (__mmask16)__a; }
__NPKCEE_F int _mm512_mask2int(__mmask16 __a) { return __a; }
__NPKCEE_F __mmask16 _mm512_kmov(__mmask16 __a) { return __a; }
__NPKCEE_F __mmask16 _mm512_kand(__mmask16 __a, __mmask16 __b) { return (__mmask16)(__a & __b); }
__NPKCEE_F __mmask16 _mm512_kandn(__mmask16 __a, __mmask16 __b) { return (__mmask16)(~__a & __b); }
__NPKCEE_F __mmask16 _mm512_kor(__mmask16 __a, __mmask16 __b) { return (__mmask16)(__a | __b); }
__NPKCEE_F __mmask16 _mm512_kxnor(__mmask16 __a, __mmask16 __b) { return (__mmask16)(~(__a ^ __b)); }
__NPKCEE_F __mmask16 _mm512_kxor(__mmask16 __a, __mmask16 __b) { return (__mmask16)(__a ^ __b); }
__NPKCEE_F __mmask16 _mm512_knot(__mmask16 __a) { return (__mmask16)~__a; }
__NPKCEE_F __mmask16 _mm512_kunpackb(__mmask16 __a, __mmask16 __b) { return (__mmask16)(__a << 8 | (__b & 255)); }
__NPKCEE_F __mmask16 _kunpackb_mask16(__mmask8 __a, __mmask8 __b) { return (__mmask16)(__a << 8 | __b); }
__NPKCEE_F int _mm512_kortestz(__mmask16 __a, __mmask16 __b) { return (__a | __b) == 0; }
__NPKCEE_F int _mm512_kortestc(__mmask16 __a, __mmask16 __b) { return (__a | __b) == 65535; }

// --- all elements as one ------------------------------------------------------------------------------------------
#define __NPKCEE_REDUCE(__v, __how) { __e __z[sizeof(__v) / sizeof(__e)]; *(__typeof__(__v) __attribute__((__aligned__(1))) *)__z = (__v); \
    for (int __n = sizeof(__v) / sizeof(__e) / 2; __n > 0; __n /= 2) for (int __k = 0; __k < __n; __k++) {         int __low = __n * sizeof(__e) < 16; __e __x = __z[__k + (__low ? 0 : __n)], __y = __z[__k + (__low ? __n : 0)]; __z[__k] = (__e)(__how); } \
    return __z[0]; }
#define __NPKCEE_REDUCE_ADD(__v) __NPKCEE_REDUCE(__v, _Generic(__x, float: __x + __y, double: __x + __y, default: (unsigned long long)__x + (unsigned long long)__y))
#define __NPKCEE_REDUCE_MUL(__v) __NPKCEE_REDUCE(__v, _Generic(__x, float: __x * __y, double: __x * __y, default: (unsigned long long)__x * (unsigned long long)__y))
#define __NPKCEE_REDUCE_MAX(__v) __NPKCEE_REDUCE(__v, __x > __y ? __x : __y)
#define __NPKCEE_REDUCE_MIN(__v) __NPKCEE_REDUCE(__v, __x < __y ? __x : __y)
#define __NPKCEE_REDUCE_AND(__v) __NPKCEE_REDUCE(__v, (unsigned long long)__x & (unsigned long long)__y)
#define __NPKCEE_REDUCE_OR(__v) __NPKCEE_REDUCE(__v, (unsigned long long)__x | (unsigned long long)__y)
__NPKCEE_F float _mm512_reduce_add_ps(__m512 __a) { typedef float __e; __NPKCEE_REDUCE_ADD(__a) }
__NPKCEE_F float _mm512_mask_reduce_add_ps(__mmask16 __u, __m512 __a) { return _mm512_reduce_add_ps((__m512)__builtin_npkcee_pick(__u, (__v16sf)__a, (__v16sf){ 0 } + (float)(0))); }
__NPKCEE_F float _mm512_reduce_mul_ps(__m512 __a) { typedef float __e; __NPKCEE_REDUCE_MUL(__a) }
__NPKCEE_F float _mm512_mask_reduce_mul_ps(__mmask16 __u, __m512 __a) { return _mm512_reduce_mul_ps((__m512)__builtin_npkcee_pick(__u, (__v16sf)__a, (__v16sf){ 0 } + (float)(1))); }
__NPKCEE_F float _mm512_reduce_max_ps(__m512 __a) { typedef float __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_F float _mm512_mask_reduce_max_ps(__mmask16 __u, __m512 __a) { return _mm512_reduce_max_ps((__m512)__builtin_npkcee_pick(__u, (__v16sf)__a, (__v16sf){ 0 } + (float)(-__builtin_inff()))); }
__NPKCEE_F float _mm512_reduce_min_ps(__m512 __a) { typedef float __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_F float _mm512_mask_reduce_min_ps(__mmask16 __u, __m512 __a) { return _mm512_reduce_min_ps((__m512)__builtin_npkcee_pick(__u, (__v16sf)__a, (__v16sf){ 0 } + (float)(__builtin_inff()))); }
__NPKCEE_F double _mm512_reduce_add_pd(__m512d __a) { typedef double __e; __NPKCEE_REDUCE_ADD(__a) }
__NPKCEE_F double _mm512_mask_reduce_add_pd(__mmask8 __u, __m512d __a) { return _mm512_reduce_add_pd((__m512d)__builtin_npkcee_pick(__u, (__v8df)__a, (__v8df){ 0 } + (double)(0))); }
__NPKCEE_F double _mm512_reduce_mul_pd(__m512d __a) { typedef double __e; __NPKCEE_REDUCE_MUL(__a) }
__NPKCEE_F double _mm512_mask_reduce_mul_pd(__mmask8 __u, __m512d __a) { return _mm512_reduce_mul_pd((__m512d)__builtin_npkcee_pick(__u, (__v8df)__a, (__v8df){ 0 } + (double)(1))); }
__NPKCEE_F double _mm512_reduce_max_pd(__m512d __a) { typedef double __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_F double _mm512_mask_reduce_max_pd(__mmask8 __u, __m512d __a) { return _mm512_reduce_max_pd((__m512d)__builtin_npkcee_pick(__u, (__v8df)__a, (__v8df){ 0 } + (double)(-__builtin_inf()))); }
__NPKCEE_F double _mm512_reduce_min_pd(__m512d __a) { typedef double __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_F double _mm512_mask_reduce_min_pd(__mmask8 __u, __m512d __a) { return _mm512_reduce_min_pd((__m512d)__builtin_npkcee_pick(__u, (__v8df)__a, (__v8df){ 0 } + (double)(__builtin_inf()))); }
__NPKCEE_F int _mm512_reduce_add_epi32(__m512i __a) { typedef int __e; __NPKCEE_REDUCE_ADD(__a) }
__NPKCEE_F int _mm512_mask_reduce_add_epi32(__mmask16 __u, __m512i __a) { return _mm512_reduce_add_epi32((__m512i)__builtin_npkcee_pick(__u, (__v16si)__a, (__v16si){ 0 } + (int)(0))); }
__NPKCEE_F int _mm512_reduce_mul_epi32(__m512i __a) { typedef int __e; __NPKCEE_REDUCE_MUL(__a) }
__NPKCEE_F int _mm512_mask_reduce_mul_epi32(__mmask16 __u, __m512i __a) { return _mm512_reduce_mul_epi32((__m512i)__builtin_npkcee_pick(__u, (__v16si)__a, (__v16si){ 0 } + (int)(1))); }
__NPKCEE_F int _mm512_reduce_max_epi32(__m512i __a) { typedef int __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_F int _mm512_mask_reduce_max_epi32(__mmask16 __u, __m512i __a) { return _mm512_reduce_max_epi32((__m512i)__builtin_npkcee_pick(__u, (__v16si)__a, (__v16si){ 0 } + (int)(-0x7fffffff - 1))); }
__NPKCEE_F unsigned int _mm512_reduce_max_epu32(__m512i __a) { typedef unsigned int __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_F unsigned int _mm512_mask_reduce_max_epu32(__mmask16 __u, __m512i __a) { return _mm512_reduce_max_epu32((__m512i)__builtin_npkcee_pick(__u, (__v16su)__a, (__v16su){ 0 } + (unsigned int)(0))); }
__NPKCEE_F int _mm512_reduce_min_epi32(__m512i __a) { typedef int __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_F int _mm512_mask_reduce_min_epi32(__mmask16 __u, __m512i __a) { return _mm512_reduce_min_epi32((__m512i)__builtin_npkcee_pick(__u, (__v16si)__a, (__v16si){ 0 } + (int)(0x7fffffff))); }
__NPKCEE_F unsigned int _mm512_reduce_min_epu32(__m512i __a) { typedef unsigned int __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_F unsigned int _mm512_mask_reduce_min_epu32(__mmask16 __u, __m512i __a) { return _mm512_reduce_min_epu32((__m512i)__builtin_npkcee_pick(__u, (__v16su)__a, (__v16su){ 0 } + (unsigned int)(-1))); }
__NPKCEE_F int _mm512_reduce_and_epi32(__m512i __a) { typedef int __e; __NPKCEE_REDUCE_AND(__a) }
__NPKCEE_F int _mm512_mask_reduce_and_epi32(__mmask16 __u, __m512i __a) { return _mm512_reduce_and_epi32((__m512i)__builtin_npkcee_pick(__u, (__v16si)__a, (__v16si){ 0 } + (int)(-1))); }
__NPKCEE_F int _mm512_reduce_or_epi32(__m512i __a) { typedef int __e; __NPKCEE_REDUCE_OR(__a) }
__NPKCEE_F int _mm512_mask_reduce_or_epi32(__mmask16 __u, __m512i __a) { return _mm512_reduce_or_epi32((__m512i)__builtin_npkcee_pick(__u, (__v16si)__a, (__v16si){ 0 } + (int)(0))); }
__NPKCEE_F long long _mm512_reduce_add_epi64(__m512i __a) { typedef long long __e; __NPKCEE_REDUCE_ADD(__a) }
__NPKCEE_F long long _mm512_mask_reduce_add_epi64(__mmask8 __u, __m512i __a) { return _mm512_reduce_add_epi64((__m512i)__builtin_npkcee_pick(__u, (__v8di)__a, (__v8di){ 0 } + (long long)(0))); }
__NPKCEE_F long long _mm512_reduce_mul_epi64(__m512i __a) { typedef long long __e; __NPKCEE_REDUCE_MUL(__a) }
__NPKCEE_F long long _mm512_mask_reduce_mul_epi64(__mmask8 __u, __m512i __a) { return _mm512_reduce_mul_epi64((__m512i)__builtin_npkcee_pick(__u, (__v8di)__a, (__v8di){ 0 } + (long long)(1))); }
__NPKCEE_F long long _mm512_reduce_max_epi64(__m512i __a) { typedef long long __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_F long long _mm512_mask_reduce_max_epi64(__mmask8 __u, __m512i __a) { return _mm512_reduce_max_epi64((__m512i)__builtin_npkcee_pick(__u, (__v8di)__a, (__v8di){ 0 } + (long long)(-0x7fffffffffffffffLL - 1))); }
__NPKCEE_F unsigned long long _mm512_reduce_max_epu64(__m512i __a) { typedef unsigned long long __e; __NPKCEE_REDUCE_MAX(__a) }
__NPKCEE_F unsigned long long _mm512_mask_reduce_max_epu64(__mmask8 __u, __m512i __a) { return _mm512_reduce_max_epu64((__m512i)__builtin_npkcee_pick(__u, (__v8du)__a, (__v8du){ 0 } + (unsigned long long)(0))); }
__NPKCEE_F long long _mm512_reduce_min_epi64(__m512i __a) { typedef long long __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_F long long _mm512_mask_reduce_min_epi64(__mmask8 __u, __m512i __a) { return _mm512_reduce_min_epi64((__m512i)__builtin_npkcee_pick(__u, (__v8di)__a, (__v8di){ 0 } + (long long)(0x7fffffffffffffffLL))); }
__NPKCEE_F unsigned long long _mm512_reduce_min_epu64(__m512i __a) { typedef unsigned long long __e; __NPKCEE_REDUCE_MIN(__a) }
__NPKCEE_F unsigned long long _mm512_mask_reduce_min_epu64(__mmask8 __u, __m512i __a) { return _mm512_reduce_min_epu64((__m512i)__builtin_npkcee_pick(__u, (__v8du)__a, (__v8du){ 0 } + (unsigned long long)(-1))); }
__NPKCEE_F long long _mm512_reduce_and_epi64(__m512i __a) { typedef long long __e; __NPKCEE_REDUCE_AND(__a) }
__NPKCEE_F long long _mm512_mask_reduce_and_epi64(__mmask8 __u, __m512i __a) { return _mm512_reduce_and_epi64((__m512i)__builtin_npkcee_pick(__u, (__v8di)__a, (__v8di){ 0 } + (long long)(-1))); }
__NPKCEE_F long long _mm512_reduce_or_epi64(__m512i __a) { typedef long long __e; __NPKCEE_REDUCE_OR(__a) }
__NPKCEE_F long long _mm512_mask_reduce_or_epi64(__mmask8 __u, __m512i __a) { return _mm512_reduce_or_epi64((__m512i)__builtin_npkcee_pick(__u, (__v8di)__a, (__v8di){ 0 } + (long long)(0))); }

#endif
