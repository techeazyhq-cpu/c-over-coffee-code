#include <stdio.h>
#include <uchar.h>

int main(void)
{
    const char     utf8_text[]  = u8"caf\u00e9";   /* é takes 2 bytes */
    const char32_t wide_text[]  = U"caf\u00e9";    /* one 32-bit unit each */

    printf("UTF-8 : %zu bytes including the stop byte\n", sizeof utf8_text);
    printf("UTF-32: %zu bytes including the stop unit\n", sizeof wide_text);
    for (size_t i = 0; utf8_text[i] != '\0'; i++) {
        printf("%02x ", (unsigned)(unsigned char)utf8_text[i]);
    }
    printf("\n");
    const char naive[] = u8"na\u00efve";
    printf("naive: %zu bytes with stop byte: ", sizeof naive);
    for (size_t i = 0; naive[i] != '\0'; i++) {
        printf("%02x ", (unsigned)(unsigned char)naive[i]);
    }
    printf("\n");
    return 0;
}
