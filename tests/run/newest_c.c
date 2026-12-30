// What C2y brings: _Countof, escapes with braces, steps for complex numbers, and a _Generic about a type.
#include <stdio.h>
#include <stddef.h>
#include <stdcountof.h>
int f(int n) { int a[n][3], b[2][n]; return countof(a) * 100 + _Countof(a[0]) * 10 + _Countof b; }
_Static_assert(_Countof(int[3][4]) == 3, ""); int \u{e9}t\u00e9 = 4;
int main(void) { int a[7]; int (*p)[5] = 0; printf("%zu %zu %d %zu\n", _Countof(a), _Countof *p, f(5), _Countof((int[]){ 1, 2 })); puts("\x{41}\o{102}\u{43}\u{000e9}"); _Complex double z = 1; z++; --z; printf("%d\n", _Generic(int, int: 5, default: 6)); printf("%d\n", été + (L'\u{1234}' == 0x1234)); return 0; }
