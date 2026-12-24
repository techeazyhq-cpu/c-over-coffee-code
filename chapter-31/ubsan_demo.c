#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define SEAT_COUNT 4
#define BUFFER_SIZE 16

static int add_one(const int value)
{
    return value + 1;
}

static int shift_left(const int value, const int bits)
{
    return value << bits;
}

static int seat_at(const int index)
{
    const int seats[SEAT_COUNT] = {10, 20, 30, 40};

    return seats[index];
}

static uint32_t read_word_at(const unsigned char buffer[], const int offset)
{
    return *(const uint32_t *)(buffer + offset);
}

int main(const int argc, char *const argv[])
{
    const unsigned char buffer[BUFFER_SIZE] = {1, 2, 3, 4, 5, 6, 7, 8};

    if (argc != 2) {
        fprintf(stderr, "usage: %s overflow|shift|index|align\n", argv[0]);
        return 1;
    }
    if (strcmp(argv[1], "overflow") == 0) {
        printf("%d\n", add_one(INT_MAX));
    } else if (strcmp(argv[1], "shift") == 0) {
        printf("%d\n", shift_left(1, 40));
    } else if (strcmp(argv[1], "index") == 0) {
        printf("%d\n", seat_at(SEAT_COUNT));
    } else if (strcmp(argv[1], "align") == 0) {
        printf("%u\n", (unsigned)read_word_at(buffer, 1));
    }
    return 0;
}
