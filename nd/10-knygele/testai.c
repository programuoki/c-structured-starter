/*
 * ND 10: funkcijų testai. Šito failo keisti nereikia. Jei testas nepavyksta,
 * assert parašo, kuri eilutė netiesa.
 * Homework 10: function tests. You don't need to change this file. When a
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
    assert(ar_vardas("R2D2") == 0);
    char inic[20];
    inicialai("Ona Petraitė", inic, (int)sizeof inic);
    assert(strcmp(inic, "O. P.") == 0);

    Studentas s[] = {
        {"Ona Petraitė", {8, 10, 7}, 3},
        {"Jonas Jonaitis", {6, 7}, 2},
        {"Agnė Kazlauskaitė", {9, 9}, 2},
        {"Bronius Bražinskas", {10, 8, 9, 10}, 4},
    };
    assert(artima(studento_vidurkis(&s[0]), 25.0 / 3));
    assert(artima(studento_vidurkis(&s[3]), 9.25));
    assert(rask_studenta(s, 4, "Jonas Jonaitis") == 1);
    assert(rask_studenta(s, 4, "Jonas") == -1);
    assert(rask_studenta(s, 0, "Ona Petraitė") == -1);
    assert(geriausias(s, 4) == 3);
    assert(geriausias(s, 1) == 0);

    rikiuok_pagal_varda(s, 4);
    assert(strcmp(s[0].vardas, "Agnė Kazlauskaitė") == 0);
    assert(strcmp(s[1].vardas, "Bronius Bražinskas") == 0);
    assert(strcmp(s[2].vardas, "Jonas Jonaitis") == 0);
    assert(strcmp(s[3].vardas, "Ona Petraitė") == 0);
    /* Pažymiai keliauja kartu su vardu. / The grades travel with the name. */
    assert(s[3].kiek == 3 && s[3].pazymiai[1] == 10);
    assert(s[2].kiek == 2 && s[2].pazymiai[0] == 6);
    assert(rask_studenta(s, 4, "Jonas Jonaitis") == 2);
    assert(geriausias(s, 4) == 1);

    /* Lygūs vidurkiai: pirmasis. / Equal averages: the first one. */
    Studentas lygus[] = {{"Rūta Rimkė", {9}, 1}, {"Ieva Ivanauskė", {9}, 1}};
    assert(geriausias(lygus, 2) == 0);

    printf("Visi funkcijų testai praėjo. / All function tests passed.\n");
    return 0;
}
