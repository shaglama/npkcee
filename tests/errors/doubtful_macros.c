/* npkcee: -std=gnu17 -Wall -Wextra -Wundef -Wunused-macros -Wdate-time */
// What the preprocessor has doubts about.
#if UNDEFD //~ warning PP-061
#endif
#if defined(X) && UNDEF2 > 1
#elif UNDEF3 //~ warning PP-061
#endif
#define UM1 1 //~ warning PP-060
#define UM2 2
#define UM3(x) x
int a = UM2; /* a /* b */ //~ warning LEX-060
int before; // this goes on \
 on the next line
int after; //~@12 warning LEX-061
/* x // y */ // z /* w
#undef UM1
#define UM4 4
#ifdef UM4
#endif
#pragma foo bar //~ warning PP-063
#pragma GCC foo //~ warning PP-063
#pragma omp parallel //~ warning PP-063
#pragma STDC FENV_ACCESS OFF
#pragma STDC FOO //~ warning PP-063
#pragma once //~ warning PP-062
const char *d = __DATE__, *t = __TIME__, *ts = __TIMESTAMP__; //~ warning PP-064 PP-064 PP-064
#define HASDEF defined(Y)
#if HASDEF //~ warning PP-070
#endif
char *tri = "??="; //~ warning LEX-074
#ifdef FOO
#else FOO //~ warning PP-001
#endif FOO //~ warning PP-001
#ident "x"
#include_next <stdio.h> //~ warning PP-068
#define UM5 1
#define UM5 1
#if 0
#if UNDEF4
#endif
#endif
#if 0 && UNDEF5
#endif
#if 1 || UNDEF6
#endif
int last = ; //~ error SYN-032
