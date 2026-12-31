#!/usr/bin/env python3
"""Which of the headers' functions aren't there with -m32, since they take or give a register of 64 bits.

    scripts/only64.py [--check]

These are the names that GCC's headers have for x86-64 and not for the i386. Each of them stands between `#ifdef __x86_64__` and `#endif` in include/npkcee.
With --check that has to be so already. scripts/avx512.py writes its headers by this too.
"""
import glob, os, re, sys

HERE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "include", "npkcee")
NAMES = set("""__andn_u64 __bextr_u64 __bextri_u64 __blcfill_u64 __blci_u64 __blcic_u64 __blcmsk_u64 __blcs_u64 __blsfill_u64 __blsi_u64 __blsic_u64 __blsmsk_u64
    __blsr_u64 __bsfq __bsrq __bswapq __crc32q __lwpins64 __lwpval64 __lzcnt64 __popcntq __rolq __rorq __t1mskc_u64 __tzcnt_u64 __tzmsk_u64 _aadd_i64
    _aand_i64 _addcarry_u64 _addcarryx_u64 _andn_u64 _aor_i64 _axor_i64 _bextr_u64 _blsi_u64 _blsmsk_u64 _blsr_u64 _bzhi_u64 _clui _cmpccxadd_epi32
    _cmpccxadd_epi64 _directstoreu_u64 _fxrstor64 _fxsave64 _lzcnt_u64 _m_from_int64 _m_prefetchit0 _m_prefetchit1 _m_to_int64 _mm256_extract_epi64
    _mm256_insert_epi64 _mm256_loadrs_epi16 _mm256_loadrs_epi32 _mm256_loadrs_epi64 _mm256_loadrs_epi8 _mm256_mask_loadrs_epi16 _mm256_mask_loadrs_epi32
    _mm256_mask_loadrs_epi64 _mm256_mask_loadrs_epi8 _mm256_maskz_loadrs_epi16 _mm256_maskz_loadrs_epi32 _mm256_maskz_loadrs_epi64
    _mm256_maskz_loadrs_epi8 _mm512_loadrs_epi16 _mm512_loadrs_epi32 _mm512_loadrs_epi64 _mm512_loadrs_epi8 _mm512_mask_loadrs_epi16
    _mm512_mask_loadrs_epi32 _mm512_mask_loadrs_epi64 _mm512_mask_loadrs_epi8 _mm512_maskz_loadrs_epi16 _mm512_maskz_loadrs_epi32
    _mm512_maskz_loadrs_epi64 _mm512_maskz_loadrs_epi8 _mm_crc32_u64 _mm_cvt_roundi64_sd _mm_cvt_roundi64_sh _mm_cvt_roundi64_ss _mm_cvt_roundsd_i64
    _mm_cvt_roundsd_si64 _mm_cvt_roundsd_u64 _mm_cvt_roundsh_i64 _mm_cvt_roundsh_u64 _mm_cvt_roundsi64_sd _mm_cvt_roundsi64_ss _mm_cvt_roundss_i64
    _mm_cvt_roundss_si64 _mm_cvt_roundss_u64 _mm_cvt_roundu64_sd _mm_cvt_roundu64_sh _mm_cvt_roundu64_ss _mm_cvti64_sd _mm_cvti64_sh _mm_cvti64_ss
    _mm_cvtm64_si64 _mm_cvtsd_i64 _mm_cvtsd_si64 _mm_cvtsd_si64x _mm_cvtsd_u64 _mm_cvtsh_i64 _mm_cvtsh_u64 _mm_cvtsi128_si64 _mm_cvtsi128_si64x
    _mm_cvtsi64_m64 _mm_cvtsi64_sd _mm_cvtsi64_si128 _mm_cvtsi64_si64x _mm_cvtsi64_ss _mm_cvtsi64x_sd _mm_cvtsi64x_si128 _mm_cvtsi64x_si64 _mm_cvtsi64x_ss
    _mm_cvtss_i64 _mm_cvtss_si64 _mm_cvtss_si64x _mm_cvtss_u64 _mm_cvtt_roundsd_i64 _mm_cvtt_roundsd_si64 _mm_cvtt_roundsd_u64 _mm_cvtt_roundsh_i64
    _mm_cvtt_roundsh_u64 _mm_cvtt_roundss_i64 _mm_cvtt_roundss_si64 _mm_cvtt_roundss_u64 _mm_cvtts_roundsd_epi64 _mm_cvtts_roundsd_epu64
    _mm_cvtts_roundss_epi64 _mm_cvtts_roundss_epu64 _mm_cvtts_sd_epi64 _mm_cvtts_sd_epu64 _mm_cvtts_ss_epi64 _mm_cvtts_ss_epu64 _mm_cvttsd_i64
    _mm_cvttsd_si64 _mm_cvttsd_si64x _mm_cvttsd_u64 _mm_cvttsh_i64 _mm_cvttsh_u64 _mm_cvttss_i64 _mm_cvttss_si64 _mm_cvttss_si64x _mm_cvttss_u64
    _mm_cvtu64_sd _mm_cvtu64_sh _mm_cvtu64_ss _mm_extract_epi64 _mm_insert_epi64 _mm_loadrs_epi16 _mm_loadrs_epi32 _mm_loadrs_epi64 _mm_loadrs_epi8
    _mm_mask_loadrs_epi16 _mm_mask_loadrs_epi32 _mm_mask_loadrs_epi64 _mm_mask_loadrs_epi8 _mm_maskz_loadrs_epi16 _mm_maskz_loadrs_epi32
    _mm_maskz_loadrs_epi64 _mm_maskz_loadrs_epi8 _mm_popcnt_u64 _mm_set_pi64x _mm_stream_si64 _movrs_i16 _movrs_i32 _movrs_i64 _movrs_i8 _mulx_u64
    _pdep_u64 _pext_u64 _ptwrite64 _rdrand64_step _rdseed64_step _readfsbase_u32 _readfsbase_u64 _readgsbase_u32 _readgsbase_u64 _senduipi _stui
    _subborrow_u64 _testui _tile_loadconfig _tile_release _tile_storeconfig _tzcnt_u64 _urdmsr _uwrmsr _writefsbase_u32 _writefsbase_u64 _writegsbase_u32
    _writegsbase_u64 _wrssq _wrussq _xrstor64 _xrstors64 _xsave64 _xsavec64 _xsaveopt64 _xsaves64""".split())
FIRST, LAST = "#ifdef __x86_64__          // a register of 64 bits\n", "#endif\n"


def guarded(text):
    """`text` with those lines around each run of such functions and macros."""
    text = text.replace(LAST + FIRST, "")
    while FIRST in text:                    # what was there before
        before, rest = text.split(FIRST, 1)
        inside, after = rest.split("\n" + LAST, 1)
        text = before + inside + "\n" + after
    out, lines, i, within = [], text.splitlines(keepends=True), 0, False
    while i < len(lines):
        m = re.match(r"#define (_\w+)\(|[A-Za-z_][^;={}\"]*?\b(_\w+)\((?!\()[^;]*\{", lines[i])
        end = i + 1
        ours = bool(m) and (m[1] or m[2]) in NAMES
        if ours and m[1]:
            while lines[end - 1].endswith("\\\n"): end += 1
        elif ours and not lines[i].rstrip().endswith("}"):
            while lines[end - 1] != "}\n": end += 1
        if ours != within: out.append(FIRST if ours else LAST)
        within = ours
        out += lines[i:end]
        i = end
    return "".join(out + [LAST] * within)


def main():
    bad = 0
    for path in sorted(glob.glob(HERE + "/*.h")):
        text = open(path).read()
        now = guarded(text)
        if now == text: continue
        if "--check" in sys.argv: print(f"{os.path.basename(path)} has some that aren't between #ifdef and #endif"); bad = 1
        else: open(path, "w").write(now)
    return bad


if __name__ == "__main__":
    sys.exit(main())
