#include "order_label.h"

#include <stdio.h>

#include "text.h"

#define LABEL_SIZE 12

void order_label_show(const char drink[])
{
    char label[LABEL_SIZE];
    const size_t stored = copy_text(label, sizeof label, drink);

    printf("Label: \"%s\" (%zu letters)\n", label, stored);
}
