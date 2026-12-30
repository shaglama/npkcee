/* npkcee: -mavx */
/* The processor's wide and old registers as operands, and memory that nobody says the size of. */
#include <immintrin.h>
#include <stdio.h>
#include <string.h>

/* xmm3 and ymm3 are one register, whose name says how much of it is meant. */
static float in_xmm(float a) { register float x __asm__("xmm3") = a; __asm__("vaddss %0, %0, %0" : "+x"(x)); return x; }
static __m256 in_ymm(__m256 a) { register __m256 x __asm__("xmm5") = a; __asm__("vaddps %0, %0, %0" : "+x"(x)); return x; }

/* a and d together */
static unsigned long long both(unsigned a, unsigned b) { unsigned low, high; __asm__("mull %3" : "=a"(low), "=d"(high) : "0"(a), "r"(b)); return (unsigned long long)high << 32 | low; }
static __int128 pair(long long a, long long b) { __int128 r; __asm__("imulq %2" : "=A"(r) : "a"(a), "r"(b)); return r; }

/* a letter for the size of an operand */
#define CLEAR(x) __asm__("mov%z0 $0, %0" : "=m"(x))

/* MMX's registers */
static int old(int a, int b) {
    __m64 x = _mm_cvtsi32_si64(a), y = _mm_cvtsi32_si64(b), z;
    __asm__("paddd %1, %0" : "+y"(x) : "y"(y));
    __asm__("movq %1, %0; pslld $1, %0" : "=y"(z) : "ym"(x));
    int r = _mm_cvtsi64_si32(z);
    __asm__("emms");
    return r;
}

/* as much as there is */
static int first_zero(const char *p) {
    const char *q = p;
    __asm__("1: cmpb $0, (%0); je 2f; inc %0; jmp 1b; 2:" : "+r"(q) : "m"(*(const char (*)[])p) : "cc");
    return q - p;
}

int main(void) {
    float f[8];
    _mm256_storeu_ps(f, in_ymm(_mm256_setr_ps(1, 2, 3, 4, 5, 6, 7, 8)));
    printf("%g %g %g\n", in_xmm(1.5f), f[0], f[7]);
    printf("%llx %llx\n", both(0xffffffff, 0xffffffff), (unsigned long long)(pair(1ll << 62, 12) >> 64));
    struct { char c; short s; int i; long long l; } all;
    memset(&all, 0xff, sizeof all);
    CLEAR(all.c); CLEAR(all.s); CLEAR(all.i); CLEAR(all.l);
    printf("%d %d %d %lld\n", all.c, all.s, all.i, all.l);
    char t[] = "up to here";
    t[5] = 0;
    printf("%d %d\n", old(3, 4), first_zero(t));
    return 0;
}
