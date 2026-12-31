/* npkcee: -std=gnu17 */
/* Declarations without a name to declare. */
typedef int number;
struct s;
struct s { int a; };
union __attribute__((packed)) u { int a; };
enum { NONE };
enum e { ONE };
enum e;
__attribute__((unused));
;
int;                                        //~ warning SYN-066
number;                                     //~ warning SYN-066
const;                                      //~ warning SYN-066
static;                                     //~ warning SYN-066
struct { int a; };                          //~ warning SYN-066
__extension__ union { int a; };             //~ warning SYN-066
typeof(int);                                //~ warning SYN-066
typedef struct s;                           //~ warning SYN-066
typedef struct t { int a; };                //~ warning SYN-066
static struct s;                            //~ warning SYN-066
struct v { int a; } const;                  //~ warning SYN-066
_Alignas(16) struct w { int a; };           //~ warning SYN-066
_Thread_local struct x { int a; };          //~ warning SYN-066
extern enum { TWO };                        //~ warning SYN-066
int inline;                                 //~ error SYN-063
inline;                                     //~ error SYN-063
inline struct y { int a; };                 //~ error SYN-063
_Noreturn int;                              //~ error SYN-063
struct t taken = { ONE + TWO };
struct { int; const; struct s; } within;    //~ warning TYP-067 warning TYP-067 warning TYP-067
int f(int a) {
    struct s;
    enum { THREE };
    int;                                    //~ warning SYN-066
    static struct z { int a; };             //~ warning SYN-066
    inline int;                             //~ error SYN-063
    _Noreturn;                              //~ error SYN-063
    switch (a) {
    case THREE: a++; __attribute__((fallthrough));
    default: a++;
    }
    return a;
}
/* Words for a function where there's none. */
inline int v1;                              //~ warning SYN-063
_Noreturn void (*v2)(void);                 //~ warning SYN-063
typedef inline int t1;                      //~ warning SYN-063
_Noreturn void f1(void), (*v3)(void);       //~ warning SYN-063
struct { _Noreturn int a; } v4;             //~ error SYN-017
int f2(inline int a, _Noreturn int b);      //~ warning SYN-063 warning SYN-063
int f3(_Thread_local int a);                //~ error SYN-020
int f4(a) static int a; { return a; }       //~ error SYN-020
int f5(a) typedef int a; { return a; }      //~ error SYN-020
int f6(a) _Alignas(16) int a; { return a; } //~ error TYP-055
int f7(a) register int a; { return a; }
int f8(void) {
    _Noreturn int a = 1;                    //~ warning SYN-063
    extern inline int f9(void); //~ warning TYP-437
    for (inline int i = 0; i < a; i++) { }  //~ warning SYN-063
    return a;
}
