#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 24
#define NUMBER_SIZE 8
#define SLIP_SIZE 48
#define DECIMAL_BASE 10
#define MAX_CUPS 20

typedef enum {
    LINE_OK,
    LINE_TOO_LONG,
    LINE_END_OF_INPUT
} line_status_t;

static line_status_t read_line(char *const buffer, const size_t capacity)
{
    if (fgets(buffer, (int)capacity, stdin) == NULL) {
        buffer[0] = '\0';
        return LINE_END_OF_INPUT;
    }

    const size_t length = strcspn(buffer, "\n");

    if (buffer[length] == '\n') {
        buffer[length] = '\0';
        return LINE_OK;
    }

    int letter = getchar();

    if (letter == '\n' || letter == EOF) {
        return LINE_OK;
    }
    while (letter != '\n' && letter != EOF) {
        letter = getchar();
    }
    return LINE_TOO_LONG;
}

static int parse_int(const char *const text, int *const result)
{
    char *end = NULL;

    errno = 0;
    const long value = strtol(text, &end, DECIMAL_BASE);

    if (end == text || *end != '\0' || errno == ERANGE
        || value < INT_MIN || value > INT_MAX) {
        return 0;
    }
    *result = (int)value;
    return 1;
}

int main(void)
{
    char name[NAME_SIZE];
    char number_text[NUMBER_SIZE];
    char slip[SLIP_SIZE];
    int cups = 0;

    printf("Name for the order? ");
    if (read_line(name, sizeof name) != LINE_OK || name[0] == '\0') {
        printf("\nSorry, I need a name that fits on the cup.\n");
        return 1;
    }

    printf("How many cups? ");
    if (read_line(number_text, sizeof number_text) != LINE_OK
        || !parse_int(number_text, &cups)
        || cups < 1 || cups > MAX_CUPS) {
        printf("\nSorry, please give a whole number from 1 to %d.\n", MAX_CUPS);
        return 1;
    }

    const int needed = snprintf(slip, sizeof slip, "%s: %d cup%s of coffee",
                                name, cups, cups == 1 ? "" : "s");

    if (needed < 0 || (size_t)needed >= sizeof slip) {
        printf("The slip was too small for this order.\n");
        return 1;
    }
    printf("Order slip: %s\n", slip);
    return 0;
}
