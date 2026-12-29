/* npkcee: -w */
// __builtin_object_size, which the library's checks go by: what's left of a variable, and of a member.
#include <stdio.h>
struct S { int i; char a[4]; int b; char t[1]; } s, *p, arr[3];
struct F { int i; char c[]; } f = { 1, "01234" };
struct N { int n; struct { char c[3]; char d[2]; } in[2]; char e[2]; } nested, *q = &nested;
struct D { int k; struct { char m[3][3]; } r; struct { int j; union { char m[3][3]; char t[1]; } u; } s; } *deep;
struct E { int k; struct { char m[3][3]; } r; } *ends;
struct U { int k; union { char m[3][3]; char t[1]; } u; } *either;
struct T { int k; struct { int j; char t[1]; } r; } *open;
struct W { int k; struct { int j, n[2]; } r; } *words;
char buf[10], v[3][5], cube[2][3][4], big[40];
extern char etext[];
static __inline__ __attribute__((always_inline)) unsigned long room(char *q) { return __builtin_object_size(q, 0); }
// As glibc writes them. The call says how large the member is.
extern __inline__ __attribute__((always_inline, gnu_inline)) unsigned long part(char *q) { return __builtin_object_size(q, 1); }
// After an asm that changes it, that's no longer true. After one that changes something else it is.
extern __inline__ __attribute__((always_inline, gnu_inline)) unsigned long changed(char *q) { __asm__("" : "+r"(q)); return __builtin_object_size(q, 1); }
extern __inline__ __attribute__((always_inline, gnu_inline)) unsigned long unchanged(char *q, int k) { __asm__("" : "+r"(k)); return __builtin_object_size(q, 1) + k; }
#define OWN(name, by, ...) static __attribute__((noinline, alloc_size by)) void *name(__VA_ARGS__) { void *p = buf; __asm__("" : "+r"(p)); return p; }
OWN(own, (2, 1), int n, int size)
// A struct before the size can be two of LLVM's parameters. A number of 128 bits is two of them itself, and nothing goes by that.
struct Two { long a, b; } two; struct More { long a, b, c; } more;
OWN(behind, (2), struct Two t, int n) OWN(over, (2), struct More t, int n) OWN(mixed, (3), double d, struct Two t, unsigned char n) OWN(after, (2), __int128 k, int n) OWN(wide, (1), __int128 n) OWN(times, (1, 2), __int128 n, int size)
#define B(x, m) (long)__builtin_object_size(x, m)
#define D(x) __builtin_dynamic_object_size(x, 0)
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
    // It's the same place as a pointer to anything else.
    P((void *)&v[1][2]); P((void *)&v[1][0]); P((const void *)&cube[1][2][0]); P((struct S *)&cube[0][1][0]); P((void *)v[1]); P((void *)*v);
    P(&v[0][2]); P(&cube[1][0][1]); P(&cube[0][0][1]); P(cube[0][1]); P(&cube[0][1]); P(etext);
    static long most = __builtin_object_size((char *)q, 0), none = __builtin_object_size((char *)q, 2);          // it has to be known now, and it isn't
    printf("%ld %ld\n", most, none);
    int k = known > 1; __asm__("" : "+r"(k));
    char rows[3][k + 4]; P(&rows[1][2]); P(rows[1]);
    P(q->in[1].c); P(&q->in[1].c[1]); P(q->in[k].d); P(&q->in[k]); P(q->e); P(&nested.in[1].d[1]);
    // At the very end there can be more of an array than it says, and of an array in an array only if it's the last one, or if there's one struct around it.
    P(deep->r.m[2]); P(deep->s.u.m[0]); P(deep->s.u.m[2]); P(deep->s.u.t); P(ends->r.m[0]); P(ends->r.m[2]); P(either->u.m[0]); P(either->u.m[2]); P(open->r.t);
    P((char *)&words->r.n[0]); P((char *)words->r.n);
    P((char *)(long)(short)(long)buf);          // it could be anywhere
    P(buf + 12); P(buf - 2); P(s.a + 5);        // and nothing's left outside
    // What comes before a member isn't in it, and there's as much room as the member has.
    P((char *)&s.b - 2); P((char *)&p->b - 2);
    // A struct that's laid over something else: what's known is the end of that.
    P(((struct S *)big)->a); P(((struct S *)&big[4])->t); P(((struct S *)&big[k])->a); P(((struct S *)&big[k])->t); P(((struct S *)&nested)->a); P(&((struct S *)q->e)->b); P((k, s.a)); P(({ q->in[k].c; }));
    // LLVM knows more once it has put the function in, if it's asked to.
    unsigned long n = room(buf + 3);
    printf("%d %ld\n", FOUND(n, 7), known);
    n = part(s.a + 1); printf("%d\n", FOUND(n, 3));
    printf("%d %d\n", changed(s.a + 1) == -1UL, FOUND(unchanged(s.a + 1, 0), 3));
    char *o = own(k + 2, 3), *a = behind(two, k + 5), *b = over(more, k + 6), *c = mixed(1, two, k + 7), *d = after(k + 1, k + 8), *e = wide(k + 9), *g = times(k + 9, 2);
    printf("%d %d %d %d %d %d %d\n", FOUND(D(o + 1), 8), FOUND(D(a), 6), FOUND(D(b), 7), FOUND(D(c), 8), FOUND(D(d), 9), D(e) == -1UL, D(g) == -1UL);
    int calls = 0;
    printf("%ld %d\n", B(&buf[calls++], 0), calls);         // never worked out
}
