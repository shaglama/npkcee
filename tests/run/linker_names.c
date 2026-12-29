// What the linker calls things and what it's told of them, before they're used and after: #pragma redefine_extname, #pragma weak, __asm__("name") and aliases.
#include <stdio.h>
extern int early(int), shared;
static int used_before(void) { return early(1) + shared; }
static int (*table[])(int) = { early };
static int *where = &shared;
#pragma redefine_extname early late_early
extern int shared __asm__("late_shared");
int says_early(int) __asm__("late_early");
int says_early(int n) { return n * 10; }
int says_shared __asm__("late_shared") = 5;
__attribute__((noinline)) static int used_after(void) { return early(2) + shared; }

#pragma redefine_extname told_before told_so
int told_before(void);
int told_before(void) { return 6; }
extern int by_that_name(void) __asm__("told_so");
#define NAME(x) told_##x
#pragma redefine_extname NAME(twice) NAME(once)
#pragma redefine_extname told_twice told_once
extern int told_twice;
int told_twice = 7;
extern int by_its_name __asm__("told_once");

#pragma weak never
int never(void), nor_this(void);
#pragma weak nor_this
extern int nothing;
_Pragma("weak nothing")

#pragma weak also_real = real
#pragma weak also_value = value
int also_real(void);
int real(void) { return 8; }
int value = 9;
extern int also_value;
extern __thread int also_own __attribute__((alias("own")));
__thread int own = 10;

// An alias is of what the linker calls that.
int swapped(void) __asm__("other"), other(void) __asm__("swapped");
int swapped(void) { return 11; }
int other(void) { return 12; }
int which(void) __attribute__((alias("swapped")));
extern int declared_only(void) __asm__("real");
int which_real(void) __attribute__((alias("real")));

// A body counts, whatever is said beside it: as with GCC that does nothing then.
static int (*choose(void))(void) { return real; }
__attribute__((alias("real"))) int with_body(void) { return 13; }
static __attribute__((weakref("real"))) int no_ref(void) { return 14; }
__attribute__((ifunc("choose"))) int not_chosen(void) { return 15; }
__attribute__((weak, alias("real"))) int old_body(a) int a; { return a; }
int no_function __attribute__((ifunc("choose"))) = 17;

int main(void) {
    printf("%d %d %d %d\n", used_before(), used_after(), table[0](3), *where);
    printf("%d %d %d %d\n", told_before(), by_that_name(), told_twice, by_its_name);
    printf("%d %d %d\n", never ? never() : -1, nor_this ? nor_this() : -2, &nothing ? nothing : -3);
    also_value++;
    also_own++;
    printf("%d %d %d %d\n", also_real(), value, own, also_real == real);
    printf("%d %d %d\n", which(), which_real(), declared_only());
    printf("%d %d %d %d %d\n", with_body(), no_ref(), not_chosen(), old_body(16), no_function);
    return 0;
}
