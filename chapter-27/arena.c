#include <stdio.h>
#include <stddef.h>

#define ARENA_BYTES 1024

static unsigned char arena[ARENA_BYTES];
static size_t arena_used;

static void *arena_take(const size_t bytes)
{
    if (bytes > ARENA_BYTES - arena_used) {
        return NULL;
    }

    void *const piece = &arena[arena_used];
    arena_used += bytes;
    return piece;
}

int main(void)
{
    int *const first = arena_take(100 * sizeof *first);
    int *const second = arena_take(100 * sizeof *second);
    int *const third = arena_take(100 * sizeof *third);

    printf("first piece:  %s\n", first != NULL ? "granted" : "refused");
    printf("second piece: %s\n", second != NULL ? "granted" : "refused");
    printf("third piece:  %s\n", third != NULL ? "granted" : "refused");
    printf("bytes used: %zu of %d\n", arena_used, ARENA_BYTES);
    return 0;
}
