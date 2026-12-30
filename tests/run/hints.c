/* Attributes that the optimizer goes by, and asm outside of functions with operands. What they say is true here, so nothing changes but the code. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int calls;
__attribute__((pure, noinline)) static int length(const char *s) { int n = 0; while (s[n]) n++; return n; }
__attribute__((const, noinline)) static int square(int x) { return x * x; }
__attribute__((malloc, noinline, returns_nonnull, assume_aligned(16), alloc_size(1))) static void *room(size_t n)
{
    void *p = malloc(n);
    if (!p) abort();
    calls++;
    return p;
}
__attribute__((cold)) static void rare(void) { calls += 100; }
__attribute__((hot)) static void often(void) { calls++; }
static int inner(int x) { return square(x) + 1; }
__attribute__((flatten)) static int flat(int x) { return inner(x) + inner(x + 1); }
__attribute__((optimize("O0"))) static int slowly(int x) { return x + 1; }
__attribute__((optimize("O3", "no-stack-protector"))) static int fast(int x) { return x + 2; }
__attribute__((nonnull(1), noinline)) static int first(const int *p, const int *q) { return q ? *p + *q : *p; }
__attribute__((noipa)) static int apart(void) { return 7; }
static __thread int mine __attribute__((tls_model("local-exec"))) = 5;
static __thread int dynamic __attribute__((tls_model("local-dynamic"))) = 6;
__attribute__((used, retain)) static int kept = 3;

static void plain(void) { calls += 1000; }
__attribute__((copy(plain))) static void again(void) { calls += 1000; }

enum __attribute__((flag_enum)) flags { A = 1, B = 2, C = 4 };
struct __attribute__((designated_init)) named { int a, b; };

static int assumed(int n)
{
    __attribute__((assume(n > 5)));
    [[gnu::assume(n < 100)]];
    __builtin_assume(n != 7);
    return n / 2;
}

struct pair { char a; int b; };
int table[4] = { 1, 2, 3, 4 };
extern int by_asm, twice_two;
asm(".pushsection .data\n.balign 4\n.globl %cc0\n%cc0: .long %c1 + %c[more]\n.popsection" :: ":"(&by_asm), "i"(sizeof(struct pair)), [more] "i"(__builtin_offsetof(struct pair, b)));
asm(".pushsection .data\n.balign 4\ntwice_two: .long 4\n.popsection");

int main(void)
{
    const char *s = "hello";
    int n = 0;
    for (int i = 0; i < length(s); i++) n += square(i) + s[i];
    char *p = room(100), *q = room(1);
    memset(p, 'x', 99);
    p[99] = 0;
    *q = 1;
    printf("%d %d %d %d\n", n, length(p), *q, (int)((size_t)p % 16));
    if (n < 0) rare();
    often();
    int x = 3, y = 4;
    printf("%d %d %d %d %d %d\n", flat(2), slowly(1), fast(1), first(&x, &y), first(&x, 0), apart());
    mine++; dynamic++;
    printf("%d %d %d\n", mine, dynamic, kept);
    plain(); again();
    struct named m = { .b = 2 };
    enum flags f = A | C;
    switch (f) { case A | C: n = 1; break; default: n = 0; }
    printf("%d %d %d %d\n", calls, m.b, n, assumed(20));
    printf("%d %d\n", by_asm, twice_two);
    free(p); free(q);
    return 0;
}
