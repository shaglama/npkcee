// A statement expression's value is taken before the variables in it are cleaned up, also when it's a struct.
#include <stdio.h>
static void wipe(int *p) { printf("wipe %d\n", *p); *p = 0; }
struct r { int a[6]; };
static void wiper(struct r *p) { printf("wiper %d\n", p->a[2]); p->a[2] = 0; }
int main(void) {
  int v = ({ __attribute__((cleanup(wipe))) int x = 5; x; });
  printf("%d\n", v);
  struct r w = ({ __attribute__((cleanup(wiper))) struct r y = { { 1, 2, 3 } }; y; });
  printf("%d\n", w.a[2]);
  printf("%d\n", ({ __attribute__((cleanup(wiper))) struct r y = { { 1, 2, 4 } }; y; }).a[2]);
  int n = 3;
  printf("%d\n", ({ int z[n]; z[2] = n; z[2] + 1; }));
}
