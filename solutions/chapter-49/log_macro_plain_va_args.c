#include <stdio.h>

#define LOG(...) fprintf(stderr, __VA_ARGS__)

int main(void)
{
    LOG("shop opened with %d tables", 12);
    LOG("shop is open");          /* no extra argument: the trap */
    return 0;
}
