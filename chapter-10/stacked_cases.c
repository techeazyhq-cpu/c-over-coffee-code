#include <stdio.h>

static int is_vowel(const char letter)
{
    switch (letter) {
    case 'a':
    case 'e':
    case 'i':
    case 'o':
    case 'u':
        return 1;
    default:
        return 0;
    }
}

static void print_price(const char size)
{
    int price = 0;

    switch (size) {
    case 'L':
        price += 20;
        /* fall through */
    case 'M':
        price += 20;
        /* fall through */
    case 'S':
        price += 100;
        break;
    default:
        printf("unknown size %c\n", size);
        return;
    }
    printf("size %c costs %d rupees\n", size, price);
}

int main(void)
{
    printf("is_vowel('e') = %d\n", is_vowel('e'));
    printf("is_vowel('k') = %d\n", is_vowel('k'));
    print_price('S');
    print_price('M');
    print_price('L');
    return 0;
}
