#include <stdio.h>
#include <threads.h>

static int greet(void *const name)
{
    printf("Hello from the %s cook\n", (const char *)name);
    return 42;
}

int main(void)
{
    thrd_t cook;
    int result = 0;

    if (thrd_create(&cook, greet, "left") != thrd_success) {
        return 1;
    }
    thrd_join(cook, &result);
    printf("the cook returned %d\n", result);
    return 0;
}
