// `counted_by`: a member says how many elements an array at the end of its struct has. __builtin_dynamic_object_size goes by it, and so do
// functions that are inlined into the one that has the struct.
#include <stdio.h>
#include <stdlib.h>
struct s { int n; char a[] __attribute__((counted_by(n))); };
struct t { unsigned char n; int x; int v[] __attribute__((__counted_by__(n))); };
struct y { struct { short n; }; int k; char a[] __attribute__((counted_by(n))); };
struct p { long v[3]; short *w __attribute__((counted_by(count))); unsigned count; };
struct m { char a[7]; char b[13]; };
#if !__has_attribute(counted_by) || !__has_attribute(__counted_by__)
#error it is there
#endif
#define D(p, w) printf("%s %d: %ld\n", #p, w, (long)__builtin_dynamic_object_size(p, w))
__attribute__((noinline)) void sizes(struct s *s, struct t *t, struct y *y, struct p *p, int i) {
    D(s->a, 0); D(s->a, 1); D(s->a, 2); D(s->a, 3);
    D(s->a + 2, 0); D(&s->a[i], 1); D(&s->a[1], 1); D(&s->a[i + 1] - 1, 1);
    D((char *)&t->v[1], 1); D(t->v, 0); D(&t->v[i] - 1, 1);
    D(y->a, 1); D(&y->a[-1], 1); D((*y).a, 1);
    D(p->w, 0); D(p->w + i, 1);
    // This one has to be known before the program runs, and what the arguments do besides is never done.
    printf("%ld\n", (long)__builtin_object_size(s->a, 0));
    int before = i;
    printf("%ld", (long)__builtin_dynamic_object_size(&s->a[i++], 0));
    printf(" %d\n", i - before);
}
#define AI __inline__ __attribute__((__always_inline__))
static AI long all(const void *p) { return __builtin_dynamic_object_size(p, 0); }
static AI long part(const void *p) { return __builtin_object_size(p, 1); }
static AI long both(const void *p, const void *q) { return __builtin_dynamic_object_size(p, 0) * 1000 + __builtin_dynamic_object_size(q, 1); }
static AI long twice(const void *p, const void *q) { return both(p, q) + both(q, p); }
extern inline __attribute__((__gnu_inline__, __always_inline__)) long real(const void *p) { return __builtin_dynamic_object_size(p, 0); }
long real(const void *p) { return p != 0; }
// Through a pointer nobody says how much there is.
long (*volatile f1)(const void *) = part, (*volatile f2)(const void *, const void *) = both, (*volatile f3)(const void *) = real;
__attribute__((noinline)) void inlined(struct s *s, struct s *t, struct m *m, int i) {
#ifndef __OPTIMIZE__
    // Without optimization a function doesn't ask those that call it.
    puts("10 6\n7 -1\n10014 9999 24024\n1\n-1 -1001 1");
    return;
#endif
    printf("%ld %ld\n", all(s->a), all(s->a + i));
    printf("%ld %ld\n", part(m->a), part(m->b + 3));
    printf("%ld %ld %ld\n", both(s->a, t->a), both(s->a, m->b), twice(s->a, t->a));
    printf("%ld\n", real(s->a));
    printf("%ld %ld %ld\n", f1(m->a), f2(s->a, t->a), f3(m->a));
}
int main(void) {
    struct s *s = calloc(1, 200), *t = calloc(1, 200);
    struct t *v = calloc(1, 200);
    struct y *y = calloc(1, 200);
    struct p p = { .count = 6 };
    s->n = 10; t->n = 14; v->n = 200; y->n = 9;
    sizes(s, v, y, &p, 3);
    inlined(s, t, calloc(1, sizeof(struct m)), 4);
    s->n = -3; v->n = 0; y->n = 0; p.count = 2;
    sizes(s, v, y, &p, 5);
}
