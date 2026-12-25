#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 64
#define DECIMAL_BASE 10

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

    if (end == text || *end != '\0' || errno == ERANGE || value < INT_MIN
        || value > INT_MAX) {
        return 0;
    }
    *result = (int)value;
    return 1;
}


static void trim_newline(char *const text)
{
    text[strcspn(text, "\n")] = '\0';
}

/* 1 when everything fitted, 0 when the text was cut. */
static int copy_text_checked(char *const destination, const size_t capacity,
                             const char *const source)
{
    if (capacity == 0) {
        return 0;
    }
    const int needed = snprintf(destination, capacity, "%s", source);

    return needed >= 0 && (size_t)needed < capacity;
}

/* words are separated by one or more spaces. Many spaces in a
   row count as one separator, and leading or trailing spaces add no word. */
static size_t count_words(const char *const text)
{
    size_t words = 0;
    bool inside_word = false;

    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            inside_word = false;
        } else if (!inside_word) {
            inside_word = true;
            words++;
        }
    }
    return words;
}


static int ends_with(const char *const text, const char *const suffix)
{
    const size_t text_length = strlen(text);
    const size_t suffix_length = strlen(suffix);

    if (suffix_length > text_length) {
        return 0;
    }
    return strcmp(text + text_length - suffix_length, suffix) == 0;
}


static int parse_double(const char *const text, double *const result)
{
    char *end = NULL;

    errno = 0;
    const double value = strtod(text, &end);

    if (end == text || *end != '\0' || errno == ERANGE) {
        return 0;
    }
    *result = value;
    return 1;
}

/* "Narmadha Rao" becomes "Rao, Narmadha". */
static int reorder_name(const char *const full_name, char *const output,
                        const size_t capacity)
{
    const char *const last_space = strrchr(full_name, ' ');

    if (last_space == NULL) {
        return snprintf(output, capacity, "%s", full_name) < (int)capacity;
    }
    const int first_length = (int)(last_space - full_name);

    return snprintf(output, capacity, "%s, %.*s", last_space + 1, first_length,
                    full_name) < (int)capacity;
}


static int ask_number(const char *const question, const int low, const int high)
{
    char line[LINE_SIZE];
    int number = 0;

    for (;;) {
        printf("%s (%d to %d): ", question, low, high);
        const line_status_t status = read_line(line, sizeof line);

        if (status == LINE_END_OF_INPUT) {
            return low - 1;               /* no more input: caller must check */
        }
        if (status == LINE_OK && parse_int(line, &number) && number >= low
            && number <= high) {
            return number;
        }
        printf("Please type a whole number from %d to %d.\n", low, high);
    }
}

/* ask for a name until it is not empty. */
static int ask_name(char *const name, const size_t capacity)
{
    for (;;) {
        printf("Name for the order: ");
        const line_status_t status = read_line(name, capacity);

        if (status == LINE_END_OF_INPUT) {
            return 0;
        }
        if (status == LINE_OK && name[0] != '\0') {
            return 1;
        }
        printf("I need a name that fits on the cup.\n");
    }
}

int main(void)
{
    char line[] = "latte\n";
    trim_newline(line);
    printf("[%s]\n", line);

    char small[6];
    const int short_fitted = copy_text_checked(small, sizeof small, "Hi");
    printf("\"Hi\" fitted: %d, small = \"%s\"\n", short_fitted, small);
    const int long_fitted = copy_text_checked(small, sizeof small, "Cappuccino");
    printf("\"Cappuccino\" fitted: %d, small = \"%s\"\n", long_fitted, small);

    printf("words: %zu %zu %zu\n", count_words("one flat white"),
           count_words("  one   flat  white "), count_words(""));
    printf("ends_with: %d %d\n", ends_with("report.txt", ".txt"),
           ends_with("txt", ".txt"));

    double price = 0.0;
    const int good = parse_double("4.75", &price);
    printf("parse_double: %d (%.2f)\n", good, price);
    printf("parse_double on 4.7x: %d\n", parse_double("4.7x", &price));

    char reordered[LINE_SIZE];
    reorder_name("Narmadha Rao", reordered, sizeof reordered);
    printf("%s\n", reordered);

    const int cups = ask_number("How many cups", 1, 20);
    char name[LINE_SIZE];

    if (cups >= 1 && ask_name(name, sizeof name)) {
        printf("%d cups for %s\n", cups, name);
    }
    return 0;
}
