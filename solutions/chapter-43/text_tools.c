/* Exercises 42 and 43: title_case and is_palindrome. */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void title_case(char text[])
{
    int at_word_start = 1;

    for (size_t i = 0; text[i] != '\0'; i++) {
        const unsigned char letter = (unsigned char)text[i];

        if (isalpha(letter)) {
            text[i] = (char)(at_word_start ? toupper(letter) : tolower(letter));
            at_word_start = 0;
        } else {
            text[i] = (char)letter;
            at_word_start = !isalnum(letter) && letter != '\'';
        }
    }
}

static int is_palindrome(const char text[])
{
    size_t left = 0;
    size_t right = strlen(text);

    while (left < right) {
        if (!isalnum((unsigned char)text[left])) {
            left++;
        } else if (!isalnum((unsigned char)text[right - 1])) {
            right--;
        } else if (tolower((unsigned char)text[left])
                   != tolower((unsigned char)text[right - 1])) {
            return 0;
        } else {
            left++;
            right--;
        }
    }
    return 1;
}

int main(void)
{
    char samples[][40] = {
        "hELLO wORLD", "two LATTES, one mocha", "it's 9 o'clock", "", "  spaced   out ",
        "caf\xc3\xa9 au lait",
    };

    for (size_t i = 0; i < sizeof samples / sizeof samples[0]; i++) {
        printf("[%s] -> ", samples[i]);
        title_case(samples[i]);
        printf("[%s]\n", samples[i]);
    }

    const char *const phrases[] = {
        "A man, a plan, a canal: Panama", "Was it a car or a cat I saw?", "racecar", "",
        "a", "Not a palindrome", "ab", "No 'x' in Nixon",
    };

    for (size_t i = 0; i < sizeof phrases / sizeof phrases[0]; i++) {
        printf("%-34s %s\n", phrases[i], is_palindrome(phrases[i]) ? "yes" : "no");
    }
    return EXIT_SUCCESS;
}
