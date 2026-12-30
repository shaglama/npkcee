/* npkcee: -std=gnu17 */
// After a mistake npkcee goes on in the same block, with what was declared before it, so that one mistake gives one message.
#include <stdint.h>
struct point { int length, width; struct { int inner; }; };
uint32 global; //~ error SYN-015
extern int f(int);
int one(void) {
  struct point p = { .lenght = 1 }; //~ error TYP-030
  p.width = 2;
  p.iner = 3; //~ error TYP-030
  unit32_t y = 4; //~ error SYN-015
  size_tt *q; //~ error SYN-015
  y = y + 1; q = 0;
  int v[] = { 1, 2, zork }; //~ error TYP-101
  v[0] = 1;
  int w[] = { [ = 1 }; //~ error SYN-032
  w[0] = f(1);
  for (int i = 0; i < y i++) { y++; } //~ error SYN-001
  if (y { y++; } //~ error SYN-001
  y = y +; //~ error SYN-032
  f(y, 2; //~ error SYN-001
  while (y) { int z = ; f(z); } //~ error SYN-032
  y = p.length + v[1] + w[0];
  return y
} //~ error SYN-001
int two(int a) { return a }  //~ error SYN-001
int three(void) { return two(1) + one(); }
struct s { int a int b; int c; }; //~ error SYN-001
int four(struct s *p) { return p->a + p->c + two(1, 2); } //~ error TYP-108
bool five(void) { return 1; } //~ error SYN-015
