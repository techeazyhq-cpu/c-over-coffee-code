/* Exercise 41: a 12-character password from letters and digits.
   arc4random_uniform takes its bytes from the system's secure generator and
   has no modulo bias. rand() is a formula: with a known or guessable seed
   every password can be rebuilt. */
#define _DEFAULT_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define PASSWORD_LENGTH 12
#define ALPHABET "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789"
#define ALPHABET_SIZE (sizeof ALPHABET - 1)

static void make_password(char out_text[PASSWORD_LENGTH + 1])
{
    for (size_t i = 0; i < PASSWORD_LENGTH; i++) {
        out_text[i] = ALPHABET[arc4random_uniform((uint32_t)ALPHABET_SIZE)];
    }
    out_text[PASSWORD_LENGTH] = '\0';
}

int main(void)
{
    char password[PASSWORD_LENGTH + 1];

    for (int i = 0; i < 3; i++) {
        make_password(password);
        puts(password);
    }
    return EXIT_SUCCESS;
}
