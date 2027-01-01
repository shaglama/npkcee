// The C library's headers, with 64-bit offsets and _FORTIFY_SOURCE: `open` is `open64` to the linker, and each has a body of its own that's put in place
// of a call.
#define _GNU_SOURCE
#define _FILE_OFFSET_BITS 64
#undef _FORTIFY_SOURCE
#define _FORTIFY_SOURCE 2
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int length(const char *, ...) __asm__("npk_length64");
int length64(const char *, ...) __asm__("npk_length64");
extern __inline __attribute__((__gnu_inline__, __always_inline__)) int length(const char *s, ...) { return s ? length64(s, 2) : -1; }
extern __inline __attribute__((__gnu_inline__, __always_inline__)) int length64(const char *s, ...) { int n = 0; while (s[n]) n++; return n; }

// A body that comes after the call.
extern __inline __attribute__((__gnu_inline__, __always_inline__)) int late(int);
__attribute__((noinline)) static int early(int a) { return late(a) + 1; }
extern __inline __attribute__((__gnu_inline__, __always_inline__)) int late(int a) { return a * 2; }

int main(void) {
    int a = open("/dev/null", O_RDONLY), b = open64("/dev/null", O_RDONLY), c = openat(AT_FDCWD, "/dev/null", O_RDWR), d = openat64(AT_FDCWD, "/dev/null", O_RDWR);
    printf("%d %d %d %d\n", b - a, c - b, d - c, open("/dev/nothing", O_RDONLY));
    printf("%ld %zd\n", (long)lseek(a, 5, SEEK_SET), pread(a, &b, sizeof b, 0));
    printf("%d %d\n", length("four"), length(0));
    printf("%d %d\n", early(4), late(5));
}
