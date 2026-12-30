// Functions for __float128, which GCC's libquadmath has: link with -lquadmath.
#ifndef __NPKCEE_QUADMATH_H
#define __NPKCEE_QUADMATH_H

#include <stddef.h>

typedef _Complex _Float128 __complex128;

extern __float128 acoshq(__float128), acosq(__float128), asinhq(__float128), asinq(__float128), atanhq(__float128), atanq(__float128),
    cbrtq(__float128), ceilq(__float128), coshq(__float128), cosq(__float128), erfcq(__float128), erfq(__float128), exp2q(__float128),
    expm1q(__float128), expq(__float128), fabsq(__float128), floorq(__float128), j0q(__float128), j1q(__float128), lgammaq(__float128),
    log10q(__float128), log1pq(__float128), log2q(__float128), logbq(__float128), logq(__float128), nearbyintq(__float128), rintq(__float128),
    roundq(__float128), sinhq(__float128), sinq(__float128), sqrtq(__float128), tanhq(__float128), tanq(__float128), tgammaq(__float128),
    truncq(__float128), y0q(__float128), y1q(__float128);
extern __float128 atan2q(__float128, __float128), copysignq(__float128, __float128), fdimq(__float128, __float128), fmaxq(__float128, __float128),
    fminq(__float128, __float128), fmodq(__float128, __float128), hypotq(__float128, __float128), nextafterq(__float128, __float128),
    powq(__float128, __float128), remainderq(__float128, __float128);
extern __float128 fmaq(__float128, __float128, __float128), frexpq(__float128, int *), ldexpq(__float128, int), modfq(__float128, __float128 *), nanq(const char *),
    remquoq(__float128, __float128, int *), scalblnq(__float128, long), scalbnq(__float128, int), jnq(int, __float128), ynq(int, __float128);
extern int finiteq(__float128), ilogbq(__float128), isinfq(__float128), isnanq(__float128), issignalingq(__float128), signbitq(__float128);
extern long lrintq(__float128), lroundq(__float128);
extern long long llrintq(__float128), llroundq(__float128);
extern void sincosq(__float128, __float128 *, __float128 *);
extern __float128 cabsq(__complex128), cargq(__complex128), cimagq(__complex128), crealq(__complex128);
extern __complex128 cexpiq(__float128), cpowq(__complex128, __complex128);
extern __complex128 cacoshq(__complex128), cacosq(__complex128), casinhq(__complex128), casinq(__complex128), catanhq(__complex128),
    catanq(__complex128), ccoshq(__complex128), ccosq(__complex128), cexpq(__complex128), clog10q(__complex128), clogq(__complex128),
    conjq(__complex128), cprojq(__complex128), csinhq(__complex128), csinq(__complex128), csqrtq(__complex128), ctanhq(__complex128),
    ctanq(__complex128);
extern __float128 strtoflt128(const char *, char **);
extern int quadmath_snprintf(char *, size_t, const char *, ...);

#undef FLT128_MAX
#define FLT128_MAX __FLT128_MAX__
#undef FLT128_MIN
#define FLT128_MIN __FLT128_MIN__
#undef FLT128_EPSILON
#define FLT128_EPSILON __FLT128_EPSILON__
#undef FLT128_DENORM_MIN
#define FLT128_DENORM_MIN __FLT128_DENORM_MIN__
#undef FLT128_MANT_DIG
#define FLT128_MANT_DIG __FLT128_MANT_DIG__
#undef FLT128_MIN_EXP
#define FLT128_MIN_EXP __FLT128_MIN_EXP__
#undef FLT128_MAX_EXP
#define FLT128_MAX_EXP __FLT128_MAX_EXP__
#undef FLT128_DIG
#define FLT128_DIG __FLT128_DIG__
#undef FLT128_MIN_10_EXP
#define FLT128_MIN_10_EXP __FLT128_MIN_10_EXP__
#undef FLT128_MAX_10_EXP
#define FLT128_MAX_10_EXP __FLT128_MAX_10_EXP__
#define HUGE_VALQ __builtin_huge_valq()
#define M_Eq 2.718281828459045235360287471352662498Q
#define M_LOG2Eq 1.442695040888963407359924681001892137Q
#define M_LOG10Eq 0.434294481903251827651128918916605082Q
#define M_LN2q 0.693147180559945309417232121458176568Q
#define M_LN10q 2.302585092994045684017991454684364208Q
#define M_PIq 3.141592653589793238462643383279502884Q
#define M_PI_2q 1.570796326794896619231321691639751442Q
#define M_PI_4q 0.785398163397448309615660845819875721Q
#define M_1_PIq 0.318309886183790671537767526745028724Q
#define M_2_PIq 0.636619772367581343075535053490057448Q
#define M_2_SQRTPIq 1.128379167095512573896158903121545172Q
#define M_SQRT2q 1.414213562373095048801688724209698079Q
#define M_SQRT1_2q 0.707106781186547524400844362104849039Q

#endif
