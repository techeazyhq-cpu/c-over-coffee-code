#include <stdio.h>

#ifdef DEBUG
#define DEBUG_LOG(...)                                   \
    do {                                                 \
        fprintf(stderr, "[%s:%d %s] ",                   \
                __FILE__, __LINE__, __func__);           \
        fprintf(stderr, __VA_ARGS__);                    \
        fputc('\n', stderr);                             \
    } while (0)
#else
#define DEBUG_LOG(...) ((void)0)
#endif

static int pour_cups(const int count)
{
    int poured = 0;

    for (int i = 0; i < count; i++) {
        DEBUG_LOG("pouring cup %d of %d", i + 1, count);
        poured = poured + 1;
    }
    return poured;
}

int main(void)
{
    DEBUG_LOG("shop is opening");
    printf("poured %d cups\n", pour_cups(2));
    return 0;
}
