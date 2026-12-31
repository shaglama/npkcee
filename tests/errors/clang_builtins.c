/* npkcee: -std=gnu23 */
// Clang's own functions, given what they aren't for. Clang refuses all of these too.
typedef int V __attribute__((vector_size(16)));
typedef float F __attribute__((vector_size(16)));
struct s { int a; } s; union u; int i, *p; V v; F f; _Atomic int ai; double d; unsigned u;
void f1(void) { v = __builtin_elementwise_ceil(v); } //~ error TYP-450
void f2(void) { f = __builtin_elementwise_add_sat(f, f); } //~ error TYP-450
void f3(void) { __builtin_elementwise_max(v, f); } //~ error TYP-450
void f4(void) { __builtin_elementwise_abs(s); } //~ error TYP-450
void f5(void) { __builtin_elementwise_abs(u); } //~ error TYP-450
void f6(void) { __builtin_reduce_add(i); } //~ error TYP-450
void f7(void) { __builtin_reduce_add(f); } //~ error TYP-450
void f8(void) { __builtin_reduce_maximum(v); } //~ error TYP-450
void f9(void) { __builtin_align_up(i, 3); } //~ error TYP-450
void f10(void) { __builtin_align_up(d, 4); } //~ error TYP-450
void f11(void) { __builtin_is_aligned(p, d); } //~ error TYP-450
void f12(void) { __builtin_is_aligned(p, 0); } //~ error TYP-450
void f13(void) { __builtin_bit_cast(long, i); } //~ error TYP-450
void f14(void) { __builtin_bit_cast(int[1], i); } //~ error TYP-450
void f15(void) { __c11_atomic_load(&i, 5); } //~ error TYP-450
void f16(void) { __c11_atomic_store(&ai, s, 5); } //~ error TYP-*
void f17(void) { __atomic_fetch_max(&d, 1, 5); } //~ error TYP-165
void f18(void) { __builtin_isfpclass(d, i); } //~ error TYP-337
void f19(void) { __builtin_isfpclass(d, 1024); } //~ error TYP-337
void f20(void) { __builtin_isfpclass(i, 1); } //~ error TYP-450
void f21(void) { __builtin_memcpy_inline(p, p, i); } //~ error TYP-337
void f22(void) { __builtin_dump_struct(p, __builtin_printf); } //~ error TYP-450
void f23(void) { __builtin_dump_struct(&s, i); } //~ error TYP-450
void f24(void) { __builtin_launder(i); } //~ error TYP-450
void f25(void) { __builtin_nontemporal_store(1, i); } //~ error TYP-450
void f26(void) { __builtin_vectorelements(i); } //~ error TYP-450
void f27(void) { __builtin_rotateleft32(1); } //~ error TYP-*
void f28(void) { __builtin_function_start(i); } //~ error TYP-450
