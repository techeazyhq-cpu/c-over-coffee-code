#include <stddef.h>
#include <stdio.h>

#define CASE_GAP ('a' - 'A')
#define BUFFER_SIZE 32

static size_t my_strlen(const char *const text)
{
    size_t length = 0;

    while (text[length] != '\0') {
        length++;
    }
    return length;
}

static int my_strcmp(const char *const left, const char *const right)
{
    size_t i = 0;

    while (left[i] != '\0' && left[i] == right[i]) {
        i++;
    }
    return (unsigned char)left[i] - (unsigned char)right[i];
}

static size_t count_letter(const char *const text, const char letter)
{
    size_t count = 0;

    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == letter) {
            count++;
        }
    }
    return count;
}

/* Adds source after the text already in destination, never past capacity.
   Returns 1 if everything fitted, 0 if the text was cut. */
static int append_text(char *const destination, const size_t capacity,
                       const char *const source)
{
    size_t end = my_strlen(destination);
    size_t i = 0;

    if (end >= capacity) {
        return 0;               /* destination was not a proper string */
    }
    while (source[i] != '\0' && end + 1 < capacity) {
        destination[end] = source[i];
        end++;
        i++;
    }
    destination[end] = '\0';
    return source[i] == '\0';
}

static void reverse_text(char *const text)
{
    const size_t length = my_strlen(text);

    if (length < 2) {
        return;
    }
    char *front = text;
    char *back = text + length - 1;

    while (front < back) {
        const char held = *front;

        *front = *back;
        *back = held;
        front++;
        back--;
    }
}

static int is_same_text(const char *const left, const char *const right)
{
    return my_strcmp(left, right) == 0;
}

static void make_upper(char *const text)
{
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - CASE_GAP);
        }
    }
}

static void make_lower(char *const text)
{
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = (char)(text[i] + CASE_GAP);
        }
    }
}

static const char *find_letter(const char *const text, const char letter)
{
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == letter) {
            return &text[i];
        }
    }
    return NULL;
}

int main(void)
{
    printf("letter f in coffee: %zu\n", count_letter("coffee", 'f'));

    char order[BUFFER_SIZE] = "flat white";
    printf("append fits: %d -> \"%s\"\n", append_text(order, sizeof order, ", please"), order);
    char tiny[8] = "flat";
    printf("append cut: %d -> \"%s\"\n", append_text(tiny, sizeof tiny, " white"), tiny);

    char even_word[] = "latte";
    char odd_word[] = "mocha!";
    reverse_text(even_word);
    reverse_text(odd_word);
    printf("%s %s\n", even_word, odd_word);

    printf("same: %d, different: %d\n", is_same_text("Latte", "Latte"),
           is_same_text("Latte", "latte"));

    char mixed[] = "Flat White";
    make_lower(mixed);
    printf("%s\n", mixed);
    make_upper(mixed);
    printf("%s\n", mixed);

    const char coffee[] = "coffee";
    const char *const found = find_letter(coffee, 'f');
    if (found != NULL) {
        printf("first f at position %td\n", found - coffee);
    }
    return 0;
}
