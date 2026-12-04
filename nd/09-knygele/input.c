/*
 * ND 9: savo input.h įgyvendinimas su fgets, strtol ir strtod
 * (9 temos ivedimas.c – geras pradžios taškas).
 * Homework 9: your own input.h implementation with fgets, strtol and strtod
 * (topic 9's ivedimas.c is a good starting point).
 *
 * Reikalavimai / Requirements:
 * - kiekviena funkcija pirma patikrina prieš-sąlygą su assert;
 *   every function first checks its precondition with assert;
 * - užklausa parodoma iškart (fflush), net jei nesibaigia \n;
 *   the prompt shows at once (fflush), even when it doesn't end with \n;
 * - kai KURSAS_ECHO=1, kiekviena perskaityta eilutė parodoma išvestyje,
 *   kaip konsolėje (to reikia testams);
 *   when KURSAS_ECHO=1, every line read is shown in the output, as the
 *   console shows it (the tests need this);
 * - kai įvestis baigiasi, į stderr parašoma „Įvestis baigėsi." ir
 *   programa baigiasi su exit(EXIT_FAILURE).
 *   when the input ends, write "Įvestis baigėsi." to stderr and end the
 *   program with exit(EXIT_FAILURE).
 *
 * Ištrink (void) eilutes, kai funkcija naudos savo parametrus.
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
