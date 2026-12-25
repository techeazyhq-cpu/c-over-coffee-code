#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bit_ops.h"

#define SIEVE_LIMIT 1000UL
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

/* The new function: turn every bit off. */
static void bitset_clear(bitset_t *const set)
{
    memset(set->words, 0, words_needed(set->bit_count) * sizeof *set->words);
}

/* The new function: how many bits are on. Unused bits of the last word are
   always 0 (calloc, and bitset_set refuses indexes past bit_count). */
static size_t bitset_count(const bitset_t *const set)
{
    size_t total = 0;

    for (size_t word = 0; word < words_needed(set->bit_count); word++) {
        total += count_bits(set->words[word]);
    }
    return total;
}

int main(void)
{
    bitset_t composite;

    if (!bitset_create(&composite, SIEVE_LIMIT)) {
        return EXIT_FAILURE;
    }
    for (size_t number = FIRST_PRIME; number < SIEVE_LIMIT; number++) {
        if (!bitset_get(&composite, number)) {
            for (size_t multiple = number * number; multiple < SIEVE_LIMIT;
                 multiple += number) {
                bitset_set(&composite, multiple);
            }
        }
    }
    const size_t composites = bitset_count(&composite);
    const size_t primes = SIEVE_LIMIT - FIRST_PRIME - composites;

    printf("below %lu: %zu composite numbers, %zu primes\n", SIEVE_LIMIT,
           composites, primes);
    assert(primes == 168);              /* the known answer */
    bitset_clear(&composite);
    assert(bitset_count(&composite) == 0);
    puts("bitset_clear works: no bit is on");
    bitset_destroy(&composite);
    return EXIT_SUCCESS;
}
