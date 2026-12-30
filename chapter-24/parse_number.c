#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define DECIMAL_BASE 10

/* Turns text into an int.
   Returns 1 on success, 0 when the text is not a whole number that fits. */
static int parse_int(const char *const text, int *const result)
{
    char *end = NULL;

    errno = 0;
    const long value = strtol(text, &end, DECIMAL_BASE);

    if (end == text || *end != '\0') {
        return 0;
    }
    if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
        return 0;
    }
    *result = (int)value;
    return 1;
}

int main(void)
{
    const char *const tests[] = {
        "3", "-12", "42abc", "", "abc", "7 cups", "99999999999999999999"
    };
    const size_t test_count = sizeof tests / sizeof tests[0];

    for (size_t i = 0; i < test_count; i++) {
        int cups = 0;

        if (parse_int(tests[i], &cups)) {
            printf("\"%s\" -> %d\n", tests[i], cups);
        } else {
            printf("\"%s\" -> not a valid number\n", tests[i]);
        }
    }
    return 0;
}
