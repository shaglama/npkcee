/* Statements of many lines: a debugger stops at each of them, and at the `}` where a function with more than one way out ends. */
#include <stdio.h>
static int calls;
static int does(int a) {
    calls += a;
    return a != 3;
}
static int all(int a, int b) {
    int result = 1;

    if (does(a) == 1
        && does(b) == 1     /* this one fails with 3 */
        && does(a + b) == 1
        && does(b - a) == 1)
        result = 0;

    return result;
}
static const char *which(int n) {
    if (n < 0)
        return "less";
    if (n == 0) {
        return "none";
    }
    return n == 1
        ? "one"
        : does(n)
        ? "more"
        : "three";
}
static int sum(int a, int b,
               int c) {
    return a
        + does(b)
        * does(c)
        - a;
}
static void leaves(int n) {
    if (n) {
        calls++;
        return;
    }
    calls--;
}
struct Point { int x, y, z; };
int main(void) {
    struct Point p = {
        .x = does(1),
        .y = does(2),
        .z = does(4)
    };
    int list[] = {
        does(5),
        does(6)
    };
    int n = all(1, 2)
        + all(1, 3);
    printf("%d %d %d\n",
           sum(p.x,
               does(7),
               p.y),
           list[0]
               + list[1],
           n);
    leaves(1);
    leaves(0);
    do {
        n = n * 2
            + 1;
    } while (n < 5
             || n == 7);
    puts(which(n));
    puts(which(1));
    puts(which(-1));
    for (int i = 0;
         i < 2;
         i++)
        calls += i;
    return calls > 5
        ? 0
        : 1;
}
