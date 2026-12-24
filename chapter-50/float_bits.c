#include <stdint.h>
#include <stdio.h>
#include <string.h>

static uint32_t bits_of_cast(const float value)
{
    return *(const uint32_t *)&value;
}

static uint32_t bits_of_memcpy(const float value)
{
    uint32_t bits;

    memcpy(&bits, &value, sizeof bits);
    return bits;
}

int main(void)
{
    printf("cast:   0x%08x\n", (unsigned)bits_of_cast(1.5f));
    printf("memcpy: 0x%08x\n", (unsigned)bits_of_memcpy(1.5f));
    return 0;
}
