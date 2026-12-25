#ifndef COMPAT_STATIC_H
#define COMPAT_STATIC_H

/* Exercise 35: STATIC_ASSERT(condition, message) for C11, C17 and C23.
   _Static_assert exists in all three. In C23 it is still allowed (static_assert
   is the new keyword spelling), so one macro covers every standard. */

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
    #define STATIC_ASSERT(condition, message) _Static_assert(condition, message)
#else
    /* Older compilers: a negative array size stops the build. */
    #define STATIC_ASSERT_JOIN2(a, b) a##b
    #define STATIC_ASSERT_JOIN(a, b) STATIC_ASSERT_JOIN2(a, b)
    #define STATIC_ASSERT(condition, message) \
        typedef char STATIC_ASSERT_JOIN(static_assert_line_, __LINE__) \
            [(condition) ? 1 : -1]
#endif

#endif
