/*
 * ND 12: prieš-sąlygos testas. Šito failo keisti nereikia.
 * grupe_pridek(NULL, &s) pažeidžia prieš-sąlygą g != NULL, todėl assert
 * grupe_pridek viduje turi sustabdyti programą.
 * Homework 12: a precondition test. You don't need to change this file.
 * grupe_pridek(NULL, &s) breaks the precondition g != NULL, so the assert
 * inside grupe_pridek must stop the program.
 */
#include <stdio.h>

#include "knygele.h"

int main(void) {
    Studentas s = {"Ona Petraitė", {8}, 1};
    int r = grupe_pridek(NULL, &s);
    printf("grupe_pridek(NULL, &s) = %d: assert nesustabdė. / no assert stopped it.\n", r);
    return 0;
}
