#include <stdio.h>

#define PRICE_PER_CUP 120
#define NOTE_TEXT_SIZE 32
#define PERCENT_DIVISOR 100.0
#define ROUND_HALF_UP 0.5

enum line_kind {
    LINE_CUPS,
    LINE_DISCOUNT,
    LINE_NOTE
};

struct bill_line {
    enum line_kind kind;
    union {
        int cups;
        double discount_percent;
        char note[NOTE_TEXT_SIZE];
    } data;
};

static struct bill_line cups_line(const int cups)
{
    const struct bill_line line = {.kind = LINE_CUPS, .data.cups = cups};

    return line;
}

static struct bill_line discount_line(const double percent)
{
    const struct bill_line line = {
        .kind = LINE_DISCOUNT, .data.discount_percent = percent};

    return line;
}

static struct bill_line note_line(const char text[])
{
    struct bill_line line = {.kind = LINE_NOTE};

    snprintf(line.data.note, sizeof line.data.note, "%s", text);
    return line;
}

/* Returns the new total in rupees after this line is applied. */
static long apply_line(const struct bill_line *const line, const long total)
{
    switch (line->kind) {
    case LINE_CUPS:
        printf("  %d cup(s) at %d each\n", line->data.cups, PRICE_PER_CUP);
        return total + (long)line->data.cups * PRICE_PER_CUP;
    case LINE_DISCOUNT: {
        const double cut = (double)total * line->data.discount_percent /
                           PERCENT_DIVISOR;

        printf("  discount of %.1f%%\n", line->data.discount_percent);
        return total - (long)(cut + ROUND_HALF_UP);
    }
    case LINE_NOTE:
        printf("  note: %s\n", line->data.note);
        return total;
    }
    return total;
}

int main(void)
{
    const struct bill_line bill[] = {
        cups_line(3),
        cups_line(2),
        note_line("table by the window"),
        discount_line(10.0),
    };
    const size_t line_count = sizeof bill / sizeof bill[0];
    long total = 0;

    printf("Bill for table 4\n");
    for (size_t i = 0; i < line_count; i++) {
        total = apply_line(&bill[i], total);
    }
    printf("Total to pay: %ld rupees\n", total);
    printf("(each line takes %zu bytes)\n", sizeof bill[0]);
    return 0;
}
