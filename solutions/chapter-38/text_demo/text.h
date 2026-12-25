#ifndef TEXT_H
#define TEXT_H

#include <stddef.h>

/* Copies as much of source as fits in capacity bytes, and always ends with
   '\0' (if capacity is at least 1). Returns the number of letters stored,
   not counting the '\0'. */
size_t copy_text(char destination[], const size_t capacity,
                 const char source[]);

#endif
