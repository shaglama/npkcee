// Every way that C has from one place to another, for the counts of --coverage: see tests/coverage.py.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
struct node { struct node *next; int v; };
static jmp_buf env;
static int sum(struct node *n) {
  int s = 0;
  while (n) {
    s += n->v;
    n = n->next;
  }
  return s;
}
static int classify(int x) {
  switch (x) {
  case 0:
  case 1:
    return 10;
  case 2:
    x += 5;
    /* fall through */
  case 3:
    x++;
    break;
  case 10 ... 200:
    x = -1;
    break;
  default:
    if (x < 0)
      return -2;
    x = 0;
  }
  return x;
}
static void unused(void) {
  puts("never");
}
inline static int small(int a) { return a ? a * 2 : 0; }
static int find(const char *s, char c) {
  for (int i = 0; s[i]; i++)
    if (s[i] == c)
      return i;
  return -1;
}
static int table(int n) {
  static void *to[] = { &&a, &&b, &&c };
  int r = 0;
again:
  goto *to[n % 3];
a:
  r += 1;
  if (n-- > 0) goto again;
  return r;
b:
  r += 10;
  n--;
  goto again;
c:
  r += 100;
  n -= 2;
  goto again;
}
static void jumper(int n) {
  if (n > 2)
    longjmp(env, n);
  printf("no jump %d\n", n);
}
static int logic(int a, int b, int c) {
  int r = a && b || c;
  if (a > 1 && (b || c))
    r += 2;
  else if (!c)
    r += 4;
  do {
    r++;
    if (r > 6)
      continue;
    if (r == 100)
      break;
  } while (r < 9);
  return r;
}
int main(int argc, char **argv) {
  struct node a = { 0, 3 }, b = { &a, 4 };
  int total = sum(&b);
  for (int i = -1; i < 14; i++)
    total += classify(i);
  if (total == 12345)
    unused();
  total += small(0) + small(3);
  total += find("hello", 'l') + find("hello", 'z');
  total += table(7);
  total += logic(1, 0, 0) + logic(2, 0, 1) + logic(3, 1, 1);
  if (setjmp(env) == 0) {
    jumper(1);
    jumper(3);
    puts("not here");
  } else
    puts("back");
  printf("%d\n", total);
  if (total)
    exit(0);
  return 1;
}
