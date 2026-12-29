/* npkcee: level 3 of _FORTIFY_SOURCE, where the C library's checks also go by lengths that aren't known before the
   program runs. glibc has it for compilers that say they're GCC 12 or Clang 9, and npkcee says GCC 4.2. So glibc is
   asked for level 2 here, and then its two macros for how much room there is ask about the running program too.

   They're in <sys/cdefs.h>. If that's the one that asks for this header, it isn't that far yet, and the rest is done
   when the next one asks. */
#ifndef __NPKCEE_FEATURES_H

#if defined _FORTIFY_SOURCE && _FORTIFY_SOURCE > 2
#pragma push_macro("_FORTIFY_SOURCE")
#undef _FORTIFY_SOURCE
#define _FORTIFY_SOURCE 2
#include_next <features.h>
#pragma pop_macro("_FORTIFY_SOURCE")
#else
#include_next <features.h>
#endif

#if defined _FORTIFY_SOURCE && _FORTIFY_SOURCE > 2 && defined __USE_FORTIFY_LEVEL && __USE_FORTIFY_LEVEL == 2
#ifdef __glibc_objsize
#define __NPKCEE_FEATURES_H
#if _FORTIFY_SOURCE > 3
#warning _FORTIFY_SOURCE > 3 is treated like 3 on this platform
#endif
#undef __USE_FORTIFY_LEVEL
#define __USE_FORTIFY_LEVEL 3
#undef __bos0
#define __bos0(ptr) __builtin_dynamic_object_size (ptr, 0)
#undef __bos
#define __bos(ptr) __builtin_dynamic_object_size (ptr, 1)
#endif
#else
#define __NPKCEE_FEATURES_H
#endif

#endif
