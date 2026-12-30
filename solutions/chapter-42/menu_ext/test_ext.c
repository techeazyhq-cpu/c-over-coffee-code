#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "menu.h"
#include "read_int.h"

static int failures = 0;

static int access_free_temp(void)
{
    FILE *const temp = fopen("saved_menu.txt.tmp", "r");

    if (temp != NULL) {
        fclose(temp);
        return 0;
    }
    return 1;
}

static void expect(const int condition, const char message[])
{
    if (!condition) {
        printf("FAILED: %s\n", message);
        failures++;
    }
}

static void test_read_int(void)
{
    const struct { const char *text; status_t status; int value; } cases[] = {
        { "42", STATUS_OK, 42 },
        { "-7", STATUS_OK, -7 },
        { "  5", STATUS_OK, 5 },          /* strtol skips leading spaces */
        { "", STATUS_EMPTY_TEXT, 0 },
        { "abc", STATUS_INVALID_CHARACTER, 0 },
        { "12abc", STATUS_INVALID_CHARACTER, 0 },
        { "12 ", STATUS_INVALID_CHARACTER, 0 },
        { "2147483647", STATUS_OK, 2147483647 },
        { "2147483648", STATUS_TOO_BIG, 0 },
        { "-2147483648", STATUS_OK, -2147483647 - 1 },
        { "-2147483649", STATUS_TOO_SMALL, 0 },
        { "99999999999999999999", STATUS_TOO_BIG, 0 },
        { "-99999999999999999999", STATUS_TOO_SMALL, 0 },
    };

    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        int value = 123456;
        const status_t status = read_int(cases[i].text, &value);

        printf("read_int(\"%s\") -> %s", cases[i].text, status_text(status));
        if (status == STATUS_OK) {
            printf(" (%d)", value);
        }
        printf("\n");
        expect(status == cases[i].status, cases[i].text);
        if (status == STATUS_OK) {
            expect(value == cases[i].value, "the value");
        } else {
            expect(value == 123456, "out_value untouched on failure");
        }
    }
}

static void test_find_and_save(void)
{
    menu_t menu;
    load_error_t error;
    int price = 0;

    expect(menu_load("good_menu.txt", &menu, &error) == STATUS_OK, "load");
    expect(menu_find(&menu, "tea", &price) == STATUS_OK && price == 180, "find tea");
    price = -99;
    expect(menu_find(&menu, "soup", &price) == STATUS_NOT_FOUND, "soup is not found");
    expect(price == -99, "price untouched when not found");
    expect(menu_save("saved_menu.txt", &menu, &error) == STATUS_OK, "save");

    menu_t again;

    expect(menu_load("saved_menu.txt", &again, &error) == STATUS_OK, "load saved");
    expect(again.count == menu.count, "same count");
    for (size_t i = 0; i < menu.count && i < again.count; i++) {
        expect(strcmp(menu.items[i].name, again.items[i].name) == 0, "same name");
        expect(menu.items[i].price_cents == again.items[i].price_cents, "same price");
    }
    menu_free(&again);
    menu_free(&menu);
    expect(access_free_temp(), "no .tmp file is left behind");
}

int main(void)
{
    test_read_int();
    test_find_and_save();
    printf(failures == 0 ? "all checks passed\n" : "%d checks failed\n", failures);
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
