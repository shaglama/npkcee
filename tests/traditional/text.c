#define CAT(a,b) a/**/b
#define STR(x) "x" 'x'
#define OBJ   one   two  
#define EMPTY
#define LOOP(x) [x]
#define NEST LOOP
  #define notadirective 1
#include "tr.h"
CAT(foo,bar) CAT( foo , bar ) x
STR(hello world) "OBJ" 'OBJ' OBJ.
LOOP( LOOP(1) ) NEST(5) LOOP LOOP (6)
LOOP(a
  b) after
FROM_H(z)
it's OBJ don't OBJ
a // OBJ
#if defined(OBJ) && defined CAT && !defined NOPE
yes __LINE__ __FILE__
#elif 1
no
#else
no
#endif
#ifdef NOPE
it's not
#else
0x1FOBJ 12OBJ OBJ_ _OBJ OBJ2
#endif
x\
y OBJ \
OBJ
EMPTY|EMPTY
/* a comment
over lines */ next OBJ
#undef OBJ
OBJ
#define B(x,y) x-y
B(1,(2,3)) B("a,b",c) B(",",')')
#pragma something OBJ
#line 100 "other.c"
__LINE__
  indented	tab
LOOP
(7)
#define Q "OBJ LOOP(1)
Q
#define A1 A2
#define A2 7
#if A1 == 7
#endif
'unfinished OBJ
"unfinished OBJ
MIN(3
