#include <stdio.h>

int main(void)
{
    const char first[] = "Latte";
    const char second[] = "Latte";

    if (first == second) {
        printf("same drink\n");
    } else {
        printf("different drinks\n");
    }
    printf("first is at  %p\n", (const void *)first);
    printf("second is at %p\n", (const void *)second);
    return 0;
}
