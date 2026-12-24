#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TARGET_COUNT 1000000
#define FIXED_STEP 100
#define START_CAPACITY 4

typedef enum { ADD_ONE, ADD_FIXED, DOUBLE } strategy_t;

static size_t next_capacity(const strategy_t strategy, const size_t capacity)
{
    if (strategy == ADD_ONE) {
        return capacity + 1;
    }
    if (strategy == ADD_FIXED) {
        return capacity + FIXED_STEP;
    }
    return capacity * 2;
}

static void run(const char *const name, const strategy_t strategy)
{
    size_t capacity = START_CAPACITY;
    size_t calls = 0;
    double worst_copies = 0;
    int *items = malloc(capacity * sizeof *items);

    if (items == NULL) {
        return;
    }

    const clock_t begin = clock();

    for (size_t length = 0; length < TARGET_COUNT; length++) {
        if (length == capacity) {
            const size_t new_capacity = next_capacity(strategy, capacity);
            int *const bigger = realloc(items, new_capacity * sizeof *bigger);

            if (bigger == NULL) {
                free(items);
                return;
            }
            calls++;
            worst_copies += (double)length;
            items = bigger;
            capacity = new_capacity;
        }
        items[length] = (int)length;
    }

    const double millis = 1000.0 * (double)(clock() - begin) / CLOCKS_PER_SEC;

    printf("%-8s %8zu calls %15.0f worst-case copies %6.1f ms\n", name, calls,
           worst_copies, millis);
    free(items);
}

int main(void)
{
    run("add one", ADD_ONE);
    run("add 100", ADD_FIXED);
    run("double", DOUBLE);
    return 0;
}
