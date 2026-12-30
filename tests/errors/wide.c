/* npkcee: -std=gnu23 */
// Whole numbers of more than 64 bits, and what doesn't go with a pointer.
_BitInt(200) a;
_BitInt(100) h;
unsigned _BitInt(300) u;
int f1(void *p) { return (int)p; } //~ warning TYP-335
void *f2(int n) { return (void *)n; } //~ warning TYP-334
short f3(void) { return (short)&a; } //~ warning TYP-335
void *f4(void) { return (void *)-1; }
_Bool f5(void *p) { return (_Bool)p; }
enum e { A } f6(void *p) { return (enum e)p; }
void *f7(void) { return (void *)a; } //~ warning TYP-334
_BitInt(65) f8(void *p) { return (_BitInt(65))p; } //~ warning TYP-335
void f9(int n) { n /= 0; n %= 0; a /= 0; u %= (unsigned _BitInt(512))0; h = h / 0; } //~ warning TYP-010 TYP-010 TYP-010 TYP-010 TYP-010
void f10(int n) { n <<= 32; a <<= 200; a = a >> -1; } //~ warning TYP-011 TYP-011 TYP-011
_BitInt(200) g1 = 0x7fffffffffffffffffffffffffffffffffffffffffffffffffwb / 2wb * 3wb; //~ warning TYP-012
_BitInt(128) g2 = 170141183460469231731687303715884105727wb + 1wb; //~ warning TYP-012
__int128 g3 = ((__int128)1 << 126) * 2; //~ warning TYP-012
_BitInt(200) g4 = 1e70; //~ warning TYP-177
unsigned _BitInt(200) g5 = -1e10L; //~ warning TYP-177
int g6 = (int)0x7fffffffffffffffffffffffffffffffffffffffffffffffffwb;
void f11(void)
{
    switch (a) {
    case 1: case 0x7fffffffffffffffffffffffffffffffffffffffffwb: break;
    case 0 ... 3: break; //~ error TYP-132
    case 0x7fffffffffffffffffffffffffffffffffffffffffwb: break; //~ error TYP-132
    case 9 ... 5: break; //~ warning TYP-131
    case 0x7ffffffffffffffffffffffffffffffffffffffffffffffffffffwb: break; //~ warning TYP-130
    case 1.5: break; //~ error CEV-001
    }
    switch (1) { case 0x7fffffffffffffffffffffffffffffffffffffffffwb: ; } //~ warning TYP-130
}
struct s { _BitInt(200) b : 201; _BitInt(200) c : 200; _BitInt(300) d : 0; } s; //~ error TYP-064 TYP-065
void f12(void) { __atomic_fetch_add(&a, 1, 5); __atomic_load_n(&a, 5); __atomic_store_n(&a, 1, 5); __atomic_exchange_n(&a, 1, 5); __sync_lock_test_and_set(&a, 1); } //~ error TYP-165 TYP-165 TYP-165 TYP-165
void f13(void) { __asm__("" : "+r"(a)); __asm__("" : "+m"(a)); __asm__("" : : "g"(a)); }
constexpr _BitInt(200) k = 0x7fffffffffffffffffffffffffffffffffffffffffwb;
static_assert(k == 0x7fffffffffffffffffffffffffffffffffffffffffwb);
static_assert(k + 1 == k); //~ error CEV-002
constexpr _BitInt(200) k2 = a; //~ error CEV-003 CEV-004
int array[0x7fffffffffffffffffffffffffffffffffffffffffwb]; //~ error TYP-084
_BitInt(0) z0; //~ error SYN-012
_BitInt(1) z1; //~ error SYN-012
unsigned _BitInt(4097) z2; //~ error SYN-012
enum big : _BitInt(200) { Z }; //~ error TYP-072
enum { E = 0x7fffffffffffffffffffffffffffffffffffffffffwb }; //~ error CEV-001
int last = ; //~ error SYN-032
