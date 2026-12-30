#include <stdio.h>

#define LOG(format, ...) \
    fprintf(stderr, "%s:%d: " format "\n", __FILE__, __LINE__, __VA_ARGS__)

int main(void)
{
    LOG("shop opened with %d tables", 12);
    LOG("shop is open");          /* no extra argument: the catch */
    return 0;
}
