// A program in assembly, with a macro, lines from another file, and a function in another section.
#include "by_hand.h"

    .text
    .globl main
    .type main, @function
main:
    .cfi_startproc
    push %rbx
    .cfi_def_cfa_offset 16
    .cfi_offset %rbx, -16
    mov $5, %edi
    call factorial
    mov %eax, %ebx
    TWICE(%ebx)
#define SECOND_TIME
#include "by_hand.h"
    mov %ebx, %eax
    pop %rbx
    .cfi_def_cfa_offset 8
    ret
    .cfi_endproc
    .size main, .-main

    .section .text.other, "ax", @progbits
    .type factorial, @function
factorial:
    .cfi_startproc
    mov $1, %eax
again:
    imul %edi, %eax
    dec %edi
    jnz again
    ret
    .cfi_endproc
    .size factorial, .-factorial

    .section .note.GNU-stack, "", @progbits
