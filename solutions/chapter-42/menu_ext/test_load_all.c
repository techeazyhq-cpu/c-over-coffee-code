#include <stdio.h>
#include <stdlib.h>

#include "menu.h"

#define MANY_BAD_FILE "many_bad.txt"
#define LINES_WRITTEN 25

static void write_many_bad_file(void)
{
    FILE *const output = fopen(MANY_BAD_FILE, "w");

    if (output == NULL) {
        exit(EXIT_FAILURE);
    }
    fprintf(output, "coffee,2.50\n");
    for (int i = 0; i < LINES_WRITTEN; i++) {
        fprintf(output, "drink%d,x\n", i);       /* every one is bad */
    }
    fprintf(output, "tea,1.80\n");
    fclose(output);
}

int main(void)
{
    write_many_bad_file();

    menu_t menu;
    load_report_t report;
    load_error_t error;
    const status_t status = menu_load_all(MANY_BAD_FILE, &menu, &report, &error);

    printf("status: %s, kept %zu messages, skipped %zu\n", status_text(status),
           report.count, report.skipped);
    menu_print_report("test", MANY_BAD_FILE, &report);

    const status_t status_two = menu_load_all("invalid_price.txt", &menu, &report, &error);

    printf("invalid_price.txt: %s, %zu message(s)\n", status_text(status_two), report.count);

    menu_t good;
    const status_t status_three = menu_load_all("good_menu.txt", &good, &report, &error);

    printf("good_menu.txt: %s, %zu items\n", status_text(status_three), good.count);
    if (status_three == STATUS_OK) {
        menu_free(&good);
    }
    return (status == STATUS_BAD_FILE && status_two == STATUS_BAD_FILE
            && status_three == STATUS_OK) ? EXIT_SUCCESS : EXIT_FAILURE;
}
