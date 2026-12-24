#include <stdio.h>

void my_strcpy(char *const destination, const char *const source)
{
    size_t i = 0;

    while (source[i] != '\0') {
        destination[i] = source[i];
        i++;
    }
    destination[i] = '\0';
}

int main(void)
{
    char small_cup[6];
    const char order[] = "Cappuccino";

    my_strcpy(small_cup, order);
    printf("%s\n", small_cup);
    return 0;
}
