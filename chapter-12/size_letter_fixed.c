#include <stdio.h>

#define SMALL_MAX_OUNCES 8
#define MEDIUM_MAX_OUNCES 12
#define LARGE_MAX_OUNCES 16
#define NO_SIZE '?'

char size_letter(const int ounces)
{
    if (ounces <= SMALL_MAX_OUNCES) {
        return 'S';
    }
    if (ounces <= MEDIUM_MAX_OUNCES) {
        return 'M';
    }
    if (ounces <= LARGE_MAX_OUNCES) {
        return 'L';
    }
    return NO_SIZE;
}

int main(void)
{
    printf("8 oz  -> %c\n", size_letter(8));
    printf("16 oz -> %c\n", size_letter(16));
    printf("20 oz -> %c\n", size_letter(20));
    return 0;
}
