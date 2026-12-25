#include <stdio.h>
#include <string.h>

#define SIGNATURE_SIZE 8

static const unsigned char student_signature[SIGNATURE_SIZE] = {
    0x89, 'C', 'A', 'F', '\r', '\n', 0x1A, '\n'};
static const unsigned char png_signature[SIGNATURE_SIZE] = {
    0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a};
static const unsigned char zip_signature[2] = {'P', 'K'};

static const char *name_the_type(const unsigned char start[],
                                 const size_t got)
{
    if (got >= SIGNATURE_SIZE &&
        memcmp(start, student_signature, SIGNATURE_SIZE) == 0) {
        return "student file";
    }
    if (got >= SIGNATURE_SIZE &&
        memcmp(start, png_signature, SIGNATURE_SIZE) == 0) {
        return "PNG picture";
    }
    if (got >= sizeof zip_signature &&
        memcmp(start, zip_signature, sizeof zip_signature) == 0) {
        return "ZIP";
    }
    return "unknown";
}

int main(const int argc, char *const argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s FILE\n", argv[0]);
        return 2;
    }

    FILE *const file = fopen(argv[1], "rb");

    if (file == NULL) {
        perror(argv[1]);
        return 1;
    }

    unsigned char start[SIGNATURE_SIZE] = {0};
    const size_t got = fread(start, 1, sizeof start, file);
    const int failed = ferror(file);

    fclose(file);
    if (failed) {
        fprintf(stderr, "%s: read error\n", argv[1]);
        return 1;
    }
    printf("%s: %s\n", argv[1], name_the_type(start, got));
    return 0;
}
