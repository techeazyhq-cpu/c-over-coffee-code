#include <limits.h>
#include <stdio.h>

#include "compat_static.h"

STATIC_ASSERT(CHAR_BIT == 8, "this code needs 8-bit bytes");
STATIC_ASSERT(sizeof(int) >= 4, "int must be at least 32 bits");

#ifdef BREAK_IT
STATIC_ASSERT(sizeof(int) == 2, "this one fails on purpose");
#endif

int main(void)
{
    printf("__STDC_VERSION__ = %ldL, checks passed\n", (long)__STDC_VERSION__);
    return 0;
}
