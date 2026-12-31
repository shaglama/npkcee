/* A range of elements gets a value where others were before: each element is as if it had been named alone. */
#include <stdio.h>
#include <string.h>
struct pair { int a, b; };
struct name { char text[7]; short n; const char *more; int *to; };
union one { char c; double d; struct { short x, y; } s; };
int base[9];

struct pair p[] = { [1] = { .a = 5 }, [0 ... 2] = { .b = 4 } };
struct pair q[] = { [0 ... 2] = { .a = 5 }, [1 ... 3] = { .b = 4 }, [2 ... 3].a = 6 };
struct name n[] = { [1] = { .to = base + 5 }, [2].text = "before", [0 ... 2] = { .n = 4, .more = "by" }, [1 ... 2].text = "ab", [2].text[1] = 'c' };
struct name cut[] = { [0 ... 2] = { .text = "abcdef", .text[1] = 'Q', .to = base + 1 } };
struct name kept[] = { [0] = { .text = "abcdef" }, [0 ... 1].text[2] = 'x' };
union one u[] = { [0 ... 3] = { .d = 2.5 }, [1 ... 2].s.y = 7, [2].c = 1, [3].d = -1 };
union one v[] = { [0 ... 2].d = 2.5, [1].c = 1 };
struct { union one in[3]; int k; } w[] = { [0 ... 1].in[0 ... 2] = { .d = 1.5 }, [1].in[1 ... 2].c = 3, [0 ... 1].k = 9, [0 ... 1].in[1] = { .s = { .y = 2 } } };
unsigned char bytes[2][20] = { [0][3] = 5, [0 ... 1] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18 }, [1][3] = 99, [0 ... 1][19] = 7 };
char row[30] = { [2 ... 27] = 'a', 'b', [5] = 'c', 'd', [9 ... 11] = 'e', 'f' };

static void pairs(const char *what, const struct pair *p, int count) {
    printf("%s", what);
    for (int i = 0; i < count; i++) printf(" %d,%d", p[i].a, p[i].b);
    puts("");
}
static void names(const char *what, const struct name *n, int count) {
    printf("%s", what);
    for (int i = 0; i < count; i++) printf(" %s,%d,%s,%d", n[i].text, n[i].n, n[i].more ? n[i].more : "none", n[i].to ? (int) (n[i].to - base) : -1);
    puts("");
}
static void hex(const char *what, const void *p, int count) {
    printf("%s ", what);
    for (int i = 0; i < count; i++) printf("%02x%s", ((const unsigned char *) p)[i], i % 8 == 7 ? " " : "");
    puts("");
}
static int calls;
static int next(void) { return ++calls; }

int main(void) {
    struct pair here[] = { [1] = { .a = 5 }, [0 ... 2] = { .b = 4 }, [2 ... 3] = { next(), 8 } };
    struct name there[] = { [1] = { .to = base + 5 }, [0 ... 2] = { .text = "abcdef", .text[1] = 'Q', .n = 3 } };
    pairs("p", p, 3); pairs("q", q, 4); pairs("here", here, 4);
    names("n", n, 3); names("cut", cut, 3); names("kept", kept, 2); names("there", there, 3);
    hex("u", u, sizeof u); hex("v", v, sizeof v); hex("w", w, sizeof w); hex("bytes", bytes, sizeof bytes);
    printf("%.30s %d\n", row + 2, calls);
}
