#include <stdio.h>
#include <stdlib.h>

/* For small tools only: a library must return NULL and let the caller decide. */
static void *checked_malloc(const size_t bytes)
{
    void *const unit = malloc(bytes);

    if (unit == NULL) {
        fprintf(stderr, "Out of memory (%zu bytes).\n", bytes);
        exit(EXIT_FAILURE);
    }
    return unit;
}

int main(void)
{
    int *const numbers = checked_malloc(4 * sizeof *numbers);

    numbers[0] = 7;
    printf("first number %d\n", numbers[0]);
    free(numbers);

    void *const too_big = checked_malloc((size_t)-1);

    printf("not reached: %p\n", too_big);
    return 0;
}
