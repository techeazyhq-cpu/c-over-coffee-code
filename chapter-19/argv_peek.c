#include <stdio.h>

int main(int argc, char **argv)
{
    printf("Words on the command line: %d\n", argc);
    printf("The first word is: %s\n", *argv);
    printf("Its first letter is: %c\n", **argv);
    return 0;
}
