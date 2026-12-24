#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define RENT_BYTES ((size_t)4 * 1024 * 1024 * 1024)
#define TOUCH_BYTES ((size_t)64 * 1024 * 1024)
#define MIB (1024 * 1024)

/* Reads how much memory the process really holds, from /proc/self/statm. */
static long resident_mib(void)
{
    long total_pages = 0;
    long resident_pages = 0;
    FILE *const statm = fopen("/proc/self/statm", "r");

    if (statm == NULL) {
        return -1;
    }
    if (fscanf(statm, "%ld %ld", &total_pages, &resident_pages) != 2) {
        resident_pages = -1;
    }
    fclose(statm);
    return resident_pages * sysconf(_SC_PAGESIZE) / MIB;
}

int main(void)
{
    char *const units = malloc(RENT_BYTES);

    if (units == NULL) {
        printf("The front desk said no.\n");
        return 1;
    }
    printf("rented 4 GiB, really in RAM: %ld MiB\n", resident_mib());

    for (size_t offset = 0; offset < TOUCH_BYTES; offset++) {
        units[offset] = 1;
    }
    printf("wrote 64 MiB,  really in RAM: %ld MiB\n", resident_mib());

    free(units);
    return 0;
}
