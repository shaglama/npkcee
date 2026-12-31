// Clang's own functions, for programs that ask with __has_builtin or that were only ever compiled with Clang.
#include <stdio.h>
#include <limits.h>
#include <float.h>
typedef int V4 __attribute__((vector_size(16)));
typedef unsigned U4 __attribute__((vector_size(16)));
typedef float F4 __attribute__((vector_size(16)));
typedef double D2 __attribute__((vector_size(16)));
typedef short S8 __attribute__((vector_size(16)));
static void pi(V4 v) { for (int i = 0; i < 4; i++) printf(" %d", v[i]); puts(""); }
static void pf(F4 v) { for (int i = 0; i < 4; i++) printf(" %g", v[i]); puts(""); }
struct in { short a; union { int u; float f; }; };
struct s { int a; char c; unsigned b : 3; float f; const char *t; struct in in; };
int main(void) {
    volatile int a = -5, b = 7; volatile unsigned u = 0x80000001u; volatile double d = -2.5; volatile float f = 0.5f; volatile short sh = -3;
    V4 v = { 1, -2, INT_MAX, INT_MIN }, w = { 3, 4, 5, -6 }; U4 uv = { 1, 2, UINT_MAX, 4 }; F4 fv = { 0.25f, -1.5f, 2.5f, 100 }, fw = { 1, 2, -3, 4 };
    pi(__builtin_elementwise_abs(v)); pi(__builtin_elementwise_add_sat(v, w)); pi(__builtin_elementwise_sub_sat(v, w)); pi(__builtin_elementwise_max(v, w)); pi(__builtin_elementwise_min(v, w));
    pi(__builtin_elementwise_bitreverse(v)); pi(__builtin_elementwise_popcount(v)); pi((V4) __builtin_elementwise_max(uv, uv + 1)); pi((V4) __builtin_elementwise_add_sat(uv, uv));
    pf(__builtin_elementwise_abs(fv)); pf(__builtin_elementwise_max(fv, fw)); pf(__builtin_elementwise_minimum(fv, fw)); pf(__builtin_elementwise_ceil(fv)); pf(__builtin_elementwise_floor(fv));
    pf(__builtin_elementwise_trunc(fv)); pf(__builtin_elementwise_roundeven(fv)); pf(__builtin_elementwise_round(fv)); pf(__builtin_elementwise_copysign(fv, fw)); pf(__builtin_elementwise_fma(fv, fw, fv)); pf(__builtin_elementwise_sqrt(__builtin_elementwise_abs(fv)));
    pf(__builtin_elementwise_fmod(fv, fw)); pf(__builtin_elementwise_canonicalize(fv)); pf(__builtin_elementwise_rint(fv)); pf(__builtin_elementwise_nearbyint(fv));
    printf("%d %d %d %u %g %g\n", __builtin_elementwise_abs(a), __builtin_elementwise_max(a, b), __builtin_elementwise_add_sat(INT_MAX, b), __builtin_elementwise_popcount(u), __builtin_elementwise_abs(d), __builtin_elementwise_max(f, 0.75f));
    printf("%zu %zu\n", sizeof __builtin_elementwise_max(sh, sh), sizeof __builtin_elementwise_abs(f));
    printf("%d %d %d %d %d %d %d\n", __builtin_reduce_add(w), __builtin_reduce_mul(w), __builtin_reduce_and(w), __builtin_reduce_or(w), __builtin_reduce_xor(w), __builtin_reduce_max(w), __builtin_reduce_min(w));
    printf("%u %g %g %g %g\n", __builtin_reduce_max(uv), __builtin_reduce_max(fv), __builtin_reduce_min(fv), __builtin_reduce_maximum(fv), __builtin_reduce_minimum(fv));
    printf("%x %x %x %llx %x %x\n", __builtin_rotateleft8(0x81, 1), __builtin_rotateleft16(0x8001, 4), __builtin_rotateleft32(u, b), (unsigned long long) __builtin_rotateleft64(u, 60), __builtin_rotateright32(u, 1), __builtin_rotateright8(u, b));
    printf("%x %x %x %llx\n", __builtin_bitreverse8(u), __builtin_bitreverse16(u), __builtin_bitreverse32(u), (unsigned long long) __builtin_bitreverse64(u));
    printf("%u %u %d %d\n", __builtin_align_up(u, 16), __builtin_align_down(u, 16), __builtin_is_aligned(u, 2), __builtin_is_aligned(64, 32));
    static _Alignas(64) char room[128]; char *p = room + 17; printf("%td %td %d\n", __builtin_align_up(p, 32) - room, __builtin_align_down(p, 16) - room, __builtin_is_aligned(p, 16));
    static char up[__builtin_align_up(17, 16)]; printf("%zu\n", sizeof up);
    printf("%d %d %d\n", __builtin_isfpclass(d, 0x3), __builtin_isfpclass(d, 0x8), __builtin_isfpclass(f, 0x100)); printf("%d\n", __builtin_flt_rounds());
    printf("%x %g\n", __builtin_bit_cast(unsigned, 1.5f), __builtin_bit_cast(float, 0x40200000)); printf("%zu\n", (size_t) __builtin_vectorelements(V4));
    char t[16]; __builtin_memcpy_inline(t, "hello", 6); puts(t); __builtin_memset_inline(t, 'x', 3); puts(t); puts(__builtin_char_memchr("hello", 'l', 5));
    int m = 5; printf("%d", __atomic_fetch_max(&m, 9, 5)); printf(" %d", __atomic_min_fetch(&m, 3, 5)); printf(" %d", m); unsigned um = 5; printf(" %u", __atomic_fetch_min(&um, -1, 5)); printf(" %u\n", __atomic_max_fetch(&um, -1, 5));
    printf("%d", __sync_swap(&m, 8)); printf(" %d", __sync_fetch_and_max(&m, 10)); printf(" %d", m); printf(" %u %d\n", __sync_fetch_and_umin(&um, 4), (int) um);
    _Atomic int ai; __c11_atomic_init(&ai, 4); printf("%d", __c11_atomic_fetch_add(&ai, 3, 5)); printf(" %d", __c11_atomic_load(&ai, 5)); __c11_atomic_store(&ai, 1, 5); int e = 1; printf(" %d", __c11_atomic_compare_exchange_strong(&ai, &e, 2, 5, 5));
    printf(" %d", __c11_atomic_exchange(&ai, 6, 5)); printf(" %d", __c11_atomic_fetch_max(&ai, 60, 5)); printf(" %d\n", ai); int arr[4] = { 1, 2, 3, 4 }; int *_Atomic ap = arr; __c11_atomic_fetch_add(&ap, 2, 5); printf("%d\n", *ap);
    _Atomic struct in ast; __c11_atomic_init(&ast, ((struct in) { 1, { 2 } })); struct in got = __c11_atomic_load(&ast, 5); printf("%d %d\n", got.a, got.u); got = __c11_atomic_exchange(&ast, ((struct in) { 3, { 4 } }), 5); printf("%d\n", got.a);
    unsigned char cb; unsigned short cs; printf("%d", __builtin_addcb(200, 100, 1, &cb)); printf(" %d", cb); printf(" %d", __builtin_subcs(1, 2, 0, &cs)); printf(" %d\n", cs); printf("%d %d\n", __builtin_clzs(3), __builtin_ctzs(8));
    struct s st = { 1, 'c', 5, 1.5f, "text", { 7, { 8 } } }; __builtin_dump_struct(&st, printf); printf("%ld\n", __builtin_unpredictable(a < 0)); printf("%d\n", *__builtin_addressof(m)); int *la = __builtin_launder(&m); printf("%d\n", *la);
    V4 nt; __builtin_nontemporal_store(w, &nt); pi(__builtin_nontemporal_load(&nt)); printf("%d\n", __builtin_annotation(a, "note")); printf("%g\n", __arithmetic_fence(d)); printf("%d\n", __builtin_COLUMN());
    unsigned short two[2] = { 0x201, 3 }; printf("%x", __sync_swap_2(two, 0x505)); printf(" %x %d\n", two[0], two[1]); return 0;
}
