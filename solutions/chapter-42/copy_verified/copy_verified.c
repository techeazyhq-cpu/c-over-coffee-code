#include <stdio.h>
#include <stdlib.h>

#include "copy_verified.h"

/* Returns the size, or -1 when fseek or ftell fails. Restores the position. */
static long size_of_stream(FILE *const stream)
{
    const long start = ftell(stream);

    if (start < 0 || fseek(stream, 0, SEEK_END) != 0) {
        return -1;
    }

    const long size = ftell(stream);

    if (fseek(stream, start, SEEK_SET) != 0) {
        return -1;
    }
    return size;
}

status_t copy_file_verified(const char from[], const char to[])
{
    status_t status = STATUS_OK;
    FILE *input = NULL;
    FILE *output = NULL;
    char *buffer = NULL;
    long input_size = 0;
    long output_size = 0;

    input = fopen(from, "rb");                          /* can fail */
    if (input == NULL) {
        status = STATUS_CANNOT_OPEN;
        goto cleanup;
    }
    input_size = size_of_stream(input);                 /* fseek, ftell, fseek */
    if (input_size < 0) {
        status = STATUS_SEEK_ERROR;
        goto cleanup;
    }
    buffer = malloc(COPY_BUFFER_SIZE);                  /* can fail */
    if (buffer == NULL) {
        status = STATUS_NO_MEMORY;
        goto cleanup;
    }
    output = fopen(to, "wb");                           /* can fail */
    if (output == NULL) {
        status = STATUS_CANNOT_OPEN;
        goto cleanup;
    }

    size_t count = 0;

    while ((count = fread(buffer, 1, COPY_BUFFER_SIZE, input)) > 0) {
        if (fwrite(buffer, 1, count, output) != count) { /* can fail */
            status = STATUS_WRITE_ERROR;
            goto cleanup;
        }
    }
    if (ferror(input)) {                                /* fread failed */
        status = STATUS_READ_ERROR;
        goto cleanup;
    }
    if (fflush(output) != 0) {                          /* data reaches the OS */
        status = STATUS_WRITE_ERROR;
        goto cleanup;
    }
    output_size = size_of_stream(output);
    if (output_size < 0) {
        status = STATUS_SEEK_ERROR;
    } else if (output_size != input_size) {
        status = STATUS_SIZE_MISMATCH;
    }

cleanup:
    if (output != NULL && fclose(output) != 0 && status == STATUS_OK) {
        status = STATUS_WRITE_ERROR;                    /* fclose can fail */
    }
    free(buffer);
    if (input != NULL) {
        fclose(input);
    }
    return status;
}
