// Functions that pass on their "..." with GNU's __builtin_va_arg_pack().
#include <complex.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define ALWAYS static inline __attribute__((always_inline))
#define ALONE extern inline __attribute__((always_inline, gnu_inline))

struct one { char c; };
struct three { char c[3]; };
struct reals { double x, y; };
struct mixed { long n; float f; };
struct large { long n[5]; };
struct bits { unsigned a : 3, b : 5; long long c : 40; };
union either { double d; int n; };
enum colour { RED, GREEN = 7 };
typedef int four __attribute__((vector_size(16)));
typedef __attribute__((aligned(32))) struct { int n; } far;

static int twice(int n) { return 2 * n; }

// Says what it's given. A letter of `kinds` is for each.
static int tell(const char *kinds, ...)
{
    va_list l;
    int count = 0;
    va_start(l, kinds);
    for (const char *k = kinds; *k; k++, count++) {
        switch (*k) {
        case 'i': printf(" %d", va_arg(l, int)); break;
        case 'l': printf(" %ld", va_arg(l, long)); break;
        case 'q': { __int128 q = va_arg(l, __int128); printf(" %llx:%llx", (unsigned long long)(q >> 64), (unsigned long long)q); break; }
        case 'd': printf(" %g", va_arg(l, double)); break;
        case 'D': printf(" %Lg", va_arg(l, long double)); break;
        case 's': printf(" \"%s\"", va_arg(l, char *)); break;
        case 'f': printf(" %d", va_arg(l, int (*)(int))(21)); break;
        case 'c': { double complex c = va_arg(l, double complex); printf(" %g%+gi", creal(c), cimag(c)); break; }
        case 'C': { float complex c = va_arg(l, float complex); printf(" %g%+gi", crealf(c), cimagf(c)); break; }
        case 'X': { long double complex c = va_arg(l, long double complex); printf(" %Lg%+Lgi", creall(c), cimagl(c)); break; }
        case '1': printf(" {%c}", va_arg(l, struct one).c); break;
        case '3': { struct three t = va_arg(l, struct three); printf(" {%.3s}", t.c); break; }
        case 'R': { struct reals r = va_arg(l, struct reals); printf(" {%g %g}", r.x, r.y); break; }
        case 'M': { struct mixed m = va_arg(l, struct mixed); printf(" {%ld %g}", m.n, m.f); break; }
        case 'L': { struct large n = va_arg(l, struct large); printf(" {%ld %ld}", n.n[0], n.n[4]); break; }
        case 'B': { struct bits b = va_arg(l, struct bits); printf(" {%d %d %lld}", b.a, b.b, (long long)b.c); break; }
        case 'U': printf(" {%g}", va_arg(l, union either).d); break;
        case 'V': { four v = va_arg(l, four); printf(" {%d %d %d %d}", v[0], v[1], v[2], v[3]); break; }
        case 'A': { far a = va_arg(l, far); printf(" {%d}", a.n); break; }
        }
    }
    va_end(l);
    puts("");
    return count;
}

ALWAYS int on(const char *kinds, ...) { return tell(kinds, __builtin_va_arg_pack()); }
ALONE int on_and_on(int level, const char *kinds, ...) { printf("%d:", level); return on(kinds, __builtin_va_arg_pack()) + 1; }
ALWAYS int count(int first, ...) { return __builtin_va_arg_pack_len(); }
ALWAYS int no_dots(int first) { return first + __builtin_va_arg_pack_len(); }
ALWAYS int all_counts(int first, ...) { return count(0, __builtin_va_arg_pack()) * 100 + count(0, 1, __builtin_va_arg_pack()) * 10 + count(__builtin_va_arg_pack_len()); }

// All that a body can have.
ALWAYS int bodies(int way, const char *how, ...)
{
    static int calls = 10;
    char text[way + 60];
    int r = 0;
    calls++;
    switch (way) {
    case 0: return printf(how, __builtin_va_arg_pack());
    case 1: r = snprintf(text, sizeof text, how, __builtin_va_arg_pack()); fputs(text, stdout); break;
    case 2: for (int i = 0; i < 3; i++) { if (i == 1) continue; r += printf(how, __builtin_va_arg_pack()); } break;
    case 3: again: r += printf(how, __builtin_va_arg_pack()); if (r < 20) goto again; break;
    case 4: r = ({ int n = printf(how, __builtin_va_arg_pack()); n * 100; }); break;
    case 5: if (__builtin_va_arg_pack_len() > 1) r = printf(how, __builtin_va_arg_pack()); else r = -1; break;
    case 6: { int (*p)(const char *, ...) = printf; r = p(how, __builtin_va_arg_pack()); break; }
    default: __asm__("leal 7(%1), %0" : "=r" (r) : "r" (way)); return r;
    }
    printf("(%d) ", calls);
    return r;
}

// With a value to give back that doesn't fit into registers, and none at all.
ALWAYS struct large record(const char *how, ...) { struct large r = { { printf(how, __builtin_va_arg_pack()), 0, 0, 0, __builtin_va_arg_pack_len() } }; return r; }
ALWAYS void nothing(const char *how, ...) { printf(how, __builtin_va_arg_pack()); }

// Both ways come to the same, whatever's known of `n`.
ALWAYS int known(int n, ...)
{
    if (__builtin_constant_p(n)) return n * 3 + __builtin_va_arg_pack_len();
    return n + n + n + __builtin_va_arg_pack_len();
}

ALWAYS size_t room(char *to, ...) { return __builtin_object_size(to, 1) + __builtin_va_arg_pack_len(); }

struct holder { int (*on)(const char *, ...); int count; };

int main(int argc, char **argv)
{
    short s = -5; char c = 'c'; float f = 1.5f; _Bool b = 1; const int k = 9; volatile int v = 8;
    struct bits bits = { 5, 17, -123456789 };
    struct three abc = { "abc" };
    struct large large = { { 1, 2, 3, 4, 5 } };
    char text[] = "array";

    printf("%d\n", on(""));
    printf("%d\n", on("i", 1));
    printf("%d\n", on("iiidis", s, c, b, f, GREEN, text));
    printf("%d\n", on("iiiii", k, v, bits.a, bits.b, argc));
    printf("%d\n", on("qDqD", (__int128)1 << 100 | 5, 2.5L, (__int128)-1, 1e300L));
    printf("%d\n", on("cCX", 1.0 + 2.0 * I, 3.0f - 1.0f * I, 0.5L + 4.0L * I));
    printf("%d\n", on("13RMLBU", (struct one){ 'z' }, abc, (struct reals){ 1, 2 }, (struct mixed){ 3, 4.5f }, large, bits, (union either){ 6.25 }));
    printf("%d\n", on("iVdVA", 1, (four){ 1, 2, 3, 4 }, 2.0, (four){ 5, 6, 7, 8 }, (far){ 77 }));
    printf("%d\n", on("ffs", twice, &twice, argv[0] ? "name" : ""));
    printf("%d\n", on("iiiiiiiidddddddddd", 1, 2, 3, 4, 5, 6, 7, 8, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0));
    printf("%d\n", on_and_on(3, "Lild", large, 5, 6L, 7.0));
    printf("%d %d %d %d %d\n", count(1), count(1, 2), count(1, large, 2.0, "x"), all_counts(1, 2, 3), no_dots(4));

    for (int i = 0; i < 8; i++) printf("%d\n", bodies(i, "%d %s|", i * 11, "a"));
    printf("%d\n", bodies(5, "%d|", 6));
    printf("%d\n", bodies(argc - 1, "%s %g %c|", "other", 2.5, 'x'));
    printf("%d\n", (int)record("%d+%d ", 3, 4).n[0]);
    printf("%d\n", (int)record("none ").n[4]);
    nothing("%s\n", "nothing");
    printf("%d %d %d\n", known(5), known(argc, 1), known(argc + 1, argc, argc));
    printf("%d\n", on("ii", on("d", 0.5), 3));
    int n = 0;
    printf("%d\n", on("i", n++));
    printf("%d\n", count(n, puts("called")) + n);
    printf("%d\n", (on)("i", 4));
    printf("%d\n", (&on)("i", 5));

    struct holder h = { tell, 0 };
    h.count = h.on("si", "member", 6);
    printf("%d\n", h.count);
    struct { char small[6], more[20]; } two;
    size_t left = room(two.small + 2, 1);
#ifdef __OPTIMIZE__
    printf("%d\n", left == 5);
#else
    printf("%d\n", left == 5 || left == 0);         // -1 and 1: it isn't known
#endif
    return 0;
}
