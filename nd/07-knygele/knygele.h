/*
 * ND 7: pažymių knygelės modulis. Funkcijų sąrašo nekeisk: jas kviečia
 * testai.c. Pakeisk komentarus į Doxygen, kaip laikas.h 7 temoje: failo
 * pradžioje žymės file ir brief, o kiekvienai funkcijai brief, param,
 * return (jei grąžina) ir pre.
 * Homework 7: the gradebook module. Don't change the list of functions:
 * testai.c calls them. Turn the comments into Doxygen, like laikas.h in
 * topic 7: the file and brief tags at the top, and for every function
 * brief, param, return (if it returns something) and pre.
 *
 * TODO: Doxygen komentarai. / TODO: Doxygen comments.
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

#endif
