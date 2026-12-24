#include <stdio.h>
#include <stdint.h>

int main(void)
{
    printf("int8_t:   %zu byte\n", sizeof(int8_t));
    printf("uint16_t: %zu bytes\n", sizeof(uint16_t));
    printf("int32_t:  %zu bytes\n", sizeof(int32_t));
    printf("uint64_t: %zu bytes\n", sizeof(uint64_t));
    printf("biggest uint8_t:  %u\n", UINT8_MAX);
    printf("biggest uint64_t: %llu\n", (unsigned long long)UINT64_MAX);
    return 0;
}
