#include <stdint.h>
#include <stdio.h>

static uintptr_t first_marker;

static void note(const int depth)
{
    const char marker = 0;

    if (depth == 0) {
        first_marker = (uintptr_t)&marker;
    } else if (depth == 1) {
        printf("one frame = %lu bytes\n",
               (unsigned long)(first_marker - (uintptr_t)&marker));
    }
}

static void go_deeper(const int depth)
{
    note(depth);
    if (depth < 1) {
        go_deeper(depth + 1);
    }
}

int main(void)
{
    go_deeper(0);
    return 0;
}
