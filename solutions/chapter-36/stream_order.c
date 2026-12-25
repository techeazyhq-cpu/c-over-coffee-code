#include <stdio.h>
#include <string.h>

#define MESSAGE_COUNT 10

int main(const int argc, char *const argv[])
{
    if (argc == 2 && strcmp(argv[1], "unbuffered") == 0) {
        setvbuf(stdout, NULL, _IONBF, 0);
    }
    for (int number = 1; number <= MESSAGE_COUNT; number++) {
        if (number % 2 == 1) {
            printf("message %d (stdout)\n", number);
        } else {
            fprintf(stderr, "message %d (stderr)\n", number);
        }
    }
    return 0;
}
