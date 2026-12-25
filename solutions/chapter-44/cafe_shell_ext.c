#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 128
#define DRINK_SIZE 16
#define MAX_LINES 8
#define MAX_QUANTITY 20

enum command_result {
    COMMAND_OK,
    COMMAND_BAD_USAGE,
    COMMAND_QUIT
};

struct menu_item {
    const char *drink;
    int price_cents;
};

struct order_line {
    char drink[DRINK_SIZE];
    int quantity;
    int price_cents;
};

struct shop {
    struct order_line lines[MAX_LINES];
    size_t line_count;
    struct order_line cancelled_line;   /* the line that cancel removed */
    bool has_cancelled_line;            /* false until a cancel happens */
};

typedef enum command_result (*command_handler_t)(struct shop *shop,
                                                 const char arguments[]);

struct command {
    const char *name;
    const char *usage;
    const char *help;
    command_handler_t handler;
};

static const struct menu_item menu[] = {
    { "latte", 450 }, { "mocha", 520 }, { "tea", 300 }, { "espresso", 350 },
};

#define MENU_COUNT (sizeof menu / sizeof menu[0])

static const struct menu_item *find_menu_item(const char drink[])
{
    for (size_t i = 0; i < MENU_COUNT; i++) {
        if (strcmp(menu[i].drink, drink) == 0) {
            return &menu[i];
        }
    }
    return NULL;
}

static enum command_result command_order(struct shop *const shop,
                                         const char arguments[])
{
    char drink[DRINK_SIZE];
    int quantity = 0;

    if (sscanf(arguments, "%15s %d", drink, &quantity) != 2
        || quantity < 1 || quantity > MAX_QUANTITY) {
        return COMMAND_BAD_USAGE;
    }
    const struct menu_item *const item = find_menu_item(drink);

    if (item == NULL) {
        printf("we do not sell '%s'\n", drink);
        return COMMAND_OK;
    }
    if (shop->line_count == MAX_LINES) {
        puts("the order is full");
        return COMMAND_OK;
    }
    struct order_line *const line = &shop->lines[shop->line_count++];

    shop->has_cancelled_line = false;       /* a new order ends the undo */

    snprintf(line->drink, sizeof line->drink, "%s", item->drink);
    line->quantity = quantity;
    line->price_cents = item->price_cents;
    printf("added %d x %s\n", quantity, item->drink);
    return COMMAND_OK;
}

static enum command_result command_cancel(struct shop *const shop,
                                          const char arguments[])
{
    (void)arguments;
    if (shop->line_count == 0) {
        puts("nothing to cancel");
    } else {
        shop->line_count--;
        shop->cancelled_line = shop->lines[shop->line_count];
        shop->has_cancelled_line = true;
        printf("removed the last line (%s)\n",
               shop->lines[shop->line_count].drink);
    }
    return COMMAND_OK;
}

static enum command_result command_undo(struct shop *const shop,
                                        const char arguments[])
{
    (void)arguments;
    if (!shop->has_cancelled_line) {
        puts("nothing to undo");
    } else if (shop->line_count == MAX_LINES) {
        puts("the order is full");
    } else {
        shop->lines[shop->line_count++] = shop->cancelled_line;
        shop->has_cancelled_line = false;
        printf("restored %d x %s\n", shop->cancelled_line.quantity,
               shop->cancelled_line.drink);
    }
    return COMMAND_OK;
}

static enum command_result command_prices(struct shop *const shop,
                                          const char arguments[])
{
    (void)shop;
    (void)arguments;
    for (size_t i = 0; i < MENU_COUNT; i++) {
        printf("  %-9s %d.%02d\n", menu[i].drink, menu[i].price_cents / 100,
               menu[i].price_cents % 100);
    }
    return COMMAND_OK;
}

static enum command_result command_list(struct shop *const shop,
                                        const char arguments[])
{
    (void)arguments;
    for (size_t i = 0; i < shop->line_count; i++) {
        printf("  %d x %-9s %4d each\n", shop->lines[i].quantity,
               shop->lines[i].drink, shop->lines[i].price_cents);
    }
    if (shop->line_count == 0) {
        puts("  (empty)");
    }
    return COMMAND_OK;
}

static enum command_result command_total(struct shop *const shop,
                                         const char arguments[])
{
    int total_cents = 0;

    (void)arguments;
    for (size_t i = 0; i < shop->line_count; i++) {
        total_cents += shop->lines[i].quantity * shop->lines[i].price_cents;
    }
    printf("total: %d.%02d\n", total_cents / 100, total_cents % 100);
    return COMMAND_OK;
}

static enum command_result command_quit(struct shop *const shop,
                                        const char arguments[])
{
    (void)shop;
    (void)arguments;
    return COMMAND_QUIT;
}

static enum command_result command_help(struct shop *shop,
                                         const char arguments[]);

static const struct command commands[] = {
    { "order",  "order <drink> <number>", "add a line to the order",
      command_order },
    { "cancel", "cancel",                 "remove the last line",
      command_cancel },
    { "undo",   "undo",                   "restore the last cancelled line",
      command_undo },
    { "price",  "price",                  "show the menu and prices",
      command_prices },
    { "list",   "list",                   "show the order",
      command_list },
    { "total",  "total",                  "show what to pay",
      command_total },
    { "help",   "help",                   "show this list",
      command_help },
    { "quit",   "quit",                   "close the shop",
      command_quit },
};

#define COMMAND_COUNT (sizeof commands / sizeof commands[0])

static enum command_result command_help(struct shop *const shop,
                                        const char arguments[])
{
    (void)shop;
    (void)arguments;
    for (size_t i = 0; i < COMMAND_COUNT; i++) {
        printf("  %-24s %s\n", commands[i].usage, commands[i].help);
    }
    return COMMAND_OK;
}

static const struct command *find_command(const char name[])
{
    for (size_t i = 0; i < COMMAND_COUNT; i++) {
        if (strcmp(commands[i].name, name) == 0) {
            return &commands[i];
        }
    }
    return NULL;
}

static enum command_result run_line(struct shop *const shop, const char line[])
{
    char name[DRINK_SIZE];
    int consumed = 0;

    if (sscanf(line, "%15s%n", name, &consumed) != 1) {
        return COMMAND_OK;
    }
    const struct command *const command = find_command(name);

    if (command == NULL) {
        printf("unknown command '%s' (try: help)\n", name);
        return COMMAND_OK;
    }
    const enum command_result result =
        command->handler(shop, line + consumed);

    if (result == COMMAND_BAD_USAGE) {
        printf("usage: %s\n", command->usage);
        return COMMAND_OK;
    }
    return result;
}

int main(void)
{
    struct shop shop = { .line_count = 0, .has_cancelled_line = false };
    char line[LINE_SIZE];

    printf("cafe> ");
    while (fgets(line, sizeof line, stdin) != NULL) {
        if (run_line(&shop, line) == COMMAND_QUIT) {
            return EXIT_SUCCESS;
        }
        printf("cafe> ");
    }
    putchar('\n');
    return EXIT_SUCCESS;
}
