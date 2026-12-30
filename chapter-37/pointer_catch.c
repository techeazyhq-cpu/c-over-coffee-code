#include <stdio.h>
#include <string.h>

#define PATH "pointer_student.bin"

typedef struct {
    const char *name;
    int roll_number;
} student_t;

static int save(void)
{
    const student_t asha = {"Asha", 101};
    FILE *const file = fopen(PATH, "wb");

    if (file == NULL) {
        return 1;
    }

    const size_t written = fwrite(&asha, sizeof asha, 1, file);

    printf("saved:  name pointer = %p\n", (const void *)asha.name);
    return (fclose(file) != 0) || written != 1;
}

static int load(void)
{
    student_t back;
    FILE *const file = fopen(PATH, "rb");

    if (file == NULL) {
        return 1;
    }

    const size_t items = fread(&back, sizeof back, 1, file);

    fclose(file);
    if (items != 1) {
        return 1;
    }

    const char *const now = "Asha";

    printf("loaded: name pointer = %p (do not follow it!)\n",
           (const void *)back.name);
    printf("today:  \"Asha\" lives at   %p\n", (const void *)now);
    return 0;
}

int main(const int argc, char *const argv[])
{
    if (argc == 2 && strcmp(argv[1], "save") == 0) {
        return save();
    }
    if (argc == 2 && strcmp(argv[1], "load") == 0) {
        return load();
    }
    fprintf(stderr, "usage: %s save|load\n", argv[0]);
    return 2;
}
