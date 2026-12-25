#include <stdio.h>
#include <stdlib.h>

#define DEPTH 3

int global_total = 0;

static void show(const int level, const int *const local,
                 const int *const static_one, const int *const heap_one)
{
    printf("level %d: global %p  static %p  local %p  malloc %p\n", level,
           (const void *)&global_total, (const void *)static_one,
           (const void *)local, (const void *)heap_one);
}

static void call_itself(const int level)
{
    static int static_counter = 0;
    int local = level;
    int *const heap_one = malloc(sizeof *heap_one);

    show(level, &local, &static_counter, heap_one);
    if (level < DEPTH) {
        call_itself(level + 1);
    }
    free(heap_one);
}

int main(void)
{
    call_itself(1);
    return 0;
}
