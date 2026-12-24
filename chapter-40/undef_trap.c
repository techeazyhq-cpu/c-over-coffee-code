#include <stdio.h>

#define DEBUG_LEVEL 2

int main(void)
{
#if DEBUG_LEVL > 1
    printf("very chatty logging\n");
#endif
    printf("done\n");
    return 0;
}
