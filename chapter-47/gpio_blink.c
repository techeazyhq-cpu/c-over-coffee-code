#include <stdint.h>

#define GPIO_BASE       0x40020000UL
#define LED_PIN         5U
#define LED_MASK        (UINT32_C(1) << LED_PIN)
#define BUTTON_MASK     (UINT32_C(1) << 13)
#define DELAY_ROUNDS    400000U

typedef struct {
    volatile uint32_t direction;   /* offset 0x00: 1 = output pin          */
    volatile uint32_t input;       /* offset 0x04: reads the pins          */
    volatile uint32_t set;         /* offset 0x08: write 1 = pin goes high */
    volatile uint32_t clear;       /* offset 0x0C: write 1 = pin goes low  */
} gpio_regs_t;

#define GPIO ((gpio_regs_t *)GPIO_BASE)

static void delay(void)
{
    for (volatile uint32_t round = 0; round < DELAY_ROUNDS; round++) {
        /* burn time */
    }
}

static void delay_without_volatile(void)
{
    for (uint32_t round = 0; round < DELAY_ROUNDS; round++) {
        /* burn time */
    }
}

void blink_forever(void)
{
    GPIO->direction = LED_MASK;
    for (;;) {
        GPIO->set = LED_MASK;
        delay();
        GPIO->clear = LED_MASK;
        delay();
    }
}

void wait_for_button(void)
{
    while ((GPIO->input & BUTTON_MASK) != 0) {
        /* the button pulls the pin low when pressed */
    }
}

void useless_pause(void)
{
    delay_without_volatile();
}
