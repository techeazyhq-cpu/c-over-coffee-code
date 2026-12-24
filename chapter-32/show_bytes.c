#include <stdint.h>
#include <stdio.h>

/* Print every byte of an object, from the lowest address up. */
static void print_bytes(const void *const object, const size_t size)
{
    const unsigned char *const bytes = object;

    for (size_t i = 0; i < size; i++) {
        printf("  address +%zu holds 0x%02x\n", i, bytes[i]);
    }
}

int main(void)
{
    const uint32_t number = 0x12345678;

    printf("The number is 0x%08x\n", (unsigned)number);
    print_bytes(&number, sizeof number);
    return 0;
}
