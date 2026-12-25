#include <stdio.h>
#include <stdlib.h>

#include "copy_common.h"

#define LOG_PATH "copy.log"

status_t copy_file(const char from[], const char to[])
{
    status_t status = STATUS_CANNOT_OPEN;
    FILE *const input = fopen(from, "rb");

    if (input != NULL) {
        status = STATUS_NO_MEMORY;
        char *const buffer = malloc(COPY_BUFFER_SIZE);

        if (buffer != NULL) {
            status = STATUS_CANNOT_OPEN;
            FILE *const output = fopen(to, "wb");

            if (output != NULL) {
                status = STATUS_CANNOT_OPEN;
                FILE *const log = fopen(LOG_PATH, "a");

                if (log != NULL) {
                    status = STATUS_OK;
                    size_t count = 0;
                    size_t total = 0;

                    while (status == STATUS_OK) {
                        count = fread(buffer, 1, COPY_BUFFER_SIZE, input);
                        if (count == 0) {
                            break;
                        }
                        if (fwrite(buffer, 1, count, output) != count) {
                            status = STATUS_WRITE_ERROR;
                        }
                        total += count;
                    }
                    if (ferror(input) && status == STATUS_OK) {
                        status = STATUS_READ_ERROR;
                    }
                    if (fprintf(log, "copied %zu bytes\n", total) < 0
                        && status == STATUS_OK) {
                        status = STATUS_WRITE_ERROR;
                    }
                    if (fclose(log) != 0 && status == STATUS_OK) {
                        status = STATUS_WRITE_ERROR;
                    }
                }
                if (fclose(output) != 0 && status == STATUS_OK) {
                    status = STATUS_WRITE_ERROR;
                }
            }
            free(buffer);
        }
        fclose(input);
    }
    return status;
}
