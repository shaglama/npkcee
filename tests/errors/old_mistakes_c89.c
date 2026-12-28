/* npkcee: -std=c89 -Wno-implicit -Wno-error=int-conversion -Werror */
/* C89 had some of it, and an option that names a mistake is stronger than -Werror. */
void number(int);
static x;
int no_type(a) { return a; }
int nothing(void) { return; }               //~ error TYP-135
void uses(void) {
    number("a");                            //~ warning TYP-006
    unheard_of();
}
