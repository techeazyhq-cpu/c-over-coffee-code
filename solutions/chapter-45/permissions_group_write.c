#include <stdio.h>
#include <stdlib.h>

#define PERMISSION_CHARS "rwxrwxrwx"
#define PERMISSION_BITS 9
#define OCTAL_BASE 8
#define OWNER_EXECUTE 0100U
#define GROUP_WRITE 0020U
#define OTHERS_WRITE 0002U
#define FILE_CREATE_MODE 0666U

/* Writes the nine letters of "ls -l" for a mode, for example "rwxr-xr--". */
static void mode_to_text(const unsigned int mode,
                         char text[PERMISSION_BITS + 1])
{
    for (int position = 0; position < PERMISSION_BITS; position++) {
        const int bit_index = PERMISSION_BITS - 1 - position;

        text[position] = ((mode >> bit_index) & 1U) != 0
                             ? PERMISSION_CHARS[position]
                             : '-';
    }
    text[PERMISSION_BITS] = '\0';
}

static void show(const char label[], const unsigned int mode)
{
    char text[PERMISSION_BITS + 1];

    mode_to_text(mode, text);
    printf("%-34s %04o  %s\n", label, mode, text);
}

int main(const int argc, const char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s MODE_IN_OCTAL UMASK_IN_OCTAL\n", argv[0]);
        return EXIT_FAILURE;
    }
    const unsigned int mode = (unsigned int)strtoul(argv[1], NULL, OCTAL_BASE);
    const unsigned int umask_value =
        (unsigned int)strtoul(argv[2], NULL, OCTAL_BASE);

    show("the mode you typed", mode);
    show("add execute for the owner", mode | OWNER_EXECUTE);
    show("remove write from group, others",
         mode & ~(GROUP_WRITE | OTHERS_WRITE));
    show("add write for the group", mode | GROUP_WRITE);
    show("new file, asked for 0666", FILE_CREATE_MODE & ~umask_value);
    printf("\nA leading zero means octal: 010 is %d, and 10 is %d.\n", 010, 10);
    return EXIT_SUCCESS;
}
