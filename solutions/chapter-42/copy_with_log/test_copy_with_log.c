#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>

#include "copy_with_log.h"
#include "fault_both.h"

#define GOOD_INPUT "input.bin"
#define GOOD_OUTPUT "output.bin"
#define GOOD_LOG "copy.log"
#define BIG_SIZE 20000

static int failures = 0;

/* Counts the open file descriptors of this process. */
static int count_descriptors(void)
{
    DIR *const folder = opendir("/proc/self/fd");
    int count = 0;

    if (folder == NULL) {
        return -1;
    }
    while (readdir(folder) != NULL) {
        count++;
    }
    closedir(folder);
    return count;
}

static void make_input(void)
{
    FILE *const file = fopen(GOOD_INPUT, "wb");

    for (int i = 0; i < BIG_SIZE; i++) {
        fputc(i % 251, file);
    }
    fclose(file);
}

static void run(const char name[], const status_t expected, const char from[],
                const char to[], const char log[])
{
    const int before = count_descriptors();
    const status_t status = copy_file_with_log(from, to, log);
    const int after = count_descriptors();
    const int good = (status == expected) && (before == after);

    printf("%-34s -> %-30s descriptors %d -> %d  %s\n", name,
           status_text(status), before, after, good ? "ok" : "UNEXPECTED");
    if (!good) {
        failures++;
    }
    fault_fopen_at(0);
    fault_malloc_at(0);
}

int main(void)
{
    make_input();
    remove(GOOD_LOG);

    run("no failure", STATUS_OK, GOOD_INPUT, GOOD_OUTPUT, GOOD_LOG);
    fault_fopen_at(1);
    run("fopen #1 fails (input)", STATUS_CANNOT_OPEN, GOOD_INPUT, GOOD_OUTPUT, GOOD_LOG);
    fault_malloc_at(1);
    run("malloc #1 fails (buffer)", STATUS_NO_MEMORY, GOOD_INPUT, GOOD_OUTPUT, GOOD_LOG);
    fault_fopen_at(2);
    run("fopen #2 fails (output)", STATUS_CANNOT_OPEN, GOOD_INPUT, GOOD_OUTPUT, GOOD_LOG);
    fault_fopen_at(3);
    run("fopen #3 fails (log)", STATUS_CANNOT_OPEN, GOOD_INPUT, GOOD_OUTPUT, GOOD_LOG);
    run("output is /dev/full (write error)", STATUS_WRITE_ERROR, GOOD_INPUT, "/dev/full", GOOD_LOG);
    run("log is /dev/full (flush error)", STATUS_WRITE_ERROR, GOOD_INPUT, GOOD_OUTPUT, "/dev/full");
    run("input is a folder (read error)", STATUS_READ_ERROR, ".", GOOD_OUTPUT, GOOD_LOG);

    printf("%d wrong\n", failures);
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
