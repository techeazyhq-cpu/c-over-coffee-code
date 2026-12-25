#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define LOG_PATH "app.log"
#define MESSAGE_COUNT 100000

typedef enum {
    LOG_REOPEN,          /* open, write, close for every message */
    LOG_KEEP_FLUSH,      /* keep the file open, fflush after every message */
    LOG_KEEP_BUFFERED    /* keep the file open, flush only at the end */
} log_design_t;

/* Design A: nothing stays open between calls. */
static bool log_message_reopen(const char level[], const char text[])
{
    FILE *const file = fopen(LOG_PATH, "a");

    if (file == NULL) {
        return false;
    }
    fprintf(file, "[%s] %s\n", level, text);
    return fclose(file) == 0;
}

/* Design B and C: one open file for the life of the program. */
static bool log_message_kept(FILE *const file, const char level[],
                             const char text[], const bool flush_each_time)
{
    if (fprintf(file, "[%s] %s\n", level, text) < 0) {
        return false;
    }
    return !flush_each_time || fflush(file) == 0;
}

static log_design_t choose_design(const char name[])
{
    if (strcmp(name, "reopen") == 0) {
        return LOG_REOPEN;
    }
    return (strcmp(name, "flush") == 0) ? LOG_KEEP_FLUSH : LOG_KEEP_BUFFERED;
}

int main(const int argc, char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s reopen|flush|buffered\n", argv[0]);
        return 2;
    }

    const log_design_t design = choose_design(argv[1]);
    FILE *const file = (design == LOG_REOPEN) ? NULL : fopen(LOG_PATH, "a");
    bool ok = design == LOG_REOPEN || file != NULL;

    for (int count = 1; ok && count <= MESSAGE_COUNT; count++) {
        if (design == LOG_REOPEN) {
            ok = log_message_reopen("INFO", "order served");
        } else {
            ok = log_message_kept(file, "INFO", "order served",
                                  design == LOG_KEEP_FLUSH);
        }
    }
    if (file != NULL) {
        ok = (fclose(file) == 0) && ok;
    }
    if (!ok) {
        perror(LOG_PATH);
        return 1;
    }
    return 0;
}
