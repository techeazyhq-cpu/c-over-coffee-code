#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* Gives the unit back and clears the caller's pointer in one step. */
static void release_int(int **const unit_holder)
{
    free(*unit_holder);
    *unit_holder = NULL;
}

int main(void)
{
    int *unit = malloc(sizeof *unit);

    if (unit == NULL) {
        return 1;
    }
    *unit = 42;

    const uintptr_t old_address = (uintptr_t)unit;

    printf("before free: unit = 0x%" PRIxPTR ", holds %d\n",
           old_address, *unit);

    free(unit);
    printf("after free:  the unit at 0x%" PRIxPTR " is no longer ours\n",
           old_address);

    unit = NULL;
    free(unit);
    printf("free(NULL) did nothing, and that is allowed\n");

    int *other = malloc(sizeof *other);

    release_int(&other);
    printf("after release_int: other = %p\n", (void *)other);
    release_int(&other);
    printf("calling it twice is safe now\n");
    return 0;
}
