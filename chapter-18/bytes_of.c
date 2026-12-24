#include <stdio.h>
#include <stddef.h>

void print_bytes(const void *const data, const size_t count)
{
    const unsigned char *const bytes = data;

    for (size_t i = 0; i < count; i++) {
        printf("%02x ", bytes[i]);
    }
    printf("\n");
}

int main(void)
{
    const int cups = 3;
    const char letter = 'A';

    print_bytes(&cups, sizeof cups);
    print_bytes(&letter, sizeof letter);
    return 0;
}
