/*
 * ND 7: prieš-sąlygos testas. Šito failo keisti nereikia.
 * vidurkis(p, 0) pažeidžia prieš-sąlygą (dalyba iš 0), todėl assert
 * vidurkis viduje turi sustabdyti programą.
 * Homework 7: a precondition test. You don't need to change this file.
 * vidurkis(p, 0) breaks the precondition (division by 0), so the assert
 * inside vidurkis must stop the program.
 */
#include <stdio.h>

#include "knygele.h"

int main(void) {
    int p[] = {8};
    double v = vidurkis(p, 0);
    printf("vidurkis(p, 0) = %.2f: assert nesustabdė. / no assert stopped it.\n", v);
    return 0;
}
