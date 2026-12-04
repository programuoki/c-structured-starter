/*
 * ND 9: funkcijų testai. Šito failo keisti nereikia. Jei testas nepavyksta,
 * assert parašo, kuri eilutė netiesa, pvz.:
 *   Assertion failed: strcmp(inic, "O. P.") == 0, file .../testai.c, line 38
 * Homework 9: function tests. You don't need to change this file. When a
 * test fails, assert prints which line was false.
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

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
    assert(rask(p, 5, 6) == -1);
    rikiuok(p, 5);
    assert(p[0] == 7 && p[1] == 8 && p[2] == 9 && p[3] == 10 && p[4] == 10);

    assert(ar_vardas("Ona Petraitė") == 1);
    assert(ar_vardas("Žydrūnė") == 1);
    assert(ar_vardas("") == 0);
    assert(ar_vardas("   ") == 0);
    assert(ar_vardas("R2D2") == 0);
    assert(ar_vardas("Ona 2") == 0);

    char inic[20];
    inicialai("Ona Petraitė", inic, (int)sizeof inic);
    assert(strcmp(inic, "O. P.") == 0);
    inicialai("Ona", inic, (int)sizeof inic);
    assert(strcmp(inic, "O.") == 0);
    inicialai("  Jonas   Jonaitis ", inic, (int)sizeof inic);
    assert(strcmp(inic, "J. J.") == 0);
    inicialai("Ana Marija Petraitė-Jonaitienė", inic, (int)sizeof inic);
    assert(strcmp(inic, "A. M. P.") == 0);
    inicialai("Žydrūnė Ąžuolaitė", inic, (int)sizeof inic);
    assert(strcmp(inic, "Ž. Ą.") == 0);
    inicialai("", inic, (int)sizeof inic);
    assert(strcmp(inic, "") == 0);

    /* Telpa tik pirmas inicialas: "O." + \0 = 3 baitai, " P." netelpa.
       Only the first initial fits: "O." + \0 = 3 bytes, " P." doesn't. */
    inicialai("Ona Petraitė", inic, 5);
    assert(strcmp(inic, "O.") == 0);
    inicialai("Ona Petraitė", inic, 6);
    assert(strcmp(inic, "O. P.") == 0);
    inicialai("Ona", inic, 2);
    assert(strcmp(inic, "") == 0);
    /* Ž – 2 baitai: "Ž." + \0 = 4. / Ž is 2 bytes: "Ž." + \0 = 4. */
    inicialai("Žydrūnė", inic, 3);
    assert(strcmp(inic, "") == 0);
    inicialai("Žydrūnė", inic, 4);
    assert(strcmp(inic, "Ž.") == 0);

    printf("Visi funkcijų testai praėjo. / All function tests passed.\n");
    return 0;
}
