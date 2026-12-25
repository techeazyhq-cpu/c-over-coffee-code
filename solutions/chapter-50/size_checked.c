/* Exercise 25: size_t versions, used for count * size in malloc.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static bool add_size_checked(const size_t left, const size_t right, size_t *const sum)
{
    if (left > SIZE_MAX - right) {
        return false;
    }
    *sum = left + right;
    return true;
}

static bool multiply_size_checked(const size_t left, const size_t right,
                                  size_t *const product)
{
    if (right != 0 && left > SIZE_MAX / right) {
        return false;
    }
    *product = left * right;
    return true;
}

/* Like calloc without the zeroing: refuses a count * size that wraps. */
static void *allocate_array(const size_t count, const size_t item_size)
{
    size_t bytes = 0;

    if (!multiply_size_checked(count, item_size, &bytes)) {
        return NULL;
    }
    return malloc(bytes);
}

/* A header plus an array: header_size + count * item_size, both checked. */
static void *allocate_with_header(const size_t header_size, const size_t count,
                                  const size_t item_size)
{
    size_t array_bytes = 0;
    size_t total_bytes = 0;

    if (!multiply_size_checked(count, item_size, &array_bytes)
        || !add_size_checked(header_size, array_bytes, &total_bytes)) {
        return NULL;
    }
    return malloc(total_bytes);
}

int main(void)
{
    int *const cups = allocate_array(1000, sizeof *cups);
    const size_t huge = SIZE_MAX / 2 + 2;     /* huge * 2 wraps to 2 */
    void *const wrapped = allocate_array(huge, 2);
    void *const wrapped_header = allocate_with_header(16, SIZE_MAX / 4, 8);

    printf("1000 ints:            %s\n", cups != NULL ? "allocated" : "refused");
    printf("count %zu * 2:        %s\n", huge, wrapped != NULL ? "allocated" : "refused");
    printf("header + SIZE_MAX/4 * 8: %s\n",
           wrapped_header != NULL ? "allocated" : "refused");
    printf("unchecked huge * 2 would be %zu bytes\n", huge * 2);
    free(cups);
    return 0;
}
