#ifndef MONEY_H
#define MONEY_H

#include <stddef.h>

/* Writes "12.50" for 1250 cents into text, which holds size bytes. */
void money_format(char text[], const size_t size, const int cents);

#endif
