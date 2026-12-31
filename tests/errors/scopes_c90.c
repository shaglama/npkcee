/* npkcee: -std=c90 -pedantic-errors -Wformat */
/* C90 has constants between { and }, no numbers for characters, and fewer ways to show things. */
#include <stdio.h>
#if 1
#elifdef A
#endif
void f(int v, char *t) {
    int a[2] = { v, 1 };
    typedef int row[v];
    row *p = 0;
    const char *s = "\u00e9";
    a[0] = sizeof *p;
    printf("%zu %s %s\n", sizeof a, s, t);
    __extension__ int late = 1;
    a[1] = late;
}
#if 0
//~@5 error PP-080
//~@8 error TYP-444
//~@9 error TYP-280
//~@11 warning LEX-082
//~@13 error TYP-446
//~@14 error TYP-281
#endif
