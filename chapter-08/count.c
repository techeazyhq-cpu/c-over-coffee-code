#include <stdio.h>

int main(void)
{
    const int characters_printed = printf("Hello!\n");

    printf("printf just printed %d characters\n", characters_printed);
    return 0;
}
