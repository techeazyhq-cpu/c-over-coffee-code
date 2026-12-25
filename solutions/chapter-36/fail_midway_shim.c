/* Test helper for exercise 29 (safe_copy). It makes the program's fread
   fail part-way through a file, the way a bad disk would.

   Build:  gcc -shared -fPIC fail_midway_shim.c -o fail_midway.so -ldl
   Use:    LD_PRELOAD=./fail_midway.so ./safe_copy src.bin dst.bin

   After FAIL_AFTER bytes it replaces the file's descriptor with a folder,
   so the next read fails (EISDIR). Not for use in real programs. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#define FAIL_AFTER 5000   /* bytes that are read before the failure */

static size_t total;
static int swapped;

size_t fread(void *ptr, size_t size, size_t count, FILE *stream)
{
    static size_t (*real_fread)(void *, size_t, size_t, FILE *);

    if (real_fread == NULL) {
        real_fread = (size_t (*)(void *, size_t, size_t, FILE *))dlsym(RTLD_NEXT, "fread");
    }
    if (total >= FAIL_AFTER && !swapped && fileno(stream) > 2) {
        const int dir = open(".", O_RDONLY);
        dup2(dir, fileno(stream));   /* the next read() now gets EISDIR */
        swapped = 1;
    }
    const size_t got = real_fread(ptr, size, count, stream);
    total += got * size;
    return got;
}
