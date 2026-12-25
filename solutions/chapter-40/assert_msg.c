/* Exercise 37: ASSERT_MSG(condition, message). Gone under NDEBUG, like assert. */
#include <stdio.h>
#include <stdlib.h>

#ifdef NDEBUG
#define ASSERT_MSG(condition, message) ((void)0)
#else
#define ASSERT_MSG(condition, message)                                  \
    do {                                                                \
        if (!(condition)) {                                             \
            fprintf(stderr, "%s:%d: assertion '%s' failed: %s\n",       \
                    __FILE__, __LINE__, #condition, (message));         \
            abort();                                                    \
        }                                                               \
    } while (0)
#endif

static int cups_per_pot(const int cups, const int pots)
{
    ASSERT_MSG(pots > 0, "pots must be at least 1");
    return cups / pots;
}

int main(void)
{
    const int cups = 12;

    if (cups > 0)
        ASSERT_MSG(cups < 100, "too many cups");
    else
        puts("no cups");
    printf("%d\n", cups_per_pot(cups, 3));
    printf("%d\n", cups_per_pot(cups, 0));
    return 0;
}
