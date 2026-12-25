/* Exercise 29: a logging macro with __VA_OPT__ that also prints __func__.
   Build: gcc -std=c2x -Wall -Wextra -Wpedantic */
#include <stdio.h>

#define LOG(format, ...)                                              \
    fprintf(stderr, "%s:%d %s(): " format "\n", __FILE__, __LINE__,   \
            __func__ __VA_OPT__(,) __VA_ARGS__)

static void open_shop(const int table_count)
{
    LOG("opening with %d tables", table_count);
    LOG("doors are open");
}

int main(void)
{
    LOG("program starts");
    open_shop(12);
    LOG("two values: %d and %s", 7, "ok");
    return 0;
}
