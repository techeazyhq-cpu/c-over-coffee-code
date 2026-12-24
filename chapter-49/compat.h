#ifndef COMPAT_H
#define COMPAT_H

/* One header that lets the same source build as C11, C17 or C23.
   Every other file includes this and uses the names below. */

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
    /* C23 or newer: bool, true, false and nullptr are keywords. */
    #define NODISCARD [[nodiscard]]
    #define NULL_POINTER nullptr
#else
    #include <stdbool.h>
    #include <stddef.h>
    #define NULL_POINTER NULL
    #if defined(__GNUC__)
        #define NODISCARD __attribute__((warn_unused_result))
    #else
        #define NODISCARD
    #endif
#endif

/* Test for a header before you include it. */
#if defined(__has_include)
    #if __has_include(<stdbit.h>)
        #include <stdbit.h>
        #define HAVE_STDBIT 1
    #endif
#endif

#ifndef HAVE_STDBIT
    #define HAVE_STDBIT 0
#endif

#endif
