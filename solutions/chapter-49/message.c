/* Exercise 30: a flexible array member.
   Build: gcc -std=c11 -Wall -Wextra -Wpedantic */
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t        length;
    unsigned char bytes[];      /* the tail: length bytes follow */
} message_t;

/* The header is just the length. The tail adds no size to the struct. */
static_assert(sizeof(message_t) == sizeof(size_t),
              "message_t should be only its header");
static_assert(offsetof(message_t, bytes) == sizeof(size_t),
              "the tail starts right after the length");

static message_t *message_create(const unsigned char data[const],
                                 const size_t length)
{
    if (length > SIZE_MAX - sizeof(message_t)) {
        return NULL;                        /* the size would wrap */
    }
    message_t *const message = malloc(sizeof *message + length);

    if (message == NULL) {
        return NULL;
    }
    message->length = length;
    if (length > 0) {
        memcpy(message->bytes, data, length);
    }
    return message;
}

static void message_destroy(message_t *const message)
{
    free(message);
}

int main(void)
{
    const unsigned char data[] = {0x48, 0x69, 0x21, 0x00, 0xFF};
    message_t *const message = message_create(data, sizeof data);

    if (message == NULL) {
        return 1;
    }
    printf("sizeof(message_t) = %zu, tail = %zu bytes\n", sizeof *message,
           message->length);
    for (size_t index = 0; index < message->length; index++) {
        printf("%02x ", message->bytes[index]);
    }
    printf("\n");
    message_destroy(message);
    return 0;
}
