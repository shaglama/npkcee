/* npkcee: -Wall */
// Built-in functions that take a number of any width, and others that are strict about what they get.
enum e { A } en; struct s { int n; int d[] __attribute__((counted_by(n))); } *p; _Bool b; char c; signed char sc; unsigned u; struct f { unsigned b : 5; } fi;
void f1(void) { __builtin_clzg(0); __builtin_clzg(b); __builtin_clzg(en); __builtin_clzg(1.5f); __builtin_clzg(c); __builtin_clzg(sc); __builtin_ffsg(u); __builtin_clrsbg(5ul); } //~ error TYP-336 TYP-336 TYP-336 TYP-336 TYP-336 TYP-336 TYP-336 TYP-336
void f2(void) { __builtin_clzg(u, 1L); __builtin_ctzg(u, 1u); __builtin_popcountg(u, 1); __builtin_clzg(); } //~ error TYP-336 TYP-336 TYP-160 TYP-160
void f3(void) { __builtin_stdc_rotate_left(u, 1.5); __builtin_stdc_rotate_left(u, en); __builtin_stdc_rotate_right(u, -1); __builtin_stdc_rotate_left(u); __builtin_stdc_rotate_left(u, b); } //~ error TYP-336 TYP-336 warning TYP-340 error TYP-160
void f4(int n) { __builtin_prefetch(&u, n); __builtin_prefetch(&u, 2); __builtin_prefetch(&u, 1, 4); __builtin_prefetch(&u, 1, 3, 1); __builtin_prefetch(u); } //~ error TYP-337 warning TYP-342 TYP-342 error TYP-160 TYP-005
void f5(void) { __builtin_clear_padding(p); __builtin_clear_padding(u); __builtin_clear_padding((const int *)&u); __builtin_clear_padding(&u); } //~ error TYP-339 TYP-339 TYP-339
void f6(void) { __builtin_counted_by_ref(p->n); __builtin_counted_by_ref(p->d); } //~ error TYP-341 warning TYP-223
void f7(unsigned n) { __builtin_crc32_data8(1, 2, n); __builtin_crc32_data64(1, 2, 3); __builtin_crc8_data8(1, 2, 3); } //~ error TYP-337 TYP-100
void f8(void) { __builtin_assoc_barrier(*p); __builtin_addc(1, 2, 3); __builtin_addcl(1, 2, 3, &u); } //~ error TYP-338 TYP-160 warning TYP-004
_Static_assert(__builtin_classify_type(enum e) == 3 && __builtin_classify_type(en) == 1 && __builtin_classify_type(int[3]) == 14, "");
void f9(void) { u = __builtin_stdc_rotate_left(fi.b, 7); }
int last = ; //~ error SYN-032
