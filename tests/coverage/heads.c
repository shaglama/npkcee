// Heads of functions in all styles, and one that nobody calls: see tests/coverage.py.
#include <stdio.h>
static int f(int x)
{
  return x;
}
static void
g(int x)
{
  if (x)
    puts("g");
}
static void h(void)
{
}
inline int only(void)
{ return 2; }
int
main(void)
{
  int a[3];
  a[0] = f(1);
  g(a[0]); g(0);
  h();
}
