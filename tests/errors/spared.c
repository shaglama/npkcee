/* npkcee: -std=gnu17 -Wall -Wextra */
// Where GCC has something to say of an address that's never null, or of a number that doesn't fit, and where not: the Linux kernel is full of these.
struct drm { int *dev; }; struct p { int a; struct drm drm; int arr[3]; } g, garr[3];
void w16(unsigned short); void w8(unsigned char);
int *addresses(struct p *q, int i) {
  int *r = 0, n = 0;
  r = (&q->drm) ? (&q->drm)->dev : 0; //~ warning TYP-218
  r = &q->drm ? r : 0; //~ warning TYP-218
  if (&q->drm) n++; //~ warning TYP-218
  if (&g) n++; //~ warning TYP-218
  if (&g.drm) n++; //~ warning TYP-218
  if (&garr[i]) n++; //~ warning TYP-218
  if (&garr[1]) n++; //~ warning TYP-218
  if (&q[1]) n++; //~ warning TYP-218
  if (&q->arr[i]) n++; //~ warning TYP-218
  if (q->arr) n++; //~ warning TYP-218
  if (g.arr) n++; //~ warning TYP-218
  if (&q->a) n++; //~ warning TYP-218
  if (!&q->drm) n++; //~ warning TYP-218
  if (&q->drm && n) n++; //~ warning TYP-218
  if (&q->drm == 0) n++; //~ warning TYP-218
  if (0 != &q->drm) n++; //~ warning TYP-218
  if (&g.drm == 0) n++; //~ warning TYP-218
  if (&*q) n++;
  if (&i) n++; //~ warning TYP-218
  while (&q->a) n++; //~ warning TYP-218
  w16(~0U); w16(0xffffffff); w16(~0); w16(0xffffffffu + 0); w16((unsigned) -1); //~ warning TYP-225 TYP-225 TYP-225 TYP-225
  w8(~0U); unsigned short us = ~0U; us = ~0u; us = ~5u; us = 0xfffffffe; //~ warning TYP-225 TYP-225 TYP-225 TYP-225 TYP-225 TYP-230
  w16(~(1u << 3)); w16(~0ul); w16(70000); w16(~70000); //~ warning TYP-225 TYP-225 TYP-225 TYP-225
  return r;
}
void h(int *);
#define dbg(d) h((d) ? (d)->dev : 0)
#define TEST(d) if (d) h(0)
#define TESTEQ(d) if ((d) == 0) h(0)
#define ADDR(q) (&(q)->drm)
#define NOT(q) if (!(q)) h(0)
void in_macros(struct p *q, struct p *r) {
  dbg(&q->drm);
  TEST(&q->drm);
  TESTEQ(&q->drm);
  if (ADDR(q)) h(0);
  NOT(&q->drm);
  TEST(&g); //~ warning TYP-218
  if (ADDR(q) == 0) h(0); //~ warning TYP-218
  TEST(in_macros); //~ warning TYP-218
  TESTEQ(in_macros);
  TEST(r + 1);
}
void in_macros_too(struct p *q, struct p *r, int i, char *s) {
  TEST(&g.drm);
  TEST(q + i);
  if (s + i) h(0); //~ warning TYP-218
  if (s++) h(0);
  if (++s) h(0);
  if (s += 1) h(0);
  while (s - 1) s--; //~ warning TYP-218
  for (; q + 1; ) q++; //~ warning TYP-218
  h(s + 1 ? 0 : 0); //~ error TYP-005 warning TYP-218
  if (!(q + 1)) h(0); //~ warning TYP-218
  if (q + 1 && i) h(0); //~ warning TYP-218
  if ((char *) q + 1) h(0); //~ warning TYP-218
  if (*&q + 0) h(0);
  if ("abc") h(0);
  if ("abc" + i) h(0); //~ warning TYP-218
  if (!(&q->drm)) h(0); //~ warning TYP-218
}
// A side of a condition that doesn't fit is often meant so.
unsigned short f1(int c, unsigned u) { return c ? u & 0xffff : ~0; } //~ warning TYP-226
unsigned char f2(int c, unsigned u) { return c ? u & 0xff : ~0; } //~ warning TYP-226
int f3(int c) { return c ? 1 : 4294967297L; }
unsigned short f4(int c) { return c ? 1 : 70000; }
unsigned short f5(int c) { return c ? 1u : ~0u; }
unsigned short f6(int c) { return c ? 1u : 70000u; }
int f7(int c, unsigned long u) { return c ? -14 : u; } //~ warning TYP-226
signed char f8(int c) { return c ? 1 : 300; }
unsigned short f9(int c, unsigned u) { return c ? u : 70000; }
unsigned short g1(int c, unsigned u) { return c ? u : -70000; } //~ warning TYP-226
void i(int c, unsigned u) { w16(c ? u : ~0); w16(c ? u : 70000); unsigned short x = c ? u : ~0; x = c ? u : 70000; x = c ? 1 : 2 ? 70000 : 1; (void) x; } //~ warning TYP-226 TYP-226
unsigned short g2(int c) { return c ? 1 : ~0u; }
unsigned short g3(int c, unsigned long u) { return c ? u : ~0; } //~ warning TYP-226
unsigned short g4(int c, unsigned long u) { return c ? u : 70000; }
unsigned char g5(int c, unsigned long u) { return c ? u : -300; } //~ warning TYP-226
int g6(int c, unsigned long u) { return c ? u : 0x1ffffffff; }
int g8(int c, long long u) { return c ? u : 0x1ffffffffll; }
struct bits { unsigned b : 3; signed d : 3; } s; void g9(int c, unsigned u) { s.b = c ? u : 9; s.b = c ? 1 : 9; s.b = c ? u : -9; s.d = c ? 1 : 9; } //~ warning TYP-226
// The same bits, once with a sign and once without.
#define EN (1 << 31)
#define MASK (0xf << 24)
#define PWM (1 << 24)
unsigned rd(int); int ri(int); unsigned char rc(void); long rl(void);
int masks(void) {
  int n = 0;
  n += (rd(1) & (EN | MASK)) == (EN | PWM); //~ warning TYP-216
  n += (rd(1) & EN) == EN; //~ warning TYP-216
  n += (ri(1) & (EN | MASK)) == (EN | PWM);
  n += (rl() & (EN | MASK)) == (EN | PWM);
  n += (rd(1) & MASK) == (EN | PWM); //~ warning TYP-228 TYP-216
  n += (ri(1) & 0xff) == -1; //~ warning TYP-228
  n += (rd(1) & -16) == -32; //~ warning TYP-216
  n += (rd(1) | 1) == 2; //~ warning TYP-228
  n += (rd(1) | EN) == PWM; //~ warning TYP-228
  n += (rc() & 0xf0) == 0x1f0; //~ warning TYP-228
  n += (rd(1) & 0xf0u) != 0x1f; //~ warning TYP-228
  n += (rl() & 0xffffffff) == -1; //~ warning TYP-228
  return n;
}
// An assignment with a cast around it is there for what it does.
extern char heap_end[]; char *heap; void *place; long wide;
void casts(int i, int k) {
  (void *) (heap = heap_end);
  (long) (i = 3);
  (long) ++i;
  (unsigned) (k ? (i = 1) : (i = 2));
  ((struct s *) (place = heap));
  (_Bool) (i = 3); //~ warning TYP-224
  (char) i++; //~ warning TYP-224
  (i = 3) == 3; //~ warning TYP-224
  (void *) heap; //~ warning TYP-223
  (char) (wide = 3);
}
