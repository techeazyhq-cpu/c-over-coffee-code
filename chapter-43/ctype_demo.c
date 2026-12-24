#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t letters;
    size_t digits;
    size_t spaces;
    size_t punctuation;
    size_t other;
} tally_t;

static tally_t count_kinds(const char text[])
{
    tally_t tally = { 0, 0, 0, 0, 0 };

    for (size_t i = 0; text[i] != '\0'; i++) {
        const unsigned char letter = (unsigned char)text[i];

        if (isalpha(letter)) {
            tally.letters++;
        } else if (isdigit(letter)) {
            tally.digits++;
        } else if (isspace(letter)) {
            tally.spaces++;
        } else if (ispunct(letter)) {
            tally.punctuation++;
        } else {
            tally.other++;
        }
    }
    return tally;
}

static void shout(char text[])
{
    for (size_t i = 0; text[i] != '\0'; i++) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}

int main(void)
{
    char order[] = "two lattes, 1 mocha & 3 muffins!";
    const tally_t tally = count_kinds(order);

    printf("letters %zu, digits %zu, spaces %zu, punctuation %zu, other %zu\n",
           tally.letters, tally.digits, tally.spaces, tally.punctuation,
           tally.other);
    shout(order);
    puts(order);
    return EXIT_SUCCESS;
}
