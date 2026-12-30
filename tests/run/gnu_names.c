/* npkcee: -mavx2 -mfma -mbmi2 */
// The names under which GCC has the processor's instructions, without any header.
#include <stdio.h>

typedef char v16qi __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
typedef double v2df __attribute__((vector_size(16)));
typedef char v32qi __attribute__((vector_size(32)));
typedef int v8si __attribute__((vector_size(32)));
typedef float v8sf __attribute__((vector_size(32)));
typedef double v4df __attribute__((vector_size(32)));

#define SHOW(kind, type, v) do { __typeof__(v) show = (v); for (unsigned i = 0; i < sizeof show / sizeof show[0]; i++) printf(kind " ", (type)show[i]); puts(""); } while (0)

int main(void) {
    v16qi a = { 100, -100, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 }, b = { 100, -100, 1, 1, 5, 5, 5, 5, 9, 9, 9, 9, 0, 0, 0, 0 };
    SHOW("%d", int, __builtin_ia32_paddsb128(a, b));
    SHOW("%d", int, __builtin_ia32_pshufb128(a, (v16qi){ 15, 14, 13, -1 }));
    printf("%x\n", __builtin_ia32_pmovmskb128(a == b));
    // With GCC these are functions, so there can be braces in what they're given.
    SHOW("%d", int, __builtin_ia32_pshufd((v4si){ 1, 2, 3, 4 }, 0x1b));
    SHOW("%lld", long long, __builtin_ia32_pslldqi128((v2di){ 1, 2 }, 24));
    SHOW("%d", int, __builtin_ia32_pmaddwd128((v8hi){ 1, 2, 3, 4, 5, 6, 7, 8 }, (v8hi){ 1, 1, 1, 1, -1, -1, 1000, 1000 }));
    SHOW("%g", double, __builtin_ia32_shufps((v4sf){ 1, 2, 3, 4 }, (v4sf){ 5, 6, 7, 8 }, 0xb1));
    SHOW("%g", double, __builtin_ia32_haddpd((v2df){ 1, 2 }, (v2df){ 5, 6 }));
    SHOW("%g", double, __builtin_ia32_minps256((v8sf){ 1, 2, 3, 4, 5, 6, 7, 8 }, (v8sf){ 8, 7, 6, 5, 4, 3, 2, 1 }));
    SHOW("%g", double, __builtin_ia32_vfmaddpd256((v4df){ 1, 2, 3, 4 }, (v4df){ 10, 10, 10, 10 }, (v4df){ 0.5, 0.25, 0, -1 }));
    SHOW("%d", int, __builtin_ia32_permvarsi256((v8si){ 10, 11, 12, 13, 14, 15, 16, 17 }, (v8si){ 7, 6, 5, 4, 3, 2, 1, 0 }));
    SHOW("%d", int, __builtin_ia32_pabsb256((v32qi){ -1, -2, 3, -128 }));
    printf("%x %llx\n", __builtin_ia32_pdep_si(0x5u, 0xf0f0u), __builtin_ia32_pext_di(0xabcdull, 0xff00ull));
    printf("%x\n", __builtin_ia32_crc32qi(1, 2));
    return 0;
}
