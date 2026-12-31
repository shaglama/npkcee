/* npkcee: -std=gnu17 -w */
// What GNU C has and Clang's own tests look at: consts as indices before the program starts, machine modes, an `extern inline` that gives way
// to a function of this file's, and what a declaration in a block says of a type.
#include <stdio.h>
#include <pmmintrin.h>

const int one = 1;
static const int two = 2;
int row[4] = { 10, 20, 30, 40 };
const int fixed[3] = { 5, 6, 7 };
int *at = &row[one + two], *before = &row[3] - one;
int from = fixed[one] + fixed[two];
const char *text = "abcdef" + two;
char letter = "abcdef"[two];
struct pair { int a, b; } pairs[3];
int *inside = &pairs[one].b;
int less = &row[1] < &row[two], alike = "x" == 0, there = !"x";

int agreed();
int uses(void) { { int agreed(int); return agreed(3); } }
int also(void) { return agreed(4); }
int agreed(int n) { return n * 2; }

extern __inline__ __attribute__((__gnu_inline__)) int given_up(int a) { return a + 1; }
int first_use(void) { return given_up(1) > 0; }
static int given_up(int a) { return a * 100; }

typedef unsigned wide_word __attribute__((mode(unwind_word)));
typedef short eight __attribute__((mode(V8HI)));
__attribute__((mode(DI))) int *still_ints = (int *)row;
int with_mode(int n __attribute__((mode(DI)))) { return sizeof n; }
int with_vector(float v __attribute__((vector_size(16)))) { return sizeof v; }

// These are worked out once, with more digits than a double has.
_Complex double quotient = (1.1 + 2.2i) / (3.3 - 4.4i), product = (0.1 + 0.2i) * (0.3 + 0.7i);
_Static_assert(__builtin_constant_p(&row[3] - row) && __builtin_constant_p(3i + 5) && __builtin_constant_p((void *)"x"), "");
enum { is_there = (_Bool)(1 ? (void *)&row : 0) };

__attribute__((function_return("thunk"), noinline)) int by_thunk(int a) { return a + 5; }
__attribute__((indirect_branch("thunk"), noinline)) int by_other_thunk(int (*f)(int)) { return f(1) + 1; }
__attribute__((target("general-regs-only"), noinline)) void copy(char *to, const char *from, int n) { for (int i = 0; i < n; i++) to[i] = from[i]; }

__attribute__((noinline, noipa)) int vanishes(volatile float *v) { return *v * 1e10f == 0; }

int main(void) {
    printf("%d %d %d %s %c %d\n", *at, *before, from, text, letter, inside == &pairs[1].b);
    printf("%d %d %d %d %d\n", less, alike, there, is_there, first_use());
    printf("%d %d %d\n", uses(), also(), given_up(3));
    printf("%zu %zu %d %zu %d %d\n", sizeof(wide_word), sizeof(eight), still_ints[1], sizeof *still_ints, with_mode(1), with_vector((float __attribute__((vector_size(16)))){ 0 }));
    printf("%a %a %a %a\n", __real__ quotient, __imag__ quotient, __real__ product, __imag__ product);
    char room[40] = "";
    copy(room, "forty characters or fewer", 26);
    printf("%d %d %s\n", by_thunk(1), by_other_thunk(by_thunk), room);
    volatile float tiny = 1e-40f;
    _MM_SET_DENORMALS_ZERO_MODE(_MM_DENORMALS_ZERO_ON);
    int none = vanishes(&tiny);
    _MM_SET_DENORMALS_ZERO_MODE(_MM_DENORMALS_ZERO_OFF);
    printf("%d %d\n", none, vanishes(&tiny));
}
