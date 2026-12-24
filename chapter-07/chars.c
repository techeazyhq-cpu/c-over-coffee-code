#include <stdio.h>

int main(void)
{
    const char letter = 'A';
    const char next_letter = letter + 1;

    printf("as a letter: %c\n", letter);
    printf("as a number: %d\n", letter);
    printf("plus one:    %c (%d)\n", next_letter, next_letter);

    printf("\n'0' is %d, but 0 is %d\n", '0', 0);
    printf("'7' - '0' = %d\n", '7' - '0');
    printf("'a' - 'A' = %d\n", 'a' - 'A');
    return 0;
}
