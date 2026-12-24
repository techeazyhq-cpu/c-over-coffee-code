#include <stdio.h>

char size_letter(const int ounces)
{
    if (ounces <= 8) {
        return 'S';
    }
    if (ounces <= 12) {
        return 'M';
    }
    if (ounces <= 16) {
        return 'L';
    }
}

int main(void)
{
    printf("8 oz  -> %c\n", size_letter(8));
    printf("16 oz -> %c\n", size_letter(16));
    printf("20 oz -> %d (as a number)\n", size_letter(20));
    return 0;
}
