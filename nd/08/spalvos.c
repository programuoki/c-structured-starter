/*
 * ND 8: čia parašyk šešias funkcijas iš spalvos.h.
 * Homework 8: write the six functions from spalvos.h here.
 *
 * Kiekviena funkcija pirmiausia patikrina prieš-sąlygą su assert.
 * Ištrink (void) eilutes, kai funkcija naudos savo parametrus.
 * Every function first checks its precondition with assert.
 * Delete the (void) lines once the function uses its parameters.
 */
#include "spalvos.h"

#include <assert.h>
#include <stddef.h>

unsigned int supakuok(unsigned int r, unsigned int g, unsigned int b) {
    /* TODO */
    (void)r;
    (void)g;
    (void)b;
    return 0;
}

void isskaidyk(unsigned int spalva, unsigned int *r, unsigned int *g, unsigned int *b) {
    /* TODO */
    (void)spalva;
    (void)r;
    (void)g;
    (void)b;
}

unsigned int invertuok(unsigned int spalva) {
    /* TODO */
    (void)spalva;
    return 0;
}

unsigned int pilka(unsigned int spalva) {
    /* TODO: naudok isskaidyk ir supakuok. / TODO: use isskaidyk and supakuok. */
    (void)spalva;
    return 0;
}

void sukeisk_rb(unsigned int *spalva) {
    /* TODO */
    (void)spalva;
}

int bitu_skaicius(unsigned int x) {
    /* TODO: ciklas su & 1u ir postūmiu. / TODO: a loop with & 1u and a shift. */
    (void)x;
    return 0;
}
