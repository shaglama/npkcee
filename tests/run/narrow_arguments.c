// What's above a narrow argument in its register or its place on the stack isn't the function's to rely on, and neither is what's above a returned value: who
// calls it may be in assembly, as Wine's is, and no ABI says that it's 0 or the sign's.
#include <stdio.h>
#ifdef __x86_64__
#define MS __attribute__((ms_abi))
#else
#define MS
#endif
#define OWN __attribute__((noipa))
typedef unsigned char u8;
typedef unsigned short u16;
OWN unsigned a1(u8 a) { return a; }
OWN int a2(signed char a) { return a; }
OWN unsigned a3(u16 a) { return a; }
OWN int a4(short a) { return a; }
OWN int a5(u8 a, int *p) { return a ? 7 : *p; }
OWN int a6(int a, int b, int c, int d, int e, int f, u8 g, short h, u8 i) { return a + b + c + d + e + f + (g ? 100 : 1) + h * 1000 + (i == 3) * 20; }
OWN int a7(const char *t, u8 at) { return t[at]; }
OWN int a8(u8 a) { switch (a) { case 0: return 10; case 1: return 11; case 2: return 15; case 3: return 9; case 4: return 2; default: return -1; } }
OWN MS int m1(long a, int b, int c, u8 d, u8 e, u16 f) { return a + b + c + (d ? 100 : 1) + (e ? 1000 : 10) + f; }
OWN MS int m2(signed char a, short b) { return a * 10 + b; }
OWN int last(unsigned a) { return a; }
OWN int a9(u8 a) { return last(a); }        // a tail call, with an argument that has to be widened again
struct bits { unsigned a : 3, b : 9; };
OWN int b1(u8 a, struct bits s) { s.b += a; return s.b; }
#if defined(__x86_64__)
OWN int b2(u8 a) { int r; __asm__("movl %1, %0" : "=r" (r) : "r" ((int)a)); return r; }
#endif
OWN unsigned long r1(void) { return (unsigned long)0xabcdef0123456780ull; }
typedef unsigned U;
#define WIDE(f, ...) ((int (*volatile)(__VA_ARGS__))(void *)f)
#define WIDEM(f, ...) ((MS int (*volatile)(__VA_ARGS__))(void *)f)
int main(void) {
    U up = 0xabcdef00u;
    int seven = 8;
    printf("%d %d %d %d\n", WIDE(a1, U)(up | 5), WIDE(a2, U)(up | 0x85), WIDE(a3, U)(0xabcd0007), WIDE(a4, U)(0xabcd8007));
    printf("%d %d\n", WIDE(a5, U, int *)(up, &seven), WIDE(a5, U, int *)(up | 1, &seven));
    printf("%d %d\n", WIDE(a6, int, int, int, int, int, int, U, U, U)(1, 2, 3, 4, 5, 6, up, 0xabcdfffe, up | 3),
           WIDE(a6, int, int, int, int, int, int, U, U, U)(1, 2, 3, 4, 5, 6, up | 9, 0xabcd0002, up | 4));
    printf("%d\n", WIDE(a7, const char *, U)("abcdef", up | 2));
    printf("%d %d %d\n", WIDE(a8, U)(up | 2), WIDE(a8, U)(up | 4), WIDE(a8, U)(up | 9));
    printf("%d %d\n", WIDEM(m1, long, int, int, U, U, U)(1, 2, 3, up, up, 0xabcd0005), WIDEM(m1, long, int, int, U, U, U)(1, 2, 3, up | 1, up | 2, 0xabcd0005));
    printf("%d\n", WIDEM(m2, U, U)(up | 0xfe, 0xabcdfffc));
    printf("%d\n", WIDE(a9, U)(up | 9));
    printf("%d\n", WIDE(b1, U, struct bits)(up | 9, (struct bits){ 1, 2 }));
#if defined(__x86_64__)
    printf("%d\n", WIDE(b2, U)(up | 9));
#else
    printf("9\n");
#endif
    int got = ((u8 (*volatile)(void))(void *)r1)(), low = ((signed char (*volatile)(void))(void *)r1)(), wide = ((short (*volatile)(void))(void *)r1)();
    printf("%d %d %d\n", got, low, wide);
    return 0;
}
