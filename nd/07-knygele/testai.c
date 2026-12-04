/*
 * ND 7: funkcijų testai. Šito failo keisti nereikia. Jie kviečia tavo
 * funkcijas per knygele.h, todėl kompiliuojasi tik tada, kai funkcijų
 * sąrašas toks, koks duotas. Jei testas nepavyksta, assert parašo, kuri
 * eilutė netiesa, pvz.:
 *   Assertion failed: didziausias(p, 5) == 10, file .../testai.c, line 22
 * Homework 7: function tests. You don't need to change this file. They call
 * your functions through knygele.h, so they build only while the list of
 * functions is as given. When a test fails, assert prints which line was
 * false.
 */
#include <assert.h>
#include <stdio.h>

#include "knygele.h"

/* Ar du double beveik lygūs. / Whether two doubles are nearly equal. */
static int artima(double a, double b) {
    return a - b < 0.000001 && b - a < 0.000001;
}

int main(void) {
    int p[] = {8, 10, 7, 9, 10};
    assert(artima(vidurkis(p, 5), 8.8));
    assert(didziausias(p, 5) == 10);
    assert(maziausias(p, 5) == 7);
    assert(rask(p, 5, 9) == 3);
    assert(rask(p, 5, 10) == 1);
    assert(rask(p, 5, 6) == -1);

    rikiuok(p, 5);
    assert(p[0] == 7 && p[1] == 8 && p[2] == 9 && p[3] == 10 && p[4] == 10);

    int vienas[] = {4};
    assert(artima(vidurkis(vienas, 1), 4.0));
    assert(didziausias(vienas, 1) == 4);
    assert(maziausias(vienas, 1) == 4);
    assert(rask(vienas, 1, 4) == 0);

    printf("Visi funkcijų testai praėjo. / All function tests passed.\n");
    return 0;
}
