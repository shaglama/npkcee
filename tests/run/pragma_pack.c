// How each #pragma pack leaves things, with and without names. In what's left out here GCC and Clang differ.
#include <stdio.h>
#define SHOW(n) struct s##n { char c; long double l; int i; short h; }; static int at##n = _Alignof(struct s##n), size##n = sizeof(struct s##n)
#define N 1
SHOW(0);
#pragma pack(1)
SHOW(1);
#pragma pack()
SHOW(2);
#pragma pack(push, 2)
#pragma pack(push)
SHOW(3);
#pragma pack(1)
SHOW(4);
#pragma pack(pop)
SHOW(5);
#pragma pack(pop)
SHOW(6);
#pragma pack(4)
#pragma pack(push, outer, 1)
#pragma pack(push, inner, 8)
#pragma pack(push, 2)
SHOW(7);
#pragma pack(pop, inner)
SHOW(8);
#pragma pack(pop, outer)
SHOW(9);
#pragma pack(push, outer)
#pragma pack(2)
#pragma pack(push, outer, 1)
SHOW(10);
#pragma pack(pop, outer)
SHOW(11);
#pragma pack(pop, outer)
SHOW(12);
#pragma pack(0)
SHOW(13);
_Pragma("pack(push, 1)") SHOW(14); _Pragma("pack(pop)")
SHOW(15);
#pragma pack(1, 2)
#pragma pack(push 1)
#pragma pack(push, three, 3)
#pragma pack(,1)
SHOW(16);
#pragma pack(0x2)
SHOW(17);

int main(void)
{
#define SAY(n) printf("%d: %d %d\n", n, at##n, size##n)
    SAY(0); SAY(1); SAY(2); SAY(3); SAY(4); SAY(5); SAY(6); SAY(7); SAY(8); SAY(9); SAY(10); SAY(11); SAY(12); SAY(13); SAY(14); SAY(15); SAY(16); SAY(17);
    return 0;
}
