/*
 * ND 10: čia įkelk savo input.c iš nd/09-knygele. Kol jo nėra, kiekviena
 * funkcija sustabdo programą su paaiškinimu.
 * Homework 10: put your input.c from nd/09-knygele here. Until then every
 * function stops the program with an explanation.
 *
 * TODO: savas input.c. / TODO: your own input.c.
 */
#include "input.h"

#include <stdio.h>
#include <stdlib.h>

static void neperkelta(void) {
    fputs("input.c: įkelk savo input.c iš nd/09-knygele.\n"
          "input.c: put your input.c from nd/09-knygele here.\n",
          stderr);
    exit(EXIT_FAILURE);
}

int read_int(const char *prompt) {
    (void)prompt;
    neperkelta();
    return 0;
}

double read_double(const char *prompt) {
    (void)prompt;
    neperkelta();
    return 0.0;
}

void read_line(const char *prompt, char text[], int size) {
    (void)prompt;
    (void)text;
    (void)size;
    neperkelta();
}
