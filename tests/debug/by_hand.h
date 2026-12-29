#ifndef SECOND_TIME
#define TWICE(r) add r, r
#else
    sub $200, %ebx

    dec %ebx
#endif
