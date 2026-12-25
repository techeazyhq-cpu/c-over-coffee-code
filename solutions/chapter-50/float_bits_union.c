#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef union {
    float    as_float;
    uint32_t as_bits;
} float_bits_t;

static uint32_t bits_of_cast(const float value) { return *(const uint32_t *)&value; }

static uint32_t bits_of_memcpy(const float value)
{
    uint32_t bits;

    memcpy(&bits, &value, sizeof bits);
    return bits;
}

static uint32_t bits_of_union(const float value)
{
    const float_bits_t both = {.as_float = value};

    return both.as_bits;
}

int main(void)
{
    const float samples[] = {1.5f, -0.0f, 0.1f};

    for (size_t index = 0; index < sizeof samples / sizeof samples[0]; index++) {
        printf("%+f: cast 0x%08x  memcpy 0x%08x  union 0x%08x\n",
               (double)samples[index], (unsigned)bits_of_cast(samples[index]),
               (unsigned)bits_of_memcpy(samples[index]),
               (unsigned)bits_of_union(samples[index]));
    }
    return 0;
}
