#include <stdio.h>
#include <stdlib.h>

#define LOG_BYTES 100

/* Rents the buffer on the first call and reuses it after that. */
static char *reserve_log(void)
{
    static char *log = NULL;

    if (log == NULL) {
        log = malloc(LOG_BYTES);
    }
    return log;
}

int main(void)
{
    for (int round = 1; round <= 3; round++) {
        char *const log = reserve_log();

        if (log == NULL) {
            return 1;
        }
        snprintf(log, LOG_BYTES, "round %d", round);
        printf("%s at %p\n", log, (void *)log);
    }
    return 0;
}
