#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define COUNT 5000000u
#define BATCH 4096u
#define VALUE_SIZE 4u
#define LINE_SIZE 32
#define DECIMAL_BASE 10
#define TEXT_PATH "values.txt"
#define BINARY_PATH "values.bin"
#define MILLIS_PER_SECOND 1000.0

/* A tiny random number maker, so every run uses the same values. */
static uint32_t next_value(uint32_t *const state)
{
    uint32_t x = *state;

    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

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

static double elapsed_ms(const clock_t start)
{
    return (double)(clock() - start) * MILLIS_PER_SECOND / CLOCKS_PER_SEC;
}

static int write_text(void)
{
    FILE *const file = fopen(TEXT_PATH, "w");
    uint32_t state = 1;

    if (file == NULL) {
        return 1;
    }
    for (uint32_t i = 0; i < COUNT; i++) {
        fprintf(file, "%u\n", (unsigned)next_value(&state));
    }
    return fclose(file) != 0;
}

static int write_binary(void)
{
    FILE *const file = fopen(BINARY_PATH, "wb");
    unsigned char batch[BATCH * VALUE_SIZE];
    uint32_t state = 1;

    if (file == NULL) {
        return 1;
    }
    for (uint32_t done = 0; done < COUNT; done += BATCH) {
        const uint32_t left = COUNT - done;
        const uint32_t now = left < BATCH ? left : BATCH;

        for (uint32_t i = 0; i < now; i++) {
            put_u32(batch + i * VALUE_SIZE, next_value(&state));
        }
        if (fwrite(batch, VALUE_SIZE, now, file) != now) {
            fclose(file);
            return 1;
        }
    }
    return fclose(file) != 0;
}

static uint64_t sum_text(void)
{
    FILE *const file = fopen(TEXT_PATH, "r");
    char line[LINE_SIZE];
    uint64_t sum = 0;

    if (file == NULL) {
        return 0;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        sum += strtoul(line, NULL, DECIMAL_BASE);
    }
    fclose(file);
    return sum;
}

static uint64_t sum_binary(void)
{
    FILE *const file = fopen(BINARY_PATH, "rb");
    unsigned char batch[BATCH * VALUE_SIZE];
    uint64_t sum = 0;
    size_t items = 0;

    if (file == NULL) {
        return 0;
    }
    while ((items = fread(batch, VALUE_SIZE, BATCH, file)) > 0) {
        for (size_t i = 0; i < items; i++) {
            sum += get_u32(batch + i * VALUE_SIZE);
        }
    }
    fclose(file);
    return sum;
}

static long file_size(const char path[])
{
    FILE *const file = fopen(path, "rb");
    long size = -1;

    if (file != NULL) {
        if (fseek(file, 0, SEEK_END) == 0) {
            size = ftell(file);
        }
        fclose(file);
    }
    return size;
}

int main(void)
{
    clock_t start = clock();

    if (write_text() != 0) {
        return 1;
    }
    printf("text:   write %7.0f ms", elapsed_ms(start));
    start = clock();

    const uint64_t text_sum = sum_text();

    printf(",  read %7.0f ms,  %ld bytes\n", elapsed_ms(start),
           file_size(TEXT_PATH));

    start = clock();
    if (write_binary() != 0) {
        return 1;
    }
    printf("binary: write %7.0f ms", elapsed_ms(start));
    start = clock();

    const uint64_t binary_sum = sum_binary();

    printf(",  read %7.0f ms,  %ld bytes\n", elapsed_ms(start),
           file_size(BINARY_PATH));
    printf("both sums agree: %s\n", text_sum == binary_sum ? "yes" : "NO");
    return 0;
}
