#include <stdio.h>

int main(const int argc, char *const argv[])
{
    printf("argc = %d\n", argc);
    printf("argv[argc] is %s\n", argv[argc] == NULL ? "NULL" : "not NULL");

    int count = 0;
    for (char *const *word = argv; *word != NULL; word++) {
        count++;
    }
    printf("Walking until NULL found %d words\n", count);
    return 0;
}
