// A program asks whether a size_t takes a pointer round the end of all addresses, as mbtowc of glibc does with SIZE_MAX. C says nothing of it, and GCC works it out.
#include <stdint.h>
#include <stdio.h>

__attribute__((noinline)) int goes_round(const char *p, size_t n) { return p + n < p; }
__attribute__((noinline)) int is_more(const char *p, size_t n) { return &p[n] >= p; }

__attribute__((noinline)) const char *end_of(const char *p, size_t n) {
    const char *end = p + n;
    if (end < p) end = (const char *)~(uintptr_t)0;
    return end;
}

int main(void) {
    static char room[16];
    printf("%d %d %d\n", goes_round(room, 0), goes_round(room, 16), goes_round(room, SIZE_MAX));
    printf("%d %d %d\n", is_more(room, 0), is_more(room, 16), is_more(room, SIZE_MAX));
    printf("%d %d\n", end_of(room, 5) == room + 5, end_of(room, SIZE_MAX - 3) == (const char *)~(uintptr_t)0);
}
