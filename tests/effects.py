#!/usr/bin/env python3
"""Is what an argument does done, and once? Every built-in function, macros of the headers, and what the language can work out early, against GCC and Clang.

    tests/effects.py [--keep DIR] [PATTERN]          only the calls that PATTERN is in

GCC has the names of its functions in it, and is asked for their types. Each function is called with something that counts in one argument after the other,
and then in all of them. CALLS has the ones that take any type, and expressions. Every count has to be what GCC's program counts, or Clang's. A call that
crashes has counted before that, since each has a process of its own.

The macros in npkcee's own headers are read too: each has to have its arguments in one place, but for constants and what only says a type.
"""
import concurrent.futures, glob, os, re, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CLANG = "/usr/lib/llvm-20/bin/clang"
OPTIONS = [["-O0"], ["-O2"], ["-O2", "-ffast-math"], ["-O1", "-fsanitize=undefined"], ["-O2", "-D_FORTIFY_SOURCE=3"]]
ROOM = 8            # what's counted in one call
# These take the process apart, or need a place that was made ready.
NOT_THESE = re.compile(r"longjmp|eh_return|unwind|va_arg_pack|va_start|va_end|va_copy|init_trampoline|adjust_tramp|nonlocal|update_setjmp|setjmp_|init_descr|adjust_descr|apply|"
                       r"profile_func|asan|tsan|ubsan|hwasan|memtag|GOMP|goacc|acc_|omp_|__builtin_ia32|__builtin___emutls|coro|gcov|cilk|chkp|_fork$|execv|execl|HARDEN|hardcfr|heap_|"
                       r"eh_|next_arg|saveregs|args_info|dwarf|init_heap|stack_restore|nested_ptr|gcc_nested|_sync_synch|cxa|Unwind|strub|tm_|_ITM|return$|preserve_access|isqrt|cexpi|_eq$|f16b$")
# npkcee says that a constant has to be there where GCC only finds out if the result is used. And neither has functions that the library hasn't.
WANTED = re.compile("has to be|not in the library|goes from 0 to 1")
# What's expected is only there for the optimizer, and GCC and Clang forget it when the value is a constant. npkcee does what it says, as for any argument.
# Clang works out which function dump_struct is to call for every line that it writes, and npkcee once.
KNOWN = re.compile(r"__builtin_expect(_with_probability)?\((1l?, #|#\(i\), 1\) \+)|__builtin_dump_struct|__builtin_nondeterministic_value")
VALUES = {"int": "1", "unsigned int": "1u", "long int": "1l", "long unsigned int": "1ul", "long long int": "1ll", "long long unsigned int": "1ull", "short unsigned int": "1",
          "unsigned char": "1", "short int": "1", "char": "'a'", "_Bool": "1", "__int128": "1", "__int128 unsigned": "1", "float": "1.5f", "double": "1.5", "long double": "1.5l",
          "_Float16": "1.5f16", "_Float32": "1.5f32", "_Float64": "1.5f64", "_Float128": "1.5f128", "__float128": "1.5f128", "_Float32x": "1.5f32x", "_Float64x": "1.5f64x",
          "_Decimal32": "1.5df", "_Decimal64": "1.5dd", "_Decimal128": "1.5dl", "_Decimal64x": "1.5d64x", "complex float": "(_Complex float) 1.5f", "complex double": "(_Complex double) 1.5",
          "complex long double": "(_Complex long double) 1.5l", "const char *": '"abc"', "char *": "buf", "wchar_t": "1", "const wchar_t *": 'L"abc"', "const int *": 'L"abc"'}

# `#` counts, and is followed by a value in brackets.
CALLS = """
__builtin_expect(#(i), #(1))
__builtin_expect(#(i), 1) + __builtin_expect(1, #(i))
__builtin_expect_with_probability(#(i), #(1), 0.9)
__builtin_constant_p(#(1))
__builtin_classify_type(#(1))
__builtin_object_size(#(buf), 0)
__builtin_dynamic_object_size(#(buf), 1)
__builtin_choose_expr(1, #(i), #(j))
__builtin_choose_expr(0, #(i), #(j))
__builtin_assume_aligned(#(buf), 16)
__builtin_assume_aligned(buf, 16, #(0))
__builtin_assume_aligned(#(buf), 16, #(8))
*(int *) __builtin_assume_aligned(#(buf), 16, #(0)) = 3
__builtin_assume_aligned(#(buf), 16, i++), #(i)
__builtin_add_overflow(#(i), #(j), #(&k))
__builtin_mul_overflow(#(i), #(l), #(&u))
__builtin_sub_overflow(#(1), #(2), #(&u))
__builtin_add_overflow_p(#(i), #(j), #(k))
__builtin_add_overflow_p(1, 2, #(k))
__builtin_mul_overflow_p(#(1), 2, (char) 0)
__builtin_sub_overflow_p(1, #(2), (_BitInt(9)) #(0))
__builtin_sadd_overflow(#(1), #(2), #(&k))
__builtin_umulll_overflow(#(1), #(2), #((unsigned long long *) buf))
__builtin_addc(#(1u), #(2u), #(1u), #(&w))
__builtin_subcl(#(1u), #(2u), #(1u), #(&u))
__builtin_isnan(#(1.5))
__builtin_isnan(#(d))
__builtin_isinf(#(f))
__builtin_isinf_sign(#(d))
__builtin_isfinite(#(d))
__builtin_isnormal(#(1.5f))
__builtin_iszero(#(d))
__builtin_issubnormal(#(d))
__builtin_issignaling(#(d))
__builtin_signbit(#(d))
__builtin_isgreater(#(d), #(1.5))
__builtin_isless(#(1.5), 2.5)
__builtin_isunordered(#(1.5), 2.5)
__builtin_isunordered(1.5, #(d))
__builtin_islessgreater(#(f), #(d))
__builtin_iseqsig(#(f), #(d))
__builtin_fpclassify(0, 1, 2, 3, 4, #(d))
__builtin_fpclassify(#(0), #(1), #(2), #(3), #(4), 1.5)
__builtin_fpclassify(#(0), #(1), #(2), #(3), #(4), d)
__builtin_complex(#(1.5), #(d))
__builtin_shuffle(#(v), #(v))
__builtin_shuffle(#(v), #(v), #(v))
__builtin_shufflevector(#(v), #(v), 0, 1, 4, 5)
__builtin_convertvector(#(v), VF)
__builtin_prefetch(#(buf))
__builtin_prefetch(#(buf), 1, 2)
__builtin_speculation_safe_value(#(i))
__builtin_speculation_safe_value(#(i), #(0))
__builtin_speculation_safe_value_4(#(i), #(0))
__builtin_assoc_barrier(#(i))
__builtin_assoc_barrier(#(d))
__builtin_clear_padding(#(&s))
__builtin___clear_cache(#((char *) buf), #((char *) buf))
__builtin_alloca(#(16))
__builtin_alloca_with_align(#(16), 128)
__builtin_alloca_with_align_and_max(#(16), 128, 64)
__builtin_extract_return_addr(#((void *) buf))
__builtin_frob_return_addr(#((void *) buf))
__builtin_extend_pointer(#((void *) buf))
__builtin_tgmath(__builtin_sinf, __builtin_sin, __builtin_sinl, #(d))
__builtin_tgmath(__builtin_powf, __builtin_pow, __builtin_powl, #(f), #(2))
__builtin_bswap32(#(1)) + __builtin_bswap64(#(l))
__builtin_bswap128(#(1))
__builtin_clzg(#(0u), #(7))
__builtin_clzg(#(1u), #(7))
__builtin_clzg(#(u), #(i))
__builtin_ctzg(#(0u), #(i))
__builtin_popcountg(#(7u))
__builtin_stdc_rotate_left(#(1u), #(3))
__builtin_stdc_rotate_right(#(u), #(3))
__builtin_stdc_bit_ceil(#(5u))
__builtin_stdc_first_leading_one(#(u))
__builtin_crc32_data8(#(1), #(2), 0x4c11db7)
__builtin_has_attribute(#(i), aligned)
__builtin_types_compatible_p(typeof(#(i)), int)
__builtin_offsetof(struct S, a[#(1)])
__builtin_cpu_supports("sse2"), #(1)
__builtin_uabs(#(-3)) + __builtin_uabs(#(i))
__builtin_iceil(#(1.5)) + __builtin_llfloorf(#(f))
__builtin_strlen(#("abc"))
__builtin_strlen(&"abc"[#(1)])
__builtin_strlen(i ? #("abc") : #("de"))
__builtin_strcmp(#("a"), "a")
__builtin_strcmp("a", #("b"))
__builtin_strcmp(#(str), str)
__builtin_strncmp("a", "b", #(0))
__builtin_strncmp(#("a"), #("b"), 0)
__builtin_memcmp(#("a"), #("b"), 0)
__builtin_memcmp("a", "b", #(1))
__builtin_memcpy(#(buf), #(buf), 0)
__builtin_memcpy(#(buf), "abc", #(0))
__builtin_memmove(#(buf), #(buf), #(3))
__builtin_memset(#(buf), #(0), #(0))
__builtin_memset(buf, 0, #(0))
__builtin_memchr("abc", #('b'), #(3))
__builtin_memchr(#(buf), 1, 0)
__builtin_strchr(#("abc"), #('b'))
__builtin_strchr("abc", #(0))
__builtin_strstr(#(str), #(""))
__builtin_strstr(#(str), "")
__builtin_strspn(#(str), "")
__builtin_strspn("", #(str))
__builtin_strcspn("", #(str))
__builtin_strpbrk(#(str), "")
__builtin_strncpy(#(buf), #("abc"), 0)
__builtin_strncat(#(buf), #("abc"), 0)
__builtin_strncat(#(buf), "", #(3))
__builtin_strcat(#(buf), #(""))
__builtin_strcpy(#(buf), #(""))
__builtin_printf("", #(1))
__builtin_printf(#(""))
__builtin_printf("abc", #(1), #(2))
__builtin_printf("%s", #(""))
__builtin_printf("%s\\n", #("x"))
__builtin_printf("%c", #('x'))
__builtin_snprintf(#(buf), #(0), "abc", #(1))
__builtin_snprintf(0, 0, "%d", #(1))
__builtin_sprintf(#(buf), "abc", #(1))
__builtin_sprintf(#(buf), "%s", #("abc"))
__builtin_pow(#(d), 0.0)
__builtin_pow(1.0, #(d))
__builtin_pow(#(d), #(2.0))
__builtin_powi(#(d), 0)
__builtin_powi(#(d), #(0))
__builtin_ldexp(#(0.0), #(3))
__builtin_ldexp(#(d), 0)
__builtin_frexp(#(1.5), #(&k))
__builtin_modf(#(1.5), #(&d))
__builtin_remquo(#(1.5), #(1.0), #(&k))
__builtin_sincos(#(0.0), #(&d), #(&d))
__builtin_fmin(#(1.5), 2.5) + __builtin_fmax(1.5, #(2.5))
__builtin_fmod(#(1.5), 1.0)
__builtin_copysign(#(d), #(1.0))
__builtin_copysign(1.0, #(d))
__builtin_fabs(#(-1.5))
__builtin_abs(#(-1)) + __builtin_labs(#(l))
__builtin_carg(#(0.0)) + __builtin_cabs(#(0.0))
__builtin_creal(#(1.5)) + __builtin_cimag(#(1.5))
__builtin_cimag(#(d))
__builtin_conj(#(1.5))
__builtin_nan(#(""))
__builtin_nans(#(""))
__builtin_isdigit(#('1')) + __builtin_isascii(#('1')) + __builtin_toascii(#('1'))
__builtin_toupper(#('a'))
__builtin_free(#((void *) 0))
__builtin_malloc(#(0))
__builtin_calloc(#(0), #(3))
__builtin_realloc(#((void *) 0), #(0))
__builtin_ffs(#(0)) + __builtin_ctz(#(1)) + __builtin_parity(#(0))
__sync_fetch_and_add(#(&k), #(1))
__sync_fetch_and_add(#(&k), #(0))
__sync_fetch_and_and(&k, #(-1))
__sync_nand_and_fetch(#(&k), #(1))
__sync_bool_compare_and_swap(#(&k), #(1), #(2))
__sync_val_compare_and_swap(#(&k), #(1), #(2))
__sync_lock_test_and_set(#(&k), #(1))
__sync_lock_release(#(&k))
__sync_lock_release(&k, #(1))
__sync_fetch_and_add(&k, 1, #(2))
__sync_fetch_and_add_4(#(&k), #(1))
__sync_val_compare_and_swap(&k, 1, 2, #(3))
__sync_bool_compare_and_swap_8(#(&l), #(1), #(2))
__atomic_load_n(#(&k), #(5))
__atomic_store_n(#(&k), #(1), #(5))
__atomic_exchange_n(#(&k), #(1), #(5))
__atomic_compare_exchange_n(#(&k), #(&j), #(1), #(0), #(5), #(5))
__atomic_compare_exchange_n(&k, &j, 1, #(1), 5, 5)
__atomic_load(#(&k), #(&j), #(5))
__atomic_store(#(&k), #(&j), #(5))
__atomic_exchange(#(&k), #(&j), #(&i), #(5))
__atomic_compare_exchange(#(&k), #(&j), #(&i), #(0), #(5), #(5))
__atomic_load(#(&s), #(&s2), #(5))
__atomic_store(#(&s), #(&s2), #(5))
__atomic_exchange(#(&s), #(&s2), #(&s2), #(5))
__atomic_compare_exchange(#(&s), #(&s2), #(&s2), #(0), #(5), #(5))
__atomic_fetch_add(#(&k), #(0), #(5))
__atomic_add_fetch(#(&k), #(1), #(5))
__atomic_fetch_nand(#(&k), #(1), #(5))
__atomic_fetch_add_8(#(&l), #(1), #(5))
__atomic_test_and_set(#(&k), #(5))
__atomic_clear(#((_Bool *) buf), #(5))
__atomic_thread_fence(#(5))
__atomic_signal_fence(#(5))
__atomic_thread_fence(#(0))
__atomic_is_lock_free(4, #(&k))
__atomic_is_lock_free(#(4), #(&k))
__atomic_is_lock_free(3, #(&k))
__atomic_is_lock_free(i, #(&k))
__atomic_always_lock_free(4, #(&k))
__atomic_always_lock_free(3, #((void *) 0))
atomic_load(#(&ai))
atomic_load_explicit(#(&ai), #(memory_order_relaxed))
atomic_store(#(&ai), #(1))
atomic_exchange(#(&ai), #(1))
atomic_compare_exchange_strong(#(&ai), #(&j), #(1))
atomic_compare_exchange_weak_explicit(#(&ai), #(&j), #(1), #(memory_order_seq_cst), #(memory_order_relaxed))
atomic_fetch_sub(#(&ai), #(1))
atomic_init(#(&ai), #(1))
atomic_is_lock_free(#(&ai))
atomic_flag_test_and_set(#(&flag))
atomic_flag_clear_explicit(#(&flag), #(memory_order_release))
atomic_thread_fence(#(memory_order_seq_cst))
kill_dependency(#(i))
ai += #(1)
*#(&ai) -= #(1)
*#(&ai) *= #(1)
(*#(&ai))++
--*#(&ai)
stdc_leading_zeros(#(1u))
stdc_bit_width(#(u))
stdc_has_single_bit(#(u))
stdc_bit_floor(#(0u))
ckd_add(#(&k), #(1), #(2))
ckd_mul(#(&u), #(i), #(l))
isnan(#(d)) + isinf(#(f)) + signbit(#(1.5l)) + fpclassify(#(1.5))
isgreater(#(1.5), #(d)) + isunordered(#(f), #(d))
sin(#(d))
pow(#(f), #(2))
fma(#(f), #(d), #(1.5l))
isalpha(#('a')) + toupper(#('a')) + tolower(#('A'))
strcpy(#(buf), #("abc"))
strncpy(#(buf), #("abc"), #(4))
memcpy(#(buf), #("abc"), #(4))
memset(#(buf), #(0), #(4))
snprintf(#(buf), #(4), "%d", #(1))
sprintf(#(buf), "%d", #(1))
strcat(#(buf), #("abc"))
offsetof(struct S, a[#(1)])
assert(#(1))
va_arg(*#(&list), int)
sizeof(#(i))
sizeof(int[#(i)])
sizeof(int[#(3)])
sizeof(int[2][#(i)])
sizeof(int (*)[#(i)])
sizeof(typeof(int[#(i)]))
sizeof(typeof(#(i)))
sizeof((int (*)[#(i)]) buf)
sizeof(*(int (*)[#(i)]) buf)
sizeof((*(int (*)[#(i)]) buf)[0])
sizeof(struct { int m; }) + #(1)
_Alignof(#(i))
_Alignof(int[#(i)])
(typeof(#(i))) #(j)
(typeof(int (*)[#(i)])) #(buf)
(void) (int (*)[#(i)]) buf
(int (*)[#(i)]) buf == (int (*)[#(i)]) buf
_Generic(#(i), int: #(1), default: #(2))
_Generic(#(1.5), int: #(1), default: #(2))
({ typeof(int[#(i)]) q; sizeof q; })
({ int q[#(i)]; sizeof q; })
({ int q[#(i)][#(j)]; sizeof q[0]; })
({ typedef int Q[#(i)]; Q q; sizeof q; })
({ typedef int Q[#(i)]; 0; })
({ extern int q[]; int (*p)[#(i)] = (void *) buf; sizeof *p; })
({ int (*p)[#(i)]; 0; })
({ int q[3] = { #(1), #(2) }; q[0]; })
({ int q[3] = { [0] = #(1), [1] = #(2), [2] = #(3) }; 0; })
({ int q[] = { [0 ... 2] = #(1) }; q[0]; })
({ struct S q = { .n = #(1), .a = { #(2), #(3) } }; q.n; })
({ struct S q = { #(1) }; 0; })
({ struct S q = #(s); 0; })
({ static int q[1]; q[#(0)]; })
({ const int q = #(1); 0; })
({ if (0) #(1); if (#(0)) #(1); else #(2); 0; })
({ while (#(0)) #(1); do #(1); while (#(0)); 0; })
({ for (#(1); #(0); #(2)) #(3); 0; })
({ switch (#(1)) { case 1: #(1); break; default: #(2); } 0; })
({ switch (#(1)) { } 0; })
({ switch (#(5)) case 1: #(1); 0; })
({ goto *#(&&there); there: 0; })
({ __asm__("" : : "r"(#(1)), "i"(3)); 0; })
({ __asm__("" : "=r"(*#(&k))); 0; })
({ __asm__("" : "+m"(buf[#(1)])); 0; })
({ __asm__("" : "+r"(buf[#(1)])); 0; })
({ [[gnu::assume(#(1))]]; 0; })
({ __attribute__((assume(#(i) == 1))); 0; })
({ int (*fun)(int) = put; fun(#(1)); })
(#(&put))(#(1))
(*#(&put))(#(1))
put(#(1)) + put(#(2))
half(#(1), #(2), #(3))
none(#(1))
pure(#(1))
pure(#(1)) * 0
fixed(#(1))
odd(#(1))
#(put)(1) * 0
#(i) * 0
0 * #(i)
#(i) & 0
#(i) | -1
#(i) % 1
#(i) - #(i)
#(i) ^ #(i)
#(i) == #(i)
#(i) / 1 + #(i) * 1
0 / #(i)
0 % #(i)
0 << #(1)
#(0) << #(1)
#(u) >= 0
#(u) < 0
#(1) && 0
#(0) && #(1)
#(0) || #(1)
#(1) || #(1)
0 && #(1)
1 || #(1)
#(1) || 1
!#(1)
!(#(1), 0)
#(1) ? #(1) : #(2)
#(0) ? #(1) : #(2)
1 ? #(1) : #(2)
0 ? #(1) : #(2)
#(1) ?: #(2)
#(0) ?: #(2)
1 ?: #(2)
#(i) ? 3 : 3
(#(i), 3)
(#(i), #(j), 3) * 0
(void) #(i)
(_Bool) #(1)
(_Bool) #(&k)
(char) #(300)
(void *) #(l) == 0
&*#(&k)
&#(&s)->n
&#(&s)->a[#(1)]
&buf[#(1)] == buf
#(buf) == #(buf)
#(buf) - #(buf)
#(buf) && 1
#(put) == 0
#("abc")[#(1)]
"abc"[#(1)]
#(1)["abc"]
#(s).n
#(s).a[#(1)]
#(&s)->b
mk(#(1)).n
mk(#(1)).a[#(1)]
(mk(#(1)), 1)
(#(&s)->b = #(5))
#(&s)->b += #(5)
#(&s)->b++
--#(&s)->b
(#(&s)->b = 5) * 0
buf[#(1)] = #(2)
buf[#(1)] += #(2)
buf[#(1)]++
buf[#(1)] = buf[#(2)] = #(3)
buf[#(1)] *= 0
buf[#(1)] &= 0
buf[#(1)] += 0
buf[#(1)] *= 1
*#(&k) = *#(&k)
*#(&s) = *#(&s)
*#(&s) = (struct S) { #(1), .b = #(2) }
(struct S) { .n = #(1), .a[#(1)] = 3 }
(struct S) { #(1), { #(2) } }.n
(int[]) { #(1), #(2) }[#(0)]
(int[2]) { [0] = #(1), [1] = #(3) }[0]
&(struct S) { #(1) } == 0
#(v)[#(1)]
v[#(1)] = #(3)
v[#(1)] += #(3)
(V) { #(1), #(2) }
#(v) * 0
#(v) == #(v)
#(1) ? #(v) : #(v)
#(v) << #(2)
__real__ #(z)
__imag__ #(z)
__imag__ #(d)
__real__ #(1)
~#(z)
#(z) * 0
#(z) == #(z)
z *= #(2.0)
#(z) / #(z)
(double) #(z)
(_Bool) #(z)
#(d) * 0.0
#(d) - #(d)
#(d) != #(d)
0.0 * #(d)
#(d) * 1.0 + 0.0 * #(f)
(int) #(1.5)
(float) #(1.5) * 0
d = #(1.5), d *= #(1.0)
#(big) * 0
#(big) + #(big)
big <<= #(3)
big += #(1)
*#(&big) *= #(3)
(_BitInt(200)) #(1) == #(big)
#(dd) + #(dd)
#(dd) * 0
#(i) + (__extension__ #(j))
({ #(1); })
({ #(1); #(2); }) * 0
({ int q = #(1); q; }) + #(2)
sizeof ({ #(1); })
({ typeof(#(1)) q = #(2); q; })
({ __auto_type q = #(1); q; })
({ auto int in(int); int in(int a) { return a + #(1); } in(#(2)); })
__builtin_elementwise_abs(#(i))
__builtin_elementwise_abs(#(-3))
__builtin_elementwise_max(#(1), #(2))
__builtin_elementwise_min(#(v), #(v))
__builtin_elementwise_add_sat(#(i), #(1))
__builtin_elementwise_popcount(#(7))
__builtin_elementwise_fma(#(d), #(d), #(1.5))
__builtin_elementwise_ceil(#(d))
__builtin_elementwise_fmod(#(d), #(d))
__builtin_reduce_add(#(v))
__builtin_reduce_max(#(v))
__builtin_rotateleft32(#(u), #(3))
__builtin_rotateleft8(#(1), 0)
__builtin_rotateright64(1, #(3))
__builtin_bitreverse16(#(5))
__builtin_bitreverse64(#(u))
__builtin_align_up(#(17), #(16))
__builtin_align_up(#(u), #(16))
__builtin_align_down(#((char *) buf), #(16))
__builtin_is_aligned(#((char *) buf), #(16))
__builtin_is_aligned(#(16), 1)
__builtin_unpredictable(#(i))
__builtin_addressof(*#(&k))
__builtin_launder(#(&k))
__builtin_bit_cast(float, #(1))
__builtin_preserve_access_index(#(i))
__builtin_canonicalize(#(d))
__builtin_isfpclass(#(d), 3)
__builtin_isfpclass(#(1.5), 3)
__builtin_nondeterministic_value(#(i))
__builtin_memcpy_inline(#(buf), #("abc"), 0)
__builtin_memcpy_inline(#(buf), #("abc"), 4)
__builtin_memset_inline(#(buf), #(1), 0)
__builtin_memset_inline(#(buf), #(1), 4)
__builtin_char_memchr(#("abc"), #('b'), #(3))
__builtin_assume_separate_storage(#(buf), #(&k))
__builtin_alloca_uninitialized(#(16))
__builtin_annotation(#(i), "x")
__builtin_clzs(#(1)) + __builtin_ctzs(#(1))
__builtin_function_start(put), #(1)
__builtin_nontemporal_load(#(&k))
__builtin_nontemporal_store(#(1), #(&k))
__builtin_addcb(#(1), #(2), #(1), #((unsigned char *) buf))
__builtin_subcs(#(1), #(2), #(1), #((unsigned short *) buf))
__builtin_dump_struct(#(&s), #(&printf))
__arithmetic_fence(#(d))
__atomic_fetch_max(#(&k), #(1), #(5))
__atomic_min_fetch(#(&k), #(1), #(5))
__sync_swap(#(&k), #(1))
__sync_fetch_and_umax(#(&w), #(1))
__c11_atomic_init(#(&ai), #(1))
__c11_atomic_load(#(&ai), #(5))
__c11_atomic_store(#(&ai), #(1), #(5))
__c11_atomic_exchange(#(&ai), #(1), #(5))
__c11_atomic_compare_exchange_strong(#(&ai), #(&k), #(1), #(5), #(5))
__c11_atomic_fetch_add(#(&ai), #(1), #(5))
__c11_atomic_fetch_min(#(&ai), #(1), #(5))
__c11_atomic_is_lock_free(#(4))
__c11_atomic_thread_fence(#(5))
""".strip().splitlines()

BEFORE = r"""
#include <assert.h>
#include <ctype.h>
#include <fenv.h>
#include <limits.h>
#include <math.h>
#include <stdarg.h>
#include <stdatomic.h>
#include <stdbit.h>
#include <stdckdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tgmath.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>
struct S { int n; int a[4]; unsigned b : 5; long l[2]; };
typedef int V __attribute__((vector_size(16)));
typedef float VF __attribute__((vector_size(16)));
static volatile int *n;
static int i = 1, j = 2, k = 3;
static long l = 4;
static unsigned long u = 5;
static unsigned w;
static float f = 1.5f;
static double d = 2.5;
static _Complex double z = 1.5;
static _BitInt(200) big = 3;
DECIMAL
static V v = { 1, 2, 3, 0 };
static struct S s, s2;
static _Atomic int ai;
static atomic_flag flag;
static va_list list;
static _Alignas(64) int buf[1024];
static char str[8] = "abc";
static __attribute__((noinline)) int put(int a) { return a + i; }
static __attribute__((noinline)) struct S mk(int a) { struct S r = { a }; return r; }
static int half(int a, int b, int c) { return b; }
static void none(int a) { }
static __attribute__((noinline, pure)) int pure(int a) { return a + i; }
static __attribute__((noinline, const)) int fixed(int a) { return a * 3; }
static inline __attribute__((always_inline)) int odd(int a) { return 0; }
"""
AFTER = r"""
int main(void) {
    n = mmap(0, sizeof(int) * ROOM * (COUNT + 1), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    int out = dup(1);
    freopen("/dev/null", "r", stdin);
    freopen("/dev/null", "w", stdout);
    freopen("/dev/null", "w", stderr);
    int running = 0;
    for (int t = 0; t < COUNT; t++) {
        if (!all[t]) continue;
        if (running == 12) { wait(0); running--; }
        if (!fork()) { alarm(2); all[t](); _exit(0); }
        running++;
    }
    while (wait(0) > 0) ;
    FILE *to = fdopen(out, "w");
    for (int t = 0; t < COUNT; t++) {
        if (!all[t]) continue;
        fprintf(to, "%d", t);
        for (int c = 0; c < ROOM; c++) fprintf(to, " %d", n[t * ROOM + c]);
        fprintf(to, "\n");
    }
    fclose(to);
    return 0;
}
"""


def run(words, **more): return subprocess.run(words, capture_output=True, text=True, errors="replace", env={**os.environ, "LC_ALL": "C"}, **more)


def split(text):
    parts, deep, now = [], 0, ""
    for c in text:
        deep += (c in "([") - (c in ")]")
        if c == "," and not deep: parts.append(now.strip()); now = ""
        else: now += c
    return parts + [now.strip()] if now.strip() else parts


# The calls of GCC's own functions, with what counts in one place and in all.
def functions():
    inside = open(run(["gcc", "-print-prog-name=cc1"]).stdout.strip(), "rb").read()
    names = sorted({m.decode() for m in re.findall(rb"\0(__builtin_\w+)(?=\0)", inside)})
    names = [n for n in names if not NOT_THESE.search(n)]
    text = "struct Z;\n" + "".join(f"enum {{ e{i} = _Generic((typeof({n}) *)0, struct Z *: 1) }};\n" for i, n in enumerate(names))
    said = run(["gcc", "-w", "-fmax-errors=0", "-fno-diagnostics-color", "-x", "c", "-", "-fsyntax-only"], input=text).stderr
    calls = []
    for m in re.finditer(r"<stdin>:(\d+):\d+: error: '_Generic' selector of type '(.*?)' is not", said):
        whole = re.fullmatch(r"(.*?) ?\(\*\)\((.*)\)", m[2])
        if not whole or whole[2] == "void" or not whole[2]: continue
        takes = [re.sub(r" ?\{aka.*?\}", "", t) for t in split(whole[2])]
        values = [VALUES.get(t, "(void *) buf" if t.endswith("*") else None) for t in takes if t != "..."]
        if None in values or not values or len(values) > ROOM: continue
        name = names[int(m[1]) - 2]
        for at in [[a] for a in range(len(values))] + [range(len(values))] * (len(values) > 1):
            calls.append(f"{name}({', '.join(f'#({v})' if a in at else v for a, v in enumerate(values))})")
    return calls


# What a macro has more than once or not at all, and may: constants, one of several branches, types, and variables that it writes to. <tgmath.h> asks for types.
MAY = re.compile(r"_mm_(shuffle|b?s[lr]li_si128|prefetch)\w* (__n|__p)|__NPKCEE_S[RL]L __n|__NPKCEE_GATHER __type|_MM_TRANSPOSE4_PS |__npkcee_atomic_value object")


# The text without what only its type counts of: sizeof(...), typeof(...) and what _Generic looks at.
def worked_out(text):
    kept, i = "", 0
    for m in iter(lambda: re.compile(r"\b(sizeof|__typeof__|typeof|_Alignof|__alignof__|_Generic)\s*\(").search(text, i), None):
        kept += text[i:m.start()]
        i, deep = m.end(), 1
        while i < len(text) and deep and not (m[1] == "_Generic" and deep == 1 and text[i] == ","): deep += (text[i] == "(") - (text[i] == ")"); i += 1
    return kept + text[i:]


def headers():
    bad = count = 0
    for path in sorted(glob.glob(ROOT + "/include/**/*.h", recursive=True)):
        if path.endswith("/tgmath.h"): continue
        for m in re.finditer(r"^[ \t]*#[ \t]*define[ \t]+(\w+)\(([^)]*)\)(.*)$", open(path).read().replace("\\\n", " "), re.M):
            count += 1
            body = worked_out(re.sub(r"/\*.*?\*/|//.*", "", m[3]))
            for name in (p.strip() for p in m[2].split(",")):
                times = len(re.findall(rf"(?<![\w.#]){re.escape(name)}\b", body)) if name.isidentifier() else 1
                if times != 1 and not MAY.search(f"{m[1]} {name}"): print(f"{os.path.relpath(path, ROOT)}: {m[1]} has {name} {times} times"); bad += 1
    print(f"{count} macros in npkcee's headers: " + (f"{bad} arguments are wrong" if bad else "each works its arguments out once"))
    return bad


def program(calls, left_out):
    lines, there = [], []
    for t, call in enumerate(calls):
        if t in left_out: there.append("0"); lines.append(""); continue
        parts, text = call.split("#("), ""
        for c, part in enumerate(parts): text += part if c == 0 else f"(n[{t * ROOM + c - 1}]++, " + part
        # A plain (a, b) can't be written to, or have its address taken: only what it points to can. Every second one does something with the result.
        lines.append(f"static void t{t}(void) {{ __auto_type q = ({text}); __asm__(\"\" : : \"r\"(&q) : \"memory\"); }}" if t % 2 else f"static void t{t}(void) {{ (void) ({text}); }}")
        there.append(f"t{t}")
    before = BEFORE.splitlines()
    text = "\n".join(before + lines) + f"\n#define COUNT {len(calls)}\n#define ROOM {ROOM}\nstatic void (*const all[])(void) = {{ {', '.join(there)} }};\n{AFTER}"
    return text, len(before) + 1


# What each call counts, by its number. A call that this compiler refuses isn't there.
def counts(cc, options, calls, folder, name, known={}):
    many = {"gcc": ["-fmax-errors=0"], "clang": ["-ferror-limit=0"]}.get(name, ["-fmax-errors=0"])
    base = f"{folder}/{name}-{'_'.join(o.strip('-').replace('=', '_') for o in options)}"
    left_out, refused = set(known), dict(known)
    for _ in range(30):
        text, first = program(calls, left_out)
        if name == "clang": text = text.replace("DECIMAL", "static double dd = 1.5;")
        else: text = text.replace("DECIMAL", "static _Decimal64 dd = 1.5dd;")
        open(base + ".c", "w").write(text)
        r = run([*cc, *options, "-std=gnu23", "-w", *many, "-o", base, base + ".c", "-lm"])
        if r.returncode == 0: break
        wrong = {int(m[1]) - first: m[2] for m in re.finditer(re.escape(base) + r"\.c:(\d+):\d+: (?:fatal |internal compiler )?error: (.*)", r.stderr)}
        wrong = {t: why for t, why in wrong.items() if 0 <= t < len(calls) and t not in left_out}
        if not wrong:
            # What the linker can't find is left out with everything that calls it.
            lost = set(re.findall(r"undefined (?:reference to|symbol:) [`'\"]?(\w+)", r.stderr))
            wrong = {t: "not in the library" for t, c in enumerate(calls) if t not in left_out and any(re.search(rf"\b(__builtin_)?{re.escape(x)}\b", c) for x in lost)}
            wrong |= {int(t): "not in the library" for t in re.findall(r"(?:in function `|:\()t(\d+)", r.stderr) if lost and int(t) not in left_out}
        # LLVM crashes on one of them, and says on which.
        if not wrong: wrong = {int(m[1]): "it crashes" for m in re.finditer(r"on function [\"']@?t(\d+)", r.stderr)}
        if not wrong: sys.exit(f"{' '.join(cc + options)} stops at {base}.c:\n{r.stderr[:1500]}")
        left_out |= set(wrong); refused |= wrong
    else: sys.exit(f"{' '.join(cc + options)} has no end of mistakes in {base}.c")
    said = run([base], timeout=100).stdout
    return {int(line.split()[0]): line.split()[1:] for line in said.splitlines()}, refused


def main():
    words = sys.argv[1:]
    keep = None
    if "--keep" in words: at = words.index("--keep"); keep = words[at + 1]; del words[at:at + 2]
    wrong = 0 if words else headers()
    calls = CALLS + functions()
    if words: calls = [c for c in calls if words[0] in c]
    calls = [c for c in calls for _ in "ab"]
    ccs = {"npkcee": [ROOT + "/build/npkcee"], "gcc": ["gcc"], "clang": [CLANG]}
    bad = 0
    with tempfile.TemporaryDirectory() as folder, concurrent.futures.ThreadPoolExecutor(8) as pool:
        if keep: os.makedirs(keep, exist_ok=True); folder = keep
        # What a compiler refuses is found once, and left out from the start with the other options.
        jobs = {(name, 0): pool.submit(counts, cc, OPTIONS[0], calls, folder, name) for name, cc in ccs.items()}
        known = {name: jobs[name, 0].result()[1] for name in ccs}
        jobs |= {(name, i): pool.submit(counts, cc, options, calls, folder, name, known[name]) for i, options in enumerate(OPTIONS) if i for name, cc in ccs.items()}
        for i, options in enumerate(OPTIONS):
            (ours, refused), (gccs, _), (clangs, _) = (jobs[name, i].result() for name in ccs)
            for t, call in enumerate(calls):
                others = [o[t] for o in (gccs, clangs) if t in o]
                if t in ours and (not others or ours[t] in others): continue
                if t not in ours and not others: continue
                used = call.count("#(")
                what = "counts " + " ".join(ours[t][:used]) if t in ours else "refused: " + refused[t]
                clangs_own = re.match("__(c11|arith|sync_swap)|__builtin_(element|reduce|rotate|bitrev|align|is_al)", call)
                if t not in ours and (t not in gccs and not clangs_own or WANTED.search(refused[t])) or t in ours and KNOWN.match(call): continue        # the first are those of GCC's that only Clang takes
                print(f"{' '.join(options)}: {call}{', and its result is used' if t % 2 else ''}\n    npkcee {what}, GCC {' '.join(gccs[t][:used]) if t in gccs else 'refuses it'}, Clang {' '.join(clangs[t][:used]) if t in clangs else 'refuses it'}")
                bad += 1
    print(f"{len(calls) // 2} calls with {len(OPTIONS)} sets of options: " + (f"{bad} are wrong" if bad else "each does what it says, as often as it says"))
    return bad + wrong > 0


if __name__ == "__main__": sys.exit(main())
