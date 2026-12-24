#include <stdio.h>

int main(const int argc, char *const argv[])
{
    if (argc > 0) {
        printf("I was started as: %s\n", argv[0]);
    }
    return 0;
}
