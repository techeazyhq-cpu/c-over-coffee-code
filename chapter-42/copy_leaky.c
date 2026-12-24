#include <stdio.h>
#include <stdlib.h>

#include "copy_common.h"

status_t copy_file(const char from[], const char to[])
{
    FILE *const input = fopen(from, "rb");

    if (input == NULL) {
        return STATUS_CANNOT_OPEN;
    }

    char *const buffer = malloc(COPY_BUFFER_SIZE);

    if (buffer == NULL) {
        return STATUS_NO_MEMORY;
    }

    FILE *const output = fopen(to, "wb");

    if (output == NULL) {
        return STATUS_CANNOT_OPEN;
    }

    size_t count = 0;

    while ((count = fread(buffer, 1, COPY_BUFFER_SIZE, input)) > 0) {
        if (fwrite(buffer, 1, count, output) != count) {
            return STATUS_WRITE_ERROR;
        }
    }

    free(buffer);
    fclose(input);
    fclose(output);
    return STATUS_OK;
}
