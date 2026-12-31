/* Arrays whose length is what a const variable starts with, where only a constant will do. Clang takes these, and GCC doesn't. */
#include <stdio.h>
static const int n = 3;
const long two = 2;
static const int sizes[2] = { 4, 5 };
static int a[n] = { 1, 2, 3 };
int b[n + 1][two];
struct { int x[n]; char c[sizes[1]]; } s = { { 4, 5, 6 }, "word" };
typedef short row[n];
row r[two] = { { 1, 2, 3 }, { 4, 5, 6 } };
extern char later[n];
char later[3] = "ab";
int (*pointer)[n] = &a;
int whole = sizeof(int [n]) + sizeof(int [2][n]);

static int inside(int i) {
    const int k = 4;
    static int lasting[k];
    int with[k] = { i, i + 1 }, more[two][k] = { { 1 }, { [3] = 9 } };
    int empty[k] = { };
    extern int b[4][k / 2];
    lasting[1] += i;
    b[3][1] = lasting[1];
    return with[0] * 1000 + with[1] * 100 + with[3] + more[1][3] * 10 + empty[2] + (int) sizeof with;
}

int main(void) {
    printf("%zu %zu %zu %zu %zu %d\n", sizeof a, sizeof b, sizeof s, sizeof r, sizeof *pointer, whole);
    printf("%d %d %s %d %s %d\n", a[2], s.x[2], s.c, r[1][2], later, (*pointer)[1]);
    int x = inside(1), y = inside(2);
    printf("%d %d %d\n", x, y, b[3][1]);
}
