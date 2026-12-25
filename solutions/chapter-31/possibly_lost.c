#include <stdio.h>
#include <stdlib.h>

#define NOTE_BYTES 32

static char *g_cursor; /* points into the middle of the block */

int main(void)
{
    char *const note = malloc(NOTE_BYTES);

    if (note == NULL) {
        return 1;
    }
    snprintf(note, NOTE_BYTES, "latte, no sugar");
    g_cursor = note + 7; /* the start of the block is no longer held */
    printf("%s\n", g_cursor);
    /* note goes out of scope here, and g_cursor is all that is left. */
    return 0;
}
