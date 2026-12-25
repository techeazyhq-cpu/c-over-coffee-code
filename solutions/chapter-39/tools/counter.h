#ifndef COUNTER_H
#define COUNTER_H

/* Returns 1 the first time, then 2, 3, ... (one count for the program). */
int counter_next(void);

/* Starts again from 0. */
void counter_reset(void);

#endif
