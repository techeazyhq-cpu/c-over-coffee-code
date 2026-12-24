#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define PLACE_SIZE 4

static void say_where_we_are(void)
{
    char place[PLACE_SIZE];

    if (getcwd(place, sizeof place) != NULL) {
        printf("Working in %s\n", place);
    }
}

int main(void)
{
    FILE *const menu = fopen("menu.txt", "r");

    if (menu == NULL) {
        say_where_we_are();
        perror("menu.txt");
        return EXIT_FAILURE;
    }
    fclose(menu);
    return EXIT_SUCCESS;
}
