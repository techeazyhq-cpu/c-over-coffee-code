#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define START_CAPACITY 2
#define LINE_SIZE 64

static char **items = NULL;
static size_t length = 0;
static size_t capacity = 0;

static int add_item(const char text[])
{
    if (length == capacity) {
        const size_t new_capacity = capacity == 0 ? START_CAPACITY : capacity * 2;
        char **const bigger = realloc(items, new_capacity * sizeof *bigger);

        if (bigger == NULL) {
            return 0;
        }
        items = bigger;
        capacity = new_capacity;
    }

    const size_t bytes = strlen(text) + 1;
    char *const copy = malloc(bytes);

    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, text, bytes);
    items[length] = copy;
    length++;
    return 1;
}

static void remove_item(const size_t number)
{
    if (number < 1 || number > length) {
        printf("no item %zu\n", number);
        return;
    }
    free(items[number - 1]);
    memmove(items + number - 1, items + number,
            (length - number) * sizeof *items);
    length--;
}

static void show_items(void)
{
    for (size_t index = 0; index < length; index++) {
        printf("%zu. %s\n", index + 1, items[index]);
    }
    if (length == 0) {
        printf("(empty)\n");
    }
}

static int read_line(char line[], const int size)
{
    if (fgets(line, size, stdin) == NULL) {
        return 0;
    }
    line[strcspn(line, "\n")] = '\0';
    return 1;
}

int main(void)
{
    char line[LINE_SIZE];

    printf("a text = add, r number = remove, s = show, q = quit\n");
    while (read_line(line, sizeof line) && line[0] != 'q') {
        if (line[0] == 'a' && line[1] == ' ') {
            if (!add_item(line + 2)) {
                break;
            }
        } else if (line[0] == 'r' && line[1] == ' ') {
            remove_item((size_t)strtoul(line + 2, NULL, 10));
        } else if (line[0] == 's') {
            show_items();
        }
    }
    for (size_t index = 0; index < length; index++) {
        free(items[index]);
    }
    free(items);
    return 0;
}
