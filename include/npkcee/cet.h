/* For assembly, with -fcf-protection: the landing place that a function which is jumped to needs, and a note that this file has them.
   The linker only marks a program as protected if all of its files have that note (the x86-64 ABI, "Program Property"). */
#ifndef __NPKCEE_CET_H
#define __NPKCEE_CET_H
#ifdef __ASSEMBLER__

#if defined __CET__ && (__CET__ & 1)
#define _CET_ENDBR endbr64
#else
#define _CET_ENDBR
#endif

#ifdef __CET__
    .pushsection ".note.gnu.property", "a", @note
    .balign 8
    .long 4, 16, 5                      /* the lengths of the name and of what follows it, and NT_GNU_PROPERTY_TYPE_0 */
    .asciz "GNU"
    .long 0xc0000002, 4, __CET__, 0     /* GNU_PROPERTY_X86_FEATURE_1_AND, its length, 1 for jumps and 2 for returns */
    .popsection
#endif

#endif
#endif
