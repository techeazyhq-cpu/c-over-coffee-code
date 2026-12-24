#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LIMIT 10000000UL
#define WORD_BITS 32UL
#define FIRST_PRIME 2UL

typedef struct {
    uint32_t *words;
    size_t bit_count;
} bitset_t;

static size_t words_needed(const size_t bit_count)
{
    return (bit_count + WORD_BITS - 1) / WORD_BITS;
}

static bool bitset_create(bitset_t *const set, const size_t bit_count)
{
    set->words = calloc(words_needed(bit_count), sizeof *set->words);
    set->bit_count = bit_count;
    return set->words != NULL;
}

static void bitset_destroy(bitset_t *const set)
{
    free(set->words);
    set->words = NULL;
    set->bit_count = 0;
}

/* index / 32 picks the word, index % 32 picks the bit inside that word. */
static bool bitset_get(const bitset_t *const set, const size_t index)
{
    assert(index < set->bit_count);
    return ((set->words[index / WORD_BITS] >> (index % WORD_BITS)) & 1U) != 0;
}

static void bitset_set(bitset_t *const set, const size_t index)
{
    assert(index < set->bit_count);
    set->words[index / WORD_BITS] |= UINT32_C(1) << (index % WORD_BITS);
}

static size_t count_primes_with_bitset(void)
{
    bitset_t composite;
    size_t prime_count = 0;

    if (!bitset_create(&composite, LIMIT)) {
        return 0;
    }
    for (size_t number = FIRST_PRIME; number < LIMIT; number++) {
        if (bitset_get(&composite, number)) {
            continue;
        }
        prime_count++;
        for (size_t multiple = number * number; multiple < LIMIT;
             multiple += number) {
            bitset_set(&composite, multiple);
        }
    }
    bitset_destroy(&composite);
    return prime_count;
}

static size_t count_primes_with_bools(void)
{
    bool *const composite = calloc(LIMIT, sizeof *composite);
    size_t prime_count = 0;

    if (composite == NULL) {
        return 0;
    }
    for (size_t number = FIRST_PRIME; number < LIMIT; number++) {
        if (composite[number]) {
            continue;
        }
        prime_count++;
        for (size_t multiple = number * number; multiple < LIMIT;
             multiple += number) {
            composite[multiple] = true;
        }
    }
    free(composite);
    return prime_count;
}

static void run(const char name[], size_t (*const counter)(void),
                const size_t bytes)
{
    const clock_t start = clock();
    const size_t prime_count = counter();
    const double seconds = (double)(clock() - start) / CLOCKS_PER_SEC;

    printf("%-12s %8zu bytes   %zu primes below %lu   %.3f seconds\n", name,
           bytes, prime_count, LIMIT, seconds);
}

int main(void)
{
    run("bool array", count_primes_with_bools, LIMIT * sizeof(bool));
    run("bit set", count_primes_with_bitset,
        words_needed(LIMIT) * sizeof(uint32_t));
    return 0;
}
