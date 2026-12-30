/* npkcee: -std=gnu17 */
// Names that the linker can't have for something, or not any more.
int twice(void) __asm__("first");
int twice(void) __asm__("second");                      //~ warning TYP-181
int twice(void) __asm__("first");
int has_a_body(void) { return 1; }
int has_a_body(void) __asm__("too_late");               //~ warning TYP-181
#pragma redefine_extname has_a_body too_late            //~ warning PP-031
int has_a_value = 1;
#pragma redefine_extname has_a_value too_late           //~ warning PP-031
#pragma redefine_extname not_yet declared
#pragma redefine_extname not_yet said_twice             //~ warning PP-031
#pragma redefine_extname not_yet declared
int not_yet(void);
#pragma redefine_extname not_yet said_twice             //~ warning PP-031
#pragma redefine_extname has_one another
int has_one(void) __asm__("its_own");                   //~ warning PP-031
typedef int type;
enum { CONSTANT };
#pragma weak type                                       //~ warning PP-031
#pragma weak CONSTANT                                   //~ warning PP-031
static int mine(void);                                  //~ error TYP-178
#pragma weak mine
#pragma weak said_before
static int said_before(void);

int real(void) { return 1; }
int value = 2;
int has_both(void) __attribute__((alias("real")));
int has_both(void) { return 3; }                        //~ error TYP-182
int by_pragma(void) { return 3; }                       //~ error TYP-182
#pragma weak by_pragma = real
int says_so_later(void) { return 3; }                   //~ error TYP-182
int says_so_later(void) __attribute__((alias("real")));
__attribute__((alias("real"))) int beside_it(void) { return 3; }                //~ warning TYP-052
__attribute__((ifunc("real"))) int chosen_beside_it(void) { return 3; }         //~ warning TYP-052
static __attribute__((weakref("real"))) int a_ref_beside_it(void) { return 3; } //~ warning TYP-052
int both(void) __attribute__((alias("real")));
__attribute__((alias("real"))) int both(void) { return 3; }                     //~ warning TYP-052 error TYP-182
int a_chosen_variable __attribute__((ifunc("real")));   //~ warning TYP-052
extern int no_function __attribute__((alias("real")));  //~ error TYP-183
#pragma weak a_function = value
int a_function(void);                                   //~ error TYP-183
int round(void) __attribute__((alias("and_round")));    //~ error TYP-184 warning TYP-371
int and_round(void) __attribute__((alias("round")));    //~ error TYP-184
int itself(void) __attribute__((alias("itself")));      //~ error TYP-184
int loses_it = 5;                                       //~ warning TYP-185
extern int loses_it __attribute__((alias("value")));
int only_tentative;
extern int only_tentative __attribute__((alias("value")));
int of_nothing(void) __attribute__((alias("nothing"))); //~ error TYP-161
#pragma weak of_nothing_too = nothing                   //~ error TYP-161
int nothing(void);
inline int is_inline(void) { return 1; }
int elsewhere(void) __attribute__((alias("is_inline")));        //~ error TYP-161
int has_new_name(void) __asm__("new_name");
int has_new_name(void) { return 1; }
int by_the_old(void) __attribute__((alias("has_new_name")));    //~ error TYP-161
int by_the_new(void) __attribute__((alias("new_name")));

// One name for two things.
int other(void) { return 2; }
int other_value = 3;
static void *choose(void) { return real; }
int is_two(void) __attribute__((alias("real")));
int is_two(void) __attribute__((alias("other")));                       //~ error TYP-188
int is_two_at_once(void) __attribute__((alias("real"), alias("other")));    //~ error TYP-188
__attribute__((alias("real"))) int is_two_around(void) __attribute__((alias("other")));     //~ error TYP-188
__attribute__((alias("real"))) int is_real(void), is_both(void) __attribute__((alias("other")));    //~ error TYP-188
int is_and_chooses(void) __attribute__((alias("real")));
int is_and_chooses(void) __attribute__((ifunc("choose")));              //~ error TYP-188
int chooses_and_is(void) __attribute__((ifunc("choose")));
int chooses_and_is(void) __attribute__((alias("real")));                //~ error TYP-188
int two_ways(void) __attribute__((ifunc("choose"), alias("choose")));   //~ error TYP-188
static int refers(void) __attribute__((weakref("real")));
static int refers(void) __attribute__((weakref("other")));              //~ error TYP-188
static int refers_and_is(void) __attribute__((weakref("real"), alias("other")));    //~ error TYP-188
int by_both(void) __attribute__((alias("real")));
#pragma weak by_both = other                                            //~ error TYP-188
#pragma weak by_both_too = other                                        //~ error TYP-188
int by_both_too(void) __attribute__((alias("real")));
int by_two(void);
#pragma weak by_two = real
#pragma weak by_two = other                                             //~ error TYP-188
extern int a_variable __attribute__((alias("value")));
extern int a_variable __attribute__((alias("other_value")));            //~ error TYP-188
#pragma weak by_the_last = real
#pragma weak by_the_last = other                                        //~ warning PP-031
#pragma weak by_the_last = other
int by_the_last(void);
int is_one(void) __attribute__((alias("real")));
int is_one(void) __attribute__((alias("real")));
#pragma weak is_one = real
int says_it_inside(void) { extern int inside(void) __attribute__((alias("real"))); return inside(); }   //~ warning TYP-052

__attribute__((symver("v@V1"))) int twice_a_version(void) { return 1; }
__attribute__((symver("v@V2"), symver("v@V1"))) int the_other(void) { return 2; }               //~ error TYP-187
__attribute__((symver("v@@V1"))) int isnt_the_same(void) { return 3; }
__attribute__((symver("s@V1"))) static int only_here(void) { return 1; }                        //~ error TYP-187
__attribute__((symver("h@V1"), visibility("hidden"))) int is_hidden(void) { return 1; }         //~ error TYP-187
__attribute__((symver("p@V1"), visibility("protected"))) int is_protected;                      //~ error TYP-187
#pragma GCC visibility push(hidden)
__attribute__((symver("d@V1"))) int is_hidden_too(void) { return 1; }                           //~ error TYP-187
__attribute__((symver("e@V1"), visibility("default"))) int isnt_hidden(void) { return 1; }
#pragma GCC visibility pop
__attribute__((symver("n"))) int no_version(void) { return 1; }                                 //~ error TYP-187
__attribute__((symver("n@@@V1"))) int three_at(void) { return 1; }                              //~ error TYP-187
__attribute__((symver("n@V1@V2"))) int two_versions(void) { return 1; }                         //~ error TYP-187
__attribute__((symver("@V1"))) int no_name(void) { return 1; }                                  //~ error TYP-187
__attribute__((symver("n m@V1"))) int two_words(void) { return 1; }                             //~ error TYP-187
__attribute__((symver("n@"), symver("n@@V.1_$"))) int is_fine(void) { return 1; }
__attribute__((symver())) int no_string(void) { return 1; }                                     //~ error SYN-004

const int weak_later = 6;
#pragma weak weak_later
int starts_with = weak_later;                           //~ error CEV-003
