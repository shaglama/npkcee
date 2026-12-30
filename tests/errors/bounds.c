/* npkcee: -std=gnu17 -Wall -Wextra -Wlogical-op -Wduplicated-cond */
// Elements that an array doesn't have, conditions that say the same twice, macros that are more than one statement.
int g(int); struct F { int n; char d[1]; } ; struct H { int n; int e[4]; }; struct K { struct H h; int z; };
int f(int i, struct F *f, struct H *h, struct K *k) { int a[4]; int b[2][3]; struct H s; a[0] = 1; a[4] = 1; //~ warning TYP-320
 a[-1] = 2; //~ warning TYP-320
 i = a[5]; //~ warning TYP-320
 b[2][0] = 1; //~ warning TYP-320
 b[0][3] = 1; //~ warning TYP-320
 i += b[1][2] + b[i][3]; //~ warning TYP-320
 f->d[5] = 1; 
 h->e[4] = 1; 
 s.e[4] = 1; //~ warning TYP-320
 k->h.e[4] = 1;
 if (0) a[9] = 1;
 int *p = &a[4];
 a[4]++; //~ warning TYP-320
 return *p + s.e[1] + sizeof(a[9]) + a[g(1)]; } //~ warning TYP-320
int l1(int x) { return x && 4; } //~ warning TYP-322
int l2(int x) { return x || 2; } int l3(int x) { return x == 1 && x == 1; } int l4(int x) { return x == 1 && x == 2; } int l5(int x) { return x != 1 || x != 2; } //~ warning TYP-322 TYP-322 TYP-322 TYP-322
int d1(int x) { if (x == 1) return 1; else if (x == 2) return 2;
 else if (x == 1) return 3; return 0; } //~ warning TYP-323 TYP-236
_Bool bo(_Bool b, int i) { return ~b + ~(i == 1); } //~ warning TYP-321 TYP-321
#define TWO(x) g(x); g(x)
#define ONE(x) do { g(x); g(x); } while (0)
void ms(int x) { if (x)
  TWO(x); //~ warning TYP-324
  if (x) ONE(x); else TWO(x); } //~ warning TYP-324
int last = ; //~ error SYN-032
