#include <stdio.h>

#define STEPS 4

static void walk(void)
{
    const void *const *frame = __builtin_frame_address(0);

    for (int step = 0; step < STEPS && frame != NULL; step++) {
        printf("step %d: frame at %p, saved marker %p, return to %p\n",
               step, (const void *)frame, frame[0], frame[1]);
        frame = frame[0];
    }
}

static void level_two(void)
{
    walk();
}

static void level_one(void)
{
    level_two();
}

int main(void)
{
    level_one();
    return 0;
}
