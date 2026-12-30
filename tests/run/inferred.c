/* npkcee: -std=gnu23 */
// A variable that has its type from its value can have all that's said of any other.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
static void gone(int *p) { printf("%d is gone\n", *p); }
static void let_go(void *p) { free(*(void **)p); puts("let go"); }
#define ours __attribute__((cleanup(let_go)))
#define KIND(x) _Generic(&(x), int *: "int", const int *: "const int", char **: "char *", double *: "double", int (**)(int): "a function's address", default: "other")
static int twice(int x) { return 2 * x; }

_Alignas(64) auto lined = 'c';
__attribute__((aligned(32))) static __auto_type lined_too = 'd';
auto placed [[gnu::section(".mine"), gnu::used]] = 7;
extern int other_name __attribute__((alias("placed")));
static _Thread_local auto own = 5;
const auto fixed_one = 11;
static const auto next = fixed_one + 1;
auto (within) = 3;
auto named asm("another") = 4;
extern int another;

static int *counted(void)
{
    static auto n = 0;
    static _Thread_local __auto_type m = 10;
    n++;
    m += n;
    printf("%d %d\n", n, m);
    return &n;
}
static int lengths(int n, void *q)
{
    auto p = (int (*)[n + 1])q;
    n = 99;
    return sizeof *p + p[1][0];
}
int main(void)
{
    int rows[2][4] = { { 1, 2, 3, 4 }, { 5, 6, 7, 8 } };
    __attribute__((cleanup(gone))) __auto_type a = 1;
    auto b __attribute__((cleanup(gone))) = 2;
    auto c [[gnu::cleanup(gone)]] = 3;
    _Alignas(64) auto d = 'x';
    register const auto e = 2.5;
    auto f = "text" + 1;
    auto g = twice;
    ours auto room = malloc(100);
    for (__attribute__((cleanup(gone))) auto i = 20; i < 22; i++) {
        [[gnu::cleanup(gone)]] auto j = i * 10;
        if (i == 20) continue;
        printf("in the loop: %d\n", j);
    }
    printf("%d %d %d %d\n", (int)((uintptr_t)&lined % 64), (int)((uintptr_t)&lined_too % 32), (int)((uintptr_t)&d % 64), (int)alignof(d));
    printf("%s %s %s %s\n", KIND(a), KIND(fixed_one), KIND(f), KIND(g));
    printf("%d %d %d %d %d %d %g %s %d\n", other_name, own, next, within, named, another, e, f, g(21));
    counted();
    printf("%d %d\n", *counted(), lengths(3, rows));
    return room == nullptr;
}
