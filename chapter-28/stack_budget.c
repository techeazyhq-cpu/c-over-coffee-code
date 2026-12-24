#include <stdio.h>
#include <sys/resource.h>

#define BYTES_PER_KIB 1024UL

int main(void)
{
    struct rlimit limit;

    if (getrlimit(RLIMIT_STACK, &limit) != 0) {
        perror("getrlimit");
        return 1;
    }
    if (limit.rlim_cur == RLIM_INFINITY) {
        printf("stack limit: unlimited\n");
    } else {
        printf("stack limit: %lu KiB\n",
               (unsigned long)limit.rlim_cur / BYTES_PER_KIB);
    }
    return 0;
}
