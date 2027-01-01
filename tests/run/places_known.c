// What's known of addresses before the program starts: which of two it is that a variable starts with.
#include <stdio.h>
struct d { int h[4]; int k; };
static struct d first;
static int *held, st, arr[10];
extern int ext;
void fn(int n);
static void sf(int n) { st += n; }
static void **a = (void **)(void *)(((&held) == ((int **)(&held))) ? (&held) : (&held));
static void *b = (((void (*)(int))0) == fn) ? ((void *)sf) : ((void *)fn);
static struct d *c = ((&((struct d *)0)->h) == &first.h) ? 0 : &first;
static void *d = (&first.k == (int *)0) ? 0 : &first;
static void *e = &ext == &st ? &st : &ext;
static void *f = &arr[2] > &arr[1] ? &arr[2] : &arr[1];
static void *g = &arr[2] - &arr[1] == 1 ? &arr[3] : &arr[1];
static long h = (long)&arr[3] - (long)&arr[1];
static long i = (char *)&first.k - (char *)&first;
static void *j = (long)&st ? &st : 0;
static int k = !(long)&st, l = (long)&st && fn, m = !fn || !&ext, n = ((long)&st ? 3 : 4) + 1;
static void *o = (&st == 0) + 1 ? &st : 0;
static struct { void *p; int n; } p = { .p = (sf != fn) ? (void *)fn : (void *)sf, .n = arr + 1 == arr };
int ext = 1;
void fn(int n) { st -= n; }
int main(void)
{
    printf("%d %d %d %d\n", a == (void **)&held, b == (void *)fn, c == &first, d == &first);
    printf("%d %d %d %ld %ld\n", e == &ext, f == arr + 2, g == arr + 3, h, i);
    printf("%d %d %d %d %d\n", j == &st, k, l, m, n);
    printf("%d %d %d\n", o == &st, p.p == (void *)fn, p.n);
}
