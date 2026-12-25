#include <stdio.h>
#include <stdlib.h>

/* The caller owns the returned block and must free it. */
static int *read_numbers(const size_t count)
{
    int *const numbers = malloc(count * sizeof *numbers);

    if (numbers == NULL) {
        return NULL;
    }
    for (size_t index = 0; index < count; index++) {
        if (scanf("%d", &numbers[index]) != 1) {
            free(numbers);
            return NULL;
        }
    }
    return numbers;
}

int main(void)
{
    size_t count = 0;

    printf("How many numbers? ");
    if (scanf("%zu", &count) != 1 || count == 0) {
        fprintf(stderr, "Please give a number above zero.\n");
        return 1;
    }

    int *const numbers = read_numbers(count);

    if (numbers == NULL) {
        fprintf(stderr, "Could not read the numbers.\n");
        return 1;
    }

    long total = 0;

    for (size_t index = 0; index < count; index++) {
        total += numbers[index];
    }
    printf("read %zu numbers, total %ld\n", count, total);
    free(numbers);
    return 0;
}
