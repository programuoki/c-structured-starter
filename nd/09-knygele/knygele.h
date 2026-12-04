/*
 * ND 9: pažymių knygelės modulis. Pirmą dalį pakeisk savo knygele.h iš
 * nd/07-knygele (su Doxygen komentarais), o naujas dalis palik, kaip yra.
 * Funkcijų sąrašo nekeisk: jas kviečia testai.c.
 * Homework 9: the gradebook module. Replace the first part with your
 * knygele.h from nd/07-knygele (with Doxygen comments) and leave the new
 * parts as they are. Don't change the list of functions: testai.c calls them.
 *
 * TODO: Doxygen komentarai iš nd/07. / TODO: the Doxygen comments from nd/07.
 */
#ifndef KNYGELE_H
#define KNYGELE_H

#define MAX_PAZYMIU 30

/* Įveda kiek pažymių, kiekvieną nuo 1 iki 10, ir klausia iš naujo, kai
   pažymys netinkamas. Prieš: 1 <= kiek <= MAX_PAZYMIU. */
void ivesk(int p[], int kiek);

/* Išveda pažymius vienoje eilutėje, atskirtus tarpu.
   Prieš: 0 <= kiek <= MAX_PAZYMIU. */
void spausdink(const int p[], int kiek);

/* Aritmetinis vidurkis. Prieš: 1 <= kiek <= MAX_PAZYMIU. */
double vidurkis(const int p[], int kiek);

/* Didžiausia reikšmė. Prieš: 1 <= kiek <= MAX_PAZYMIU. */
int didziausias(const int p[], int kiek);

/* Mažiausia reikšmė. Prieš: 1 <= kiek <= MAX_PAZYMIU. */
int maziausias(const int p[], int kiek);

/* Surikiuoja didėjančiai, išrinkimo būdu.
   Prieš: 0 <= kiek <= MAX_PAZYMIU. */
void rikiuok(int p[], int kiek);

/* Tiesinė paieška: pirmos reikšmės indeksas arba -1.
   Prieš: 0 <= kiek <= MAX_PAZYMIU. */
int rask(const int p[], int kiek, int reiksme);

/* Išveda, kiek kartų pasitaikė kiekvienas pažymys (tik esantys).
   Prieš: 0 <= kiek <= MAX_PAZYMIU, visi p[i] nuo 1 iki 10. */
void pasiskirstymas(const int p[], int kiek);

/* ── Nauja 9 temoje / New in topic 9 ── */

/** Vardo ir pavardės masyvo dydis (su \0). */
#define MAX_VARDO 40

/**
 * @brief Ar tekstas tinka vardui ir pavardei.
 *
 * Tinka, kai jame yra bent vienas ne tarpo simbolis ir nėra nė vieno
 * skaitmens (isdigit).
 *
 * @param vardas tikrinamas tekstas
 * @return 1 – tinka, 0 – netinka
 * @pre vardas != NULL
 */
int ar_vardas(const char *vardas);

/**
 * @brief Inicialai: kiekvieno žodžio pirma raidė su tašku, atskirti tarpu.
 *
 * „Ona Petraitė" → „O. P.". Žodžius skiria vienas ar keli tarpai.
 * Raidė UTF-8 gali užimti kelis baitus (Ž, Ą): kopijuok pirmą baitą ir
 * visus po jo einančius tęsinio baitus, t. y. tuos, kurių
 * (b & 0xC0u) == 0x80u („Žydrūnė Ąžuolaitė" → „Ž. Ą.").
 * Inicialas (su tarpu prieš jį) pridedamas tik tada, kai telpa visas kartu
 * su \0; nuo pirmo netelpančio toliau nebededama.
 *
 * @param vardas vardas ir pavardė
 * @param inic čia įrašomi inicialai; visada baigiasi \0
 * @param dydis masyvo inic dydis
 * @pre vardas != NULL, inic != NULL, dydis >= 1
 */
void inicialai(const char *vardas, char inic[], int dydis);

#endif
