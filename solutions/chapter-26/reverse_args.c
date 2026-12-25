#include <stdio.h>

/* Version 1: counts with argc. Version 2: walks to the NULL stop sign. */
static void reverse_with_argc(const int argc, char *const argv[])
{
    for (int i = argc - 1; i >= 1; i--) {
        printf("%s\n", argv[i]);
    }
}

static void reverse_with_null(char *const argv[])
{
    char *const *end = argv;

    while (*end != NULL) {
        end++;                       /* end now sits on the NULL */
    }
    while (end > argv + 1) {
        end--;
        printf("%s\n", *end);
    }
}

int main(const int argc, char *const argv[])
{
    reverse_with_argc(argc, argv);
    printf("--\n");
    reverse_with_null(argv);
    return 0;
}
