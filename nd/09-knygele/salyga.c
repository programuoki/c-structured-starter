/*
 * ND 9: prieš-sąlygos testas. Šito failo keisti nereikia.
 * inicialai su dydis 0 pažeidžia prieš-sąlygą dydis >= 1 (nėra vietos net
 * \0), todėl assert inicialai viduje turi sustabdyti programą.
 * Homework 9: a precondition test. You don't need to change this file.
 * inicialai with dydis 0 breaks the precondition dydis >= 1 (no room even for
 * \0), so the assert inside inicialai must stop the program.
 */
#include <stdio.h>

#include "knygele.h"

int main(void) {
    char inic[4];
    inicialai("Ona Petraitė", inic, 0);
    printf("inicialai(..., 0): assert nesustabdė. / no assert stopped it.\n");
    return 0;
}
