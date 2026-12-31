/* npkcee: -std=c23 -Wall -Wextra -Wcast-qual -Wconversion */
// What a declaration says of a type is so where it's in force, and what else was found by going through Clang's tests.
int said();
extern int lengths[], alike[];
void inner(void) { { extern int lengths[4]; lengths[0] = sizeof lengths; } { extern int alike[3]; alike[0] = 1; } }
int later = sizeof lengths; //~ error TYP-112
extern int alike[5]; //~ error TYP-043
static int hidden;
void behind(int hidden) { { extern int hidden; hidden = 1; } (void)hidden; } //~ warning TYP-045

void on_the_stack(void) { int here __asm__("there"); here = 1; (void)here; } //~ warning TYP-443

// Nothing in a register has an address, and an array is one.
int *held(void) { register int a[4] = { 0 }; int n = a[1]; (void)n; return a; } //~ error TYP-019 warning TYP-307
struct four { int a[4]; };
int held_too(void) { register struct four s = { { 0 } }; int *p = s.a; return *p; } //~ error TYP-019
void itself(int a) { { auto a = a + 1; (void)a; } } //~ error SYN-105

// Machine modes are about all of what's declared.
typedef int bytes __attribute__((mode(V16QI))); //~ warning TYP-051
_Static_assert(sizeof(bytes) == 16);
__attribute__((mode(DI))) int *place;
_Static_assert(sizeof *place == 4);
void wide_one(int n __attribute__((mode(DI)))) { _Static_assert(sizeof n == 8); (void)n; }
__attribute__((mode(QI))) int none(void); //~ error TYP-051
int odd_one __attribute__((mode(V3SI))); //~ error TYP-051

// What stands where
struct s4 { int a; };
struct [[deprecated]] s4 *used; //~ error SYN-122
void compatible(int *p) __attribute__((nonnull)) { *p = 1; } //~ warning SYN-123
__thread extern int swapped; //~ warning SYN-124
struct unsized_one;
struct counts { int n; struct unsized_one *p __attribute__((counted_by(n))); }; //~ error TYP-330

// Attributes that say the opposite of each other, and what they say through a pointer
__attribute__((cold)) void both_ways(void);
__attribute__((hot)) void both_ways(void); //~ warning TYP-052
__attribute__((const, noreturn)) int never_back(void); //~ warning TYP-052
__attribute__((noinline)) inline int not_really(void) { return 1; } //~ warning TYP-052
__attribute__((function_return("nothing"))) void gone(void) { } //~ warning TYP-052
__attribute__((vector_size)) int no_size; //~ error TYP-052
void (*wants)(void *) __attribute__((nonnull));
int (*gives)(void) __attribute__((warn_unused_result));
struct ways { void (*wants)(void *) __attribute__((nonnull)); };
void call_them(struct ways *w) { wants(0); w->wants(0); gives(); } //~ warning TYP-267 TYP-267 TYP-266
int only_gives(int) __attribute__((const));
void for_nothing(void) { only_gives(1); (void)only_gives(1); } //~ warning TYP-223

typedef signed char tiny __attribute__((vector_size(8)));
tiny spread_out(tiny a) { return a & 0xF0; } //~ warning TYP-445
void deeper(const char **p, char c) { char **q = (char **)p; (void)q; c = c + 1; c = c + 1 + c; (void)c; } //~ warning TYP-295 TYP-311
_Bool before(int (*a)(void), int (*b)(void)) { return a > b; }

#if 0x7FFFFFFFFFFFFFFF + 1 //~ warning PP-077
#endif
#if -1 < 0u //~ warning PP-078
#endif
#define stuck!on //~ warning PP-079
#if 1
#elifdef stuck
#endif
#define __has_include 1 //~ warning PP-074
#pragma STDC FP_CONTRACT SOMETIMES //~ warning PP-063
# 80 "scopes.c" 2 1 //~ error PP-009
