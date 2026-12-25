/* Exercise 25: a tiny fuzzer in C. It damages a copy of a file, runs the
   program on it with fork and exec, and reports every exit status that is
   not 0 to 4 (or a death by signal).
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic -O2 -o fuzz fuzz.c
   Use:   ./fuzz ROUNDS PROGRAM MENU SALES  (damages the SALES file;
          ./fuzz ROUNDS PROGRAM MENU SALES menu  damages the MENU file) */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_FILE_SIZE 65536
#define LAST_GOOD_EXIT 4
#define DAMAGED_PATH "/tmp/fuzz_damaged.txt"

static size_t read_whole(const char path[const], unsigned char buffer[const])
{
    FILE *const file = fopen(path, "rb");
    size_t size = 0;

    if (file != NULL) {
        size = fread(buffer, 1, MAX_FILE_SIZE, file);
        fclose(file);
    }
    return size;
}

/* One kind of damage per round, chosen by the random number generator. */
static size_t damage(unsigned char buffer[const], const size_t size)
{
    const int kind = rand() % 5;
    size_t new_size = size;

    if (size == 0) {
        return 0;
    }
    switch (kind) {
    case 0:                                   /* flip one random bit */
        buffer[(size_t)rand() % size] ^= (unsigned char)(1u << (rand() % 8));
        break;
    case 1:                                   /* overwrite a byte */
        buffer[(size_t)rand() % size] = (unsigned char)rand();
        break;
    case 2:                                   /* cut the file short */
        new_size = (size_t)rand() % size;
        break;
    case 3:                                   /* a very long line */
        if (size + 300 < MAX_FILE_SIZE) {
            memset(buffer + size, 'x', 300);
            new_size = size + 300;
        }
        break;
    default:                                  /* delete a random byte */
        {
            const size_t at = (size_t)rand() % size;

            memmove(buffer + at, buffer + at + 1, size - at - 1);
            new_size = size - 1;
        }
        break;
    }
    return new_size;
}

static int run_program(const char program[const], const char menu[const],
                       const char sales[const])
{
    const pid_t child = fork();

    if (child == 0) {
        if (freopen("/dev/null", "w", stdout) == NULL ||
            freopen("/dev/null", "w", stderr) == NULL) {
            _exit(126);
        }
        execl(program, program, menu, sales, (char *)NULL);
        _exit(127);
    }
    int status = 0;

    waitpid(child, &status, 0);
    return status;
}

int main(const int argc, const char *const argv[])
{
    if (argc < 5) {
        fprintf(stderr, "usage: %s ROUNDS PROGRAM MENU SALES [menu]\n", argv[0]);
        return 2;
    }
    const int rounds = atoi(argv[1]);
    const int damage_menu = argc > 5 && strcmp(argv[5], "menu") == 0;
    static unsigned char original[MAX_FILE_SIZE];
    static unsigned char copy[MAX_FILE_SIZE];
    const size_t original_size = read_whole(damage_menu ? argv[3] : argv[4], original);
    int problems = 0;

    srand(12345);                              /* the same rounds every time */
    for (int round = 1; round <= rounds; round++) {
        memcpy(copy, original, original_size);
        const size_t size = damage(copy, original_size);
        FILE *const out = fopen(DAMAGED_PATH, "wb");

        fwrite(copy, 1, size, out);
        fclose(out);

        const int status = damage_menu
            ? run_program(argv[2], DAMAGED_PATH, argv[4])
            : run_program(argv[2], argv[3], DAMAGED_PATH);

        if (WIFSIGNALED(status)) {
            printf("round %d: killed by signal %d\n", round, WTERMSIG(status));
            problems++;
        } else if (WEXITSTATUS(status) > LAST_GOOD_EXIT) {
            printf("round %d: exit status %d\n", round, WEXITSTATUS(status));
            problems++;
        }
    }
    printf("%d rounds, %d problem(s)\n", rounds, problems);
    return problems == 0 ? 0 : 1;
}
