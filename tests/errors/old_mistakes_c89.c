/* npkcee: -std=c89 -Wno-implicit -Wreturn-type -Wno-error=int-conversion -Werror */
/* C89 had some of it, so it's told of only where an option asks for it, and one that names a mistake is stronger than -Werror. */
void number(int);
static x;
int no_type(a) { return a; }
int nothing(void) { return; }               //~ error TYP-135 error LEX-064
void uses(void) {
    number("a");                            //~ warning TYP-006
    unheard_of();
}
