#include <stdio.h>
#include <limits.h>

int main(void)
{
    printf("unsigned short: 0 to %u\n", USHRT_MAX);
    printf("unsigned int:   0 to %u\n", UINT_MAX);
    printf("unsigned long:  0 to %lu\n", ULONG_MAX);
    return 0;
}
