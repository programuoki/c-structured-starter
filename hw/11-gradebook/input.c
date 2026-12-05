/*
 * Homework 11: put your input.c from hw/10-gradebook here. Until then every
 * function stops the program with an explanation.
 *
 * TODO: your own input.c.
 */
#include "input.h"

#include <stdio.h>
#include <stdlib.h>

static void not_moved(void) {
    fputs("input.c: put your input.c from hw/10-gradebook here.\n", stderr);
    exit(EXIT_FAILURE);
}

int read_int(const char *prompt) {
    (void)prompt;
    not_moved();
    return 0;
}

double read_double(const char *prompt) {
    (void)prompt;
    not_moved();
    return 0.0;
}

void read_line(const char *prompt, char text[], int size) {
    (void)prompt;
    (void)text;
    (void)size;
    not_moved();
}
