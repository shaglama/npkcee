/* npkcee: -std=gnu23 */
#pragma GCC diagnostic ignored "-Wscalar-storage-order"
/* Structs whose numbers have their highest byte first, whoever says so: the attribute, the #pragma or a typedef. */
#include <stdio.h>
#include <string.h>
#define BIG __attribute__((scalar_storage_order("big-endian")))
static void say(const char *n, const void *p, int size) { const unsigned char *c = p; printf("%s ", n); for (int i = 0; i < size; i++) printf("%02x", c[i]); puts(""); }

/* A header as it comes over a network. */
struct BIG __attribute__((packed)) packet {
  unsigned version : 4, length : 4;
  unsigned char service;
  unsigned short total;
  unsigned offset : 13;
  unsigned flags : 3;
  unsigned from, to;
  double weight;
};
struct BIG wide { int i; _BitInt(200) w; _Float16 h; unsigned _BitInt(70) u; struct { short s; int t : 7; } in; union { int q; char c[4]; }; };
constexpr struct wide c = { 5, 12345678901234567890123456789012wb, 1.5f16, 99uwb, { 3, -5 }, { 9 } };
static_assert(c.i == 5 && c.w == 12345678901234567890123456789012wb && c.h == 1.5 && c.u == 99 && c.in.t == -5 && c.q == 9);
struct wide before = { 5, 12345678901234567890123456789012wb, 1.5f16, 99uwb, { 3, -5 }, { 9 } };
struct BIG small { char c; int x : 5; unsigned y : 13; long z; };
struct inside { struct small s; int i; };
typedef struct inside turned BIG;
struct BIG text { __WCHAR_TYPE__ t[4]; } hello = { L"abc" };
#pragma scalar_storage_order big-endian
volatile struct { int a; int b : 3; } looked_at = { 1, 2 };
#pragma scalar_storage_order default
struct plain { int a; } plain = { 1 };

void varying(int n) {
  struct BIG { int a[n]; int b; short c; unsigned d : 9, e : 14; } v;
  memset(&v, 0, sizeof v);
  for (int i = 0; i < n; i++) v.a[i] = i + 1;
  v.b = 0x1234; v.c = 7; v.d = 257; v.e = 9999;
  v.b++; v.e += 3;
  say("varying", &v, sizeof v);
  printf("%d %d %d %d %d\n", v.a[n - 1], v.b, v.c, v.d, v.e);
}
struct small through(struct small p) { p.x++; return p; }
int sum(int n, ...) { __builtin_va_list a; __builtin_va_start(a, n); struct small p = __builtin_va_arg(a, struct small); __builtin_va_end(a); return p.x + p.y + p.z; }

int main(void) {
  struct packet p = { 4, 5, 0, 60, 0, 2, 0x7f000001, 0xc0a80001, 1.5 };
  say("packet", &p, sizeof p);
  p.total -= 20; p.offset = 0x1234; p.to++; p.weight /= 4;
  say("packet", &p, sizeof p);
  printf("%d %x %x %g\n", p.total, p.offset, p.to, p.weight);
  struct wide a = { 5, 12345678901234567890123456789012wb, 1.5f16, 99uwb, { 3, -5 }, { 9 } };
  printf("%d %d\n", memcmp(&c, &before, sizeof c), memcmp(&c, &a, sizeof c));
  a.w *= 3; a.h *= 2; a.u += 1;
  say("wide", &a, sizeof a);
  printf("%d %d %d %d\n", (int)a.w, (int)a.h, (int)a.u, a.q);
  varying(3);
  struct small s;
  memset(&s, 255, sizeof s); __builtin_clear_padding(&s);
  say("small", &s, sizeof s);
  printf("%ld %d\n", through((struct small){ 1, 2, 3, 4 }).z + through((struct small){ 1, 2, 3, 4 }).x, sum(1, (struct small){ 1, 2, 3, 4 }));
  turned t = { { 1, 2, 3, 4 }, 5 };
  t.i++;
  say("turned", &t, sizeof t);
  struct text now = { L"abc" };
  say("text", &now, sizeof now);
  printf("%d %c%c%c\n", memcmp(&now, &hello, sizeof now), (int)now.t[0], (int)now.t[1], (int)2[now.t]);
  looked_at.a++; looked_at.b--;
  printf("%d %d\n", looked_at.a, looked_at.b);
  say("plain", &plain, sizeof plain);
  typeof(a.i) y = 3;
  auto z = a.i;
  int *q = &y;
  *q += *&z;
  printf("%d %d %d\n", *q, _Generic(a.i, int: 1), ((struct BIG { int a[3]; }){ { 1, 2, 3 } }).a[1]);
}
