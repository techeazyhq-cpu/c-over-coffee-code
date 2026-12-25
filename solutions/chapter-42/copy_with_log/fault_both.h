#ifndef FAULT_BOTH_H
#define FAULT_BOTH_H

/* The Nth call to the wrapped fopen / malloc fails. 0 means never. */
void fault_fopen_at(const unsigned long call_number);
void fault_malloc_at(const unsigned long call_number);

#endif /* FAULT_BOTH_H */
