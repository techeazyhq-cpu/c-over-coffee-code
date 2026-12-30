#include <stddef.h>

#include "status.h"

static const char *const status_texts[STATUS_COUNT] = {
    [STATUS_OK] = "no error",
    [STATUS_EMPTY_TEXT] = "the text is empty",
    [STATUS_INVALID_CHARACTER] = "the text has a character that is not allowed",
    [STATUS_TOO_MANY_DECIMALS] = "a price has at most two digits after the dot",
    [STATUS_TOO_BIG] = "the number is too big",
    [STATUS_CANNOT_OPEN] = "cannot open the file",
    [STATUS_READ_ERROR] = "cannot read the file",
    [STATUS_WRITE_ERROR] = "cannot write the file",
    [STATUS_LINE_TOO_LONG] = "the line is too long",
    [STATUS_MISSING_COMMA] = "the line needs a comma between name and price",
    [STATUS_NAME_TOO_LONG] = "the name is too long",
    [STATUS_NO_MEMORY] = "out of memory",
    [STATUS_TOO_SMALL] = "the number is too small",
    [STATUS_DUPLICATE_NAME] = "this drink is already on the menu",
    [STATUS_PRICE_NEGATIVE] = "a price cannot be negative",
    [STATUS_NOT_FOUND] = "not found",
    [STATUS_EMPTY_MENU] = "the menu has no drinks",
    [STATUS_BAD_FILE] = "the file has errors",
    [STATUS_SIZE_MISMATCH] = "the copy has a different size",
};

const char *status_text(const status_t status)
{
    if ((int)status < 0 || status >= STATUS_COUNT
        || status_texts[status] == NULL) {
        return "unknown error";
    }
    return status_texts[status];
}
