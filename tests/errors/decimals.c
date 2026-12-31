/* npkcee: -std=gnu23 */
// Decimal floating point: what doesn't go together.
_Decimal64 d = 1.5dd; double b; _Complex double z; int i;
_Complex _Decimal64 c; //~ error SYN-011
unsigned _Decimal32 u; //~ error SYN-011
double f(_Bool q) {
  d = d + b; //~ error TYP-395
  d = d * 2.5; //~ error TYP-395
  d = d + z; //~ error TYP-395
  d = d % 2; //~ error TYP-020
  d = d << 1; //~ error TYP-020
  d = ~d; //~ error TYP-014
  d++; d = -d; d = !d;
  if (d < b) return 1;  //~ error TYP-395
  if (d == z) return 2; if (d && b) return 3; //~ error TYP-395
  b = q ? d : b; //~ error TYP-395
  b = d; d = b; i = d;
  d += b; //~ error TYP-395
  d += 1; int a[(int) 1.5dd];
  int *p = d; //~ error TYP-002
  p = (int *) d; //~ error TYP-031
  d = (_Decimal64) p; //~ error TYP-031
  switch (d) { } //~ error TYP-133
  _Decimal32 bad = 1.5dF; //~ error LEX-040
  return __builtin_isgreater(d, b) + //~ error TYP-395
    a[d]; //~ error TYP-020
}
typedef _Decimal64 v __attribute__((vector_size(16))); //~ error TYP-168
_Decimal128 g(_Decimal32 x) { return x; } int h(int, ...); void k(void) { h(1, 1.5df, d); g(1.5); }
struct { _Decimal64 x : 3; } s; enum { E = (int) 2.5dd }; _Static_assert(1.5dd > 1.4dd, ""); int arr[1.5dd > 1.4dd ? 1 : -1]; //~ error TYP-063 warning TYP-427
