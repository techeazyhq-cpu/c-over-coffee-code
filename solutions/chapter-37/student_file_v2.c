/* student_file_v2.c: the Chapter 37 student file, extended.
   Format version 2 adds an 8-bit age to every record (25 bytes instead
   of 24). This program reads version 1 and version 2 files and writes
   version 2.

   Build the new program:     gcc -std=c11 -Wall -Wextra -pedantic \
                                  -D_POSIX_C_SOURCE=200809L student_file_v2.c
   Build an "old" program
   that knows version 1 only: add -DKNOWN_VERSION=1

   Commands: write, list, show [--check], set, find, add, remove, sort,
   export (CSV to the screen) and import (CSV to a binary file). */

#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* ---- The file format ----------------------------------------------------
   bytes  0..7   signature  89 'C' 'A' 'F' 0D 0A 1A 0A
   bytes  8..9   format version      (16 bits, least significant first)
   bytes 10..11  name size           (16 bits)
   bytes 12..15  number of records   (32 bits)
   then, for each record:
       18 bytes  name, padded with zero bytes
        4 bytes  roll number         (32 bits)
        2 bytes  marks times ten     (16 bits)
        1 byte   age                 (8 bits, version 2 only)
   last 4 bytes  CRC-32 of everything before them
   ------------------------------------------------------------------------ */

#ifndef KNOWN_VERSION
#define KNOWN_VERSION 2
#endif
#ifndef MAX_FILE_SIZE
#define MAX_FILE_SIZE (1u << 20)
#endif

#define NAME_SIZE 18
#define SIGNATURE_SIZE 8
#define HEADER_SIZE 16
#define RECORD_SIZE_V1 24
#define RECORD_SIZE_V2 25
#define CHECKSUM_SIZE 4
#define MAX_MARKS 100.0
#define MARKS_SCALE 10.0
#define MAX_MARKS_TENTHS 1000
#define MAX_AGE 255
#define PATH_SIZE 256
#define TEMP_SUFFIX ".tmp"
#define DECIMAL_BASE 10
#define CRC_START 0xFFFFFFFFu
#define CRC_POLYNOMIAL 0xEDB88320u
#define BITS_PER_BYTE 8
#define BLOCK_SIZE 4096
#define CSV_LINE_SIZE 128
#define CSV_HEADER "name,roll,marks,age"
#define CSV_FIELDS_MIN 3
#define CSV_FIELDS_MAX 4

#define OFFSET_VERSION 8
#define OFFSET_NAME_SIZE 10
#define OFFSET_COUNT 12
#define OFFSET_ROLL NAME_SIZE
#define OFFSET_MARKS (NAME_SIZE + 4)
#define OFFSET_AGE (NAME_SIZE + 6)

typedef struct {
    char name[NAME_SIZE];
    int roll_number;
    double marks;
    int age;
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
    STORE_NEWER_VERSION,
    STORE_BAD_COUNT,
    STORE_BAD_CHECKSUM,
    STORE_BAD_DATA,
    STORE_BAD_INPUT,
    STORE_BAD_INDEX,
    STORE_NO_MEMORY,
    STORE_NOT_FOUND,
    STORE_STATUS_COUNT
} store_status_t;

static const char *const status_text[STORE_STATUS_COUNT] = {
    [STORE_OK] = "ok",
    [STORE_CANNOT_OPEN] = "cannot open the file",
    [STORE_READ_ERROR] = "read error",
    [STORE_WRITE_ERROR] = "write error",
    [STORE_TOO_BIG] = "file is too big",
    [STORE_TOO_SHORT] = "file is too short to be a student file",
    [STORE_BAD_SIGNATURE] = "wrong signature: this is not a student file",
    [STORE_BAD_VERSION] = "unknown format version or name size",
    [STORE_NEWER_VERSION] =
        "this file was made by a newer program: please update this one",
    [STORE_BAD_COUNT] = "the record count does not match the file size",
    [STORE_BAD_CHECKSUM] = "checksum mismatch: the file is damaged",
    [STORE_BAD_DATA] = "a record holds impossible values",
    [STORE_BAD_INPUT] = "a name, roll number, marks or age cannot be saved",
    [STORE_BAD_INDEX] = "no such record number",
    [STORE_NO_MEMORY] = "out of memory",
    [STORE_NOT_FOUND] = "no student with that name",
};

static const unsigned char signature[SIGNATURE_SIZE] = {
    0x89, 'C', 'A', 'F', '\r', '\n', 0x1A, '\n'};

/* ---- Checksum ------------------------------------------------------ */

static uint32_t crc32_update(const uint32_t start, const unsigned char data[],
                             const size_t size)
{
    uint32_t crc = start;

    for (size_t i = 0; i < size; i++) {
        crc ^= data[i];
        for (int bit = 0; bit < BITS_PER_BYTE; bit++) {
            const uint32_t lowest = crc & 1u;

            crc >>= 1;
            if (lowest != 0) {
                crc ^= CRC_POLYNOMIAL;
            }
        }
    }
    return crc;
}

static uint32_t crc32(const unsigned char data[], const size_t size)
{
    return ~crc32_update(CRC_START, data, size);
}

/* ---- Numbers as bytes, least significant byte first ---------------- */

static void put_u16(unsigned char bytes[], const uint16_t value)
{
    bytes[0] = (unsigned char)value;
    bytes[1] = (unsigned char)(value >> 8);
}

static void put_u32(unsigned char bytes[], const uint32_t value)
{
    bytes[0] = (unsigned char)value;
    bytes[1] = (unsigned char)(value >> 8);
    bytes[2] = (unsigned char)(value >> 16);
    bytes[3] = (unsigned char)(value >> 24);
}

static uint16_t get_u16(const unsigned char bytes[])
{
    return (uint16_t)(bytes[0] | (bytes[1] << 8));
}

static uint32_t get_u32(const unsigned char bytes[])
{
    return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8) |
           ((uint32_t)bytes[2] << 16) | ((uint32_t)bytes[3] << 24);
}

/* ---- Versions and record sizes ------------------------------------- */

static size_t record_size_for(const uint16_t version)
{
    if (version == 1) {
        return RECORD_SIZE_V1;
    }
    return (version == 2) ? RECORD_SIZE_V2 : 0;
}

/* ---- One student <-> one record ------------------------------------ */

static bool name_is_valid(const char name[])
{
    const size_t length = strnlen(name, NAME_SIZE);

    if (length == 0 || length == NAME_SIZE) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        if (!isprint((unsigned char)name[i]) || name[i] == ',') {
            return false;
        }
    }
    return true;
}

static store_status_t encode_student(unsigned char record[],
                                     const uint16_t version,
                                     const student_t *const student)
{
    if (!name_is_valid(student->name) || student->roll_number < 0 ||
        !(student->marks >= 0.0 && student->marks <= MAX_MARKS) ||
        student->age < 0 || student->age > MAX_AGE) {
        return STORE_BAD_INPUT;
    }
    memset(record, 0, record_size_for(version));
    memcpy(record, student->name, strlen(student->name));
    put_u32(record + OFFSET_ROLL, (uint32_t)student->roll_number);
    put_u16(record + OFFSET_MARKS,
            (uint16_t)(student->marks * MARKS_SCALE + 0.5));
    if (version >= 2) {
        record[OFFSET_AGE] = (unsigned char)student->age;
    }
    return STORE_OK;
}

static store_status_t decode_student(const unsigned char record[],
                                     const uint16_t version,
                                     student_t *const student)
{
    const uint32_t roll_number = get_u32(record + OFFSET_ROLL);
    const uint16_t marks_tenths = get_u16(record + OFFSET_MARKS);

    if (roll_number > INT_MAX || marks_tenths > MAX_MARKS_TENTHS) {
        return STORE_BAD_DATA;
    }
    memcpy(student->name, record, NAME_SIZE);
    student->name[NAME_SIZE - 1] = '\0';   /* never trust the file */
    student->roll_number = (int)roll_number;
    student->marks = marks_tenths / MARKS_SCALE;
    student->age = (version >= 2) ? record[OFFSET_AGE] : 0;
    return STORE_OK;
}

/* ---- The header ---------------------------------------------------- */

static store_status_t check_header(const unsigned char header[],
                                   uint16_t *const version,
                                   uint32_t *const count)
{
    if (memcmp(header, signature, SIGNATURE_SIZE) != 0) {
        return STORE_BAD_SIGNATURE;
    }

    const uint16_t found = get_u16(header + OFFSET_VERSION);

    if (found > KNOWN_VERSION) {
        return STORE_NEWER_VERSION;
    }
    if (found == 0 || get_u16(header + OFFSET_NAME_SIZE) != NAME_SIZE) {
        return STORE_BAD_VERSION;
    }
    *version = found;
    *count = get_u32(header + OFFSET_COUNT);
    return STORE_OK;
}

/* ---- Writing: streaming, all or nothing ---------------------------- */

/* Writes header, records and checksum one piece at a time. The CRC grows
   as we go, so the whole file never has to be in memory. */
static bool write_stream(FILE *const file, const student_t list[],
                         const size_t count)
{
    unsigned char header[HEADER_SIZE] = {0};
    unsigned char record[RECORD_SIZE_V2];
    unsigned char tail[CHECKSUM_SIZE];

    memcpy(header, signature, SIGNATURE_SIZE);
    put_u16(header + OFFSET_VERSION, KNOWN_VERSION);
    put_u16(header + OFFSET_NAME_SIZE, NAME_SIZE);
    put_u32(header + OFFSET_COUNT, (uint32_t)count);

    uint32_t crc = crc32_update(CRC_START, header, sizeof header);

    if (fwrite(header, 1, sizeof header, file) != sizeof header) {
        return false;
    }
    for (size_t i = 0; i < count; i++) {
        if (encode_student(record, KNOWN_VERSION, &list[i]) != STORE_OK) {
            return false;
        }

        const size_t size = record_size_for(KNOWN_VERSION);

        crc = crc32_update(crc, record, size);
        if (fwrite(record, 1, size, file) != size) {
            return false;
        }
    }
    put_u32(tail, ~crc);
    if (fwrite(tail, 1, sizeof tail, file) != sizeof tail) {
        return false;
    }
    return fflush(file) == 0 && fsync(fileno(file)) == 0;
}

static store_status_t store_save(const char path[], const student_t list[],
                                 const size_t count)
{
    char temp_path[PATH_SIZE];

    if (count > (MAX_FILE_SIZE - HEADER_SIZE - CHECKSUM_SIZE) /
                    record_size_for(KNOWN_VERSION)) {
        return STORE_TOO_BIG;
    }
    if (snprintf(temp_path, sizeof temp_path, "%s%s", path, TEMP_SUFFIX) >=
        (int)sizeof temp_path) {
        return STORE_CANNOT_OPEN;
    }

    FILE *const file = fopen(temp_path, "wb");

    if (file == NULL) {
        return STORE_CANNOT_OPEN;
    }

    bool ok = write_stream(file, list, count);

    ok = (fclose(file) == 0) && ok;
    if (!ok) {
        remove(temp_path);
        return STORE_BAD_INPUT;       /* a bad record is the usual cause */
    }
    if (rename(temp_path, path) != 0) {
        remove(temp_path);
        return STORE_WRITE_ERROR;
    }
    return STORE_OK;
}

/* ---- Reading: trust nothing ---------------------------------------- */

static store_status_t read_whole_file(const char path[],
                                      unsigned char **const image,
                                      size_t *const size)
{
    FILE *const file = fopen(path, "rb");

    if (file == NULL) {
        return STORE_CANNOT_OPEN;
    }

    store_status_t status = STORE_OK;
    long length = -1;

    if (fseek(file, 0, SEEK_END) == 0) {
        length = ftell(file);
    }
    if (length < 0 || fseek(file, 0, SEEK_SET) != 0) {
        status = STORE_READ_ERROR;
    } else if ((unsigned long)length > MAX_FILE_SIZE) {
        status = STORE_TOO_BIG;
    } else {
        *size = (size_t)length;
        *image = malloc(*size > 0 ? *size : 1);
        if (*image == NULL) {
            status = STORE_NO_MEMORY;
        } else if (fread(*image, 1, *size, file) != *size) {
            free(*image);
            status = STORE_READ_ERROR;
        }
    }
    fclose(file);
    return status;
}

static store_status_t decode_all(const unsigned char image[],
                                 const size_t size, student_t **const list,
                                 size_t *const count)
{
    uint16_t version = 0;
    uint32_t records = 0;
    store_status_t status = STORE_TOO_SHORT;

    if (size >= HEADER_SIZE + CHECKSUM_SIZE) {
        status = check_header(image, &version, &records);
    }
    if (status != STORE_OK) {
        return status;
    }

    const size_t record_size = record_size_for(version);
    const size_t payload = size - HEADER_SIZE - CHECKSUM_SIZE;

    if (payload % record_size != 0 || payload / record_size != records) {
        return STORE_BAD_COUNT;
    }
    if (get_u32(image + size - CHECKSUM_SIZE) !=
        crc32(image, size - CHECKSUM_SIZE)) {
        return STORE_BAD_CHECKSUM;
    }

    student_t *const found = calloc(records > 0 ? records : 1, sizeof *found);

    if (found == NULL) {
        return STORE_NO_MEMORY;
    }
    for (size_t i = 0; i < records; i++) {
        status = decode_student(image + HEADER_SIZE + i * record_size,
                                version, &found[i]);
        if (status != STORE_OK) {
            free(found);
            return status;
        }
    }
    *list = found;
    *count = records;
    return STORE_OK;
}

static store_status_t store_load(const char path[], student_t **const list,
                                 size_t *const count)
{
    unsigned char *image = NULL;
    size_t size = 0;
    store_status_t status = read_whole_file(path, &image, &size);

    if (status == STORE_OK) {
        status = decode_all(image, size, list, count);
        free(image);
    }
    return status;
}

/* Checks the checksum by reading the file in blocks: no big buffer. */
static bool checksum_is_good(FILE *const file, const long size)
{
    unsigned char block[BLOCK_SIZE];
    unsigned char tail[CHECKSUM_SIZE];
    long left = size - CHECKSUM_SIZE;
    uint32_t crc = CRC_START;

    if (size < CHECKSUM_SIZE || fseek(file, 0, SEEK_SET) != 0) {
        return false;
    }
    while (left > 0) {
        const size_t want = (left > BLOCK_SIZE) ? BLOCK_SIZE : (size_t)left;

        if (fread(block, 1, want, file) != want) {
            return false;
        }
        crc = crc32_update(crc, block, want);
        left -= (long)want;
    }
    return fread(tail, 1, sizeof tail, file) == sizeof tail &&
           get_u32(tail) == ~crc;
}

/* Reads one record without reading the others. With check set it also
   verifies the whole file's checksum, which costs a full read. */
static store_status_t store_peek(const char path[], const size_t index,
                                 const bool check, student_t *const student)
{
    FILE *const file = fopen(path, "rb");

    if (file == NULL) {
        return STORE_CANNOT_OPEN;
    }

    unsigned char header[HEADER_SIZE];
    unsigned char record[RECORD_SIZE_V2];
    uint16_t version = 0;
    uint32_t count = 0;
    store_status_t status = STORE_TOO_SHORT;

    if (fread(header, 1, sizeof header, file) == sizeof header) {
        status = check_header(header, &version, &count);
    }
    if (status == STORE_OK && index >= count) {
        status = STORE_BAD_INDEX;
    }

    const size_t record_size = record_size_for(version);

    if (status == STORE_OK && check) {
        const bool sized = fseek(file, 0, SEEK_END) == 0;
        const long size = sized ? ftell(file) : -1;

        if (size != (long)(HEADER_SIZE + count * record_size + CHECKSUM_SIZE)) {
            status = STORE_BAD_COUNT;
        } else if (!checksum_is_good(file, size)) {
            status = STORE_BAD_CHECKSUM;
        }
    }
    if (status == STORE_OK &&
        fseek(file, (long)(HEADER_SIZE + index * record_size), SEEK_SET) !=
            0) {
        status = STORE_READ_ERROR;
    }
    if (status == STORE_OK &&
        fread(record, 1, record_size, file) != record_size) {
        status = STORE_TOO_SHORT;
    }
    if (status == STORE_OK) {
        status = decode_student(record, version, student);
    }
    fclose(file);
    return status;
}

/* ---- Helpers for the commands -------------------------------------- */

static bool parse_long(const char text[], const long low, const long high,
                       long *const number)
{
    char *end = NULL;

    *number = strtol(text, &end, DECIMAL_BASE);
    return end != text && *end == '\0' && *number >= low && *number <= high;
}

static bool parse_marks(const char text[], double *const marks)
{
    char *end = NULL;

    *marks = strtod(text, &end);
    return end != text && *end == '\0' && isfinite(*marks) &&
           *marks >= 0.0 && *marks <= MAX_MARKS;
}

static bool roll_exists(const student_t list[], const size_t count,
                        const int roll_number)
{
    for (size_t i = 0; i < count; i++) {
        if (list[i].roll_number == roll_number) {
            return true;
        }
    }
    return false;
}

static void print_student(const size_t index, const student_t *const student)
{
    printf("%zu: %-10s roll %d  marks %.1f", index, student->name,
           student->roll_number, student->marks);
#if KNOWN_VERSION >= 2
    printf("  age %d", student->age);
#endif
    printf("\n");
}

static int fail(const store_status_t status)
{
    fprintf(stderr, "student_file: %s\n", status_text[status]);
    return 1;
}

/* ---- Commands -------------------------------------------------------- */

static int command_write(const char path[])
{
    const student_t class_list[] = {
        {"Asha", 101, 78.5, 17},
        {"Ravi", 102, 91.0, 18},
        {"Meena", 103, 85.5, 17},
        {"Karthik", 104, 62.0, 19},
    };
    const size_t count = sizeof class_list / sizeof class_list[0];
    const store_status_t status = store_save(path, class_list, count);

    if (status != STORE_OK) {
        return fail(status);
    }
    printf("saved %zu students to %s (format version %d)\n", count, path,
           KNOWN_VERSION);
    return 0;
}

static int command_list(const char path[])
{
    student_t *list = NULL;
    size_t count = 0;
    const store_status_t status = store_load(path, &list, &count);

    if (status != STORE_OK) {
        return fail(status);
    }
    for (size_t i = 0; i < count; i++) {
        print_student(i, &list[i]);
    }
    free(list);
    return 0;
}

static int command_show(const char path[], const char index_text[],
                        const bool check)
{
    long index = 0;
    student_t student;

    if (!parse_long(index_text, 0, LONG_MAX, &index)) {
        return fail(STORE_BAD_INDEX);
    }

    const store_status_t status = store_peek(path, (size_t)index, check,
                                             &student);

    if (status != STORE_OK) {
        return fail(status);
    }
    print_student((size_t)index, &student);
    return 0;
}

static int command_set(const char path[], const char index_text[],
                       const char marks_text[])
{
    long index = 0;
    double marks = 0.0;
    student_t *list = NULL;
    size_t count = 0;

    if (!parse_long(index_text, 0, LONG_MAX, &index) ||
        !parse_marks(marks_text, &marks)) {
        return fail(STORE_BAD_INPUT);
    }

    store_status_t status = store_load(path, &list, &count);

    if (status == STORE_OK && (size_t)index >= count) {
        status = STORE_BAD_INDEX;
    }
    if (status == STORE_OK) {
        list[index].marks = marks;
        status = store_save(path, list, count);
    }
    free(list);
    if (status != STORE_OK) {
        return fail(status);
    }
    printf("record %ld now has marks %.1f\n", index, marks);
    return 0;
}

/* find: loads and decodes EVERY record, then searches. */
static int command_find(const char path[], const char name[])
{
    student_t *list = NULL;
    size_t count = 0;
    const store_status_t status = store_load(path, &list, &count);

    if (status != STORE_OK) {
        return fail(status);
    }

    bool found = false;

    for (size_t i = 0; i < count; i++) {
        if (strncmp(list[i].name, name, NAME_SIZE) == 0) {
            print_student(i, &list[i]);
            found = true;
        }
    }
    free(list);
    return found ? 0 : fail(STORE_NOT_FOUND);
}

static int command_add(const char path[], const char name[],
                       const char roll_text[], const char marks_text[],
                       const char age_text[])
{
    long roll = 0;
    long age = 0;
    student_t newcomer = {.name = ""};

    if (strlen(name) >= NAME_SIZE || !parse_long(roll_text, 0, INT_MAX, &roll)
        || !parse_marks(marks_text, &newcomer.marks)
        || !parse_long(age_text, 0, MAX_AGE, &age)) {
        return fail(STORE_BAD_INPUT);
    }
    strcpy(newcomer.name, name);
    newcomer.roll_number = (int)roll;
    newcomer.age = (int)age;

    student_t *list = NULL;
    size_t count = 0;
    store_status_t status = store_load(path, &list, &count);

    if (status == STORE_OK && roll_exists(list, count, newcomer.roll_number)) {
        status = STORE_BAD_INPUT;
    }
    if (status == STORE_OK) {
        student_t *const bigger = realloc(list, (count + 1) * sizeof *list);

        if (bigger == NULL) {
            status = STORE_NO_MEMORY;
        } else {
            list = bigger;
            list[count] = newcomer;
            status = store_save(path, list, count + 1);
        }
    }
    free(list);
    if (status != STORE_OK) {
        return fail(status);
    }
    printf("added %s\n", name);
    return 0;
}

static int command_remove(const char path[], const char index_text[])
{
    long index = 0;
    student_t *list = NULL;
    size_t count = 0;

    if (!parse_long(index_text, 0, LONG_MAX, &index)) {
        return fail(STORE_BAD_INDEX);
    }

    store_status_t status = store_load(path, &list, &count);

    if (status == STORE_OK && (size_t)index >= count) {
        status = STORE_BAD_INDEX;
    }
    if (status == STORE_OK) {
        memmove(&list[index], &list[index + 1],
                (count - (size_t)index - 1) * sizeof *list);
        status = store_save(path, list, count - 1);
    }
    free(list);
    if (status != STORE_OK) {
        return fail(status);
    }
    printf("record %ld removed\n", index);
    return 0;
}

/* Best marks first; the same marks are ordered by roll number. */
static int compare_students(const void *const left, const void *const right)
{
    const student_t *const a = left;
    const student_t *const b = right;

    if (a->marks != b->marks) {
        return (a->marks < b->marks) ? 1 : -1;
    }
    return (a->roll_number > b->roll_number) - (a->roll_number < b->roll_number);
}

static int command_sort(const char path[])
{
    student_t *list = NULL;
    size_t count = 0;
    store_status_t status = store_load(path, &list, &count);

    if (status == STORE_OK) {
        qsort(list, count, sizeof *list, compare_students);
        status = store_save(path, list, count);
    }
    free(list);
    if (status != STORE_OK) {
        return fail(status);
    }
    printf("sorted by marks\n");
    return 0;
}

static int command_export(const char path[])
{
    student_t *list = NULL;
    size_t count = 0;
    const store_status_t status = store_load(path, &list, &count);

    if (status != STORE_OK) {
        return fail(status);
    }
    printf("%s\n", CSV_HEADER);
    for (size_t i = 0; i < count; i++) {
        printf("%s,%d,%.1f,%d\n", list[i].name, list[i].roll_number,
               list[i].marks, list[i].age);
    }
    free(list);
    return 0;
}

/* Splits "name,roll,marks[,age]" in place. Returns the number of fields. */
static int split_csv(char line[], char *fields[], const int max_fields)
{
    int found = 0;
    char *cursor = line;

    while (found < max_fields) {
        fields[found++] = cursor;
        cursor = strchr(cursor, ',');
        if (cursor == NULL) {
            return found;
        }
        *cursor++ = '\0';
    }
    return max_fields + 1;      /* too many fields */
}

static bool parse_csv_line(char line[], student_t *const student)
{
    char *fields[CSV_FIELDS_MAX];
    long roll = 0;
    long age = 0;
    const int found = split_csv(line, fields, CSV_FIELDS_MAX);

    if (found < CSV_FIELDS_MIN || found > CSV_FIELDS_MAX ||
        strlen(fields[0]) >= NAME_SIZE || !name_is_valid(fields[0]) ||
        !parse_long(fields[1], 0, INT_MAX, &roll) ||
        !parse_marks(fields[2], &student->marks) ||
        (found == CSV_FIELDS_MAX && !parse_long(fields[3], 0, MAX_AGE, &age))) {
        return false;
    }
    strcpy(student->name, fields[0]);
    student->roll_number = (int)roll;
    student->age = (int)age;
    return true;
}

/* import CSV FILE: all or nothing. Any bad line stops the import. */
static int command_import(const char csv_path[], const char path[])
{
    FILE *const csv = fopen(csv_path, "r");

    if (csv == NULL) {
        perror(csv_path);
        return 1;
    }

    student_t *list = NULL;
    size_t count = 0;
    size_t capacity = 0;
    char line[CSV_LINE_SIZE];
    long line_number = 0;
    bool ok = true;

    while (ok && fgets(line, sizeof line, csv) != NULL) {
        line_number++;
        line[strcspn(line, "\r\n")] = '\0';
        if (line_number == 1 && strcmp(line, CSV_HEADER) == 0) {
            continue;
        }

        student_t student = {.name = ""};

        if (strlen(line) == CSV_LINE_SIZE - 1 || !parse_csv_line(line, &student)
            || roll_exists(list, count, student.roll_number)) {
            fprintf(stderr, "line %ld: cannot import this line\n", line_number);
            ok = false;
        } else if (count == capacity) {
            capacity = (capacity == 0) ? 4 : capacity * 2;

            student_t *const bigger = realloc(list, capacity * sizeof *list);

            if (bigger == NULL) {
                ok = false;
            } else {
                list = bigger;
            }
        }
        if (ok) {
            list[count++] = student;
        }
    }
    ok = ok && !ferror(csv);
    fclose(csv);
    if (ok) {
        const store_status_t status = store_save(path, list, count);

        ok = status == STORE_OK;
        if (!ok) {
            fail(status);
        }
    }
    free(list);
    if (!ok) {
        fprintf(stderr, "nothing was written\n");
        return 1;
    }
    printf("imported %zu students into %s\n", count, path);
    return 0;
}

static int usage(const char program[])
{
    fprintf(stderr,
            "usage: %s write FILE\n"
            "       %s list FILE\n"
            "       %s show FILE N [--check]\n"
            "       %s set FILE N MARKS\n"
            "       %s find FILE NAME\n"
            "       %s add FILE NAME ROLL MARKS [AGE]\n"
            "       %s remove FILE N\n"
            "       %s sort FILE\n"
            "       %s export FILE\n"
            "       %s import CSV FILE\n",
            program, program, program, program, program, program, program,
            program, program, program);
    return 2;
}

int main(const int argc, char *const argv[])
{
    if (argc < 2) {
        return usage(argv[0]);
    }

    const char *const command = argv[1];

    if (argc == 3 && strcmp(command, "write") == 0) {
        return command_write(argv[2]);
    }
    if (argc == 3 && strcmp(command, "list") == 0) {
        return command_list(argv[2]);
    }
    if ((argc == 4 || argc == 5) && strcmp(command, "show") == 0) {
        const bool check = argc == 5 && strcmp(argv[4], "--check") == 0;

        return (argc == 5 && !check) ? usage(argv[0])
                                     : command_show(argv[2], argv[3], check);
    }
    if (argc == 5 && strcmp(command, "set") == 0) {
        return command_set(argv[2], argv[3], argv[4]);
    }
    if (argc == 4 && strcmp(command, "find") == 0) {
        return command_find(argv[2], argv[3]);
    }
    if ((argc == 6 || argc == 7) && strcmp(command, "add") == 0) {
        return command_add(argv[2], argv[3], argv[4], argv[5],
                           argc == 7 ? argv[6] : "0");
    }
    if (argc == 4 && strcmp(command, "remove") == 0) {
        return command_remove(argv[2], argv[3]);
    }
    if (argc == 3 && strcmp(command, "sort") == 0) {
        return command_sort(argv[2]);
    }
    if (argc == 3 && strcmp(command, "export") == 0) {
        return command_export(argv[2]);
    }
    if (argc == 4 && strcmp(command, "import") == 0) {
        return command_import(argv[2], argv[3]);
    }
    return usage(argv[0]);
}
