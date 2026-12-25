/* Exercise 23: two threads print two reports from one menu.
   The library has no global state that changes, so what is READ-ONLY and
   shared needs no lock (menu, quantities, lines). What is shared AND written
   needs one: stdout. Each thread builds its report into its own memory
   stream and the finished text is written under a lock.
   Build (from ledger_ext): gcc -std=c11 -Wall -Wextra -g -O1 -pthread -Isrc
        ../extras/report_threads.c src/menu.c src/report.c src/sales.c src/text.c */
#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#include "menu.h"
#include "report.h"
#include "sales.h"

typedef struct {
    const menu_t *menu;
    const long *quantities;
    const report_format_t *format;
    const char *label;
} job_t;

static pthread_mutex_t output_lock = PTHREAD_MUTEX_INITIALIZER;

static void *print_one_report(void *const argument)
{
    const job_t *const job = argument;
    report_line_t *lines = NULL;
    size_t count = 0;

    if (report_create(job->menu, job->quantities, &lines, &count) != REPORT_OK) {
        return NULL;
    }
    char *text = NULL;
    size_t text_size = 0;
    FILE *const memory = open_memstream(&text, &text_size);   /* private */
    const report_view_t view = {.top = 3, .min_quantity = 0,
                                .name_width = menu_name_longest(job->menu)};

    report_print(memory, lines, count, &view, job->format);
    fclose(memory);

    pthread_mutex_lock(&output_lock);          /* only stdout is shared */
    printf("--- %s ---\n%s", job->label, text);
    pthread_mutex_unlock(&output_lock);

    free(text);
    free(lines);
    return NULL;
}

int main(const int argc, const char *const argv[])
{
    menu_t *menu = NULL;
    size_t error_line = 0;
    sales_summary_t summary;

    if (argc != 3 || menu_load(argv[1], &menu, &error_line) != MENU_OK) {
        fprintf(stderr, "usage: %s MENU SALES\n", argv[0]);
        return 1;
    }
    long *const quantities = calloc(menu_count(menu), sizeof *quantities);

    if (quantities == NULL ||
        sales_tally(argv[2], menu, quantities, &summary, NULL, NULL) != SALES_OK) {
        return 1;
    }
    const job_t jobs[2] = {
        {menu, quantities, &REPORT_TABLE, "table"},
        {menu, quantities, &REPORT_CSV, "csv"},
    };
    pthread_t threads[2];

    for (int i = 0; i < 2; i++) {
        pthread_create(&threads[i], NULL, print_one_report, (void *)&jobs[i]);
    }
    for (int i = 0; i < 2; i++) {
        pthread_join(threads[i], NULL);
    }
    free(quantities);
    menu_destroy(menu);
    return 0;
}
