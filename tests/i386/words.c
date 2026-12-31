/* npkcee: -std=gnu23 -latomic */
// What a word of 32 bits means for C's types, constants and the library.
#include <limits.h>
#include <setjmp.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#define KIND(e) _Generic((e), int: "int", unsigned: "unsigned", long: "long", unsigned long: "unsigned long", long long: "long long", unsigned long long: "unsigned long long", default: "?")
static int x[10], *p = &x[3]; static uintptr_t where = (uintptr_t) &x[2]; static struct { char c; int *q; void (*f)(void); } s = { 1, x + 5, 0 }; static int apart = (char *) &x[7] - (char *) x;
extern int weak[] __attribute__((weak)); static jmp_buf buf; static void *own[5];
static _Atomic long long ll; static _Atomic double d; static _Atomic(int *) ap = x; static _Atomic long double al;
static void jumps(void) { __builtin_longjmp(own, 1); }
static int nested(int n) { int k = n; int add(int m) { return k += m; } int (*f)(int) = add; f(1); return add(2) + k; }
static int labels(int n) { static const int to[] = { &&a - &&a, &&b - &&a }; goto *(&&a + to[n]); a: return 10; b: return 20; }
static __attribute__((noinline)) unsigned long long widest(int n, unsigned long long v) { return (unsigned long long) ((n ? (unsigned _BitInt(65)) v * 4 : 1) >> 1); }          // twelve bytes
int main(void) {
    printf("%zu %zu %zu %zu %zu %zu %zu\n", sizeof(long), sizeof(void *), sizeof(size_t), sizeof(long double), sizeof(jmp_buf), sizeof(max_align_t), sizeof(wchar_t));
    printf("%s %s %s %s %s %s %s\n", KIND(sizeof 1), KIND(p - x), KIND(L'a'), KIND(2147483648), KIND(0xffffffff), KIND(4294967296u), KIND((intmax_t) 0));
    printf("%s %s %s %s %s\n", KIND((uintptr_t) 0), KIND((int64_t) 0), KIND((ptrdiff_t) 0), KIND((int_fast16_t) 0), KIND((wint_t) 0));
    printf("%td %d %d %d %d\n", p - x, where == (uintptr_t) (x + 2), (int) (s.q - x), apart, weak == 0);
    unsigned long long u = 0xfedcba9876543210ull; long long i = -0x123456789abcdefll; volatile int n = 37;
    printf("%llx %llx %llx %llx %llx\n", u << n, u >> n, i >> n, u / 1000000007, i % 1000003); printf("%lld %llu %.17g %.17g %a\n", (long long) -1.5e15, (unsigned long long) 1.8e19, (double) u, (double) i, (float) u);
    printf("%lu %ld %zu %td %jd %p\n", ULONG_MAX, LONG_MIN, SIZE_MAX, PTRDIFF_MAX, INTMAX_MAX, (void *) 0x12345678);
    ll = 1; ll += 1ll << 40; d = 1.5; d *= 3; atomic_fetch_add(&ap, 2); long long was = 1 + (1ll << 40); printf("%lld %g %d ", (long long) ll, (double) d, (int) (ap - x)); int did = atomic_compare_exchange_strong(&ll, &was, 7); printf("%d %d\n", did, (int) ll); al = 2.5L; al += 1; printf("%Lg\n", (long double) al);
    printf("%d %d %d\n", __builtin_clzl(1), __builtin_ctzll(1ull << 40), __builtin_popcountl(~0ul)); printf("%d %d %d\n", nested(5), labels(0), labels(1));
    if (setjmp(buf)) puts("back"); else longjmp(buf, 1);
    if (__builtin_setjmp(own)) puts("back too"); else jumps();
    int k = 3; char vla[k + 5][k]; printf("%zu %zu %s\n", sizeof vla, sizeof vla[0], KIND(sizeof vla)); char *m = malloc(100); memset(m, 'a', 99); m[99] = 0; printf("%zu %d\n", strlen(m), __builtin_object_size(x, 0) == sizeof x); free(m);
    printf("%ls %lc\n", L"wide", (wint_t) L'c'); _BitInt(200) b = 1; for (int j = 1; j < 40; j++) b *= j; printf("%llx %g %d\n", (unsigned long long) (b >> 64), (double) b, (int) (b % 41)); printf("%.0f %d\n", (double) (__float128) 1e30 / 1e10, (__float128) 1 / 3 > (__float128) 0.33);
    printf("%llx %llx\n", widest(1, 0xf000000000000003), widest(0, 5));
}
