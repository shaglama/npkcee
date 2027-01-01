// A struct that's the value of `?:`, of an assignment or of `({ })` is another object than the one it came from (C11 6.2.4p8).
#include <stdio.h>
struct row { int a[4]; };
struct deep { struct row in; int k; };
struct plain { int a, b; };
union either { int a[2]; long l; };
struct row one = { { 1, 2, 3, 4 } }, two = { { 5, 6, 7, 8 } };
const struct row fixed = { { 9 } };
struct deep three = { { { 1 } }, 2 };
union either four = { { 1, 2 } };
int yes = 1;

struct row give(void) { return one; }

static void put(const char *what, const int *p, int *own) {
    int before = *own;
    *own = 70;
    printf("%s: %d\n", what, *p);
    *own = before;
}

int main(void) {
    put("?:", (yes ? one : two).a, one.a);
    put("?: with a const one", (yes ? one : fixed).a, one.a);
    put("?: in ?:", (yes ? (yes ? one : two) : two).a, one.a);
    put("?: deeper", (yes ? three : three).in.a, three.in.a);
    put("?: of a union", (yes ? four : four).a, four.a);
    put("=", (two = one).a, two.a);
    put("({ })", ({ one; }).a, one.a);
    put("a call", give().a, one.a);
    (yes ? one : two).a[1] = 44;
    (two = one).a[2] = 45;
    printf("%d %d %d\n", one.a[1], two.a[1], two.a[2]);
    struct plain x = { 1, 2 }, y = { 3, 4 };
    printf("%d %d\n", (yes ? x : y).b, (y = x).a);
    return 0;
}
