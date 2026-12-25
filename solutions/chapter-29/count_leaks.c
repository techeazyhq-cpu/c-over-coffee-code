#include <stdio.h>
#include <stdlib.h>

static int units_out = 0;

static void *my_malloc(const size_t bytes)
{
    void *const unit = malloc(bytes);

    if (unit != NULL) {
        units_out++;
    }
    return unit;
}

static void my_free(void *const unit)
{
    if (unit != NULL) {
        units_out--;
    }
    free(unit);
}

int main(void)
{
    char *const first = my_malloc(10);
    char *const second = my_malloc(20);
    char *const third = my_malloc(30);

    my_free(first);
    my_free(third);
    printf("units still out: %d\n", units_out);
    (void)second;
    return 0;
}
