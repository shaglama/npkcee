/* npkcee: -w -std=gnu23 */
// An attribute in [[ ]] is about what it stands behind: after a struct's `}` it's about this use of the struct, and most have nothing to say of that. GNU's older
// __attribute__ in the same place is about the struct.
#include <stdio.h>
#define S(n, ...) __VA_ARGS__;
S(a1, [[gnu::packed]] struct s1 { char c; int a; } v_a1)
S(a2, struct s2 { char c; int a; } [[gnu::packed]] v_a2)
S(a3, struct [[gnu::packed]] s3 { char c; int a; } v_a3)
[[gnu::packed]] struct s4 { char c; int a; }; S(a4, struct s4 v_a4)
struct s5 { char c; int a; } [[gnu::packed]]; S(a5, struct s5 v_a5)
S(a6, [[gnu::aligned(32)]] int v_a6)
S(a7, int [[gnu::aligned(32)]] v_a7)
S(a8, int v_a8 [[gnu::aligned(32)]])
S(a9, int v_a9[3] [[gnu::aligned(32)]])
S(b1, int *[[gnu::aligned(32)]] v_b1)
S(b2, [[gnu::vector_size(16)]] int v_b2)
S(b3, int [[gnu::vector_size(16)]] v_b3)
S(b4, int v_b4 [[gnu::vector_size(16)]])
S(b5, [[gnu::mode(DI)]] int v_b5)
S(b6, int [[gnu::mode(DI)]] v_b6)
S(b7, int v_b7 [[gnu::mode(DI)]])
S(b8, struct { char c; [[gnu::packed]] int a; } v_b8)
S(b9, struct { char c; int a [[gnu::packed]]; } v_b9)
S(c1, struct { char c; int [[gnu::packed]] a; } v_c1)
S(c2, struct { char c; int [[gnu::aligned(16)]] a; } v_c2)
S(c3, struct { char c; int a [[gnu::aligned(16)]]; } v_c3)
S(c4, struct { char c; [[gnu::aligned(16)]] int a; } v_c4)
typedef int [[gnu::aligned(16)]] t1; S(c5, t1 v_c5)
typedef int t2 [[gnu::aligned(16)]]; S(c6, t2 v_c6)
[[gnu::aligned(16)]] typedef int t3; S(c7, t3 v_c7)
S(c8, int *[[gnu::vector_size(16)]] v_c8)
S(c9, int v_c9[2] [[gnu::vector_size(16)]])
S(d1, __attribute__((packed)) struct sd1 { char c; int a; } v_d1)
S(d2, struct sd2 { char c; int a; } __attribute__((packed)) v_d2)
__attribute__((packed)) struct sd3 { char c; int a; }; S(d3, struct sd3 v_d3)
S(d4, enum [[gnu::packed]] ed4 { X4 } v_d4)
S(d5, enum ed5 { X5 } [[gnu::packed]] v_d5)
S(d6, [[gnu::packed]] enum ed6 { X6 } v_d6)
S(d7, [[gnu::aligned(16)]] struct sd7 { char c; int a; } v_d7)
S(d8, struct sd8 { char c; int a; } [[gnu::aligned(16)]] v_d8)
S(d9, struct sd9 { char c; int a; } __attribute__((aligned(16))) v_d9)
[[gnu::aligned(16)]] struct se1 { char c; int a; }; S(e1, struct se1 v_e1)
struct se2 { char c; int a; } [[gnu::aligned(16)]]; S(e2, struct se2 v_e2)
S(e3, __typeof__(int [[gnu::aligned(16)]]) v_e3)
S(e4, __typeof__(int __attribute__((aligned(16)))) v_e4)
S(e5, union { [[gnu::aligned(8)]] char c; } v_e5)
S(e6, struct { char c; struct { char d; int a; } [[gnu::packed]] x; } v_e6)
S(e7, struct { char c; struct { char d; int a; } __attribute__((packed)) x; } v_e7)
int main(void) {
    printf("a1 %zu %zu %zu\n", sizeof(__typeof__(v_a1)), _Alignof(__typeof__(v_a1)), _Alignof(v_a1));
    printf("a2 %zu %zu %zu\n", sizeof(__typeof__(v_a2)), _Alignof(__typeof__(v_a2)), _Alignof(v_a2));
    printf("a3 %zu %zu %zu\n", sizeof(__typeof__(v_a3)), _Alignof(__typeof__(v_a3)), _Alignof(v_a3));
    printf("a4 %zu %zu %zu\n", sizeof(__typeof__(v_a4)), _Alignof(__typeof__(v_a4)), _Alignof(v_a4));
    printf("a5 %zu %zu %zu\n", sizeof(__typeof__(v_a5)), _Alignof(__typeof__(v_a5)), _Alignof(v_a5));
    printf("a6 %zu %zu %zu\n", sizeof(__typeof__(v_a6)), _Alignof(__typeof__(v_a6)), _Alignof(v_a6));
    printf("a7 %zu %zu %zu\n", sizeof(__typeof__(v_a7)), (size_t)0, _Alignof(v_a7));
    printf("a8 %zu %zu %zu\n", sizeof(__typeof__(v_a8)), _Alignof(__typeof__(v_a8)), _Alignof(v_a8));
    printf("a9 %zu %zu %zu\n", sizeof(__typeof__(v_a9)), (size_t)0, _Alignof(v_a9));
    printf("b1 %zu %zu %zu\n", sizeof(__typeof__(v_b1)), (size_t)0, _Alignof(v_b1));
    printf("b2 %zu %zu %zu\n", sizeof(__typeof__(v_b2)), _Alignof(__typeof__(v_b2)), _Alignof(v_b2));
    printf("b3 %zu %zu %zu\n", sizeof(__typeof__(v_b3)), _Alignof(__typeof__(v_b3)), _Alignof(v_b3));
    printf("b4 %zu %zu %zu\n", sizeof(__typeof__(v_b4)), _Alignof(__typeof__(v_b4)), _Alignof(v_b4));
    printf("b5 %zu %zu %zu\n", sizeof(__typeof__(v_b5)), _Alignof(__typeof__(v_b5)), _Alignof(v_b5));
    printf("b6 %zu %zu %zu\n", sizeof(__typeof__(v_b6)), _Alignof(__typeof__(v_b6)), _Alignof(v_b6));
    printf("b7 %zu %zu %zu\n", sizeof(__typeof__(v_b7)), _Alignof(__typeof__(v_b7)), _Alignof(v_b7));
    printf("b8 %zu %zu %zu\n", sizeof(__typeof__(v_b8)), _Alignof(__typeof__(v_b8)), _Alignof(v_b8));
    printf("b9 %zu %zu %zu\n", sizeof(__typeof__(v_b9)), _Alignof(__typeof__(v_b9)), _Alignof(v_b9));
    printf("c1 %zu %zu %zu\n", sizeof(__typeof__(v_c1)), _Alignof(__typeof__(v_c1)), _Alignof(v_c1));
    printf("c2 %zu %zu %zu\n", sizeof(__typeof__(v_c2)), _Alignof(__typeof__(v_c2)), _Alignof(v_c2));
    printf("c3 %zu %zu %zu\n", sizeof(__typeof__(v_c3)), _Alignof(__typeof__(v_c3)), _Alignof(v_c3));
    printf("c4 %zu %zu %zu\n", sizeof(__typeof__(v_c4)), _Alignof(__typeof__(v_c4)), _Alignof(v_c4));
    printf("c5 %zu %zu %zu\n", sizeof(__typeof__(v_c5)), _Alignof(__typeof__(v_c5)), _Alignof(v_c5));
    printf("c6 %zu %zu %zu\n", sizeof(__typeof__(v_c6)), _Alignof(__typeof__(v_c6)), _Alignof(v_c6));
    printf("c7 %zu %zu %zu\n", sizeof(__typeof__(v_c7)), _Alignof(__typeof__(v_c7)), _Alignof(v_c7));
    printf("c8 %zu %zu %zu\n", sizeof(__typeof__(v_c8)), _Alignof(__typeof__(v_c8)), _Alignof(v_c8));
    printf("c9 %zu %zu %zu\n", sizeof(__typeof__(v_c9)), _Alignof(__typeof__(v_c9)), _Alignof(v_c9));
    printf("d1 %zu %zu %zu\n", sizeof(__typeof__(v_d1)), _Alignof(__typeof__(v_d1)), _Alignof(v_d1));
    printf("d2 %zu %zu %zu\n", sizeof(__typeof__(v_d2)), _Alignof(__typeof__(v_d2)), _Alignof(v_d2));
    printf("d3 %zu %zu %zu\n", sizeof(__typeof__(v_d3)), _Alignof(__typeof__(v_d3)), _Alignof(v_d3));
    printf("d4 %zu %zu %zu\n", sizeof(__typeof__(v_d4)), _Alignof(__typeof__(v_d4)), _Alignof(v_d4));
    printf("d5 %zu %zu %zu\n", sizeof(__typeof__(v_d5)), _Alignof(__typeof__(v_d5)), _Alignof(v_d5));
    printf("d6 %zu %zu %zu\n", sizeof(__typeof__(v_d6)), _Alignof(__typeof__(v_d6)), _Alignof(v_d6));
    printf("d7 %zu %zu %zu\n", sizeof(__typeof__(v_d7)), _Alignof(__typeof__(v_d7)), _Alignof(v_d7));
    printf("d8 %zu %zu %zu\n", sizeof(__typeof__(v_d8)), (size_t)0, _Alignof(v_d8));
    printf("d9 %zu %zu %zu\n", sizeof(__typeof__(v_d9)), _Alignof(__typeof__(v_d9)), _Alignof(v_d9));
    printf("e1 %zu %zu %zu\n", sizeof(__typeof__(v_e1)), _Alignof(__typeof__(v_e1)), _Alignof(v_e1));
    printf("e2 %zu %zu %zu\n", sizeof(__typeof__(v_e2)), _Alignof(__typeof__(v_e2)), _Alignof(v_e2));
    printf("e3 %zu %zu %zu\n", sizeof(__typeof__(v_e3)), _Alignof(__typeof__(v_e3)), _Alignof(v_e3));
    printf("e4 %zu %zu %zu\n", sizeof(__typeof__(v_e4)), _Alignof(__typeof__(v_e4)), _Alignof(v_e4));
    printf("e5 %zu %zu %zu\n", sizeof(__typeof__(v_e5)), _Alignof(__typeof__(v_e5)), _Alignof(v_e5));
    printf("e6 %zu %zu %zu\n", sizeof(__typeof__(v_e6)), _Alignof(__typeof__(v_e6)), _Alignof(v_e6));
    printf("e7 %zu %zu %zu\n", sizeof(__typeof__(v_e7)), _Alignof(__typeof__(v_e7)), _Alignof(v_e7));
    return 0;
}
