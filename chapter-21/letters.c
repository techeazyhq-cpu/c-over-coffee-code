#include <stdio.h>

#define LETTER_COUNT 5

int main(void)
{
    const char letters[LETTER_COUNT] = {'L', 'A', 'T', 'T', 'E'};
    const char *const end = letters + LETTER_COUNT;

    for (const char *walker = letters; walker < end; walker++) {
        printf("%c", *walker);
    }
    printf("\n");
    return 0;
}
