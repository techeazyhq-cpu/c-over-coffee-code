#include <stdio.h>

#define LINE_CAPACITY 100

int main(void)
{
    char text[LINE_CAPACITY] = "";

    fgets(text, sizeof text, stdin);
    printf("%s", text);
    return 0;
}
