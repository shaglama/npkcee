/* npkcee: -std=gnu17 */
// The words of a declaration: what goes together, and what can be there once.
__int128 signed signed *a1; //~ error SYN-104
unsigned unsigned a2; //~ error SYN-104
short short a3; //~ error SYN-104
_Complex _Complex double a4; //~ error SYN-104
static static int a5; //~ error SYN-104
extern extern int a6; //~ error SYN-104
typedef typedef int a7; //~ error SYN-104
inline inline int a8(void) { return 1; }
_Noreturn _Noreturn void a9(void);
_Thread_local _Thread_local int a10; //~ error SYN-104
int f1(register register int x); //~ error SYN-104
long _BitInt(42) a11; //~ error SYN-011
_BitInt(42) long a12; //~ error SYN-011
short _BitInt(42) a13; //~ error SYN-011
_BitInt(42) short a13b; //~ error SYN-011
_BitInt(42) _BitInt(42) a14; //~ error SYN-011
int _BitInt(42) a15; //~ error SYN-011
_Complex _BitInt(42) a16; //~ error SYN-011
unsigned _BitInt(42) unsigned a17; //~ error SYN-104
typedef _Thread_local int a18; //~ error SYN-010
_Thread_local typedef int a19; //~ error SYN-010
void f2(void) { _Thread_local int x; } //~ error SYN-065
void f3(void) { auto _Thread_local int x; } //~ error SYN-010 SYN-065
void f4(void) { _Thread_local register int x; } //~ error SYN-010 SYN-065
void f5(_Thread_local int x); //~ error SYN-020
_Thread_local int f6(void); //~ error SYN-060
_Thread_local extern int a20;
_Thread_local static int a21;
__auto_type a22 = 1, a23 = 2; //~ error SYN-105
__auto_type long a24 = 0; //~ error SYN-011
short __auto_type a25 = 0; //~ error SYN-011
struct { int b : 3; } g1;
void f7(void) { __auto_type v = g1.b; } //~ error SYN-105
void f8(char buf[static *]); //~ error SYN-023
struct inc;
int a26 = _Alignof(struct inc); //~ error TYP-112
int a27 = __alignof__(struct inc); //~ error TYP-112
_Alignas(struct inc) char a28; //~ error TYP-112
int a29 = _Alignof(int[]); //~ error TYP-112
int a30 = _Alignof(int[][1]); //~ error TYP-112
int a31 = _Alignof(void);
int a32 = _Alignof(int(void));
int a33 = __alignof__(void);
int a34 = __alignof__(int(void));
extern struct inc a35;
int a36 = __alignof__(a35);
extern int a37[];
int a38 = __alignof__(a37);
int a39 = sizeof(a37); //~ error TYP-112
int a40 = sizeof(int[]); //~ error TYP-112
void g5(register void); //~ error TYP-083
void g6(const void); //~ error TYP-083
void g7(void, int); //~ error TYP-083
void g8(int, void); //~ error TYP-083
void g9(void x); //~ error TYP-083
void g10(static void); //~ error SYN-020
void g11(typedef int x); //~ error SYN-020
void g12(extern int x); //~ error SYN-020
void g13(auto int x); //~ error SYN-020
void g14(inline int x); //~ warning SYN-063
void g15(_Noreturn int x); //~ warning SYN-063
long float a41; //~ error SYN-011
long char a42; //~ error SYN-011
signed double a43; //~ error SYN-011
unsigned void *a44; //~ error SYN-011
float int a45; //~ error SYN-011
int int a46; //~ error SYN-011
double double a47; //~ error SYN-011
long long long a48; //~ error SYN-011
long long double a49; //~ error SYN-011
_Bool int a50; //~ error SYN-011
unsigned _Bool a51; //~ error SYN-011
struct { int x; } int a52; //~ error SYN-011
int struct { int x; } a53; //~ error SYN-011 SYN-015
typedef int T;
T int a54; //~ error SYN-011
unsigned T a55; //~ error TYP-041 SYN-001
long T a56; //~ error TYP-043 SYN-001
T T a57; //~ error SYN-015 SYN-001
int T a58; //~ error TYP-043 SYN-001
_Complex void a59; //~ error SYN-011
_Complex _Bool a60; //~ error SYN-011
restrict int a61; //~ error TYP-053
int restrict a62; //~ error TYP-053
const const int a63;
_Atomic _Atomic int a64;
extern static int a65; //~ error SYN-010
register int a66; //~ error SYN-062
auto int a67; //~ error SYN-062
void f9(void) { register static int x; } //~ error SYN-010
void f10(void) { extern register int x; } //~ error SYN-010
static struct { int x; }; //~ warning SYN-066
int last = ; //~ error SYN-032
