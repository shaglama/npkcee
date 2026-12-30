// Functions that are called as Windows' are, `ms_abi`, and structs with bit-fields where its compiler puts them, `ms_struct`.
#include <stdio.h>
#define M __attribute__((ms_abi))
M __attribute__((noinline)) int va(int n, ...) { __builtin_ms_va_list ap, aq; __builtin_ms_va_start(ap, n); __builtin_ms_va_copy(aq, ap); int r = __builtin_va_arg(ap, int); double d = __builtin_va_arg(ap, double); long double l = __builtin_va_arg(ap, long double); struct { int a[5]; } s = __builtin_va_arg(ap, __typeof(s)); r += __builtin_va_arg(aq, int); __builtin_ms_va_end(ap); return r + d + l + s.a[4]; }
struct s { long a, b, c; }; typedef struct s (M *fp)(struct s, char, double, int, int, __int128);
M __attribute__((noinline)) struct s f(struct s x, char c, double d, int e, int g, __int128 i) { x.a += c; x.b += d; x.c += e * g + (long)i; return x; }
fp keep = f;
#define W __attribute__((ms_struct))
struct W one { int d; unsigned char a; unsigned short b : 7; char c; }; struct W two { char a : 3; int : 0; char b; int c : 5; short e : 9; }; union W three { char a : 3; long b : 40; };
struct W four { char a : 4; char b : 4; char c : 4; short e : 9; short g : 8; long h : 33; } __attribute__((packed));
M __attribute__((noinline)) _Complex double cd(_Complex double a, __int128 b, long double c, float d, _Bool e, _Complex float g) { return a + (double)b + c * d + e + __real__ g; }
int main(void) { printf("%zu %zu %zu %zu\n", sizeof(struct one), sizeof(struct two), sizeof(union three), sizeof(struct four)); struct four w = { 1, 2, 3, 4, 5, 6 }; unsigned char bytes[sizeof w]; __builtin_memcpy(bytes, &w, sizeof w); for (int i = 0; i < (int)sizeof w; i++) printf("%02x", bytes[i]); puts("");
    _Complex double z = cd(1 + 2i, 3, 4, 5, 1, 6 + 7i); printf("%g %g\n", __real__ z, __imag__ z); struct { int a[5]; } s = { { 1, 2, 3, 4, 5 } }; printf("%d\n", va(1, 2, 3.0, 4.0L, s)); struct s q = { 1, 2, 3 }; struct s r = keep(q, 1, 2.5, 3, 4, 100); printf("%ld %ld %ld %ld\n", r.a, r.b, r.c, q.a); }
