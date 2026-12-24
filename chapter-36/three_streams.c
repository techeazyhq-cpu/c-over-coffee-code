#include <stdio.h>

int main(void)
{
    printf("This line goes to stdout (the normal results).\n");
    fprintf(stdout, "So does this one: printf is fprintf with stdout.\n");
    fprintf(stderr, "This line goes to stderr (the warnings).\n");
    return 0;
}
