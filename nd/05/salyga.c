/*
 * ND 5: prieš-sąlygos testas. Šito failo keisti nereikia.
 * dbd(-1, 5) pažeidžia prieš-sąlygą, todėl assert dbd viduje turi sustabdyti
 * programą. Jei ji pasiekia printf, assert'o nėra.
 * Homework 5: a precondition test. You don't need to change this file.
 * dbd(-1, 5) breaks the precondition, so the assert inside dbd must stop the
 * program. If it reaches the printf, the assert is missing.
 */
#include <stdio.h>

#include "funkcijos.h"

int main(void) {
    int d = dbd(-1, 5);
    printf("dbd(-1, 5) grąžino %d: assert nesustabdė. / returned %d: no assert stopped it.\n", d,
           d);
    return 0;
}
