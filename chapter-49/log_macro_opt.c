#include <stdio.h>

/* C23 adds __VA_OPT__: the comma appears only if there is an argument. */
#define LOG(format, ...) \
    fprintf(stderr, "%s:%d: " format "\n", __FILE__, __LINE__ \
            __VA_OPT__(,) __VA_ARGS__)

int main(void)
{
    LOG("shop opened with %d tables", 12);
    LOG("shop is open");
    return 0;
}
