#include <stdio.h>
#include <string.h>

int main(const int argc, char *const argv[])
{
    size_t letters = 0;

    for (int i = 1; i < argc; i++) {
        letters += strlen(argv[i]);
    }
    printf("%d arguments, %zu characters in total\n", argc - 1, letters);
    return 0;
}
