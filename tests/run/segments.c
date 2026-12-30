// GNU's __seg_fs and __seg_gs: what's as far from where those registers say, in every kind of access.
#include <stdio.h>
#include <string.h>
#include <sys/syscall.h>
#include <unistd.h>
struct s { int a; char c[8], many[300]; struct { long l; double d; } in; int bits : 5, more : 9; _Complex float z; };
volatile struct s room; static __seg_gs struct s off;
__attribute__((noinline)) long g(struct s __seg_gs *p, int i) { p->a = 5; p->c[i] = 'x'; p->in.d = 2.5; p->bits = 7; p->more = 100; p->bits += 2; p->z = 1 + 2i; return p->in.l + p->a + p->bits + p->more + (long)__imag__ p->z; }
__attribute__((noinline)) struct s k(struct s __seg_gs *p) { return *p; }
__attribute__((noinline)) void m(struct s __seg_gs *p, struct s v) { *p = v; }
int main(void) {
    syscall(SYS_arch_prctl, 0x1001, &room);         // ARCH_SET_GS
    struct s __seg_gs *zero = 0; room.in.l = 1000;
    long gg = g(zero, 3); printf("%ld %d %c %g\n", gg, room.a, room.c[3], room.in.d);
    struct s v = k(zero); v.a = 77; m(zero, v); printf("%d %d %d %d\n", room.a, v.more, v.bits, room.bits);
    int __seg_gs *pi = &zero->a; *pi = 90; (*pi)++; ++*pi; *pi <<= 1; printf("%d %d\n", room.a, *pi);
    int r; __asm__("movl %1, %0" : "=r"(r) : "m"(*pi)); __asm__("incl %0" : "+m"(*pi)); printf("%d %d\n", r, room.a);
    char __seg_gs *c = zero->c; c[1] = 'q'; printf("%c %d %d\n", room.c[1], (int)((char __seg_gs *)&zero->in - (char __seg_gs *)zero), (int)sizeof *zero);
    volatile int __seg_gs *vp = pi; *vp = 9; r = *vp + *vp; printf("%d\n", r);
    __asm__("movl %%fs:0, %0" : "=r"(r)); int __seg_fs *fs = 0; printf("%d\n", *fs == r);
    return 0;
}
