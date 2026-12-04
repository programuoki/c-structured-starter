/*
 * ND 12: funkcijų testai. Šito failo keisti nereikia. Jei testas nepavyksta,
 * assert parašo, kuri eilutė netiesa. GitHub CI juos leidžia su
 * AddressSanitizer: neatlaisvinta atmintis irgi yra klaida.
 * Homework 12: function tests. You don't need to change this file. When a
 * test fails, assert prints which line was false. GitHub CI runs them with
 * AddressSanitizer: memory that isn't freed is an error too.
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "knygele.h"

#define TESTO_FAILAS "nd12_testas.txt"

/* Ar du double beveik lygūs. / Whether two doubles are nearly equal. */
static int artima(double a, double b) {
    return a - b < 0.000001 && b - a < 0.000001;
}

/* Įrašo tekstą į TESTO_FAILAS. / Writes text to TESTO_FAILAS. */
static void rasyk(const char *tekstas) {
    FILE *f = fopen(TESTO_FAILAS, "w");
    assert(f != NULL);
    assert(fputs(tekstas, f) != EOF);
    assert(fclose(f) == 0);
}

int main(void) {
    int p[] = {8, 10, 7, 9, 10};
    assert(artima(vidurkis(p, 5), 8.8));

    Grupe g;
    grupe_pradek(&g);
    assert(g.s == NULL && g.n == 0 && g.talpa == 0);

    /* 25 studentai – daugiau nei MAX_STUDENTU, atvirkštine tvarka:
       „Studentas Y", „Studentas X", ..., „Studentas A".
       25 students – more than MAX_STUDENTU, in reverse order. */
    for (int i = 0; i < 25; i++) {
        Studentas s;
        snprintf(s.vardas, sizeof s.vardas, "Studentas %c", 'Y' - i);
        s.kiek = 1;
        s.pazymiai[0] = 1 + i % 10;
        assert(grupe_pridek(&g, &s) == 1);
        assert(g.n == i + 1 && g.talpa >= g.n);
    }
    assert(g.talpa == 32); /* 4, 8, 16, 32 */
    assert(strcmp(g.s[0].vardas, "Studentas Y") == 0);
    assert(strcmp(g.s[24].vardas, "Studentas A") == 0 && g.s[24].pazymiai[0] == 5);

    /* Senos funkcijos be MAX_STUDENTU ribos. / The old functions without the limit. */
    rikiuok_pagal_varda(g.s, g.n);
    assert(strcmp(g.s[0].vardas, "Studentas A") == 0);
    assert(strcmp(g.s[17].vardas, "Studentas R") == 0);
    assert(rask_studenta(g.s, g.n, "Studentas T") == 19);
    /* 10 turi P ir F; po rikiavimo pirmas F. / P and F have 10; after sorting F is first. */
    assert(geriausias(g.s, g.n) == 5);

    /* Įrašyti ir perskaityti 25. / Save and load 25. */
    assert(grupe_issaugok(TESTO_FAILAS, &g) == KN_GERAI);
    Grupe h;
    grupe_pradek(&h);
    int nr = -1;
    assert(grupe_ikelk(TESTO_FAILAS, &h, &nr) == KN_GERAI);
    assert(h.n == 25);
    assert(strcmp(h.s[24].vardas, "Studentas Y") == 0 && h.s[5].pazymiai[0] == 10);
    grupe_atlaisvink(&h);
    assert(h.s == NULL && h.n == 0 && h.talpa == 0);
    grupe_atlaisvink(&g);
    assert(g.s == NULL && g.n == 0 && g.talpa == 0);

    /* Viena eilutė. / One line. */
    Studentas s;
    assert(eilute_i_studenta("Ona Petraitė: 8 10 7\n", &s) == 1);
    assert(strcmp(s.vardas, "Ona Petraitė") == 0 && s.kiek == 3 && s.pazymiai[1] == 10);
    assert(eilute_i_studenta("Ona Petraitė: 9", &s) == 1 && s.kiek == 1);
    assert(eilute_i_studenta("Ona Petraitė: 8,5\n", &s) == 0);
    assert(eilute_i_studenta("Ona Petraitė 8\n", &s) == 0);
    assert(eilute_i_studenta("Ona Petraitė: 11\n", &s) == 0);
    assert(eilute_i_studenta("\n", &s) == 0);

    /* Klaidos: failo nėra; bloga 2 eilutė – grupėje lieka 1, ją reikia atlaisvinti.
       Errors: no file; a bad line 2 – 1 stays in the group and must be freed. */
    remove("nd12_nera.txt");
    assert(grupe_ikelk("nd12_nera.txt", &h, &nr) == KN_NEATIDARYTA && h.n == 0);
    rasyk("Ona Petraitė: 8\nJonas Jonaitis: 11\n");
    assert(grupe_ikelk(TESTO_FAILAS, &h, &nr) == KN_BLOGAS_FORMATAS);
    assert(nr == 2 && h.n == 1);
    grupe_atlaisvink(&h);

    remove(TESTO_FAILAS);
    printf("Visi funkcijų testai praėjo. / All function tests passed.\n");
    return 0;
}
