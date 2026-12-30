#ifndef STATUS_H
#define STATUS_H

#define NODISCARD __attribute__((warn_unused_result))

typedef enum {
    STATUS_OK = 0,
    STATUS_EMPTY_TEXT,
    STATUS_INVALID_CHARACTER,
    STATUS_TOO_MANY_DECIMALS,
    STATUS_TOO_BIG,
    STATUS_CANNOT_OPEN,
    STATUS_READ_ERROR,
    STATUS_WRITE_ERROR,
    STATUS_LINE_TOO_LONG,
    STATUS_MISSING_COMMA,
    STATUS_NAME_TOO_LONG,
    STATUS_NO_MEMORY,
    STATUS_TOO_SMALL,
    STATUS_DUPLICATE_NAME,
    STATUS_PRICE_NEGATIVE,
    STATUS_NOT_FOUND,
    STATUS_EMPTY_MENU,
    STATUS_BAD_FILE,
    STATUS_SIZE_MISMATCH,
    STATUS_COUNT
} status_t;

/* A short English sentence for each status. Never returns NULL. */
const char *status_text(const status_t status);

#endif /* STATUS_H */
