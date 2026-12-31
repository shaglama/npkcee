/* npkcee: alignment. C17 7.15. */
#ifndef __NPKCEE_STDALIGN_H
#define __NPKCEE_STDALIGN_H
#ifndef _STDALIGN_H
#define _STDALIGN_H                 /* what GCC's has, and what some programs look for */
#endif
#if __STDC_VERSION__ < 202311L
#define alignas _Alignas
#define alignof _Alignof
#define __alignas_is_defined 1
#define __alignof_is_defined 1
#endif
#endif
