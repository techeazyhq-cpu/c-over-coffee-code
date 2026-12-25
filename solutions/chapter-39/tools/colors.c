#include "colors.h"

#include <stddef.h>

/* The table lives here, private to this file, and not in the header: a
   table defined in a header would be copied into every file. */
static const char *const names[COLOR_COUNT] = {
    [COLOR_RED] = "red",
    [COLOR_GREEN] = "green",
    [COLOR_BLUE] = "blue",
    [COLOR_YELLOW] = "yellow",
};

const char *color_name(const color_t color)
{
    if ((int)color < 0 || color >= COLOR_COUNT || names[color] == NULL) {
        return "unknown";
    }
    return names[color];
}
