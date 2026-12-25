#include <stdio.h>
#include <stdlib.h>

#define TEXT_BYTES 8

int main(void)
{
    char *const text = malloc(TEXT_BYTES);

    if (text == NULL) {
        return 1;
    }
    text[0] = 'H';
    text[1] = 'i';
    /* The bug: text[2] = '\0' is never written. */
    printf("text = [%s]\n", text);
    free(text);
    return 0;
}
