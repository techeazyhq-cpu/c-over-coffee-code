#include <stdio.h>
#include <time.h>

#define LOG_PATH "visits.log"
#define STAMP_SIZE 32
#define STAMP_FORMAT "%Y-%m-%d %H:%M:%S"

int main(void)
{
    const time_t now = time(NULL);
    const struct tm *const local = localtime(&now);
    char stamp[STAMP_SIZE];

    if (local == NULL || strftime(stamp, sizeof stamp, STAMP_FORMAT, local) == 0) {
        fprintf(stderr, "cannot format the time\n");
        return 1;
    }

    FILE *const file = fopen(LOG_PATH, "a");

    if (file == NULL) {
        perror(LOG_PATH);
        return 1;
    }
    fprintf(file, "visit at %s\n", stamp);
    if (fclose(file) == EOF) {
        perror("saving " LOG_PATH);
        return 1;
    }
    return 0;
}
