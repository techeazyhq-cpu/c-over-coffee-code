#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const char text[] = "caf\xc3\xa9";    /* "café" in UTF-8 */
    size_t letters = 0;

    for (size_t i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {    /* plain char may be negative: cast needed */
            letters++;
        }
    }
    printf("letters: %zu\n", letters);
    return EXIT_SUCCESS;
}
