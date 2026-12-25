#ifndef COLORS_H
#define COLORS_H

typedef enum {
    COLOR_RED,
    COLOR_GREEN,
    COLOR_BLUE,
    COLOR_YELLOW,
    COLOR_COUNT          /* always last: the number of colours */
} color_t;

/* The name of a colour. Returns "unknown" for a value that is not a colour. */
const char *color_name(const color_t color);

#endif /* COLORS_H */
