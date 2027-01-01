// Where `ms_abi` stands says which function is called as Windows' are: what's told of no function does nothing.
#include <stdio.h>
#define MS __attribute__((ms_abi))
typedef void *FP(int);
typedef int F(int);
static int sum;
static MS int ms(int n) { sum += n; return n; }
static int sysv(int n) { sum += 100 * n; return n; }
static MS void *ms_p(int n) { sum += n; return &sum; }
static MS int (*give_ms(int n))(int) { sum += n; return sysv; }             // it's called so itself
static int (* MS give(int n))(int) { sum += 100 * n; return ms; }           // what it gives is
static int (MS *give_too(int n))(int) { sum += 100 * n; return ms; }
struct ops { int (MS **far)(int); void *(MS *near)(int); int (*(MS *both)(int))(int); };
static int through(int (MS *one)(int), int (MS **two)(int), void * MS three(int), F MS *four) { return one(1) + (*two)(2) + (three(3) != 0) + four(4); }
int main(void)
{
    static int (MS *table[2])(int) = { ms, ms };
    int (MS *one)(int) = ms, (MS **two)(int) = &one, (MS ***three)(int) = &two;
    int (* MS after[2])(int) = { ms, ms };
    void * MS (*p)(int) = ms_p;
    void *(MS *q)(int) = ms_p, *(MS **r)(int) = &q;
    F MS *by_name = ms;
    int (*usual)(int) = sysv;
#pragma GCC diagnostic ignored "-Wattributes"
    MS int (**nothing)(int) = &usual;                   // it's neither a function nor does it point at one
    int (*list[1])(int) MS = { sysv };
    printf("%d %d %d\n", table[1](1), one(2), (*two)(3));
    printf("%d %d\n", (**three)(4), after[1](5));
    printf("%d %d %d\n", p(6) != 0, q(7) != 0, (*r)(8) != 0);
    printf("%d %d %d\n", by_name(9), (*nothing)(1), list[0](2));
    printf("%d %d %d\n", give_ms(1)(2), give(3)(4), give_too(5)(6));
    struct ops o = { two, ms_p, give_ms };
    printf("%d %d %d\n", (*o.far)(1), o.near(2) != 0, o.both(3)(4));
    printf("%d\n", through(ms, two, ms_p, ms));
    printf("%d %d\n", ((int (MS *)(int))one)(1), (*(int (MS **)(int))two)(2));
    printf("%d\n", sum);
}
