#define _POSIX_C_SOURCE 200809L
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "check.h"

#define THREAD_COUNT 4
#define REPEATS 20000                   /* count each text many times */
#define SEPARATORS " ,.\n"

/* STRTOK_FUNCTION is strtok_r (safe) or, for the demonstration, the plain
 * strtok (it hides ONE static pointer that all threads share). */
static const char *const texts[THREAD_COUNT] = {
    "latte mocha tea espresso latte",
    "one two three four five six seven",
    "coffee, coffee, coffee. tea!",
    "a b c d e f g h i j",
};
static const int expected_words[THREAD_COUNT] = { 5, 7, 4, 10 };

typedef struct {
    const char *text;
    int words;                          /* words counted in all repeats */
} job_t;

static int count_words_once(char text[])
{
    int words = 0;
#ifdef USE_PLAIN_STRTOK
    for (const char *w = strtok(text, SEPARATORS); w != NULL;
         w = strtok(NULL, SEPARATORS)) {
        words++;
    }
#else
    char *save = NULL;                  /* strtok_r keeps its place HERE */

    for (const char *w = strtok_r(text, SEPARATORS, &save); w != NULL;
         w = strtok_r(NULL, SEPARATORS, &save)) {
        words++;
    }
#endif
    return words;
}

static void *count_words(void *const arg)
{
    job_t *const job = arg;
    char copy[128];                     /* strtok writes into the text */

    for (int i = 0; i < REPEATS; i++) {
        snprintf(copy, sizeof copy, "%s", job->text);
        job->words += count_words_once(copy);
    }
    return NULL;
}

int main(void)
{
    pthread_t threads[THREAD_COUNT];
    job_t jobs[THREAD_COUNT];
    int wrong = 0;

    for (int i = 0; i < THREAD_COUNT; i++) {
        jobs[i] = (job_t){ .text = texts[i], .words = 0 };
        check_pthread(pthread_create(&threads[i], NULL, count_words, &jobs[i]),
                      "create");
    }
    for (int i = 0; i < THREAD_COUNT; i++) {
        check_pthread(pthread_join(threads[i], NULL), "join");
        const int expected = expected_words[i] * REPEATS;

        printf("thread %d counted %6d words (expected %6d)%s\n", i, jobs[i].words,
               expected, jobs[i].words == expected ? "" : "   <-- UNEXPECTED");
        wrong += jobs[i].words != expected;
    }
    return wrong == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
