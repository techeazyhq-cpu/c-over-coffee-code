#include <stdio.h>
#include <string.h>

#define NAME_SIZE 16

typedef enum {
    LINE_OK,
    LINE_TOO_LONG,
    LINE_END_OF_INPUT
} line_status_t;

/* Reads one line into buffer, removes the newline, and throws away
   any extra letters of a too-long line. */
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

int main(void)
{
    char name[NAME_SIZE];

    printf("Your full name? ");
    const line_status_t status = read_line(name, sizeof name);

    if (status == LINE_END_OF_INPUT) {
        printf("\nNo name given.\n");
        return 1;
    }
    printf("Hello, [%s]\n", name);
    if (status == LINE_TOO_LONG) {
        printf("(Your name was longer than %d letters, so it was cut.)\n",
               NAME_SIZE - 1);
    }
    return 0;
}
