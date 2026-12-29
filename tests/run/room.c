/* npkcee: -w */
// __builtin_object_size, which the library's checks go by: what's left of a variable, and of a member.
#include <stdio.h>
struct S { int i; char a[4]; int b; char t[1]; } s, *p, arr[3];
struct F { int i; char c[]; } f = { 1, "01234" };
struct N { int n; struct { char c[3]; char d[2]; } in[2]; char e[2]; } nested, *q = &nested;
char buf[10], v[3][5], big[40];
static __inline__ __attribute__((always_inline)) unsigned long room(char *q) { return __builtin_object_size(q, 0); }
// As glibc writes them. The call says how large the member is.
extern __inline__ __attribute__((always_inline, gnu_inline)) unsigned long part(char *q) { return __builtin_object_size(q, 1); }
static __attribute__((noinline, alloc_size(2, 1))) void *own(int n, int size) { void *p = buf; __asm__("" : "+r"(p)); return p; }
#define B(x, m) (long)__builtin_object_size(x, m)
#ifdef __OPTIMIZE__
#define FOUND(n, wanted) ((n) == (wanted))
#else
#define FOUND(n, wanted) ((n) == -1UL)
#endif
#define P(x) printf("%s %ld %ld %ld %ld\n", #x, B(x, 0), B(x, 1), B(x, 2), B(x, 3))
int main(void)
{
    static long known = __builtin_object_size(buf, 0);
    p = &s;
    P(s.a); P(&s.a[1]); P(&s.b); P(s.t); P(&s); P(&arr[1].a[2]); P(&arr[1]); P(f.c); P(&f); P(buf + 2); P("abc"); P(&s.a[4]);
    printf("%ld %ld %ld %ld\n", B(p->a, 1), B(&p->b, 1), B(p->t, 1), B(p->t, 0));
    // An array of arrays: up to the end of the row with &v[1][2], and of them all with v[1] + 2.
    P(&v[1][2]); P(v[1] + 2); P(&v[1]);
    int k = known > 1; __asm__("" : "+r"(k));
    P(q->in[1].c); P(&q->in[1].c[1]); P(q->in[k].d); P(&q->in[k]); P(q->e); P(&nested.in[1].d[1]);
    // What comes before a member isn't in it, and there's as much room as the member has.
    P((char *)&s.b - 2); P((char *)&p->b - 2);
    // A struct that's laid over something else: what's known is the end of that.
    P(((struct S *)big)->a); P(((struct S *)&big[4])->t); P(((struct S *)&big[k])->a); P(((struct S *)&big[k])->t); P(((struct S *)&nested)->a); P(&((struct S *)q->e)->b); P((k, s.a)); P(({ q->in[k].c; }));
    // LLVM knows more once it has put the function in, if it's asked to.
    unsigned long n = room(buf + 3);
    printf("%d %ld\n", FOUND(n, 7), known);
    n = part(s.a + 1); printf("%d\n", FOUND(n, 3));
    char *o = own(k + 2, 3); n = __builtin_dynamic_object_size(o + 1, 0); printf("%d\n", FOUND(n, 8));
    int calls = 0;
    printf("%ld %d\n", B(&buf[calls++], 0), calls);         // never worked out
}
