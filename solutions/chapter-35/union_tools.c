#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OCTET_COUNT 4
#define SHAPE_COUNT 5
#define TOKEN_MAX 8
#define PI 3.14159265358979

/* ---- bytes of a uint32_t and the byte order ---- */

union word_view {
    uint32_t word;
    unsigned char bytes[OCTET_COUNT];
};

static bool is_little_endian(void)
{
    const union word_view view = {.word = 1};

    return view.bytes[0] == 1;
}

/* ---- ip address ---- */

typedef union {
    uint32_t whole;
    uint8_t octets[OCTET_COUNT];
} ip_address_t;

/* Assumes a little-endian machine: octets[0] is the lowest byte. */
static ip_address_t make_ip(const uint8_t a, const uint8_t b, const uint8_t c,
                            const uint8_t d)
{
    const ip_address_t address = {.octets = {a, b, c, d}};

    return address;
}

/* ---- tagged union ---- */

typedef enum { VALUE_INT, VALUE_DOUBLE, VALUE_TEXT } value_kind_t;

typedef struct {
    value_kind_t kind;
    union {
        int number;
        double decimal;
        const char *text;
    } as;
} value_t;

static value_t make_int(const int number)
{
    return (value_t){.kind = VALUE_INT, .as.number = number};
}

static value_t make_double(const double decimal)
{
    return (value_t){.kind = VALUE_DOUBLE, .as.decimal = decimal};
}

static value_t make_text(const char *const text)
{
    return (value_t){.kind = VALUE_TEXT, .as.text = text};
}

static void print_value(const value_t value)
{
    switch (value.kind) {
    case VALUE_INT:
        printf("int %d\n", value.as.number);
        break;
    case VALUE_DOUBLE:
        printf("double %g\n", value.as.decimal);
        break;
    case VALUE_TEXT:
        printf("text \"%s\"\n", value.as.text);
        break;
    }
}

static bool value_equal(const value_t left, const value_t right)
{
    if (left.kind != right.kind) {
        return false;
    }
    switch (left.kind) {
    case VALUE_INT:
        return left.as.number == right.as.number;
    case VALUE_DOUBLE:
        return left.as.decimal == right.as.decimal;
    case VALUE_TEXT:
        return strcmp(left.as.text, right.as.text) == 0;
    }
    return false;
}

/* ---- calculator tokens ---- */

typedef enum { TOKEN_NUMBER, TOKEN_OPERATOR, TOKEN_END } token_kind_t;

typedef struct {
    token_kind_t kind;
    union {
        double number;
        char symbol;
    } as;
} token_t;

/* Returns how many tokens were written (the last one is TOKEN_END). */
static size_t tokenise(const char text[], token_t tokens[const])
{
    size_t count = 0;
    const char *position = text;

    while (*position != '\0' && count + 1 < TOKEN_MAX) {
        if (*position == ' ') {
            position++;
        } else if (strchr("+-*/", *position) != NULL) {
            tokens[count++] = (token_t){.kind = TOKEN_OPERATOR,
                                        .as.symbol = *position};
            position++;
        } else {
            char *end = NULL;
            const double number = strtod(position, &end);

            if (end == position) {
                break; /* something we do not understand */
            }
            tokens[count++] = (token_t){.kind = TOKEN_NUMBER, .as.number = number};
            position = end;
        }
    }
    tokens[count++] = (token_t){.kind = TOKEN_END};
    return count;
}

/* ---- shapes ---- */

typedef enum { SHAPE_CIRCLE, SHAPE_RECTANGLE, SHAPE_TRIANGLE } shape_kind_t;

typedef struct {
    shape_kind_t kind;
    union {
        double radius;
        struct {
            double width;
            double height;
        };
        struct {
            double base;
            double triangle_height;
        };
    };
} shape_t;

static double shape_area(const shape_t *const shape)
{
    switch (shape->kind) {
    case SHAPE_CIRCLE:
        return PI * shape->radius * shape->radius;
    case SHAPE_RECTANGLE:
        return shape->width * shape->height;
    case SHAPE_TRIANGLE:
        return 0.5 * shape->base * shape->triangle_height;
    }
    return 0.0;
}

/* ---- messages ---- */

typedef enum { MESSAGE_LOGIN, MESSAGE_MOVE, MESSAGE_QUIT } message_kind_t;

typedef struct {
    message_kind_t label;
    union {
        struct { char name[16]; } login;
        struct { int x; int y; } move;
        struct { int unused; } quit; /* empty structs are not standard C */
    } body;
} message_t;

static void handle_message(const message_t *const message)
{
    switch (message->label) {
    case MESSAGE_LOGIN:
        printf("login by %s\n", message->body.login.name);
        break;
    case MESSAGE_MOVE:
        printf("move to (%d, %d)\n", message->body.move.x, message->body.move.y);
        break;
    case MESSAGE_QUIT:
        printf("quit\n");
        break;
    }
}

/* ---- JSON-like value ---- */

typedef enum { JSON_NULL, JSON_BOOL, JSON_NUMBER, JSON_STRING } json_kind_t;

typedef struct {
    json_kind_t kind;
    union {
        bool boolean;
        double number;
        const char *string;
    } as;
} json_t;

static void print_json(const json_t value)
{
    switch (value.kind) {
    case JSON_NULL:
        printf("null\n");
        break;
    case JSON_BOOL:
        printf("%s\n", value.as.boolean ? "true" : "false");
        break;
    case JSON_NUMBER:
        printf("%g\n", value.as.number);
        break;
    case JSON_STRING:
        printf("\"%s\"\n", value.as.string);
        break;
    }
}

int main(void)
{
    union word_view view = {.word = 0x11223344U};

    printf("bytes of 0x11223344 in memory order: %02X %02X %02X %02X (%s-endian)\n",
           view.bytes[0], view.bytes[1], view.bytes[2], view.bytes[3],
           is_little_endian() ? "little" : "big");

    const ip_address_t home = make_ip(192, 168, 0, 1);

    printf("%u.%u.%u.%u  (whole = 0x%08X)\n", home.octets[0], home.octets[1],
           home.octets[2], home.octets[3], home.whole);

    const value_t values[] = {make_int(7), make_double(2.5), make_text("latte")};

    for (size_t index = 0; index < 3; index++) {
        print_value(values[index]);
    }
    printf("equal(7, 7) %d, equal(7, 7.0) %d, equal(latte, latte) %d, equal(latte, tea) %d\n",
           value_equal(make_int(7), make_int(7)),
           value_equal(make_int(7), make_double(7.0)),
           value_equal(make_text("latte"), make_text("latte")),
           value_equal(make_text("latte"), make_text("tea")));

    token_t tokens[TOKEN_MAX];
    const size_t token_count = tokenise("3 + 4", tokens);

    for (size_t index = 0; index < token_count; index++) {
        if (tokens[index].kind == TOKEN_NUMBER) {
            printf("number %g\n", tokens[index].as.number);
        } else if (tokens[index].kind == TOKEN_OPERATOR) {
            printf("operator %c\n", tokens[index].as.symbol);
        } else {
            printf("end\n");
        }
    }

    shape_t shapes[SHAPE_COUNT] = {
        {.kind = SHAPE_CIRCLE, .radius = 1.0},
        {.kind = SHAPE_RECTANGLE, .width = 2.0, .height = 3.0},
        {.kind = SHAPE_TRIANGLE, .base = 4.0, .triangle_height = 5.0},
        {.kind = SHAPE_CIRCLE, .radius = 0.5},
        {.kind = SHAPE_RECTANGLE, .width = 1.0, .height = 1.0},
    };
    double total = 0.0;

    for (size_t index = 0; index < SHAPE_COUNT; index++) {
        total += shape_area(&shapes[index]);
    }
    printf("total area %.3f\n", total);

    message_t login = {.label = MESSAGE_LOGIN};
    snprintf(login.body.login.name, sizeof login.body.login.name, "%s", "Asha");
    const message_t move = {.label = MESSAGE_MOVE, .body.move = {3, 4}};
    const message_t quit = {.label = MESSAGE_QUIT};

    handle_message(&login);
    handle_message(&move);
    handle_message(&quit);

    const json_t json_values[] = {
        {.kind = JSON_NULL},
        {.kind = JSON_BOOL, .as.boolean = true},
        {.kind = JSON_NUMBER, .as.number = 42.5},
        {.kind = JSON_STRING, .as.string = "coffee"},
    };

    for (size_t index = 0; index < 4; index++) {
        print_json(json_values[index]);
    }
    return 0;
}
