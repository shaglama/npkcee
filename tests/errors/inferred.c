/* npkcee: -std=gnu23 */
/* What can't have its type from its value, and what's wrong of one that has. */
void nothing(void); int number; void clean(void *);
struct s { int a; };
typedef auto a1 = 5;                                    //~ error SYN-015 SYN-010
register auto a2 = 5;                                   //~ error SYN-062
auto a3;                                                //~ error SYN-001
auto a4 = number;                                       //~ error CEV-*
auto a5 = nothing();                                    //~ error TYP-141
auto a6 = 1;
auto a6 = 2;                                            //~ error TYP-041
extern int a7;
auto a7 = 3;                                            //~ error TYP-041
extern auto a8 = 5;                                     //~ warning TYP-197
extern int a9 = 5;                                      //~ warning TYP-197
inline auto a10 = 5;                                    //~ warning SYN-063
auto a11 = { 1 };                                       //~ error SYN-032
auto a12[] = "a";                                       //~ error SYN-001
void in_a_function(int n) {
    auto b1 = nothing();                                //~ error TYP-141
    extern auto b2 = 5;                                 //~ error TYP-143
    _Thread_local auto b3 = 5;                          //~ error SYN-065
    static auto b4 = number;                            //~ error CEV-*
    const auto b5 = 5; b5 = 6;                          //~ error TYP-*
    constexpr auto b6 = number;                         //~ error CEV-*
    _Alignas(1) auto b7 = 5;                            //~ error TYP-054
    register _Alignas(8) auto b8 = 5;                   //~ error TYP-055
    __attribute__((cleanup(number))) auto b9 = 5;       //~ error TYP-146
    auto b10 = 5; auto b10 = 6;                         //~ error TYP-041
    auto b11 = b11;                                     //~ error TYP-101
    goto x;                                             //~ error SYN-055
    auto b12 = (int (*)[n])0;
x:  ;
}
