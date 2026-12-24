#include <stdio.h>

int my_strcmp(const char *const left, const char *const right)
{
    size_t i = 0;

    while (left[i] != '\0' && left[i] == right[i]) {
        i++;
    }
    return (unsigned char)left[i] - (unsigned char)right[i];
}

int main(void)
{
    const char first[] = "Latte";
    const char second[] = "Latte";
    const char third[] = "Latte!";
    const char fourth[] = "Mocha";

    printf("Latte vs Latte  : %d\n", my_strcmp(first, second));
    printf("Latte vs Latte! : %d\n", my_strcmp(first, third));
    printf("Latte vs Mocha  : %d\n", my_strcmp(first, fourth));
    printf("Mocha vs Latte  : %d\n", my_strcmp(fourth, first));
    return 0;
}
