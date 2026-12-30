/* npkcee: -std=gnu23 */
/* Built-in functions that few programs use: sums with a carry, checksums, padding, whole numbers of floating ones. */
#include <stdio.h>
#include <string.h>

static_assert(__builtin_stdc_bit_ceil(5u) == 8 && __builtin_clzg((unsigned char)1) == 7 && __builtin_ctzg(0u, 32) == 32);
static_assert(__builtin_bswap128((unsigned __int128)1) >> 120 == 1 && __builtin_uabs(-0x7fffffff - 1) == 0x80000000u && __builtin_add_overflow_p(10, 10, (_BitInt(5))0));

struct inner { char c; long double x; };
struct holes { char a; int b : 5; int : 3; int c : 9; double d; char e; struct inner f[2]; _Bool g; _BitInt(37) h; union { short s; int i; char t[3]; } u; };

static void dump(const char *what, const void *p, size_t n)
{
    printf("%s ", what);
    for (size_t i = 0; i < n; i++) printf("%02x", ((const unsigned char *)p)[i]);
    printf("\n");
}

static void vla(int n)
{
    struct { char a; int b; } s[n];
    memset(s, 0xff, sizeof s);
    __builtin_clear_padding(&s);
    dump("vla", s, sizeof s);
}

struct counted { int n; unsigned char many; int data[] __attribute__((counted_by(n))); };

int main(void)
{
    unsigned long carry = 1, a[3] = { -1ul, -1ul, 5 }, b[3] = { 0, 1, -7ul }, s[3];
    for (int i = 0; i < 3; i++) s[i] = __builtin_addcl(a[i], b[i], carry, &carry);
    printf("%lx %lx %lx %lu\n", s[0], s[1], s[2], carry);
    for (int i = 0; i < 3; i++) s[i] = __builtin_subcl(a[i], b[i], carry, &carry);
    printf("%lx %lx %lx %lu\n", s[0], s[1], s[2], carry);
    unsigned c1;
    unsigned long long c2;
    printf("%x", __builtin_addc(-1u, -1u, 1u, &c1)); printf(" %u", c1);
    printf(" %llx", __builtin_subcll(0, 0, 1, &c2)); printf(" %llu\n", c2);

    unsigned crc = -1u;
    unsigned short c16 = 0;
    unsigned char c8 = 0;
    unsigned long c64 = 0;
    for (const char *p = "123456789"; *p; p++) {
        crc = __builtin_rev_crc32_data8(crc, *p, 0x04c11db7);
        c16 = __builtin_crc16_data8(c16, *p, 0x1021);
        c8 = __builtin_crc8_data8(c8, *p, 0x07);
        c64 = __builtin_crc64_data8(c64, *p, 0x42f0e1eba9ea3693);
    }
    printf("%08x %04x %02x %016lx\n", ~crc, c16, c8, c64);
    printf("%08x %016lx %04x\n", __builtin_crc32_data32(1, 0x12345678, 0x04c11db7), __builtin_rev_crc64_data32(5, 0xdeadbeef, 0x1b), __builtin_rev_crc16_data16(7, 0xbeef, 0x8005));

    struct holes h;
    memset(&h, 0xff, sizeof h);
    __builtin_clear_padding(&h);
    dump("holes", &h, sizeof h);
    struct inner many[40];
    memset(many, 0xff, sizeof many);
    __builtin_clear_padding(&many);
    dump("many", &many[38], sizeof many[0]);
    vla(3);

    volatile double d = -2.5;
    volatile float f = 7.5f;
    volatile long double l = 1e12L + 0.5L;
    printf("%d %d %d %d", __builtin_iceil(d), __builtin_ifloor(d), __builtin_irint(d), __builtin_iround(d));
    printf(" %ld %ld %lld %lld\n", __builtin_lceilf(f), __builtin_lfloorf(f), __builtin_llceill(l), __builtin_llfloorl(l));
    int q;
    printf("%g", __builtin_remquo(29.0, 3.0, &q));
    printf(" %d %d %lu\n", q & 7, __builtin_iseqsig(d, -2.5), __builtin_ulabs(-5));
    printf("%d %g\n", __builtin_speculation_safe_value(5), __builtin_assoc_barrier(d + 1) - 1);

    static struct counted t = { 3, 0, { 1, 2, 3 } };
    *__builtin_counted_by_ref(t.data) = 2;
    printf("%d %d\n", t.n, _Generic(__builtin_counted_by_ref(t.data), int *: 1, default: 0));
    printf("%d\n", __builtin_counted_by_ref((&h)->u.t) == (void *)0);
    __builtin_prefetch(&t);
    __builtin_prefetch(&t, 1, 0);
    return 0;
}
