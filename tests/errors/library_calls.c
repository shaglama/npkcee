/* npkcee: -std=gnu17 -Wall -Wextra */
// Calls of the C library that read past the end, get a null pointer, or copy a place onto itself.
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
char d[8], e[4], big[100]; struct s { int a, b, c; char t[4]; } g;
void f1(void) { memcpy(big, e, 8); } //~ warning TYP-366
void f2(void) { memcpy(big, "abc", 8); } //~ warning TYP-366
int f3(void) { return memcmp(d, e, 6); } //~ warning TYP-366
void *f4(void) { return memchr(e, 'a', 5); } //~ warning TYP-366
void f5(void) { fwrite(d, 1, 9, stdout); } //~ warning TYP-366
void f6(void) { fwrite(d, 4, 2, stdout); }
void f7(void) { write(1, d, 9); } //~ warning TYP-366
size_t f8(void) { return strnlen(e, 5); } //~ warning TYP-366
char *f9(void) { return strndup(e, 5); } //~ warning TYP-366
void f10(char *p) { memcpy(p, p + 4, 8); } //~ warning TYP-302
void f11(char *p) { memcpy(p, p + 4, 4); }
void f12(char *p) { memcpy(p, p, 4); } //~ warning TYP-302
void f13(char *p) { strcpy(p, p); } //~ warning TYP-302
void f14(void) { strcpy(big, big + 1); }
void f15(void) { memmove(big, big + 1, 5); }
void f16(void) { memcpy(big + 3, big, 4); } //~ warning TYP-302
void f17(void) { memcpy(&g.a, &g.b, 8); } //~ warning TYP-302
void f18(void) { memcpy(&g.a, &g.b, 4); }
void f19(int i) { memcpy(&big[i], &big[i + 1], 4); }
const char n1[3] = "abc"; const char n2[4] = "abc"; //~ warning TYP-270
size_t f20(void) { return strlen(n1); } //~ warning TYP-365
size_t f21(void) { return strlen(n2); }
int f22(char *p) { return strcmp(p, n1); } //~ warning TYP-365
char ns[4] __attribute__((nonstring));
size_t f23(void) { return strlen(ns); } //~ warning TYP-365
int f24(char *p) { return strncmp(ns, p, 4); }
void f25(void) { __builtin_memset(0, 0, 1); } //~ warning TYP-267
void f26(void) { __builtin_memset(0, 0, 0); }
void f27(int n) { __builtin_memset(0, 0, n); }
size_t f28(int c, char *p) { return strlen(c ? p : 0); } //~ warning TYP-267
void f29(void) { __builtin_strcpy(0, "a"); } //~ warning TYP-267
void f30(void) { __builtin_puts(0); } //~ warning TYP-267
void f31(char *p) { strncpy(p, p, 4); } //~ warning TYP-302
void f32(char *p) { strcat(p, p); } //~ warning TYP-302
size_t f33(char *p) { return strnlen(p, -1); } //~ warning TYP-366
void *f34(char *p) { return memchr(p, 1, -1); } //~ warning TYP-366
int f35(char *p, char *q) { return memcmp(p, q, (size_t)1 << 63); } //~ warning TYP-366 TYP-366
void f36(void) { char *p = malloc(4); memcpy(big, p, 8); } //~ warning TYP-366
void f37(void) { char b[4]; char *p = b; memcpy(big, p, 5); } //~ warning TYP-366
void f38(char *p) { sprintf(p, "%s", p); } //~ warning TYP-302
void f39(void) { printf(0); } //~ warning TYP-267
void f40(char *restrict a, char *restrict b); void f41(char *p) { f40(p, p); } //~ warning TYP-302
void f42(char *p) { snprintf(p, 5, "%d%s", 1, p); } //~ warning TYP-302
void f43(char *p) { sprintf(p, "%p", p); }
int f44(void) { return memcmp("abc", big, 4); }
int f45(void) { return memcmp("abc", big, 5); } //~ warning TYP-366
void f46(struct s *p) { memcpy(big, p, sizeof *p + 1); }
void f47(void) { memcpy(big, &g, sizeof g + 1); } //~ warning TYP-366
void f48(void) { memcpy(big, &g.b, 12); }
void f49(void) { memcpy(big, g.t, 5); } //~ warning TYP-366
void f50(void) { memcpy(big, &g.b, 13); } //~ warning TYP-366
int last = ; //~ error SYN-032
