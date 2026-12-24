#include <stdio.h>

int main(void)
{
#ifdef __STDC_VERSION__
    printf("__STDC_VERSION__ = %ldL\n", (long)__STDC_VERSION__);
#else
    puts("__STDC_VERSION__ is not defined (this is C89 or older)");
#endif

#ifdef __STDC_NO_VLA__
    puts("variable length arrays: not supported");
#endif
#ifdef __STDC_NO_THREADS__
    puts("<threads.h>: not supported");
#endif
#ifdef __STDC_NO_ATOMICS__
    puts("<stdatomic.h>: not supported");
#endif
#ifdef __STDC_LIB_EXT1__
    puts("Annex K (the _s functions): supported");
#else
    puts("Annex K (the _s functions): not supported");
#endif
    return 0;
}
