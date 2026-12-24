#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define STEP_COUNT 400000000UL

typedef uint32_t (*step_fn_t)(uint32_t, uint32_t);

static uint32_t mix_a(const uint32_t state, const uint32_t index)
{
    return state * 31u + index;
}

static uint32_t mix_b(const uint32_t state, const uint32_t index)
{
    return state * 33u + (index ^ 5u);
}

static uint32_t run_direct(void)
{
    uint32_t state = 1;

    for (uint32_t i = 0; i < STEP_COUNT; i++) {
        state = mix_a(state, i);
    }
    return state;
}

static uint32_t run_through_pointer(const step_fn_t step)
{
    uint32_t state = 1;

    for (uint32_t i = 0; i < STEP_COUNT; i++) {
        state = step(state, i);
    }
    return state;
}

static double seconds_since(const clock_t start)
{
    return (double)(clock() - start) / CLOCKS_PER_SEC;
}

int main(const int argc, const char *const argv[])
{
    (void)argv;
    const step_fn_t choices[] = { mix_a, mix_b };
    const step_fn_t chosen = choices[argc > 5];
    clock_t start = clock();
    const uint32_t direct = run_direct();

    printf("direct call:  %.2f seconds (result %u)\n", seconds_since(start),
           direct);
    start = clock();
    const uint32_t indirect = run_through_pointer(chosen);

    printf("via pointer:  %.2f seconds (result %u)\n", seconds_since(start),
           indirect);
    return EXIT_SUCCESS;
}
