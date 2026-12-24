#include <stdio.h>

void make_upper(char *const text)
{
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
}

int main(void)
{
    char order[] = "one flat white, please";

    printf("before: %s\n", order);
    make_upper(order);
    printf("after : %s\n", order);
    return 0;
}
