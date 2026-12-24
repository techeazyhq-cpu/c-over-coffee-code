#include <stdint.h>
#include <stdio.h>

/* A status register of the espresso machine: one bit per fact. */
union machine_status {
    uint32_t raw;
    struct {
        unsigned int heater_on : 1;
        unsigned int water_low : 1;
        unsigned int beans_low : 1;
        unsigned int brewing : 1;
        unsigned int error_code : 4;
    } bits;
};

static void print_status(const union machine_status status)
{
    printf("raw = 0x%02X  heater_on = %u  water_low = %u  beans_low = %u  "
           "brewing = %u  error_code = %u\n",
           status.raw, status.bits.heater_on, status.bits.water_low,
           status.bits.beans_low, status.bits.brewing, status.bits.error_code);
}

int main(void)
{
    union machine_status status = {.raw = 0};

    print_status(status);

    status.bits.heater_on = 1;
    print_status(status);

    status.bits.brewing = 1;
    status.bits.water_low = 1;
    print_status(status);

    status.raw = 0x91; /* heater on, and error code 9 */
    print_status(status);
    return 0;
}
