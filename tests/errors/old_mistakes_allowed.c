/* npkcee: -std=gnu17 -fpermissive -Wno-return-type -Werror=implicit-int */
/* The same with -fpermissive, and with what options say of some of them. */
void number(int);
void calls(int (*)(int));
int other(long);
x;                                          //~ error SYN-015 warning SYN-015
int bare(a, b);                             //~ warning SYN-095
int *five = 5;                              //~ warning TYP-005
int nothing(void) { return; }
void something(void) { return 1; }
void uses(void) {
    number("a");                            //~ warning TYP-006
    calls(other);                           //~ warning TYP-004
    unheard_of();                           //~ warning TYP-100
}
