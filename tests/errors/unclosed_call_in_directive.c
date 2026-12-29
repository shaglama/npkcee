// In a directive, a macro's call has to end before the line does. What's on the next line isn't part of it.
#define F(a) a
#if F(1                         //~ error PP-012
int a = nothing;
#endif
#if 0
#elif F(F(2)                    //~ error PP-012
int b = nothing;
#endif
#line F(3                       //~ error PP-012 PP-009
#include F("there.h"            //~ error PP-012 PP-003
#include <stddef.h> F(4         //~ error PP-012 warning PP-001
size_t c;
int d[] = {
#embed __FILE__ limit(F(5       //~ error PP-012 PP-041
};
int e = nothing;                //~ error TYP-101
