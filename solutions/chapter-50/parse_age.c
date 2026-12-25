/* Exercise 26: parse_age with strtol, checking that the value fits an int
   BEFORE converting. Build: gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion */
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_AGE 150

typedef enum {
    AGE_OK, AGE_NOT_A_NUMBER, AGE_TRAILING_TEXT, AGE_TOO_BIG, AGE_OUT_OF_RANGE
} age_status_t;

static age_status_t parse_age(const char text[const], int *const age)
{
    char *end = NULL;

    errno = 0;
    const long value = strtol(text, &end, 10);

    if (end == text) {
        return AGE_NOT_A_NUMBER;
    }
    if (*end != '\0') {
        return AGE_TRAILING_TEXT;
    }
    if (errno == ERANGE || value > INT_MAX || value < INT_MIN) {
        return AGE_TOO_BIG;              /* checked before the cast to int */
    }
    if (value < 0 || value > MAX_AGE) {
        return AGE_OUT_OF_RANGE;
    }
    *age = (int)value;
    return AGE_OK;
}

static const char *status_text(const age_status_t status)
{
    static const char *const names[] = {"ok", "not a number", "trailing text",
                                        "does not fit in an int", "not a sensible age"};
    return names[status];
}

int main(void)
{
    const char *const inputs[] = {"42", "99999999999", "abc", "12x", "-5", "200",
                                  "2147483648", "4294967338", ""};

    for (size_t index = 0; index < sizeof inputs / sizeof inputs[0]; index++) {
        int age = 0;
        const age_status_t status = parse_age(inputs[index], &age);

        printf("\"%s\": %s", inputs[index], status_text(status));
        if (status == AGE_OK) {
            printf(" (%d)", age);
        }
        printf("\n");
    }
    printf("unchecked (int)strtol(\"4294967338\") = %d\n",
           (int)strtol("4294967338", NULL, 10));
    return 0;
}
