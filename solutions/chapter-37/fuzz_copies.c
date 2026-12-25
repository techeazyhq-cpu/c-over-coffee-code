#define _POSIX_C_SOURCE 200809L

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COPY_COUNT 1000
#define MAX_FILE 4096
#define MAX_KINDS 64
#define LINE_SIZE 256
#define COMMAND_SIZE 256
#define DAMAGED_PATH "damaged.dat"
#define MAX_FLIPS 3
#define SEED 12345u

typedef struct {
    char text[LINE_SIZE];
    int count;
} kind_t;

static kind_t kinds[MAX_KINDS];
static int kind_count;

static void count_message(const char line[])
{
    for (int i = 0; i < kind_count; i++) {
        if (strcmp(kinds[i].text, line) == 0) {
            kinds[i].count++;
            return;
        }
    }
    if (kind_count < MAX_KINDS) {
        snprintf(kinds[kind_count].text, LINE_SIZE, "%s", line);
        kinds[kind_count++].count = 1;
    }
}

/* Makes one damaged copy: 1 to 3 random bit flips, and in about one case
   in four also a cut somewhere in the file. */
static size_t damage(unsigned char copy[], const size_t size)
{
    size_t new_size = size;
    const int flips = 1 + rand() % MAX_FLIPS;

    for (int i = 0; i < flips; i++) {
        copy[(size_t)rand() % size] ^= (unsigned char)(1u << (rand() % 8));
    }
    if (rand() % 4 == 0) {
        new_size = (size_t)rand() % size;
    }
    return new_size;
}

int main(const int argc, char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s GOOD_FILE PROGRAM\n", argv[0]);
        return 2;
    }

    unsigned char original[MAX_FILE];
    FILE *const good = fopen(argv[1], "rb");

    if (good == NULL) {
        perror(argv[1]);
        return 1;
    }

    const size_t size = fread(original, 1, sizeof original, good);

    fclose(good);
    if (size == 0) {
        fprintf(stderr, "%s is empty\n", argv[1]);
        return 1;
    }

    char command[COMMAND_SIZE];

    snprintf(command, sizeof command, "%s list " DAMAGED_PATH " 2>&1", argv[2]);
    srand(SEED);
    for (int round = 0; round < COPY_COUNT; round++) {
        unsigned char copy[MAX_FILE];

        memcpy(copy, original, size);

        const size_t new_size = damage(copy, size);

        if (new_size == size && memcmp(copy, original, size) == 0) {
            count_message("(the flips cancelled out: the copy is unchanged)");
            continue;
        }

        FILE *const out = fopen(DAMAGED_PATH, "wb");

        if (out == NULL || fwrite(copy, 1, new_size, out) != new_size ||
            fclose(out) != 0) {
            perror(DAMAGED_PATH);
            return 1;
        }

        FILE *const pipe = popen(command, "r");
        char line[LINE_SIZE] = "";

        if (pipe == NULL) {
            perror("popen");
            return 1;
        }
        if (fgets(line, sizeof line, pipe) == NULL) {
            snprintf(line, sizeof line, "(no output)");
        }
        while (fgetc(pipe) != EOF) {
            /* read the rest so that the program can finish */
        }
        pclose(pipe);
        line[strcspn(line, "\n")] = '\0';
        if (line[0] >= '0' && line[0] <= '9' && strstr(line, "roll") != NULL) {
            snprintf(line, sizeof line, "ACCEPTED: a record was printed");
        }
        count_message(line);
    }
    remove(DAMAGED_PATH);
    printf("%d damaged copies of %s\n", COPY_COUNT, argv[1]);
    for (int i = 0; i < kind_count; i++) {
        printf("%5d  %s\n", kinds[i].count, kinds[i].text);
    }
    return 0;
}
