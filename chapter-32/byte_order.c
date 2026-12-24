#include <stdint.h>
#include <stdio.h>

/* Ask the machine: which byte sits at the lowest address? */
static int is_little_endian(void)
{
    const uint16_t probe = 0x0001;
    const unsigned char *const first = (const unsigned char *)&probe;

    return first[0] == 1;
}

int main(void)
{
    const uint32_t number = 0x12345678;

    /* Shifts work on the VALUE, so they give the same answer everywhere. */
    printf("By value : top byte 0x%02x, bottom byte 0x%02x\n",
           (unsigned)(number >> 24), (unsigned)(number & 0xFF));
    printf("This machine is %s-endian\n",
           is_little_endian() ? "little" : "big");
    return 0;
}
