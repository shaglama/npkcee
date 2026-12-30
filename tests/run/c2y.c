/* npkcee: -std=gnu2y */
/* What C23 and C2y add for types and statements: tags that are written out again, declarations in the head of an `if`, loops with names, 0o17. */
#include <stdio.h>

struct point { int x, y; };
struct point { int x, y; };                             // the same once more
enum color { RED, GREEN = 5 };
enum color { RED, GREEN = 5 };
typedef struct list { struct list *next; int n; } list;
struct list { struct list *next; int n; };
union either { int i; float f; };

static struct point swap(struct point p) { return (struct point){ p.y, p.x }; }

#define PAIR(T) struct pair_##T { T first, second; }
static PAIR(int) make(int a, int b) { return (PAIR(int)){ a, b }; }
static int sum(PAIR(int) p) { return p.first + p.second; }

static int answer(void) { return 42; }

static int find(int n, int m, int wanted)
{
    int looked = 0;
rows:
    for (int i = 1; i <= n; i++) {
    columns:
        for (int j = 1; j <= m; j++) {
            looked++;
            if (i * j == wanted) break rows;
            if (i * j > wanted) continue rows;
            switch (j) {
            case 5: break columns;
            case 4: continue;
            default: if (i == 2 && j == 3) continue columns;
            }
            looked += 100;
        }
    }
    return looked;
}

static void leave(int *p) { printf("left %d\n", *p); }

static int states(int x)
{
    int n = 0;
machine:
    switch (x) {
    case 0:
        for (;;) { if (n++ > 3) break machine; }
    case 1: n = 50; break;
    default:
    inner: do { n++; if (n == 3) continue inner; if (n > 5) break machine; } while (n < 100);
    }
    return n;
}

int main(void)
{
    struct point p = { 1, 2 };
    {
        struct point { int x, y; } q = p;               // another type with the same in it
        struct point r = swap(q);
        printf("%d %d %d\n", r.x, r.y, _Generic(&q, typeof(p) *: 1, default: 0));
        union either { float f; int i; } u = { .f = 1 };
        union either *v = &u;
        printf("%g %d\n", v->f, sum(make(3, 4)));
        enum color { GREEN = 5, RED = 0 } c = GREEN;
        extern int same_color(enum color);
        printf("%d\n", same_color(c));
    }
    if (int i = answer()) printf("%d\n", i); else printf("none\n");
    if (int i = answer(); i > 50) printf("many\n");
    else if (int j = i / 2) printf("%d %d\n", i, j);
    else printf("%d\n", i + j);
    if (const char *s = nullptr) printf("%s\n", s); else printf("nothing\n");
    switch (int k = answer() % 5; k + 1) {
    case 3: printf("three, from %d\n", k); break;
    default: printf("other\n");
    }
    switch (int k = 7) { case 7: printf("%d\n", k); }
    for (int i = 0; i < 2; i++) {
        if (int held __attribute__((cleanup(leave))) = i) printf("held\n");
        else printf("zero\n");
    }
    int n = 3;
    if (int a[n] = {}; sizeof a == 12) printf("%d\n", a[2]);
    printf("%d %d %d\n", find(3, 6, 6), find(2, 9, 100), find(4, 4, 7));
    printf("%d %d %d\n", states(0), states(1), states(2));
    int turns = 0;
outer:
    while (1) {
        for (int i = 0; i < 5; i++) {
            int held __attribute__((cleanup(leave))) = 10 + turns;
            if (++turns == 2) continue outer;
            if (turns == 3) break outer;
        }
    }
    static_assert(0o17 == 15 && 0O7'7 == 63 && 0o0 == 0);
#if 0o20 != 16 || __STDC_VERSION__ <= 202311L
#error "wrong"
#endif
    return 0;
}

int same_color(enum color c) { return c == GREEN; }
