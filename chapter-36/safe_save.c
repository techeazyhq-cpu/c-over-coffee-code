#define _POSIX_C_SOURCE 200809L

#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define TEMP_SUFFIX ".tmp"
#define PATH_SIZE 256

/* Writes the whole text to temp_path. Returns false if anything failed. */
static bool write_whole_file(const char temp_path[], const char text[])
{
    FILE *const file = fopen(temp_path, "w");

    if (file == NULL) {
        return false;
    }

    bool ok = fputs(text, file) != EOF;

    ok = ok && fflush(file) == 0;
    ok = ok && fsync(fileno(file)) == 0;
    ok = (fclose(file) == 0) && ok;
    return ok;
}

/* Replaces the file at path with text, all or nothing. */
static bool save_text(const char path[], const char text[])
{
    char temp_path[PATH_SIZE];

    if (snprintf(temp_path, sizeof temp_path, "%s%s", path, TEMP_SUFFIX)
        >= (int)sizeof temp_path) {
        return false;
    }
    if (!write_whole_file(temp_path, text)) {
        remove(temp_path);
        return false;
    }
    if (rename(temp_path, path) != 0) {
        remove(temp_path);
        return false;
    }
    return true;
}

int main(void)
{
    if (!save_text("menu.txt", "latte 120\nmocha 150\nespresso 90\n")) {
        perror("save_text");
        return 1;
    }
    printf("menu.txt saved\n");
    return 0;
}
