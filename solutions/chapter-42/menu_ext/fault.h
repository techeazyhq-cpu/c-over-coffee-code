#ifndef FAULT_H
#define FAULT_H

/* Makes the Nth call to malloc or realloc fail. 0 means never fail. */
void fault_fail_at(const unsigned long call_number);

/* Makes call number N and every later call to malloc or realloc fail. */
void fault_fail_from(const unsigned long call_number);

/* How many allocation calls have been made since fault_fail_at. */
unsigned long fault_calls_so_far(void);

#endif /* FAULT_H */
