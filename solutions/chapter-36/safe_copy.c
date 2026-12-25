#define _POSIX_C_SOURCE 200809L

#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>

#define TEMP_SUFFIX ".tmp"
#define PATH_SIZE 256
#define BLOCK_SIZE 4096

/* Copies every byte of src into dst and forces it to the disk. */
static bool copy_to_temp(FILE *const src, FILE *const dst)
{
    unsigned char block[BLOCK_SIZE];
    size_t got = fread(block, 1, sizeof block, src);

    while (got > 0) {
        if (fwrite(block, 1, got, dst) != got) {
            return false;
        }
        got = fread(block, 1, sizeof block, src);
    }
    return !ferror(src) && fflush(dst) == 0 && fsync(fileno(dst)) == 0;
}

/* Copies src to dst, all or nothing: dst is either the old file or a
   complete new copy, never half of one. */
static bool safe_copy(const char src_path[], const char dst_path[])
{
    char temp_path[PATH_SIZE];

    if (snprintf(temp_path, sizeof temp_path, "%s%s", dst_path, TEMP_SUFFIX)
        >= (int)sizeof temp_path) {
        return false;
    }

    FILE *const src = fopen(src_path, "rb");

    if (src == NULL) {
        return false;
    }

    FILE *const temp = fopen(temp_path, "wb");

    if (temp == NULL) {
        fclose(src);
        return false;
    }

    bool ok = copy_to_temp(src, temp);

    ok = (fclose(temp) == 0) && ok;
    fclose(src);
    if (ok) {
        ok = rename(temp_path, dst_path) == 0;
    }
    if (!ok) {
        remove(temp_path);
    }
    return ok;
}

int main(const int argc, char *const argv[])
{
    if (argc != 3) {
        fprintf(stderr, "usage: %s src dst\n", argv[0]);
        return 2;
    }
    if (!safe_copy(argv[1], argv[2])) {
        perror("safe_copy");
        fprintf(stderr, "%s was left as it was\n", argv[2]);
        return 1;
    }
    printf("copied %s to %s\n", argv[1], argv[2]);
    return 0;
}
