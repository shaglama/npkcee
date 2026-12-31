/* npkcee: -ffreestanding */
// Three questions about a letter that never call a library, which a kernel doesn't have.
int printf(const char *, ...);
int digit(int c) { return __builtin_isdigit(c); }
int ascii(int c) { return __builtin_isascii(c) * 2 + (__builtin_toascii(c) & 1); }
_Static_assert(__builtin_isdigit('5') && !__builtin_isdigit('a') && __builtin_toascii(200) == 72, "");
int isdigit(int c) { return 100 + c; }
int isascii(int c) { return 200 + c; }
int main(void) {
    int digits = 0, some = 0, x = '3';
    for (int i = -300; i < 300; i++) { digits += __builtin_isdigit(i); some += __builtin_isascii(i); }
    printf("%d %d %d %d\n", digits, some, __builtin_isdigit(x++), x);
    printf("%d %d %d %d\n", digit('/'), digit('9'), ascii(65), ascii(200));
    return 0;
}
