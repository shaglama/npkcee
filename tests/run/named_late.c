/* npkcee: -O2 */
// What the linker calls something can be said after its body, as long as no other file has to know of that: glibc does it with its own inline functions.
#include <stdio.h>
#include <string.h>

// `real` is the one in another file, and here it's further down.
extern int real(int);
extern __typeof(real) again __asm__("real");
extern __inline __attribute__((__gnu_inline__)) int real(int a) { return __builtin_constant_p(a) ? 100 + a : again(a); }
extern __typeof(real) real __asm__("inner_real") __attribute__((visibility("hidden")));
int inner_real(int a) { return 200 + a; }
static __attribute__((noinline)) int calls(int a) { return real(a); }
__asm__(".globl real\nreal: leal 300(%rdi), %eax\n ret\n");

static __attribute__((noinline)) int down(int a) { return a ? 1 + down(a - 1) : 0; }
static __attribute__((noinline)) int before(int a) { return down(a) * 10; }
static int down(int) __asm__("goes_down");
static int count = 4;
static int more(void) { return count++; }
static int count __asm__("the_count");

// One name that stands for something, said twice.
int plain(int a) { return a + 1; }
extern __typeof(plain) one __asm__("the_same") __attribute__((alias("plain")));
extern __typeof(plain) two __asm__("the_same") __attribute__((alias("plain"), visibility("hidden")));

// <string.h> says that __builtin_free is for what strdup gives back, and this isn't that.
static int freed;
static void free(void *p) { freed += *(char *)p; }
static __attribute__((noinline)) int size(int *p) { return __builtin_abs(*p); }
static int abs = 7;
static __attribute__((noinline)) int size_again(int *p) { return __builtin_abs(*p) + abs++; }

int main(void) {
    int n;
    int (*volatile p)(int) = real;
    printf("%d %d %d\n", real(1) % 100, calls(2) % 100, p(3));
    n = more() * 10; n += more();
    printf("%d %d %d %d\n", before(5), down(3), n, count);
    n = -3;
    printf("%d %d\n", one(1), two(2));
    free(strdup("a")); free("b");
    printf("%d %d ", freed, size(&n)); printf("%d ", size_again(&n)); printf("%d\n", abs);
}
