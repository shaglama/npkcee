// GNU's structs of variable size, parameters that are told of first, and a variable that is the stack pointer.
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
int f(int n) {
    struct S { char head; short text[n]; double last; int bits : 5, more : 9; char tail[3]; } s, *p = &s, t;
    memset(&s, 0, sizeof s);
    s.head = 1; s.last = 2.5; s.bits = 7; s.more = 200; s.tail[2] = 9;
    for (int i = 0; i < n; i++) s.text[i] = i * i;
    t = s; t.text[0] = 50;
    printf("%zu %zu %zu %zu %d %d\n", sizeof s, offsetof(struct S, last), offsetof(struct S, tail), offsetof(struct S, text[2]), (int)_Alignof(struct S), (int)((char *)&p->last - (char *)p));
    printf("%d %g %d %d %d %d %d\n", p->head, p->last, p->bits, p->more, p->tail[2], p->text[n - 1], t.text[0]);
    struct S many[3]; many[1] = t; many[2] = s; p = many; p++;
    printf("%zu %d %d %g %d\n", sizeof many, p->text[0], p[1].text[n - 1], p[1].last, (int)(&many[2] - p));
    union U { int a[n]; char c[n * 3 + 1]; long l; } u; u.l = 77;
    printf("%zu %d\n", sizeof u, u.a[0]);
    struct { struct S in; int after; struct { char x[n]; int y; }; } o; o.in = s; o.after = 5; o.y = 6; o.x[n - 1] = 3;
    printf("%zu %d %g %d %d\n", sizeof o, o.after, o.in.last, o.y, o.x[n - 1]);
    struct __attribute__((packed)) { char c; int v[n]; long z; } q; q.z = 123456789012; q.v[0] = 3;
    printf("%zu %ld %d\n", sizeof q, q.z, q.v[0]);
    struct { int (*row)[n]; int k; } r; int m[4][n]; m[2][n - 1] = 42; r.row = m; r.k = 1;
    printf("%zu %d\n", sizeof r, r.row[2][n - 1]);
    struct E { char a[n]; int b; } e = {}; printf("%d %d\n", e.a[n - 1], e.b);
    return 0;
}
int g(int n) {
    struct S { int a; int b[n]; };
    struct S twice(struct S x) { for (int i = 0; i < n; i++) x.b[i] *= 2; x.a++; return x; }
    int total(struct S x, int k) { int r = x.a * k; for (int i = 0; i < n; i++) r += x.b[i]; x.a = 0; return r; }
    struct S v; v.a = 3; for (int i = 0; i < n; i++) v.b[i] = i + 1;
    v = twice(v); struct S w; w = twice(v); w = twice(w);
    int (*tp)(struct S, int) = total;
    return total(v, 2) * 1000 + tp(w, 3);
}
int h(int n, struct T { char a[n]; } *b) { return sizeof *b; }
// GNU's parameter that's told of before it's declared
int row(int n; int a[2][n], int n) { return a[1][n - 1] + (int)(sizeof a[0]); }
register unsigned long sp asm("rsp");
__attribute__((noinline)) unsigned long where(void) { return sp; }
int main(void) {
    int two[2][3] = { { 1, 2, 3 }, { 4, 5, 6 } };
    unsigned long far = (unsigned long)__builtin_frame_address(0) - where();
    printf("%d %d\n", row(two, 3), far < 65536); f(5); f(1); f(16); printf("%d %d %d\n", g(4), g(1), h(9, 0)); }
