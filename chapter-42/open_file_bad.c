#include <stdio.h>

int main(void)
{
    FILE *const menu = fopen("menu.txt", "r");
    char line[80];

    fgets(line, sizeof line, menu);
    printf("first line: %s", line);
    fclose(menu);
    return 0;
}
