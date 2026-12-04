/*
 * ND 8: prieš-sąlygos testas. Šito failo keisti nereikia.
 * supakuok(256, 0, 0) pažeidžia prieš-sąlygą, todėl assert supakuok viduje
 * turi sustabdyti programą.
 * Homework 8: a precondition test. You don't need to change this file.
 * supakuok(256, 0, 0) breaks the precondition, so the assert inside
 * supakuok must stop the program.
 */
#include <stdio.h>

#include "spalvos.h"

int main(void) {
    unsigned int s = supakuok(256, 0, 0);
    printf("supakuok(256, 0, 0) = %06X: assert nesustabdė. / no assert stopped it.\n", s);
    return 0;
}
