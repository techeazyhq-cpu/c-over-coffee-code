#include <stdarg.h>
#include <stdio.h>

/* Same count_args, but main forgets the NULL once. Compile with -Wall to see
 * "missing sentinel in function call". Do not run the broken line for real. */
__attribute__((sentinel))
static int count_args(const char first[], ...)
{
    if (first == NULL) {
        return 0;
    }
    int count = 1;
    va_list words;
    va_start(words, first);

    while (va_arg(words, const char *) != NULL) {
        count++;
    }
    va_end(words);
    return count;
}

int main(void)
{
    printf("with the sentinel: %d\n", count_args("a", "b", NULL));
#ifdef FORGET_THE_SENTINEL
    printf("without it: %d\n", count_args("a", "b"));   /* reads past the list */
#endif
    return 0;
}
