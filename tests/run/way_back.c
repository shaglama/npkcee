/* `noreturn` says something of a function and of a pointer to one. Of a pointer to such a pointer, and of an array of them, GNU C says nothing with it:
   what comes after the call is still there. Clang takes it for what's called, so GCC alone says what's right. */
#include <setjmp.h>
#include <stdio.h>

typedef void (*proc)(int) __attribute__((noreturn));
static int seen;
static jmp_buf out;
static void comes_back(int a) { seen += a; }
static __attribute__((noreturn)) void leaves(int a) { seen += a; longjmp(out, 1); }

static void (*many[2])(int) __attribute__((noreturn)) = { comes_back, comes_back };
struct ways { void (**where)(int) __attribute__((noreturn)); proc gone[2]; proc *first; };

__attribute__((noinline)) static void by_pointer(void (**p)(int) __attribute__((noreturn)), int n) { p[n](1); seen += 10; }
__attribute__((noinline)) static void by_member(struct ways *w) { w->where[1](2); seen += 100; }
__attribute__((noinline)) static void by_array(int n) { many[n](3); seen += 1000; }
__attribute__((noinline)) static void by_cast(proc p) { ((void (*)(int))p)(4); seen += 10000; }

__attribute__((noinline, noreturn)) static void never(struct ways *w, void *p, int how)
{
    if (how == 0) w->gone[1](1);
    else if (how == 1) w->first[1](2);
    else if (how == 2) ((proc)p)(3);
    else if (how == 3) ((proc *)p)[1](4);
    else (how == 4 ? (proc)p : w->gone[0])(5);
}

int main(void)
{
    struct ways w = { many, { leaves, leaves }, w.gone };
    by_pointer(many, 1);
    by_member(&w);
    by_array(0);
    by_cast(comes_back);
    printf("%d\n", seen);
    for (volatile int how = 0; how < 6; how++) {
        seen = 0;
        if (!setjmp(out)) never(&w, how == 3 ? (void *)w.gone : (void *)leaves, how);
        printf("%d %d\n", how, seen);
    }
    return 0;
}
