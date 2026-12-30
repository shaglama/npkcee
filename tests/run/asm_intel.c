/* npkcee: -masm=intel -mssse3 */
// Assembly as Intel writes it, beside the headers' functions, whose own assembly is in AT&T's way whatever the command says.
#include <immintrin.h>
#include <stdio.h>

static int add(int a, int b) { __asm__("add %0, %1" : "+r"(a) : "r"(b) : "cc"); return a; }
static long load(const long *p, long i) { long r; __asm__("mov %0, qword ptr [%1 + %2 * 8]" : "=r"(r) : "r"(p), "r"(i)); return r; }
static int put(int *p) { __asm__("mov dword ptr %0, 77" : "=m"(*p)); return *p; }
static __m128i less(__m128i a, __m128i b) { __asm__("psubd %0, %1" : "+x"(a) : "x"(b)); return a; }

int main(void) {
    long numbers[3] = { 5, 6, 7 };
    int k = 0;
    printf("%d %ld %d\n", add(40, 2), load(numbers, 2), put(&k));
    printf("%d\n", _mm_cvtsi128_si32(less(_mm_set1_epi32(50), _mm_set1_epi32(8))));
    // the order of the two matters in each of these
    __m128i a = _mm_setr_epi8(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16), b = _mm_set1_epi8(3);
    unsigned char out[16];
    _mm_storeu_si128((__m128i *)out, _mm_shuffle_epi8(a, _mm_and_si128(a, _mm_set1_epi8(7))));
    for (int i = 0; i < 16; i++) printf("%d ", out[i]);
    _mm_storeu_si128((__m128i *)out, _mm_subs_epu8(a, b));
    for (int i = 0; i < 16; i++) printf("%d ", out[i]);
    _mm_storeu_si128((__m128i *)out, _mm_packus_epi16(a, b));
    for (int i = 0; i < 16; i++) printf("%d ", out[i]);
    puts("");
    return 0;
}
