#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_DRINKS 8
#define CENTS_PER_DOLLAR 100

typedef enum {
    LEVEL_INFO,
    LEVEL_ERROR
} log_level_t;

static const char *const level_names[] = { "INFO", "ERROR" };

/* ---- the three tools -------------------------------------------- */

__attribute__((format(printf, 4, 5)))
static void log_at(const log_level_t level, const char file[],
                   const int line, const char format[], ...)
{
    fprintf(stderr, "[%s] %s:%d: ", level_names[level], file, line);

    va_list values;
    va_start(values, format);
    vfprintf(stderr, format, values);
    va_end(values);

    fputc('\n', stderr);
}

#define LOG_INFO(...)  log_at(LEVEL_INFO,  __FILE__, __LINE__, __VA_ARGS__)
#define LOG_ERROR(...) log_at(LEVEL_ERROR, __FILE__, __LINE__, __VA_ARGS__)

/* Log an error and stop. It never returns, and gcc knows that. */
__attribute__((format(printf, 3, 4), noreturn))
static void die_at(const char file[], const int line,
                   const char format[], ...)
{
    fprintf(stderr, "[FATAL] %s:%d: ", file, line);

    va_list values;
    va_start(values, format);
    vfprintf(stderr, format, values);
    va_end(values);

    fputc('\n', stderr);
    exit(EXIT_FAILURE);
}

#define DIE(...) die_at(__FILE__, __LINE__, __VA_ARGS__)

static int sum_array(const size_t count, const int values[])
{
    int total = 0;
    for (size_t i = 0; i < count; i++) {
        total += values[i];
    }
    return total;
}

#define SUM(...)                                                     \
    sum_array(sizeof((const int[]){ __VA_ARGS__ }) / sizeof(int),    \
              (const int[]){ __VA_ARGS__ })

/* ---- the cafe code ----------------------------------------------- */

static void print_bill(const size_t count, const int prices[])
{
    if (count > MAX_DRINKS) {
        DIE("%zu drinks on one bill, the limit is %d", count, MAX_DRINKS);
    }

    const int total = sum_array(count, prices);
    LOG_INFO("bill for %zu drinks: $%d.%02d", count,
             total / CENTS_PER_DOLLAR, total % CENTS_PER_DOLLAR);
}

int main(void)
{
    LOG_INFO("shop opened");

    const int morning_total = SUM(350, 450, 275);
    LOG_INFO("morning total: %d cents", morning_total);

    const int prices[] = { 350, 350, 450, 275 };
    print_bill(sizeof prices / sizeof prices[0], prices);

    const int too_many[MAX_DRINKS + 1] = { 0 };
    print_bill(sizeof too_many / sizeof too_many[0], too_many);

    LOG_INFO("this line is never reached");
    return EXIT_SUCCESS;
}
