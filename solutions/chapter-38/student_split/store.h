#ifndef STORE_H
#define STORE_H

#include <stddef.h>

#define NAME_SIZE 18

typedef struct {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
} student_t;

typedef enum {
    STORE_OK,
    STORE_CANNOT_OPEN,
    STORE_READ_ERROR,
    STORE_WRITE_ERROR,
    STORE_TOO_BIG,
    STORE_TOO_SHORT,
    STORE_BAD_SIGNATURE,
    STORE_BAD_VERSION,
    STORE_BAD_COUNT,
    STORE_BAD_CHECKSUM,
    STORE_BAD_DATA,
    STORE_BAD_INPUT,
    STORE_BAD_INDEX,
    STORE_NO_MEMORY,
    STORE_STATUS_COUNT
} store_status_t;

/* A sentence for a status, for people. */
const char *store_status_text(const store_status_t status);

/* Writes the whole list, all or nothing (temporary file and rename). */
store_status_t store_save(const char path[], const student_t list[],
                          const size_t count);

/* Reads and checks the whole file. The caller frees *list. */
store_status_t store_load(const char path[], student_t **const list,
                          size_t *const count);

/* Reads one record without reading the others (no checksum check). */
store_status_t store_peek(const char path[], const size_t index,
                          student_t *const student);

#endif
