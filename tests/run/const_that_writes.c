// A function with the attribute `const` or `pure` that writes something all the same. GCC takes two calls for one then, but a call that's needed does all that its
// body does, whatever is known of the result. glibc's tests of <tgmath.h> rest on that.
#include <stdio.h>

static const char *volatile who = "nobody";
static int calls;
extern float flat(float) __attribute__((const, nothrow, leaf));
extern int sized(const int *) __attribute__((pure));
volatile float v = 3;
volatile int w = 4;

static void first(void) { v = flat(v); }
static void second(void) { int k = w; w = sized(&k); }

float flat(float x) { calls++; who = "flat"; return 0; }
int sized(const int *p) { calls += 10; who = "sized"; return 7; }

int main(void)
{
    first();
    printf("%s %d %g\n", who, calls, v);
    second();
    printf("%s %d %d\n", who, calls, w);
    return 0;
}
