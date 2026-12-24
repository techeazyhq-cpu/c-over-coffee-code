#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static int shop_counter = 0;

static int add(const int first, const int second)
{
    return first + second;
}

static void show(const char label[], const uintptr_t address)
{
    printf("%-24s 0x%012" PRIxPTR "\n", label, address);
}

int main(void)
{
    int on_stack = 1;
    int *const on_heap = malloc(sizeof *on_heap);

    if (on_heap == NULL) {
        return EXIT_FAILURE;
    }
    show("function add", (uintptr_t)add);
    show("function main", (uintptr_t)main);
    show("function printf", (uintptr_t)printf);
    show("global shop_counter", (uintptr_t)&shop_counter);
    show("heap block", (uintptr_t)on_heap);
    show("local on_stack", (uintptr_t)&on_stack);
    printf("add(2, 3) = %d\n", add(2, 3));
    free(on_heap);
    return EXIT_SUCCESS;
}
