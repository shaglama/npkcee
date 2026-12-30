/* npkcee: -std=gnu23 */
// Attributes in double brackets come before it's known whether a declaration or a statement follows.
#include <stdint.h>
#include <stdio.h>
static void gone(int *p) { printf("%d is gone\n", *p); }
[[gnu::aligned(64)]] int in_file = 1;
static int labels(int a)
{
    if (a) goto x;
    puts("no jump");
x:  [[gnu::cleanup(gone)]] int j = 10;
    switch (a) {
    case 1: [[gnu::unused]] int k; puts("case 1");
    case 2: [[fallthrough]];
    default: [[gnu::cleanup(gone)]] int l = 12; puts("default");
    }
y:  __attribute__((unused)) ;
z:  __attribute__((unused)) a++;
    if (a) w: [[]] a++;
    return a;
}
int main(void)
{
    [[gnu::cleanup(gone)]] int j = 1;
    __extension__ [[gnu::aligned(64)]] int k = 2;
    [[gnu::aligned(32)]] [[gnu::unused]] static int l = 3;
    [[gnu::vector_size(16)]] int v = { 1, 2, 3, 4 };
    [[gnu::mode(DI)]] int wide = 5;
    [[gnu::aligned(16)]] typedef int lined;
    [[gnu::cleanup(gone)]] int m = 6, n = 7;
    { [[gnu::cleanup(gone)]] int o = 8; }
    for ([[gnu::cleanup(gone)]] int i = 20; i < 22; i++) { [[gnu::cleanup(gone)]] int p = i * 10; if (i == 20) continue; }
    if (j) { [[gnu::unused, gnu::cleanup(gone)]] int q = 9; puts("in it"); }
    [[]] j++;
    [[]] { [[]] int r = 5; n += r; }
    [[]];
    printf("%d %d %d\n", (int)((uintptr_t)&k % 64), (int)((uintptr_t)&l % 32), (int)((uintptr_t)&in_file % 64));
    printf("%d %d %d %d\n", (int)sizeof v, (int)sizeof wide, (int)alignof(lined), v[3]);
    printf("%d\n", labels(0));
    printf("%d\n", labels(1));
    return 0;
}
