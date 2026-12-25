#ifndef TEXT_H
#define TEXT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef enum {
    LINE_OK,
    LINE_EOF,
    LINE_TOO_LONG
} line_status_t;

/* Reads one line into line[], without the newline.
   A line that does not fit is read to its end and thrown away. */
line_status_t text_read_line(FILE *const stream, const size_t size,
                             char *const line);

/* Converts the whole text to a number between min and max. */
bool text_parse_long(const char *const text, const long min, const long max,
                     long *const out_value);

/* True for blank lines and lines that start with '#'. */
bool text_is_skippable(const char *const line);

#endif
