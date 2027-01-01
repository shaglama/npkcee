// Calls through a pointer that never come back: what follows them isn't reached, whoever says so, the pointer itself or the typedef that it's declared with.
#include <setjmp.h>
#include <stdio.h>

static jmp_buf back;
static int calls;
static __attribute__((noreturn)) void out(void) { calls++; longjmp(back, 1); }
static __attribute__((noreturn)) void out_with(int n) { calls += n; longjmp(back, 1); }

typedef void (*leaves)(void) __attribute__((noreturn));

void (*first)(void) __attribute__((noreturn)) = out;
static __attribute__((noreturn)) void (*second)(void) = out;
leaves third = out;
struct ways { int n; void (*one)(int) __attribute__((noreturn)); leaves two; } ways = { 1, out_with, out };
void (*comes_back)(void);
static void stays(void) { calls += 100; }

// Each would have to return something if it could come to its end.
static int a(void) { first(); }
static int b(void) { (*second)(); }
static int c(void) { third(); }
static int e(struct ways *w) { w->one(1); }
static int f(struct ways *w) { (*w->two)(); }
static int h(leaves there) { there(); }
static int j(void (*there)(void) __attribute__((noreturn))) { (**there)(); }
static int k(int n) { int r; if (n) r = n; else first(); return r; }
static int l(void) { ((void (*)(void))comes_back)(); return 5; }

int main(void)
{
    comes_back = stays;
    static int (*const plain[])(void) = { a, b, c };
    static int (*const with[])(struct ways *) = { e, f };
    for (volatile int n = 0; n < 3; n++) if (!setjmp(back)) { plain[n](); puts("it came back"); }
    for (volatile int n = 0; n < 2; n++) if (!setjmp(back)) { with[n](&ways); puts("it came back"); }
    if (!setjmp(back)) { h(out); puts("it came back"); }
    if (!setjmp(back)) { j(out); puts("it came back"); }
    if (!setjmp(back)) { k(0); puts("it came back"); }
    int before = calls, three = k(3), five = l();
    printf("%d %d %d\n", before, three, five);
    printf("%d\n", calls);
    return 0;
}
