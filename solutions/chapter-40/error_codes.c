/* Exercise 34: an X macro for error codes and their texts. */
#include <stdio.h>

#define ERROR_LIST(X)                          \
    X(ERR_NONE, "no error")                    \
    X(ERR_NOT_FOUND, "item not found")         \
    X(ERR_FULL, "the till is full")

#define AS_ENUM(id, text) id,
enum error_code { ERROR_LIST(AS_ENUM) ERROR_COUNT };
#undef AS_ENUM

#define AS_TEXT(id, text) [id] = text,
static const char *const error_texts[ERROR_COUNT] = { ERROR_LIST(AS_TEXT) };
#undef AS_TEXT

static const char *error_text(const enum error_code code)
{
    if (code < 0 || code >= ERROR_COUNT) {
        return "unknown error";
    }
    return error_texts[code];
}

int main(void)
{
    for (int code = 0; code < ERROR_COUNT; code++) {
        printf("%d: %s\n", code, error_text((enum error_code)code));
    }
    printf("99: %s\n", error_text((enum error_code)99));
    return 0;
}
