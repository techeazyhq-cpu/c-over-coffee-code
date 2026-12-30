#include <stdio.h>
#include <string.h>

#define NAME_SIZE 32

int main(void)
{
    char name[NAME_SIZE];

    if (fgets(name, sizeof name, stdin) == NULL) {
        return 1;
    }
    printf("Hello, [%s]\n", name);
    printf("letters before strip: %zu\n", strlen(name));

    name[strcspn(name, "\n")] = '\0';

    printf("Hello, [%s]\n", name);
    printf("letters after strip:  %zu\n", strlen(name));
    return 0;
}
