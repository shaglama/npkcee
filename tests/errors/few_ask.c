/* npkcee: -std=gnu17 -Wvector-operation-performance -Wstack-protector -fstack-protector */
// Warnings that few ask for, and one that nobody has to: -Wif-not-aligned.
typedef unsigned long long u64 __attribute__((aligned(4), warn_if_not_aligned(8)));
struct low { int a, b; u64 x; }; //~ warning TYP-456
struct aside { int a; u64 x; } __attribute__((aligned(8))); //~ warning TYP-456
struct fine { int a, b; u64 x; } __attribute__((aligned(8)));
struct own { int a; int y __attribute__((warn_if_not_aligned(16))); int z[2]; } __attribute__((aligned(16))); //~ warning TYP-456
struct whole { int i; } __attribute__((warn_if_not_aligned(8)));
struct around { int n; struct whole w; }; //~ warning TYP-456 TYP-456
union all { u64 x; char c; }; //~ warning TYP-456
typedef u64 again;
struct passed_on { int a; again x[2], *y; } __attribute__((aligned(8))); //~ warning TYP-456

typedef int v8 __attribute__((vector_size(32)));
typedef int v4 __attribute__((vector_size(16)));
typedef int v2 __attribute__((vector_size(8)));
typedef float f4 __attribute__((vector_size(16)));
void wide(v8 *a, v8 *b) { *a = *a + *b; } //~ warning TYP-457
void turned(v8 *a) { *a = ~*a; } //~ warning TYP-457
void negative(v8 *a) { *a = -*a; } //~ warning TYP-457
void more(v8 *a, v8 *b) { *a += *b; } //~ warning TYP-457
void turned_whole(v4 *a) { *a = ~*a; *a = -*a; *a += *a; }
void divided(v4 *a, v4 *b) { *a = *a / *b; } //~ warning TYP-457
void shifted(v4 *a, v4 *b) { *a = *a << *b; *a = *a << 3; } //~ warning TYP-457
void times(v4 *a, v4 *b, v2 *c, v2 *d) { *a = *a * *b; *c = *c * *d; } //~ warning TYP-457
void plain(v4 *a, v4 *b, f4 *x) { *a = *a + *b; *a = *a & *b; *x = *x / *x; }
__attribute__((target("avx2"))) void with_more(v8 *a, v8 *b, v4 *c) { *a = *a * *b; *c = *c << *c; }

void use(void *);
void unknown(int n) { char b[n]; use(b); } //~ warning TYP-458
void made(int n) { use(__builtin_alloca(n)); } //~ warning TYP-458
void few(void) { char b[3]; use(b); } //~ warning TYP-458
void enough(void) { char b[3], c[30]; use(b); use(c); }
void numbers(void) { int b[30]; use(b); }
__attribute__((no_stack_protector)) void not_asked(void) { char b[3]; use(b); }
