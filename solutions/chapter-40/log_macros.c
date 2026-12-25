/* Exercise 32: LOG_ERROR always prints; LOG_INFO only when VERBOSE is defined. */
#include <stdio.h>

#define LOG_ERROR(...)                                          \
    do {                                                        \
        fprintf(stderr, "ERROR %s:%d: ", __FILE__, __LINE__);   \
        fprintf(stderr, __VA_ARGS__);                           \
        fputc('\n', stderr);                                    \
    } while (0)

#ifdef VERBOSE
#define LOG_INFO(...)                                           \
    do {                                                        \
        fprintf(stderr, "INFO  %s:%d: ", __FILE__, __LINE__);   \
        fprintf(stderr, __VA_ARGS__);                           \
        fputc('\n', stderr);                                    \
    } while (0)
#else
#define LOG_INFO(...) ((void)0)
#endif

static int pour(const int cups)
{
    if (cups < 0) {
        LOG_ERROR("cannot pour %d cups", cups);
        return 0;
    }
    LOG_INFO("pouring %d cups", cups);
    return cups;
}

int main(void)
{
    LOG_INFO("shop is opening");
    printf("poured %d\n", pour(2));
    printf("poured %d\n", pour(-1));
    if (pour(1) == 1)
        LOG_INFO("one cup is fine");
    else
        LOG_ERROR("something is wrong");
    return 0;
}
