/*
 * ND 11: pažymių knygelės modulis. Pirmą dalį pakeisk savo knygele.h iš
 * nd/10-knygele, o naują dalį palik, kaip yra. Funkcijų sąrašo nekeisk:
 * jas kviečia testai.c.
 * Homework 11: the gradebook module. Replace the first part with your
 * knygele.h from nd/10-knygele and leave the new part as it is. Don't
 * change the list of functions: testai.c calls them.
 *
 * TODO: pirma dalis iš nd/10. / TODO: the first part from nd/10.
 */
#ifndef KNYGELE_H
#define KNYGELE_H

#define MAX_PAZYMIU 30
#define MAX_VARDO 40

void ivesk(int p[], int kiek);
void spausdink(const int p[], int kiek);
double vidurkis(const int p[], int kiek);
int didziausias(const int p[], int kiek);
int maziausias(const int p[], int kiek);
void rikiuok(int p[], int kiek);
int rask(const int p[], int kiek, int reiksme);
void pasiskirstymas(const int p[], int kiek);
int ar_vardas(const char *vardas);
void inicialai(const char *vardas, char inic[], int dydis);

/* ── Nauja 10 temoje / New in topic 10 ── */

/** Kiek daugiausia studentų telpa į knygelę. */
#define MAX_STUDENTU 10

/** Vienas studentas: vardas ir jo pažymiai. */
typedef struct {
    char vardas[MAX_VARDO];    /**< vardas ir pavardė */
    int pazymiai[MAX_PAZYMIU]; /**< pažymiai nuo 1 iki 10 */
    int kiek;                  /**< kiek pažymių, nuo 1 iki MAX_PAZYMIU */
} Studentas;

/**
 * @brief Įveda studentą: vardą (kol ar_vardas grąžins 1), pažymių skaičių
 *        (nuo 1 iki MAX_PAZYMIU) ir pažymius.
 *
 * Klausia tais pačiais žodžiais, kaip 9 temos main: „Vardas ir pavardė: ",
 * „Kiek pažymių? " ir ivesk.
 *
 * @param s studentas, į kurį rašoma
 * @pre s != NULL
 */
void ivesk_studenta(Studentas *s);

/**
 * @brief Studento pažymių vidurkis.
 * @param s studentas
 * @return vidurkis(s->pazymiai, s->kiek)
 * @pre s != NULL, 1 <= s->kiek <= MAX_PAZYMIU
 */
double studento_vidurkis(const Studentas *s);

/**
 * @brief Išveda studentą vienoje eilutėje:
 *        „Ona Petraitė (O. P.), vidurkis 8.33: 8 10 7".
 * @param s studentas
 * @pre s != NULL, 1 <= s->kiek <= MAX_PAZYMIU
 */
void spausdink_studenta(const Studentas *s);

/**
 * @brief Ieško studento pagal tikslų vardą (strcmp).
 * @param s studentų masyvas
 * @param n kiek jų yra
 * @param vardas ieškomas vardas ir pavardė
 * @return pirmo rasto indeksas arba -1
 * @pre s != NULL, vardas != NULL, 0 <= n <= MAX_STUDENTU
 */
int rask_studenta(const Studentas s[], int n, const char *vardas);

/**
 * @brief Surikiuoja studentus pagal vardą, kaip strcmp, išrinkimo būdu.
 * @param s studentų masyvas
 * @param n kiek jų yra
 * @pre s != NULL, 0 <= n <= MAX_STUDENTU
 */
void rikiuok_pagal_varda(Studentas s[], int n);

/**
 * @brief Studentas su didžiausiu vidurkiu.
 * @param s studentų masyvas
 * @param n kiek jų yra
 * @return jo indeksas; kai keli lygūs, pirmojo
 * @pre s != NULL, 1 <= n <= MAX_STUDENTU
 */
int geriausias(const Studentas s[], int n);

/* ── Nauja 11 temoje / New in topic 11 ── */

/** Failas, kuriame laikoma knygelė (programos aplanke). */
#define KNYGELES_FAILAS "knygele.txt"

/** Kuo baigėsi darbas su failu. */
typedef enum {
    KN_GERAI = 0,       /**< pavyko */
    KN_NEATIDARYTA,     /**< failo nepavyko atidaryti */
    KN_BLOGAS_FORMATAS, /**< eilutė ne „Vardas Pavardė: 8 10 7" */
    KN_PER_DAUG,        /**< faile daugiau studentų, nei telpa */
    KN_NEIRASYTA        /**< rašant įvyko klaida */
} Klaida;

/**
 * @brief Klaidos kodo aprašas žmogui.
 * @param k klaidos kodas
 * @return „gerai", „failo nepavyko atidaryti", „blogas eilutės formatas",
 *         „per daug studentų" arba „nepavyko įrašyti"
 */
const char *klaidos_tekstas(Klaida k);

/**
 * @brief Įrašo studentus į failą, po vieną eilutėje: „Ona Petraitė: 8 10 7".
 *
 * Failas perrašomas iš naujo. Tikrina fprintf ir fclose rezultatus.
 *
 * @param kelias failo kelias
 * @param s studentų masyvas
 * @param n kiek jų yra
 * @return KN_GERAI, KN_NEATIDARYTA arba KN_NEIRASYTA
 * @pre kelias != NULL, s != NULL, 0 <= n <= MAX_STUDENTU
 */
Klaida issaugok(const char *kelias, const Studentas s[], int n);

/**
 * @brief Perskaito studentus iš failo, kurį įrašė issaugok.
 *
 * Kiekviena eilutė: vardas (iki pirmo ':', ar_vardas grąžina 1, telpa į
 * MAX_VARDO), tada nuo 1 iki MAX_PAZYMIU pažymių nuo 1 iki 10, atskirtų
 * tarpais. Bet kuri kita eilutė (ir tuščia, ir „8,5") – KN_BLOGAS_FORMATAS.
 * Tuščias failas – KN_GERAI ir *n = 0.
 *
 * @param kelias failo kelias
 * @param s masyvas, į kurį rašoma
 * @param max kiek daugiausia studentų telpa į s
 * @param n čia įrašoma, kiek studentų perskaityta (klaidos atveju – iki jos)
 * @param nr klaidos atveju – eilutės, kurioje sustota, numeris (nuo 1)
 * @return KN_GERAI, KN_NEATIDARYTA, KN_BLOGAS_FORMATAS arba KN_PER_DAUG
 * @pre kelias, s, n, nr != NULL, 1 <= max <= MAX_STUDENTU
 */
Klaida ikelk(const char *kelias, Studentas s[], int max, int *n, int *nr);

#endif
