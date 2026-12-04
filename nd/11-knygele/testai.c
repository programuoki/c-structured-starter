/*
 * ND 11: funkcijų testai. Šito failo keisti nereikia. Jei testas nepavyksta,
 * assert parašo, kuri eilutė netiesa. Testai kuria failus nd11_*.txt
 * aplanke, iš kurio paleisti, ir juos ištrina.
 * Homework 11: function tests. You don't need to change this file. When a
 * test fails, assert prints which line was false. The tests create files
 * nd11_*.txt in the folder they run in and delete them.
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "knygele.h"

#define TESTO_FAILAS "nd11_testas.txt"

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

/* ikelk iš failo su duotu tekstu. / ikelk from a file with the given text. */
static Klaida ikelk_teksta(const char *tekstas, int max, int *n, int *nr) {
    static Studentas s[MAX_STUDENTU];
    rasyk(tekstas);
    return ikelk(TESTO_FAILAS, s, max, n, nr);
}

int main(void) {
    int p[] = {8, 10, 7, 9, 10};
    assert(artima(vidurkis(p, 5), 8.8));
    Studentas a[] = {{"Ona Petraitė", {8, 10, 7}, 3}, {"Jonas Jonaitis", {6, 7}, 2}};
    assert(rask_studenta(a, 2, "Jonas Jonaitis") == 1);

    assert(strcmp(klaidos_tekstas(KN_GERAI), "gerai") == 0);
    assert(strcmp(klaidos_tekstas(KN_NEATIDARYTA), "failo nepavyko atidaryti") == 0);
    assert(strcmp(klaidos_tekstas(KN_BLOGAS_FORMATAS), "blogas eilutės formatas") == 0);
    assert(strcmp(klaidos_tekstas(KN_PER_DAUG), "per daug studentų") == 0);
    assert(strcmp(klaidos_tekstas(KN_NEIRASYTA), "nepavyko įrašyti") == 0);

    /* Įrašyti ir perskaityti. / Save and load. */
    assert(issaugok(TESTO_FAILAS, a, 2) == KN_GERAI);
    FILE *f = fopen(TESTO_FAILAS, "r");
    assert(f != NULL);
    char eil[100];
    assert(fgets(eil, sizeof eil, f) != NULL && strcmp(eil, "Ona Petraitė: 8 10 7\n") == 0);
    assert(fgets(eil, sizeof eil, f) != NULL && strcmp(eil, "Jonas Jonaitis: 6 7\n") == 0);
    assert(fgets(eil, sizeof eil, f) == NULL);
    fclose(f);

    Studentas b[MAX_STUDENTU];
    int n = -1;
    int nr = -1;
    assert(ikelk(TESTO_FAILAS, b, MAX_STUDENTU, &n, &nr) == KN_GERAI);
    assert(n == 2);
    assert(strcmp(b[0].vardas, "Ona Petraitė") == 0 && b[0].kiek == 3 && b[0].pazymiai[2] == 7);
    assert(strcmp(b[1].vardas, "Jonas Jonaitis") == 0 && b[1].kiek == 2 && b[1].pazymiai[0] == 6);

    /* Tuščia knygelė – tuščias failas. / An empty gradebook is an empty file. */
    assert(issaugok(TESTO_FAILAS, a, 0) == KN_GERAI);
    assert(ikelk(TESTO_FAILAS, b, MAX_STUDENTU, &n, &nr) == KN_GERAI && n == 0);

    /* Paskutinė eilutė be \n. / The last line without \n. */
    assert(ikelk_teksta("Ona Petraitė: 8 10", MAX_STUDENTU, &n, &nr) == KN_GERAI && n == 1);

    /* Failo nėra; aplanko nėra. / No such file; no such folder. */
    remove("nd11_nera.txt");
    assert(ikelk("nd11_nera.txt", b, MAX_STUDENTU, &n, &nr) == KN_NEATIDARYTA);
    assert(issaugok("nd11_nera_tokio_aplanko/x.txt", a, 2) == KN_NEATIDARYTA);

    /* Blogas formatas: kuri eilutė ir kiek perskaityta iki jos.
       Bad format: which line, and how many were read before it. */
    const char *gera = "Ona Petraitė: 8 10 7\n";
    char tekstas[200];
    const char *blogos[] = {
        "Jonas Jonaitis 6 7\n",   /* nėra ':' / no ':' */
        "Jonas Jonaitis: 6 11\n", /* pažymys > 10 / a grade > 10 */
        "Jonas Jonaitis: 0 7\n",  /* pažymys < 1 / a grade < 1 */
        "Jonas Jonaitis: 8,5\n",  /* kablelis / a comma */
        "Jonas Jonaitis: 7 x\n",  /* ne skaičius / not a number */
        "Jonas Jonaitis:\n",      /* nėra pažymių / no grades */
        ": 8 9\n",                /* nėra vardo / no name */
        "R2D2: 8\n",              /* ar_vardas == 0 */
        "\n",                     /* tuščia eilutė / an empty line */
        /* vardas ilgesnis už MAX_VARDO / a name longer than MAX_VARDO */
        "Jonas Jonaitis Jonaitis Jonaitis Jonaitis: 8\n",
    };
    for (size_t i = 0; i < sizeof blogos / sizeof blogos[0]; i++) {
        snprintf(tekstas, sizeof tekstas, "%s%s", gera, blogos[i]);
        n = -1;
        nr = -1;
        assert(ikelk_teksta(tekstas, MAX_STUDENTU, &n, &nr) == KN_BLOGAS_FORMATAS);
        assert(nr == 2 && n == 1);
    }

    /* Per daug studentų. / Too many students. */
    assert(ikelk_teksta("Ona Petraitė: 8\nJonas Jonaitis: 7\nAgnė Kazlauskaitė: 9\n", 2, &n, &nr) ==
           KN_PER_DAUG);
    assert(nr == 3 && n == 2);

    remove(TESTO_FAILAS);
    printf("Visi funkcijų testai praėjo. / All function tests passed.\n");
    return 0;
}
