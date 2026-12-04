/*
 * ND 12: pažymių knygelės modulis. Pirmą dalį pakeisk savo knygele.h iš
 * nd/11-knygele, o naują dalį palik, kaip yra. Funkcijų sąrašo nekeisk:
 * jas kviečia testai.c.
 * Homework 12: the gradebook module. Replace the first part with your
 * knygele.h from nd/11-knygele and leave the new part as it is. Don't
 * change the list of functions: testai.c calls them.
 *
 * TODO: pirma dalis iš nd/11. / TODO: the first part from nd/11.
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

/* ── Nauja 12 temoje / New in topic 12 ── */

/**
 * Studentų grupė be MAX_STUDENTU ribos: masyvas dinaminėje atmintyje.
 * Nuo šios temos rask_studenta, rikiuok_pagal_varda ir geriausias dirba su
 * bet kokiu n: jų prieš-sąlygoje nebelieka n <= MAX_STUDENTU.
 */
typedef struct {
    Studentas *s; /**< studentai arba NULL, kol grupė tuščia */
    int n;        /**< kiek studentų */
    int talpa;    /**< kiek telpa į s, kol reikės realloc */
} Grupe;

/**
 * @brief Tuščia grupė be atminties: s = NULL, n = 0, talpa = 0.
 * @param g grupė
 * @pre g != NULL
 */
void grupe_pradek(Grupe *g);

/**
 * @brief Prideda studento kopiją gale. Kai vietos nėra, talpą didina su
 *        realloc: 4, 8, 16, ...
 * @param g grupė
 * @param s studentas
 * @return 1 – pridėta, 0 – trūksta atminties (grupė nepakeista)
 * @pre g != NULL, s != NULL
 */
int grupe_pridek(Grupe *g, const Studentas *s);

/**
 * @brief Atlaisvina grupės atmintį; grupė vėl tuščia (kaip po grupe_pradek).
 * @param g grupė
 * @pre g != NULL
 */
void grupe_atlaisvink(Grupe *g);

/**
 * @brief Viena failo eilutė „Ona Petraitė: 8 10 7" į *s – tos pačios
 *        taisyklės, kaip ikelk. '\n' gale leidžiamas.
 * @param eilute eilutė
 * @param s studentas, į kurį rašoma
 * @return 1 – gera eilutė, 0 – blogas formatas
 * @pre eilute != NULL, s != NULL
 */
int eilute_i_studenta(const char *eilute, Studentas *s);

/**
 * @brief Perskaito visus failo studentus į tuščią grupę, be MAX_STUDENTU ribos.
 *
 * Klaidos atveju g lieka su tuo, kas perskaityta iki klaidos: atlaisvink ją.
 *
 * @param kelias failo kelias
 * @param g tuščia grupė
 * @param nr klaidos atveju – eilutės, kurioje sustota, numeris (nuo 1)
 * @return KN_GERAI, KN_NEATIDARYTA, KN_BLOGAS_FORMATAS arba KN_PER_DAUG
 *         (trūksta atminties)
 * @pre kelias, g, nr != NULL, g->n == 0
 */
Klaida grupe_ikelk(const char *kelias, Grupe *g, int *nr);

/**
 * @brief Įrašo visą grupę į failą tuo pačiu formatu, kaip issaugok.
 * @param kelias failo kelias
 * @param g grupė
 * @return KN_GERAI, KN_NEATIDARYTA arba KN_NEIRASYTA
 * @pre kelias != NULL, g != NULL
 */
Klaida grupe_issaugok(const char *kelias, const Grupe *g);

#endif
