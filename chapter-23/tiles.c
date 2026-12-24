#include <stdio.h>

int main(void)
{
    const char drink[] = "Latte";

    printf("sizeof drink = %zu\n", sizeof drink);

    for (size_t i = 0; i < sizeof drink; i++) {
        if (drink[i] == '\0') {
            printf("drink[%zu] = %3d  '\\0'  (the stop tile)\n", i, drink[i]);
        } else {
            printf("drink[%zu] = %3d  '%c'\n", i, drink[i], drink[i]);
        }
    }
    return 0;
}
