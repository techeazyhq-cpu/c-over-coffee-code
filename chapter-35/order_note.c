#include <stdio.h>
#include <string.h>

#define NOTE_TEXT_SIZE 24

/* The label says which member of the locker is in use today. */
enum note_kind {
    NOTE_CUPS,
    NOTE_DISCOUNT,
    NOTE_TEXT
};

struct order_note {
    enum note_kind kind;
    union {
        int cups;
        double discount_percent;
        char text[NOTE_TEXT_SIZE];
    } value;
};

static struct order_note make_cups_note(const int cups)
{
    const struct order_note note = {.kind = NOTE_CUPS, .value.cups = cups};

    return note;
}

static struct order_note make_discount_note(const double percent)
{
    const struct order_note note = {
        .kind = NOTE_DISCOUNT, .value.discount_percent = percent};

    return note;
}

static struct order_note make_text_note(const char text[])
{
    struct order_note note = {.kind = NOTE_TEXT};

    snprintf(note.value.text, sizeof note.value.text, "%s", text);
    return note;
}

static void print_note(const struct order_note *const note)
{
    switch (note->kind) {
    case NOTE_CUPS:
        printf("cups: %d\n", note->value.cups);
        break;
    case NOTE_DISCOUNT:
        printf("discount: %.1f%%\n", note->value.discount_percent);
        break;
    case NOTE_TEXT:
        printf("text: \"%s\"\n", note->value.text);
        break;
    }
}

int main(void)
{
    const struct order_note notes[] = {
        make_cups_note(3),
        make_discount_note(12.5),
        make_text_note("extra hot, no sugar"),
    };
    const size_t note_count = sizeof notes / sizeof notes[0];

    for (size_t i = 0; i < note_count; i++) {
        print_note(&notes[i]);
    }

    printf("\nsizeof(struct order_note) = %zu\n", sizeof(struct order_note));
    printf("sizeof(enum note_kind)    = %zu\n", sizeof(enum note_kind));
    printf("sizeof the union alone    = %zu\n", sizeof notes[0].value);
    return 0;
}
