#include <ctype.h>
#include <stdio.h>

#define WORD_SIZE 256

int main(const int argc, char *const argv[])
{
    char buffer[WORD_SIZE];

    for (int i = 1; i < argc; i++) {
        size_t length = 0;

        /* Copy each word first: argv must not be changed. */
        while (argv[i][length] != '\0' && length + 1 < sizeof buffer) {
            buffer[length] = (char)toupper((unsigned char)argv[i][length]);
            length++;
        }
        buffer[length] = '\0';
        printf("%s\n", buffer);
    }
    return 0;
}
