/*
 * ND 5: funkcijų testai. Šito failo keisti nereikia. Jei testas nepavyksta,
 * assert parašo, kuri eilutė netiesa, pvz.:
 *   Assertion failed: dbd(84, 36) == 12, file .../testai.c, line 14
 * Homework 5: function tests. You don't need to change this file. When a
 * test fails, assert prints which line was false.
 */
#include <assert.h>
#include <stdio.h>

#include "funkcijos.h"

int main(void) {
    assert(dbd(84, 36) == 12);
    assert(dbd(36, 84) == 12);
    assert(dbd(17, 5) == 1);
    assert(dbd(7, 0) == 7);
    assert(dbd(0, 5) == 5);

    assert(skaitmenu_suma(0) == 0);
    assert(skaitmenu_suma(7) == 7);
    assert(skaitmenu_suma(472) == 13);
    assert(skaitmenu_suma(2147483647) == 46);

    assert(!ar_pirminis(0));
    assert(!ar_pirminis(1));
    assert(ar_pirminis(2));
    assert(ar_pirminis(97));
    assert(!ar_pirminis(91));

    printf("Visi funkcijų testai praėjo. / All function tests passed.\n");
    return 0;
}
