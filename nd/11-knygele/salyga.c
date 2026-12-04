/*
 * ND 11: prieš-sąlygos testas. Šito failo keisti nereikia.
 * issaugok("x.txt", s, -1) pažeidžia prieš-sąlygą n >= 0, todėl assert
 * issaugok viduje turi sustabdyti programą.
 * Homework 11: a precondition test. You don't need to change this file.
 * issaugok("x.txt", s, -1) breaks the precondition n >= 0, so the assert
 * inside issaugok must stop the program.
 */
#include <stdio.h>

#include "knygele.h"

int main(void) {
    Studentas s[1] = {{"Ona Petraitė", {8}, 1}};
    Klaida k = issaugok("nd11_salyga.txt", s, -1);
    printf("issaugok(..., -1) = %d: assert nesustabdė. / no assert stopped it.\n", (int)k);
    return 0;
}
