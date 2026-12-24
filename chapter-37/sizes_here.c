#include <stdint.h>
#include <stdio.h>

int main(void)
{
    printf("short      %zu bytes\n", sizeof(short));
    printf("int        %zu bytes\n", sizeof(int));
    printf("long       %zu bytes\n", sizeof(long));
    printf("long long  %zu bytes\n", sizeof(long long));
    printf("size_t     %zu bytes\n", sizeof(size_t));
    printf("double     %zu bytes\n", sizeof(double));
    printf("---\n");
    printf("uint16_t   %zu bytes\n", sizeof(uint16_t));
    printf("uint32_t   %zu bytes\n", sizeof(uint32_t));
    printf("uint64_t   %zu bytes\n", sizeof(uint64_t));
    return 0;
}
