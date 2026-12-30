/* npkcee: -std=gnu17 */
// Something _Atomic can't have the other storage order, with GCC either. It's only in the way where somebody uses it.
struct __attribute__((scalar_storage_order("big-endian"))) S { long double wide; _Atomic int once; int i; };
int fine(struct S *s) { return s->i++; }
void once(struct S *s) { s->once = 1; } //~ error TYP-396
