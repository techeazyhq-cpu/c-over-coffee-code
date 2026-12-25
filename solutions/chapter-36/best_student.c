#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 32
#define LINE_SIZE 128
#define DECIMAL_BASE 10
#define MAX_MARKS 100

typedef struct {
    char name[NAME_SIZE];
    int marks;
} student_t;

/* Parses "name,marks". Returns false for anything else. */
static bool parse_student(const char line[], student_t *const student)
{
    const char *const comma = strchr(line, ',');

    if (comma == NULL || comma == line || (size_t)(comma - line) >= NAME_SIZE) {
        return false;
    }

    char *end = NULL;

    errno = 0;
    const long marks = strtol(comma + 1, &end, DECIMAL_BASE);

    if (end == comma + 1 || errno != 0 || marks < 0 || marks > MAX_MARKS) {
        return false;
    }
    while (*end == ' ' || *end == '\r' || *end == '\n') {
        end++;
    }
    if (*end != '\0') {
        return false;
    }
    memcpy(student->name, line, (size_t)(comma - line));
    student->name[comma - line] = '\0';
    student->marks = (int)marks;
    return true;
}

int main(const int argc, char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s file.csv\n", argv[0]);
        return 2;
    }

    FILE *const file = fopen(argv[1], "r");

    if (file == NULL) {
        perror(argv[1]);
        return 1;
    }

    char line[LINE_SIZE];
    long line_number = 0;
    long count = 0;
    student_t best = {.name = "", .marks = -1};
    bool tie = false;

    while (fgets(line, sizeof line, file) != NULL) {
        line_number++;

        student_t current;

        if (strchr(line, '\n') == NULL && !feof(file)) {
            int letter = fgetc(file);          /* skip the rest of the line */

            while (letter != '\n' && letter != EOF) {
                letter = fgetc(file);
            }
            fprintf(stderr, "line %ld skipped: too long\n", line_number);
            continue;
        }
        if (!parse_student(line, &current)) {
            fprintf(stderr, "line %ld skipped: not name,marks\n", line_number);
            continue;
        }
        count++;
        if (current.marks > best.marks) {
            best = current;
            tie = false;
        } else if (current.marks == best.marks) {
            tie = true;
        }
    }
    fclose(file);
    if (count == 0) {
        fprintf(stderr, "no students found\n");
        return 1;
    }
    printf("%ld students. Best: %s with %d marks%s\n", count, best.name,
           best.marks, tie ? " (others have the same marks)" : "");
    return 0;
}
