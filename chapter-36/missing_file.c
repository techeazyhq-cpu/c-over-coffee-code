#include <errno.h>
#include <stdio.h>
#include <string.h>

#define MISSING_PATH "no_such_file.txt"

int main(void)
{
    FILE *const file = fopen(MISSING_PATH, "r");

    if (file == NULL) {
        const int saved_errno = errno;

        printf("errno    = %d\n", saved_errno);
        printf("strerror = %s\n", strerror(saved_errno));
        errno = saved_errno;
        perror("perror  ");
        return 1;
    }
    fclose(file);
    return 0;
}
