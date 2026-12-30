/* npkcee: -std=gnu17 */
// The address of a member that needn't be aligned, and functions of the C library that are declared otherwise.
#include <stdint.h>
#pragma pack(push, 1)
struct hdr { uint8_t t; uint32_t len; uint16_t w[3]; struct { uint32_t a, b; } in; };
#pragma pack(pop)
struct __attribute__((packed)) p { char c; int i; char d[4]; }; struct __attribute__((packed, aligned(4))) q { int a; char c; int i; };
struct n { char c; int i; }; struct n v; struct p x; struct q y; struct hdr h;
void use(void *), usei(int *), useu(uint32_t *), uses(uint16_t *), usec(char *);
void f1(void) { use(&x.i); }
void f2(void) { usei(&x.i); } //~ warning TYP-370
void f3(void) { usei(&y.a); }
void f4(void) { usei(&y.i); } //~ warning TYP-370
void f5(void) { usei(&v.i); }
void f6(void) { useu(&h.len); }
void f7(void) { uses(h.w); }
void f8(void) { uses(&h.w[1]); }
void f9(void) { useu(&h.in.b); }
void f10(void) { usec(x.d); }
void f11(void) { int *p = (int *) x.d; }
int *f12(struct p *p) { return &p->i; } //~ warning TYP-370
void f13(void) { *(int *) &x.i = 1; }
void f14(struct hdr *p) { uint32_t *q = &p->len; }
int f15(void) { return *&x.i; }
void f16(void) { usei((int *) (void *) &x.i); } //~ warning TYP-370
void f17(void) { uintptr_t u = (uintptr_t) &x.i; }
int strlen(const char *); //~ warning TYP-371
void *malloc(int); //~ warning TYP-371
void free(char *); //~ warning TYP-371
int printf(char *, ...);
int abs(long); //~ warning TYP-371
double sin(float); //~ warning TYP-371
int puts(const char *, int); //~ warning TYP-371
int memcpy; //~ warning TYP-371
void exit(void); //~ warning TYP-371
long strtol(const char *, char **, int);
void abort(int); //~ warning TYP-371
float sqrtf(float);
int isalpha(char); //~ warning TYP-371
int index; //~ warning TYP-371
double y1; //~ warning TYP-371
double gamma; //~ warning TYP-371
int fprintf(void *, const char *, ...);
void *memset(void *, char, unsigned long); //~ warning TYP-371
void *calloc(unsigned, unsigned); //~ warning TYP-371
int last = ; //~ error SYN-032
