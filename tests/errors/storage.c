/* npkcee: -std=gnu17 */
// scalar_storage_order: structs whose numbers have their highest byte first.
#define BIG __attribute__((scalar_storage_order("big-endian")))
void *malloc(unsigned long);
void *memcpy(void *, const void *, unsigned long);
void take(void *), take_ints(int *);
struct BIG S { char c; int i; int a[4], m[2][3]; char t[8]; int *p; float f; _Complex float z; int b : 5; struct { int q; } in; long double wide; _Atomic int once; };
struct __attribute__((scalar_storage_order("middle"))) T { int i; }; //~ error TYP-052
struct __attribute__((scalar_storage_order)) U { int i; }; //~ error SYN-001
int BIG number; //~ warning TYP-052
struct N { int i; };
typedef struct N BIG NB;
union BIG V { int i; struct N n; }; //~ warning TYP-397
union W { NB n; int i; }; //~ warning TYP-397
void addresses(struct S *s) {
  void *v;
  v = &s->c; //~ error TYP-396
  v = &s->i; //~ error TYP-396
  v = &s->f; //~ error TYP-396
  v = &s->z; //~ error TYP-396
  v = &s->b; //~ error TYP-018
  v = &s->a[1]; //~ error TYP-396
  v = &s->m[1][1]; //~ error TYP-396
  v = &s->p;
  v = &s->t;
  v = s->t + 1;
  v = &s->in;
  v = &s->in.q;
  take_ints(s->a); //~ warning TYP-397
  take_ints(s->a + 1); //~ warning TYP-397
  take_ints(s->m[1]); //~ warning TYP-397
  v = (char *)&s->a; //~ warning TYP-397
}
void pointers(struct S *s, struct N *n, NB *b, void *v) {
  *n = *b; //~ error TYP-002
  s = v; //~ warning TYP-397
  v = s; //~ warning TYP-397
  v = (void *)s;
  v = n;
  take(s); //~ warning TYP-397
  take(n);
  s = malloc(sizeof *s);
  s = 0;
  memcpy(s, b, 4);
}
void *back(struct S *s) { return s; } //~ warning TYP-397
struct S known = { .p = &number };
struct BIG L { long n; } unknown = { (long)&number }; //~ error CEV-003
struct S wide = { .wide = 1.5L }; //~ error CEV-003
#pragma GCC diagnostic ignored "-Wscalar-storage-order"
void *quiet(struct S *s) { return s; }
#pragma scalar_storage_order big-endian
struct P { int i; };
#pragma scalar_storage_order little-endian
struct Q { int i; };
#pragma scalar_storage_order default
struct R { int i; };
#pragma scalar_storage_order //~ warning PP-031
#pragma scalar_storage_order other //~ warning PP-031
void orders(struct P *p, struct Q *q, struct R *r) { (void)&p->i; //~ error TYP-396
  (void)&q->i; (void)&r->i; }
