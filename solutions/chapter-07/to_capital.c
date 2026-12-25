#include <stdio.h>

#define CASE_GAP ('a' - 'A')   /* 32: the lowercase letter is 32 above its capital */

int main(void)
{
    const char letter = 'g';
    const char capital = (char)(letter - CASE_GAP);

    printf("%c becomes %c\n", letter, capital);
    return 0;
}
