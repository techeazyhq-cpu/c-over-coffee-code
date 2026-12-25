#include <stdint.h>
#include <stdio.h>

#define MAX_DEPTH 5

static void probe(const int depth, const uintptr_t previous)
{
    const char marker = 0;
    const uintptr_t here = (uintptr_t)&marker;

    if (depth == 1) {
        printf("depth %d: marker at %p\n", depth, (const void *)&marker);
    } else {
        printf("depth %d: marker at %p, %lu bytes below the last one\n",
               depth, (const void *)&marker,
               (unsigned long)(previous - here));
    }
    if (depth < MAX_DEPTH) {
        probe(depth + 1, here);
    }
}

int main(void)
{
    probe(1, 0);
    return 0;
}
