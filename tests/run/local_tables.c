// Tables in functions, which are copied from where constants are, with and without something in them that isn't constant.
#include <stdio.h>
#include <string.h>
#include <stddef.h>
struct T { int a; short b; char name[6]; double d; unsigned f:3, g:9; };
static int id(int x) { __asm__("" : "+r"(x)); return x; }
__attribute__((noinline)) void show(const void *p, int n) { const unsigned char *c = p; for (int i = 0; i < n; i++) printf("%02x", c[i]); puts(""); }
int main(void) {
    int v = id(77);
    int a[12] = {1,2,3,4,5,6,7,8,9,10,11,12};
    int b[12] = {1,2,3,v,5,6,7,8,v+1,10,11,12};
    double d[20] = {1.5,2.5,-0.0,4,5,6,7};
    struct T t[4] = {{1,2,"abc",3.5,5,300},{v,3,"abcdef",v,v&7,301},{.b=7,.name="zz",.g=511},{4,5,{1,2,3},1e300,1,2}};
    char c[200] = {1,2,3,4,5,6,7,8,9,[150]=3};
    char e[5000] = {[0 ... 9]=7, [4990]=8};
    short w[600] = {[0 ... 511]=3};
    long double l[5] = {1,2,3,4,5};
    _Complex double z[4] = {1,2,3+4.0i,5,6};
    __int128 q[5] = {1,-2,3,(__int128)1<<100,v};
    _Bool o[40] = {1,1,0,1,1,1,1,[30]=1};
    void *p[8] = {(void*)1,(void*)2,0,(void*)4,(void*)5,p,(void*)7};
    union { int i; double f; } u[6] = {{1},{.f=2},{3},{.f=4},{5},{v}};
    struct { struct T s; int k[6]; } n = {t[1], {1,2,3,4,5,6}};
    float f[2][5][3] = {{{1,2,3},{4,5,6}},{{7,8},{v}}};
    const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    _BitInt(37) bi[7] = {1,-2,3,4,5,-6,7};
    wchar_t ws[20] = L"hello, wide";
    show(a,sizeof a);show(b,sizeof b);show(d,sizeof d);show(c,sizeof c);show(w,sizeof w);show(q,sizeof q);show(o,sizeof o);show(f,sizeof f);show(ws,sizeof ws);
    for (int i=0;i<5;i++) printf("%Lf ", l[i]);
    for (int i=0;i<4;i++) printf("%d %d %.6s %f %u %u\n", t[i].a,t[i].b,t[i].name,t[i].d,t[i].f,t[i].g);
    for (int i=0;i<4;i++) printf("%f %f ", __real z[i], __imag z[i]);
    printf("%d %d %d %d\n", (int)(long)p[1], p[5]==(void*)p, (int)(long)p[6], p[7]==0);
    printf("%d %f %d %f %d %d\n", u[0].i,u[1].f,u[2].i,u[3].f,u[4].i,u[5].i);
    printf("%d %s %d %d %d\n", n.s.a, "", n.s.b, n.k[0], n.k[5]);
    printf("%d %d %d %d\n", days[id(1)], days[id(11)], (int)bi[id(1)], (int)bi[id(5)]);
    int s=0; for (int i=0;i<5000;i++) s+=e[i]*i; printf("%d\n", s);
}
