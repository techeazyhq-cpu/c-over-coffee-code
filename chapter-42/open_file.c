#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    FILE *const menu = fopen("menu.txt", "r");

    if (menu == NULL) {
        perror("menu.txt");
        return EXIT_FAILURE;
    }

    char line[80];

    if (fgets(line, sizeof line, menu) != NULL) {
        printf("first line: %s", line);
    }
    fclose(menu);
    return EXIT_SUCCESS;
}
