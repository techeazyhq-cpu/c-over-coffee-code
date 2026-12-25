#include "text.h"

size_t copy_text(char destination[], const size_t capacity,
                 const char source[])
{
    size_t stored = 0;

    if (capacity == 0) {
        return 0;
    }
    while (stored < capacity - 1 && source[stored] != '\0') {
        destination[stored] = source[stored];
        stored++;
    }
    destination[stored] = '\0';
    return stored;
}
