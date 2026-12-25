#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FLAG_BOLD (1U << 0)
#define FLAG_ITALIC (1U << 1)
#define FLAG_UNDERLINE (1U << 2)

#define DAY_BITS 5
#define MONTH_BITS 4
#define YEAR_BITS 7
#define DAY_MASK ((1U << DAY_BITS) - 1U)
#define MONTH_MASK ((1U << MONTH_BITS) - 1U)
#define YEAR_MASK ((1U << YEAR_BITS) - 1U)
#define MONTH_SHIFT DAY_BITS
#define YEAR_SHIFT (DAY_BITS + MONTH_BITS)
#define BASE_YEAR 2000U
#define BYTE_BITS 8
#define SEAT_COUNT 32
#define TABLE_COUNT 40
#define LINE_SIZE 32

/* ---- flags: masks and shifts, then bit fields ---- */

static uint8_t pack_flags(const bool bold, const bool italic, const bool underline)
{
    return (uint8_t)((bold ? FLAG_BOLD : 0U) | (italic ? FLAG_ITALIC : 0U)
                     | (underline ? FLAG_UNDERLINE : 0U));
}

static bool has_flag(const uint8_t flags, const unsigned int flag)
{
    return (flags & flag) != 0;
}

struct text_style {
    unsigned int bold : 1;
    unsigned int italic : 1;
    unsigned int underline : 1;
};

/* ---- packed time ---- */

struct packed_time {
    unsigned int hour : 5;   /* 0 to 31 */
    unsigned int minute : 6; /* 0 to 63 */
    unsigned int second : 6; /* 0 to 63 */
};

static void print_time(const struct packed_time time)
{
    printf("%02u:%02u:%02u\n", time.hour, time.minute, time.second);
}

/* ---- packed date, with checking ---- */

struct plain_date {
    int year;
    int month;
    int day;
};

struct packed_date_bits {
    unsigned int day : DAY_BITS;
    unsigned int month : MONTH_BITS;
    unsigned int year_since_2000 : YEAR_BITS;
};

static bool set_day(struct packed_date_bits *const date, const unsigned int day)
{
    if (day < 1 || day > 31) {
        return false;
    }
    date->day = day;
    return true;
}

/* Returns false (and stores nothing) if a value does not fit its field. */
static bool pack_date_checked(const unsigned int day, const unsigned int month,
                              const unsigned int year_since_2000,
                              uint16_t *const packed)
{
    if (day > DAY_MASK || month > MONTH_MASK || year_since_2000 > YEAR_MASK) {
        return false;
    }
    *packed = (uint16_t)(day | (month << MONTH_SHIFT)
                         | (year_since_2000 << YEAR_SHIFT));
    return true;
}

static struct plain_date unpack_date(const uint16_t packed)
{
    const struct plain_date date = {
        .day = (int)(packed & DAY_MASK),
        .month = (int)((packed >> MONTH_SHIFT) & MONTH_MASK),
        .year = (int)(BASE_YEAR + ((packed >> YEAR_SHIFT) & YEAR_MASK)),
    };

    return date;
}

/* A fixed byte order for files: high byte first. */
static void date_to_bytes(const uint16_t packed, uint8_t buffer[const])
{
    buffer[0] = (uint8_t)(packed >> BYTE_BITS);
    buffer[1] = (uint8_t)packed;
}

static uint16_t date_from_bytes(const uint8_t buffer[const])
{
    return (uint16_t)(((unsigned int)buffer[0] << BYTE_BITS) | buffer[1]);
}

static bool is_leap_year(const int year)
{
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

static int days_in_month(const int year, const int month)
{
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    return month == 2 && is_leap_year(year) ? 29 : days[month - 1];
}

/* ---- rgb565 ---- */

typedef union {
    uint16_t raw;
    struct {
        unsigned int blue : 5;
        unsigned int green : 6;
        unsigned int red : 5;
    } parts;
} rgb565_t;

static rgb565_t make_rgb565(const uint8_t red, const uint8_t green,
                            const uint8_t blue)
{
    rgb565_t colour = {.raw = 0};

    colour.parts.red = (unsigned int)red >> 3;
    colour.parts.green = (unsigned int)green >> 2;
    colour.parts.blue = (unsigned int)blue >> 3;
    return colour;
}

/* ---- thermostat register ---- */

typedef union {
    uint8_t raw;
    struct {
        unsigned int power : 1;
        unsigned int heating : 1;
        unsigned int cooling : 1;
        unsigned int target_temperature : 5;
    } bits;
} thermostat_t;

static void print_thermostat(const thermostat_t status)
{
    printf("raw 0x%02X: power %u, heating %u, cooling %u, target %u\n",
           status.raw, status.bits.power, status.bits.heating,
           status.bits.cooling, status.bits.target_temperature);
}

/* ---- bits ---- */

static unsigned int count_set_bits(const uint32_t value)
{
    unsigned int count = 0;

    for (uint32_t rest = value; rest != 0; rest >>= 1) {
        count += rest & 1U;
    }
    return count;
}

static void show_switches(const unsigned int value)
{
    for (int bit = BYTE_BITS - 1; bit >= 0; bit--) {
        printf("%s", ((value >> bit) & 1U) ? "[X]" : "[ ]");
    }
    printf("\n");
}

typedef struct {
    unsigned int is_open : 1;
    unsigned int is_full : 1;
    unsigned int table_number : 6;
} table_state_t;

/* ---- seat map ---- */

static void book_seat(uint32_t *const seats, const unsigned int seat)
{
    *seats |= UINT32_C(1) << seat;
}

static void free_seat(uint32_t *const seats, const unsigned int seat)
{
    *seats &= ~(UINT32_C(1) << seat);
}

static bool is_booked(const uint32_t seats, const unsigned int seat)
{
    return ((seats >> seat) & 1U) != 0;
}

static unsigned int count_booked(const uint32_t seats)
{
    return count_set_bits(seats);
}

int main(void)
{
    const uint8_t flags = pack_flags(true, false, true);
    const struct text_style style = {.bold = 1, .underline = 1};

    printf("flags 0x%02X: bold %d, italic %d, underline %d; bit-field style: %u %u %u\n",
           flags, has_flag(flags, FLAG_BOLD), has_flag(flags, FLAG_ITALIC),
           has_flag(flags, FLAG_UNDERLINE), style.bold, style.italic,
           style.underline);

    const struct packed_time noon = {.hour = 13, .minute = 45, .second = 9};

    printf("packed_time uses 5 + 6 + 6 = 17 bits, sizeof = %zu: ", sizeof noon);
    print_time(noon);

    struct packed_date_bits date_bits = {.day = 1, .month = 1, .year_since_2000 = 0};

    const bool ok_31 = set_day(&date_bits, 31);
    const bool ok_40 = set_day(&date_bits, 40);
    const bool ok_0 = set_day(&date_bits, 0);

    printf("set_day(31) %d, set_day(40) %d, set_day(0) %d; day is now %u\n",
           ok_31, ok_40, ok_0, date_bits.day);

    uint16_t packed = 0;

    const bool fits = pack_date_checked(21, 12, 26, &packed);
    const bool too_big = pack_date_checked(32, 12, 26, &packed);

    printf("pack_date_checked(21, 12, 26) %d, (32, 12, 26) %d\n", fits, too_big);

    unsigned long checked_days = 0;
    unsigned long mismatches = 0;

    for (int year = 2000; year <= 2099; year++) {
        for (int month = 1; month <= 12; month++) {
            for (int day = 1; day <= days_in_month(year, month); day++) {
                uint8_t bytes[2];
                uint16_t value = 0;

                if (!pack_date_checked((unsigned)day, (unsigned)month,
                                       (unsigned)(year - (int)BASE_YEAR), &value)) {
                    mismatches++;
                    continue;
                }
                date_to_bytes(value, bytes);

                const struct plain_date back = unpack_date(date_from_bytes(bytes));

                checked_days++;
                if (back.year != year || back.month != month || back.day != day) {
                    mismatches++;
                }
            }
        }
    }
    printf("round trip over %lu days, mismatches: %lu\n", checked_days, mismatches);

    const rgb565_t colour = make_rgb565(200, 160, 100);

    printf("rgb565 of (200,160,100): 0x%04X (red %u, green %u, blue %u)\n",
           colour.raw, colour.parts.red, colour.parts.green, colour.parts.blue);

    thermostat_t thermostat = {.raw = 0};

    thermostat.bits.power = 1;
    thermostat.bits.heating = 1;
    thermostat.bits.target_temperature = 22;
    print_thermostat(thermostat);

    printf("count_set_bits: 0 -> %u, 255 -> %u, 0xF0F0F0F0 -> %u (builtin %d)\n",
           count_set_bits(0), count_set_bits(255), count_set_bits(0xF0F0F0F0U),
           __builtin_popcount(0xF0F0F0F0U));

    table_state_t tables[TABLE_COUNT] = {{0}};

    tables[7] = (table_state_t){.is_open = 1, .is_full = 0, .table_number = 7};
    printf("table_state_t is %zu bytes (a bit field needs a whole unsigned int), array of %d is %zu bytes\n",
           sizeof(table_state_t), TABLE_COUNT, sizeof tables);

    uint32_t seats = 0;

    book_seat(&seats, 0);
    book_seat(&seats, 5);
    book_seat(&seats, 31);
    free_seat(&seats, 5);
    printf("seats 0x%08X: seat 0 %d, seat 5 %d, seat 31 %d, booked %u of %d\n",
           seats, is_booked(seats, 0), is_booked(seats, 5), is_booked(seats, 31),
           count_booked(seats), SEAT_COUNT);

    char line[LINE_SIZE];

    printf("hex byte? ");
    if (fgets(line, sizeof line, stdin) != NULL) {
        char *end = NULL;
        const long value = strtol(line, &end, 16);

        if (end == line || value < 0 || value > 0xFF) {
            printf("not a byte\n");
        } else {
            show_switches((unsigned int)value);
        }
    }
    return 0;
}
