#include <stdio.h>
#include <stdlib.h>

#define LINE_SIZE 32

struct button {
    const char *label;
    void (*on_click)(void);
};

static void click_order(void)
{
    puts("ordering a drink");
}

static void click_pay(void)
{
    puts("paying the bill");
}

static void click_quit(void)
{
    puts("closing the menu");
}

static const struct button buttons[] = {
    { "Order", click_order },
    { "Pay",   click_pay },
    { "Quit",  click_quit },
};

#define BUTTON_COUNT (sizeof buttons / sizeof buttons[0])

static void show_buttons(void)
{
    for (size_t i = 0; i < BUTTON_COUNT; i++) {
        printf("%zu) %s\n", i + 1, buttons[i].label);
    }
}

int main(void)
{
    char line[LINE_SIZE];
    size_t chosen = 0;

    show_buttons();
    while (fgets(line, sizeof line, stdin) != NULL) {
        if (sscanf(line, "%zu", &chosen) != 1 || chosen < 1
            || chosen > BUTTON_COUNT) {
            puts("please type 1, 2 or 3");
            continue;
        }
        buttons[chosen - 1].on_click();
        if (chosen == BUTTON_COUNT) {
            break;
        }
    }
    return EXIT_SUCCESS;
}
