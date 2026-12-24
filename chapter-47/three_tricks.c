#include <stdint.h>

/* Plain pointers: the compiler may keep a copy in a register. */
int read_twice(const int *const mailbox)
{
    const int first = *mailbox;
    const int second = *mailbox;
    return first + second;
}

void ring_bell(uint32_t *const bell)
{
    *bell = 1;
    *bell = 0;
}

/* The same code, with volatile in the pointer's type. */
int read_twice_v(const volatile int *const mailbox)
{
    const int first = *mailbox;
    const int second = *mailbox;
    return first + second;
}

void ring_bell_v(volatile uint32_t *const bell)
{
    *bell = 1;
    *bell = 0;
}
