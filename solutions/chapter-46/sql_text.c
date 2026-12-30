#include <stdio.h>
#include <stdlib.h>

#define QUERY_SIZE 256

/* THE UNEXPECTED WAY: the user's text becomes part of the command. This program
 * only prints the text. It never talks to a database. */
static int build_query_unsafe(char query[], const size_t size,
                              const char customer[])
{
    return snprintf(query, size, "SELECT * FROM orders WHERE customer = '%s'",
                    customer);
}

/* THE RIGHT WAY: the command has a placeholder, and the value travels
 * separately. A real database library takes both (a "prepared statement"):
 * the command is parsed once and the value is only ever data. */
#define QUERY_WITH_PLACEHOLDER "SELECT * FROM orders WHERE customer = ?"

int main(void)
{
    char query[QUERY_SIZE];
    const char *const customers[] = {
        "Ann",
        "x' OR '1'='1",
        "x'; DROP TABLE orders; --",
    };

    for (size_t i = 0; i < sizeof customers / sizeof customers[0]; i++) {
        build_query_unsafe(query, sizeof query, customers[i]);
        printf("unsafe: %s\n", query);
    }
    printf("\nsafe command: %s\n", QUERY_WITH_PLACEHOLDER);
    printf("safe values : sent on their own, never joined into the text\n");
    return EXIT_SUCCESS;
}
