/* Exercise 44: insert at the front and remove at an index, with memmove.
   The source and the destination overlap, so memcpy would be wrong. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 8

/* The array must have room for count + 1 items. Returns the new count. */
static size_t insert_front(int values[], const size_t count, const int new_value)
{
    memmove(&values[1], &values[0], count * sizeof values[0]);
    values[0] = new_value;
    return count + 1;
}

/* Returns the new count. An index that is not in the array changes nothing. */
static size_t remove_at(int values[], const size_t count, const size_t index)
{
    if (index >= count) {
        return count;
    }
    memmove(&values[index], &values[index + 1], (count - index - 1) * sizeof values[0]);
    return count - 1;
}

static void show(const char label[], const int values[], const size_t count)
{
    printf("%-22s [", label);
    for (size_t i = 0; i < count; i++) {
        printf("%s%d", i > 0 ? " " : "", values[i]);
    }
    printf("]  count %zu\n", count);
}

int main(void)
{
    int values[CAPACITY] = { 10, 20, 30 };
    size_t count = 3;

    show("start", values, count);
    count = insert_front(values, count, 5);
    show("insert_front(5)", values, count);
    count = remove_at(values, count, 0);
    show("remove_at(0)", values, count);
    count = remove_at(values, count, count - 1);
    show("remove_at(last)", values, count);
    count = remove_at(values, count, 1);
    show("remove_at(1)", values, count);
    count = remove_at(values, count, 7);
    show("remove_at(7): ignored", values, count);

    size_t empty_count = 0;
    int one[CAPACITY];

    empty_count = insert_front(one, empty_count, 99);
    show("insert into empty", one, empty_count);
    empty_count = remove_at(one, empty_count, 0);
    show("remove the only item", one, empty_count);
    return EXIT_SUCCESS;
}
