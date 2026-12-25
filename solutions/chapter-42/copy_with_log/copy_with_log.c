#include <stdio.h>
#include <stdlib.h>

#include "copy_with_log.h"

status_t copy_file_with_log(const char from[], const char to[],
                            const char log_path[])
{
    status_t status = STATUS_OK;
    FILE *input = NULL;
    char *buffer = NULL;
    FILE *output = NULL;
    FILE *log = NULL;
    size_t total = 0;

    input = fopen(from, "rb");
    if (input == NULL) {
        status = STATUS_CANNOT_OPEN;
        goto cleanup;
    }
    buffer = malloc(COPY_BUFFER_SIZE);
    if (buffer == NULL) {
        status = STATUS_NO_MEMORY;
        goto cleanup;
    }
    output = fopen(to, "wb");
    if (output == NULL) {
        status = STATUS_CANNOT_OPEN;
        goto cleanup;
    }
    log = fopen(log_path, "a");
    if (log == NULL) {
        status = STATUS_CANNOT_OPEN;
        goto cleanup;
    }

    size_t count = 0;

    while ((count = fread(buffer, 1, COPY_BUFFER_SIZE, input)) > 0) {
        if (fwrite(buffer, 1, count, output) != count) {
            status = STATUS_WRITE_ERROR;
            goto cleanup;
        }
        total += count;
    }
    if (ferror(input)) {
        status = STATUS_READ_ERROR;
        goto cleanup;
    }
    if (fprintf(log, "copied %s to %s: %zu bytes\n", from, to, total) < 0) {
        status = STATUS_WRITE_ERROR;
    }

cleanup:
    if (log != NULL && fclose(log) != 0 && status == STATUS_OK) {
        status = STATUS_WRITE_ERROR;
    }
    if (output != NULL && fclose(output) != 0 && status == STATUS_OK) {
        status = STATUS_WRITE_ERROR;
    }
    free(buffer);
    if (input != NULL) {
        fclose(input);
    }
    return status;
}
