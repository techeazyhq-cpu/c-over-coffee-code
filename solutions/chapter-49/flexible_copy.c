#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct order_note {
    int  table_number;
    char text[];                /* flexible array member: no size here */
};

static struct order_note *note_create(const int table_number,
                                      const char text[])
{
    const size_t text_size = strlen(text) + 1;
    struct order_note *note = malloc(sizeof *note + text_size);

    if (note == NULL) {
        return NULL;
    }
    note->table_number = table_number;
    memcpy(note->text, text, text_size);
    return note;
}

int main(void)
{
    struct order_note *note = note_create(4, "oat milk, no sugar, extra hot");

    if (note == NULL) {
        return 1;
    }
    printf("sizeof(struct order_note) = %zu\n", sizeof *note);
    printf("table %d: %s\n", note->table_number, note->text);
    struct order_note copy = *note;
    printf("copy: table %d, text: [%s]\n", copy.table_number, copy.text);
    free(note);
    return 0;
}
