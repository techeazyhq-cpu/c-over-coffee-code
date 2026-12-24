#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>
#include <time.h>

int main(void)
{
    printf("size_t    : %zu bytes\n", sizeof(size_t));
    printf("ptrdiff_t : %zu bytes\n", sizeof(ptrdiff_t));
    printf("time_t    : %zu bytes\n", sizeof(time_t));
    printf("off_t     : %zu bytes\n", sizeof(off_t));
    printf("uint8_t   : %zu byte\n", sizeof(uint8_t));
    printf("int32_t   : %zu bytes\n", sizeof(int32_t));
    printf("uint64_t  : %zu bytes\n", sizeof(uint64_t));
    return 0;
}
