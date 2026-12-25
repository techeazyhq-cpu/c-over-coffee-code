#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define TEMP_SUFFIX ".tmp"
#define BACKUP_SUFFIX ".bak"
#define PATH_SIZE 256

static bool make_path(char out[], const size_t out_size, const char path[],
                      const char suffix[])
{
    return snprintf(out, out_size, "%s%s", path, suffix) < (int)out_size;
}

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

/* Like save_text in safe_save.c, but the old file becomes path.bak. */
static bool save_text_with_backup(const char path[], const char text[])
{
    char temp_path[PATH_SIZE];
    char backup_path[PATH_SIZE];

    if (!make_path(temp_path, sizeof temp_path, path, TEMP_SUFFIX)
        || !make_path(backup_path, sizeof backup_path, path, BACKUP_SUFFIX)) {
        return false;
    }
    if (!write_whole_file(temp_path, text)) {
        remove(temp_path);
        return false;
    }

    /* The very first save has no old file: ENOENT is not an error. */
    const bool had_old_file = rename(path, backup_path) == 0;

    if (!had_old_file && errno != ENOENT) {
        remove(temp_path);
        return false;
    }
    if (rename(temp_path, path) != 0) {
        const int saved_errno = errno;

        if (had_old_file) {
            rename(backup_path, path);   /* put the old menu back */
        }
        remove(temp_path);
        errno = saved_errno;
        return false;
    }
    return true;
}

int main(void)
{
    if (!save_text_with_backup("menu.txt", "latte 120\nmocha 150\n")) {
        perror("save_text_with_backup");
        return 1;
    }
    printf("menu.txt saved, old copy in menu.txt.bak\n");
    return 0;
}
