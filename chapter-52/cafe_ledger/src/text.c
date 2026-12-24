#include "text.h"

#include <ctype.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

line_status_t text_read_line(FILE *const stream, const size_t size,
                             char *const line)
{
    if (fgets(line, (int)size, stream) == NULL) {
        return LINE_EOF;
    }

    const size_t newline_at = strcspn(line, "\n");
    if (line[newline_at] == '\n') {
        line[newline_at] = '\0';
        return LINE_OK;
    }

    if (feof(stream)) {
        return LINE_OK; /* last line without a newline */
    }

    int ch = fgetc(stream); /* too long: read to the end of the line */
    while (ch != '\n' && ch != EOF) {
        ch = fgetc(stream);
    }
    return LINE_TOO_LONG;
}

bool text_parse_long(const char *const text, const long min, const long max,
                     long *const out_value)
{
    if (text[0] == '\0') {
        return false;
    }

    char *end = NULL;
    errno = 0;
    const long value = strtol(text, &end, 10);

    if (errno != 0 || *end != '\0' || value < min || value > max) {
        return false;
    }
    *out_value = value;
    return true;
}

bool text_is_skippable(const char *const line)
{
    const char *cursor = line;
    while (isspace((unsigned char)*cursor)) {
        cursor++;
    }
    return *cursor == '\0' || *cursor == '#';
}
