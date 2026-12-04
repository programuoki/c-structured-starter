/*
 * ND 10: prieš-sąlygos testas. Šito failo keisti nereikia.
 * geriausias(s, 0) pažeidžia prieš-sąlygą n >= 1 (nėra iš ko rinktis), todėl
 * assert geriausias viduje turi sustabdyti programą.
 * Homework 10: a precondition test. You don't need to change this file.
 * geriausias(s, 0) breaks the precondition n >= 1 (nothing to choose from),
 * so the assert inside geriausias must stop the program.
 */
#include <stdio.h>

#include "knygele.h"

int main(void) {
    Studentas s[1] = {{"Ona Petraitė", {8}, 1}};
    int i = geriausias(s, 0);
    printf("geriausias(s, 0) = %d: assert nesustabdė. / no assert stopped it.\n", i);
    return 0;
}
