/*
 * Homework 9: your own input.h implementation with fgets, strtol and strtod
 * (topic 9's safe_input.c is a good starting point).
 *
 * Requirements:
 * - every function first checks its precondition with assert;
 * - the prompt shows at once (fflush), even when it doesn't end with \n;
 * - when INPUT_ECHO=1, every line read is shown in the output, as the
 *   console shows it (the tests need this);
 * - when the input ends, write "The input ended." to stderr and end the
 *   program with exit(EXIT_FAILURE).
 *
 * Delete the (void) lines once the function uses its parameters.
 */
#include "input.h"

int read_int(const char *prompt) {
    /* TODO */
    (void)prompt;
    return 0;
}

double read_double(const char *prompt) {
    /* TODO */
    (void)prompt;
    return 0.0;
}

void read_line(const char *prompt, char text[], int size) {
    /* TODO */
    (void)prompt;
    (void)size;
    text[0] = '\0';
}
