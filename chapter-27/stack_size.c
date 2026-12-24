#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>

int main(void)
{
    struct rlimit limit;
    if (getrlimit(RLIMIT_STACK, &limit) != 0) {
        perror("getrlimit");
        return EXIT_FAILURE;
    }

    printf("Stack limit: %lu bytes\n", (unsigned long)limit.rlim_cur);
    return EXIT_SUCCESS;
}
