// Assembly for the i386: numbers in edx:eax, registers tied to each other, and a call of Linux.
#include <stdio.h>
static inline unsigned long long rd(void) { unsigned long long v; __asm__ volatile ("rdtsc" : "=A"(v)); return v; }
static inline void cpuid(unsigned l, unsigned *a, unsigned *b, unsigned *c, unsigned *d) { __asm__ volatile ("cpuid" : "=a"(*a), "=b"(*b), "=c"(*c), "=d"(*d) : "0"(l), "2"(0)); }
static inline unsigned long long mul(unsigned a, unsigned b) { unsigned long long r; __asm__ ("mull %2" : "=A"(r) : "a"(a), "rm"(b)); return r; }
static inline unsigned div64(unsigned long long n, unsigned d, unsigned *r) { unsigned q; __asm__ ("divl %3" : "=a"(q), "=d"(*r) : "A"(n), "rm"(d)); return q; }
static inline void *ptr(void *p) { void *r; __asm__ ("leal 4(%1), %0" : "=r"(r) : "r"(p)); return r; }
static inline int byte(int x) { unsigned char c; __asm__ ("cmpl $5, %1; sete %0" : "=q"(c) : "r"(x)); return c; }
static inline int sys(int n, int a, const void *b, int c) { int r; __asm__ volatile ("int $0x80" : "=a"(r) : "0"(n), "b"(a), "c"(b), "d"(c) : "memory"); return r; }
static inline void *mc(void *d, const void *s, unsigned n) { int a, b, c; __asm__ volatile ("rep ; movsl\n\tmovl %4,%%ecx\n\tandl $3,%%ecx\n\tjz 1f\n\trep ; movsb\n\t1:" : "=&c"(a), "=&D"(b), "=&S"(c) : "0"(n / 4), "g"(n), "1"((long)d), "2"((long)s) : "memory"); return d; }
int main(void) { unsigned a, b, c, d, r; rd(); cpuid(0, &a, &b, &c, &d); printf("%d ", a > 0); printf("%llu ", mul(4000000000u, 3000000000u)); printf("%u ", div64(10000000007ull, 10, &r)); printf("%u ", r); int x[2] = {1, 2}; printf("%d %d %d\n", *(int *) ptr(x), byte(5), byte(6)); fflush(stdout); sys(4, 1, "sys\n", 4); char buf[12]; mc(buf, "hello world", 12); puts(buf); }
