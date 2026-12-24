#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WORD_BYTES sizeof(size_t)

static void show_unit(const size_t asked)
{
    unsigned char *const unit = malloc(asked);

    if (unit == NULL) {
        return;
    }

    size_t header = 0;

    /* Learning only: look at the 8 bytes just before the unit. */
    memcpy(&header, unit - WORD_BYTES, WORD_BYTES);

    printf("asked %4zu  usable %4zu  header word %4zu (0x%zx)  address %p\n",
           asked, malloc_usable_size(unit), header, header, (void *)unit);
    free(unit);
}

int main(void)
{
    const size_t requests[] = {1, 8, 24, 25, 40, 100, 1000};
    const size_t request_count = sizeof requests / sizeof requests[0];

    for (size_t index = 0; index < request_count; index++) {
        show_unit(requests[index]);
    }
    return 0;
}
