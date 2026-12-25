/* Records with a name of any length from 1 to 255 letters:
     1 byte  name length, then the letters (no padding)
     4 bytes roll number, 2 bytes marks times ten
   The records have different sizes, so the n-th record cannot be found
   by multiplication. An index at the end of the file fixes that:

   bytes 0..3     number of records
   records...
   index          one 4-byte offset for each record
   last 4 bytes   position where the index starts                      */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PATH "varname.dat"
#define MAX_NAME 255
#define U32_SIZE 4
#define MARKS_SIZE 2

typedef struct {
    const char *name;
    uint32_t roll_number;
    uint16_t marks_tenths;
} entry_t;

static void put_u32(unsigned char bytes[], const uint32_t value)
{
    bytes[0] = (unsigned char)value;
    bytes[1] = (unsigned char)(value >> 8);
    bytes[2] = (unsigned char)(value >> 16);
    bytes[3] = (unsigned char)(value >> 24);
}

static uint32_t get_u32(const unsigned char bytes[])
{
    return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8) |
           ((uint32_t)bytes[2] << 16) | ((uint32_t)bytes[3] << 24);
}

static bool write_u32(FILE *const file, const uint32_t value)
{
    unsigned char bytes[U32_SIZE];

    put_u32(bytes, value);
    return fwrite(bytes, 1, sizeof bytes, file) == sizeof bytes;
}

static bool write_entries(const char path[], const entry_t list[],
                          const size_t count)
{
    FILE *const file = fopen(path, "wb");
    uint32_t *const offsets = calloc(count > 0 ? count : 1, sizeof *offsets);

    if (file == NULL || offsets == NULL) {
        if (file != NULL) {
            fclose(file);
        }
        free(offsets);
        return false;
    }

    bool ok = write_u32(file, (uint32_t)count);
    long position = U32_SIZE;

    for (size_t i = 0; ok && i < count; i++) {
        const size_t length = strlen(list[i].name);
        const unsigned char length_byte = (unsigned char)length;
        unsigned char numbers[U32_SIZE + MARKS_SIZE];

        ok = length > 0 && length <= MAX_NAME;
        offsets[i] = (uint32_t)position;
        put_u32(numbers, list[i].roll_number);
        numbers[4] = (unsigned char)list[i].marks_tenths;
        numbers[5] = (unsigned char)(list[i].marks_tenths >> 8);
        ok = ok && fwrite(&length_byte, 1, 1, file) == 1 &&
             fwrite(list[i].name, 1, length, file) == length &&
             fwrite(numbers, 1, sizeof numbers, file) == sizeof numbers;
        position += 1 + (long)length + (long)sizeof numbers;
    }
    for (size_t i = 0; ok && i < count; i++) {
        ok = write_u32(file, offsets[i]);
    }
    ok = ok && write_u32(file, (uint32_t)position);
    ok = (fclose(file) == 0) && ok;
    free(offsets);
    return ok;
}

/* Reads record number n by looking it up in the index: three small reads. */
static bool read_entry(FILE *const file, const uint32_t n)
{
    unsigned char word[U32_SIZE];
    unsigned char numbers[U32_SIZE + MARKS_SIZE];
    unsigned char length_byte = 0;
    char name[MAX_NAME + 1];

    if (fseek(file, -(long)U32_SIZE, SEEK_END) != 0 ||
        fread(word, 1, sizeof word, file) != sizeof word) {
        return false;
    }

    const uint32_t index_start = get_u32(word);

    if (fseek(file, 0, SEEK_SET) != 0 ||
        fread(word, 1, sizeof word, file) != sizeof word ||
        n >= get_u32(word)) {
        return false;
    }
    if (fseek(file, (long)(index_start + n * U32_SIZE), SEEK_SET) != 0 ||
        fread(word, 1, sizeof word, file) != sizeof word ||
        fseek(file, (long)get_u32(word), SEEK_SET) != 0 ||
        fread(&length_byte, 1, 1, file) != 1 ||
        fread(name, 1, length_byte, file) != length_byte ||
        fread(numbers, 1, sizeof numbers, file) != sizeof numbers) {
        return false;
    }
    name[length_byte] = '\0';
    printf("record %u: %s, roll %u, marks %.1f\n", (unsigned)n, name,
           (unsigned)get_u32(numbers),
           (numbers[4] | (numbers[5] << 8)) / 10.0);
    return true;
}

int main(void)
{
    const entry_t list[] = {
        {"Asha", 101, 785},
        {"Ravi Kumar Subramanian", 102, 910},
        {"Li", 103, 855},
        {"Karthikeyan", 104, 620},
    };
    const size_t count = sizeof list / sizeof list[0];

    if (!write_entries(PATH, list, count)) {
        perror(PATH);
        return 1;
    }

    FILE *const file = fopen(PATH, "rb");

    if (file == NULL) {
        perror(PATH);
        return 1;
    }
    for (uint32_t n = count; n-- > 0;) {
        if (!read_entry(file, n)) {
            fprintf(stderr, "could not read record %u\n", (unsigned)n);
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    return 0;
}
