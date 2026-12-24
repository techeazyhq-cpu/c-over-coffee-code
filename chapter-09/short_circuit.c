#include <stdio.h>

static int noisy_true(const char label[])
{
    printf("  checked %s\n", label);
    return 1;
}

static int noisy_false(const char label[])
{
    printf("  checked %s\n", label);
    return 0;
}

int main(void)
{
    printf("false && true:\n");
    if (noisy_false("left") && noisy_true("right")) {
        printf("  both true\n");
    }

    printf("true || true:\n");
    if (noisy_true("left") || noisy_true("right")) {
        printf("  at least one true\n");
    }
    return 0;
}
