#include <stdio.h>

int main(const int argc, char *const argv[])
{
    if (argc < 2) {
        printf("Please type one word after the program name.\n");
        return 1;
    }

    const char *const word = argv[1];

    printf("The word is: %s\n", word);
    for (int i = 0; word[i] != '\0'; i++) {
        printf("  word[%d] = '%c' (character code %d)\n", i, word[i], word[i]);
    }
    printf("  word[end] = the stop tile, code 0\n");
    return 0;
}
