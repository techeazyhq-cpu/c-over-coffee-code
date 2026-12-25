#ifndef FAULT_FOPEN_H
#define FAULT_FOPEN_H

/* Makes the next call to fopen fail with the given errno value. */
void fault_fopen_fail_next(const int error_number);

/* How many times the wrapped fopen has been called. */
unsigned long fault_fopen_calls(void);

#endif /* FAULT_FOPEN_H */
