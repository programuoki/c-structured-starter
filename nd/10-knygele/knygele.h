/*
 * ND 10: pažymių knygelės modulis. Pirmą dalį pakeisk savo knygele.h iš
 * nd/09-knygele (su Doxygen), o naują dalį palik, kaip yra. Funkcijų sąrašo
 * nekeisk: jas kviečia testai.c.
 * Homework 10: the gradebook module. Replace the first part with your
 * knygele.h from nd/09-knygele (with Doxygen) and leave the new part as it
 * is. Don't change the list of functions: testai.c calls them.
 *
 * TODO: pirma dalis iš nd/09. / TODO: the first part from nd/09.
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

#endif
