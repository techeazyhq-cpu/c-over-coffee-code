#include <ctype.h>
#include <stdio.h>

int main(void)
{
    int letter;

    while ((letter = fgetc(stdin)) != EOF) {
        fputc(toupper(letter), stdout);
    }
    return 0;
}
