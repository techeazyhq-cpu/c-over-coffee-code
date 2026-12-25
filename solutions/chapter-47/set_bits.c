#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* Version 1: read-modify-write. Three steps: read, change, write back. */
static void set_bits(volatile uint32_t *const reg, const uint32_t mask)
{
    const uint32_t old_value = *reg;                /* 1. read   */
    *reg = old_value | mask;                        /* 2+3. change and write */
}

static void clear_bits(volatile uint32_t *const reg, const uint32_t mask)
{
    const uint32_t old_value = *reg;
    *reg = old_value & ~mask;
}

/* Version 2: a chip with a "set" register and a "clear" register. A write of
 * 1 to a bit in "set" turns that bit on, a write of 1 to "clear" turns it
 * off, and bits written as 0 are not touched. One write, no read. */
typedef struct {
    volatile uint32_t output;       /* the real pin levels (read only here) */
    volatile uint32_t set;          /* write 1: pin goes high */
    volatile uint32_t clear;        /* write 1: pin goes low  */
} gpio_t;

/* The "hardware": what the chip does when it sees a write. */
static void chip_apply(gpio_t *const gpio)
{
    gpio->output |= gpio->set;
    gpio->output &= ~gpio->clear;
    gpio->set = 0;
    gpio->clear = 0;
}

static void gpio_set_bits(gpio_t *const gpio, const uint32_t mask)
{
    gpio->set = mask;               /* one write: nothing to lose */
}

int main(void)
{
    volatile uint32_t reg = 0x01;

    set_bits(&reg, 0x30);
    clear_bits(&reg, 0x01);
    printf("read-modify-write: 0x%02X\n", (unsigned int)reg);

    gpio_t gpio = { 0x01, 0, 0 };

    gpio_set_bits(&gpio, 0x30);
    chip_apply(&gpio);
    gpio.clear = 0x01;
    chip_apply(&gpio);
    printf("set/clear regs   : 0x%02X\n", (unsigned int)gpio.output);
    return EXIT_SUCCESS;
}
