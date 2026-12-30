#define _POSIX_C_SOURCE 200809L

#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* ---- The file format, version 1 ------------------------------------
   bytes  0..7   signature  89 'C' 'A' 'F' 0D 0A 1A 0A
   bytes  8..9   format version      (16 bits, least significant first)
   bytes 10..11  name size           (16 bits)
   bytes 12..15  number of records   (32 bits)
   then, for each record, 24 bytes:
       18 bytes  name, padded with zero bytes
        4 bytes  roll number         (32 bits)
        2 bytes  marks times ten     (16 bits, so 78.5 is stored as 785)
   last 4 bytes  CRC-32 of everything before them
   --------------------------------------------------------------------- */

#define NAME_SIZE 18
#define SIGNATURE_SIZE 8
#define HEADER_SIZE 16
#define RECORD_SIZE 24
#define CHECKSUM_SIZE 4
#define FORMAT_VERSION 1
#define MAX_FILE_SIZE (1u << 20)
#define MAX_MARKS 100.0
#define MARKS_SCALE 10.0
#define MAX_MARKS_TENTHS 1000
#define PATH_SIZE 256
#define TEMP_SUFFIX ".tmp"
#define DECIMAL_BASE 10
#define CRC_START 0xFFFFFFFFu
#define CRC_POLYNOMIAL 0xEDB88320u
#define BITS_PER_BYTE 8

#define OFFSET_VERSION 8
#define OFFSET_NAME_SIZE 10
#define OFFSET_COUNT 12
#define OFFSET_ROLL NAME_SIZE
#define OFFSET_MARKS (NAME_SIZE + 4)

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

static const char *const status_text[STORE_STATUS_COUNT] = {
    [STORE_OK] = "ok",
    [STORE_CANNOT_OPEN] = "cannot open the file",
    [STORE_READ_ERROR] = "read error",
    [STORE_WRITE_ERROR] = "write error",
    [STORE_TOO_BIG] = "file is too big",
    [STORE_TOO_SHORT] = "file is too short to be a student file",
    [STORE_BAD_SIGNATURE] =
        "signature not recognised: this is not a student file",
    [STORE_BAD_VERSION] = "unknown format version or name size",
    [STORE_BAD_COUNT] = "the record count does not match the file size",
    [STORE_BAD_CHECKSUM] = "checksum mismatch: the file is damaged",
    [STORE_BAD_DATA] = "a record holds impossible values",
    [STORE_BAD_INPUT] = "a name, roll number or marks cannot be saved",
    [STORE_BAD_INDEX] = "no such record number",
    [STORE_NO_MEMORY] = "out of memory",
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

/* ---- One student <-> one record ------------------------------------ */

static store_status_t encode_student(unsigned char record[],
                                     const student_t *const student)
{
    if (student->roll_number < 0 || student->marks < 0.0 ||
        student->marks > MAX_MARKS ||
        strnlen(student->name, NAME_SIZE) == NAME_SIZE) {
        return STORE_BAD_INPUT;
    }
    memset(record, 0, RECORD_SIZE);
    memcpy(record, student->name, strlen(student->name));
    put_u32(record + OFFSET_ROLL, (uint32_t)student->roll_number);
    put_u16(record + OFFSET_MARKS,
            (uint16_t)(student->marks * MARKS_SCALE + 0.5));
    return STORE_OK;
}

static store_status_t decode_student(const unsigned char record[],
                                     student_t *const student)
{
    const uint32_t roll_number = get_u32(record + OFFSET_ROLL);
    const uint16_t marks_tenths = get_u16(record + OFFSET_MARKS);

    if (roll_number > INT_MAX || marks_tenths > MAX_MARKS_TENTHS) {
        return STORE_BAD_DATA;
    }
    memcpy(student->name, record, NAME_SIZE);
    student->name[NAME_SIZE - 1] = '\0';   /* the file is only a claim */
    student->roll_number = (int)roll_number;
    student->marks = marks_tenths / MARKS_SCALE;
    return STORE_OK;
}

/* ---- The header ---------------------------------------------------- */

static store_status_t check_header(const unsigned char header[],
                                   uint32_t *const count)
{
    if (memcmp(header, signature, SIGNATURE_SIZE) != 0) {
        return STORE_BAD_SIGNATURE;
    }
    if (get_u16(header + OFFSET_VERSION) != FORMAT_VERSION ||
        get_u16(header + OFFSET_NAME_SIZE) != NAME_SIZE) {
        return STORE_BAD_VERSION;
    }
    *count = get_u32(header + OFFSET_COUNT);
    return STORE_OK;
}

/* ---- Writing: all or nothing --------------------------------------- */

static bool write_whole_file(const char path[], const unsigned char data[],
                             const size_t size)
{
    FILE *const file = fopen(path, "wb");

    if (file == NULL) {
        return false;
    }

    bool ok = fwrite(data, 1, size, file) == size;

    ok = ok && fflush(file) == 0;
    ok = ok && fsync(fileno(file)) == 0;
    ok = (fclose(file) == 0) && ok;
    return ok;
}

static store_status_t store_save(const char path[], const student_t list[],
                                 const size_t count)
{
    char temp_path[PATH_SIZE];

    if (count > (MAX_FILE_SIZE - HEADER_SIZE - CHECKSUM_SIZE) / RECORD_SIZE) {
        return STORE_TOO_BIG;
    }
    if (snprintf(temp_path, sizeof temp_path, "%s%s", path, TEMP_SUFFIX) >=
        (int)sizeof temp_path) {
        return STORE_CANNOT_OPEN;
    }

    const size_t size = HEADER_SIZE + count * RECORD_SIZE + CHECKSUM_SIZE;
    unsigned char *const image = calloc(size, 1);

    if (image == NULL) {
        return STORE_NO_MEMORY;
    }
    memcpy(image, signature, SIGNATURE_SIZE);
    put_u16(image + OFFSET_VERSION, FORMAT_VERSION);
    put_u16(image + OFFSET_NAME_SIZE, NAME_SIZE);
    put_u32(image + OFFSET_COUNT, (uint32_t)count);
    for (size_t i = 0; i < count; i++) {
        const store_status_t status =
            encode_student(image + HEADER_SIZE + i * RECORD_SIZE, &list[i]);

        if (status != STORE_OK) {
            free(image);
            return status;
        }
    }
    put_u32(image + size - CHECKSUM_SIZE, crc32(image, size - CHECKSUM_SIZE));

    store_status_t status = STORE_OK;

    if (!write_whole_file(temp_path, image, size) ||
        rename(temp_path, path) != 0) {
        remove(temp_path);
        status = STORE_WRITE_ERROR;
    }
    free(image);
    return status;
}

/* ---- Reading: check everything ------------------------------------- */

/* Reads the whole file into memory. The caller frees *image. */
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
    uint32_t records = 0;
    store_status_t status = STORE_TOO_SHORT;

    if (size >= HEADER_SIZE + CHECKSUM_SIZE) {
        status = check_header(image, &records);
    }
    if (status != STORE_OK) {
        return status;
    }

    const size_t payload = size - HEADER_SIZE - CHECKSUM_SIZE;

    if (payload % RECORD_SIZE != 0 || payload / RECORD_SIZE != records) {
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
        status = decode_student(image + HEADER_SIZE + i * RECORD_SIZE,
                                &found[i]);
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

/* Reads one record without reading the others. It does not check the
   checksum, because that needs the whole file. */
static store_status_t store_peek(const char path[], const size_t index,
                                 student_t *const student)
{
    FILE *const file = fopen(path, "rb");

    if (file == NULL) {
        return STORE_CANNOT_OPEN;
    }

    unsigned char header[HEADER_SIZE];
    unsigned char record[RECORD_SIZE];
    uint32_t count = 0;
    store_status_t status = STORE_TOO_SHORT;

    if (fread(header, 1, sizeof header, file) == sizeof header) {
        status = check_header(header, &count);
    }
    if (status == STORE_OK && index >= count) {
        status = STORE_BAD_INDEX;
    }
    if (status == STORE_OK &&
        fseek(file, (long)(HEADER_SIZE + index * RECORD_SIZE), SEEK_SET) !=
            0) {
        status = STORE_READ_ERROR;
    }
    if (status == STORE_OK &&
        fread(record, 1, sizeof record, file) != sizeof record) {
        status = STORE_TOO_SHORT;
    }
    if (status == STORE_OK) {
        status = decode_student(record, student);
    }
    fclose(file);
    return status;
}

/* ---- The command line ---------------------------------------------- */

static void print_student(const size_t index, const student_t *const student)
{
    printf("%zu: %-10s roll %d  marks %.1f\n", index, student->name,
           student->roll_number, student->marks);
}

static bool parse_number(const char text[], long *const number)
{
    char *end = NULL;

    *number = strtol(text, &end, DECIMAL_BASE);
    return end != text && *end == '\0';
}

static int fail(const store_status_t status)
{
    fprintf(stderr, "student_file: %s\n", status_text[status]);
    return 1;
}

static int command_write(const char path[])
{
    const student_t class_list[] = {
        {"Asha", 101, 78.5},
        {"Ravi", 102, 91.0},
        {"Meena", 103, 85.5},
        {"Karthik", 104, 62.0},
    };
    const size_t count = sizeof class_list / sizeof class_list[0];
    const store_status_t status = store_save(path, class_list, count);

    if (status != STORE_OK) {
        return fail(status);
    }
    printf("saved %zu students to %s\n", count, path);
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

static int command_show(const char path[], const char index_text[])
{
    long index = 0;
    student_t student;

    if (!parse_number(index_text, &index) || index < 0) {
        return fail(STORE_BAD_INDEX);
    }

    const store_status_t status = store_peek(path, (size_t)index, &student);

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
    char *end = NULL;
    student_t *list = NULL;
    size_t count = 0;
    const double marks = strtod(marks_text, &end);

    if (!parse_number(index_text, &index) || index < 0 ||
        end == marks_text || *end != '\0') {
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

int main(const int argc, char *const argv[])
{
    if (argc == 3 && strcmp(argv[1], "write") == 0) {
        return command_write(argv[2]);
    }
    if (argc == 3 && strcmp(argv[1], "list") == 0) {
        return command_list(argv[2]);
    }
    if (argc == 4 && strcmp(argv[1], "show") == 0) {
        return command_show(argv[2], argv[3]);
    }
    if (argc == 5 && strcmp(argv[1], "set") == 0) {
        return command_set(argv[2], argv[3], argv[4]);
    }
    fprintf(stderr,
            "usage: %s write FILE\n"
            "       %s list FILE\n"
            "       %s show FILE N\n"
            "       %s set FILE N MARKS\n",
            argv[0], argv[0], argv[0], argv[0]);
    return 2;
}
