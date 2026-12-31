/* npkcee: -std=gnu23 -w */
// What neither GCC nor Clang takes. Some 50,000 lines with every operator between every two kinds of types, and every two words in a declaration, showed where
// npkcee did.
enum E { A, B } e; _BitInt(17) n; int *p; int f(int); _Decimal64 dec; _Complex double z; int i;
int v __attribute__((vector_size(16))); float w __attribute__((vector_size(16)));
void nothing(int k) {
  (void) (nullptr < p); //~ error TYP-020
  (void) (nullptr > nullptr); //~ error TYP-020
  (void) (nullptr == p); (void) (nullptr != nullptr);
  (void) (int) nullptr; //~ error TYP-031
  (void) (float) nullptr; //~ error TYP-031
  (void) (_Bool) nullptr; (void) (int *) nullptr; (void) nullptr;
  (void) (typeof(nullptr)) p; //~ error TYP-031
  (void) (typeof(nullptr)) 1; //~ error TYP-031
  (void) (typeof(nullptr)) 0; (void) (typeof(nullptr)) (void *) 0; (void) (typeof(nullptr)) nullptr;
  dec += z; //~ error TYP-020
  z = i ? z : dec; //~ error TYP-024
  v = v + e; //~ error TYP-172
  w = w * n; //~ error TYP-172
  v = v & w; //~ error TYP-171
  v %= w; //~ error TYP-171
  v = v + A; w = w * 2;
  goto *f; //~ error TYP-136
  static int open[]; //~ error TYP-142
  static int filled[] = { 1 };
  extern int varies[k]; //~ error TYP-084
  (void) sizeof(_Alignas(16) int); //~ error SYN-017
  (void) (static inline int) { 1 }; //~ error SYN-017
  (void) (static int) { 1 }; (void) (_Alignas(16) int) { 1 };
}
static [[maybe_unused]] int mixed; //~ error SYN-010
[[maybe_unused]] static int before; static int [[maybe_unused]] after; int [[gnu::aligned(8)]] *at;
static __extension__ int late; //~ error SYN-010
__extension__ static int early; __extension__ [[maybe_unused]] static int both;
auto struct tagged { int a; }; //~ error SYN-062
struct members {
  _Alignas(16) int narrow : 3; //~ error TYP-055
  _Atomic int once : 3; //~ error TYP-063
  constexpr int always; //~ error SYN-010
  __extension__ int fine; _Alignas(16) int wide; _Atomic int whole;
};
char from_ints[4] = (int[]){ 1, 2 }; //~ error TYP-125
int too_few[3] = (int[]){ 1, 2 }; //~ error TYP-125
const int same[] = (int[]){ 1, 2 }; int rows[2][2] = (int[2][2]){ { 1 } };
int whats_left = { 1, { 2, 3 }, 4 };
void named(void) {
  char name[] = __func__; //~ error TYP-125
  static int seven = ({ ; 7; });
  static int later = ({ seven++; 7; }); //~ error CEV-003
}
