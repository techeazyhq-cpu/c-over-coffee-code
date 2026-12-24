#include <errno.h>
#include <stdio.h>
#include <string.h>

#define SHOW(code) { #code, code }

typedef struct {
    const char *name;
    int value;
} errno_entry_t;

int main(void)
{
    const errno_entry_t entries[] = {
        SHOW(ENOENT), SHOW(EACCES), SHOW(EEXIST), SHOW(EISDIR),
        SHOW(ENOTDIR), SHOW(EMFILE), SHOW(ENOSPC), SHOW(ENOMEM),
        SHOW(EINVAL), SHOW(ERANGE), SHOW(EINTR), SHOW(EIO),
    };
    const size_t count = sizeof entries / sizeof entries[0];

    for (size_t i = 0; i < count; i++) {
        printf("%-8s %3d  %s\n", entries[i].name, entries[i].value,
               strerror(entries[i].value));
    }
    return 0;
}
