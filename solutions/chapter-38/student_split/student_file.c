#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "store.h"

#define DECIMAL_BASE 10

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
    fprintf(stderr, "student_file: %s\n", store_status_text(status));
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
