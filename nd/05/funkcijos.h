/*
 * ND 5: funkcijų sąrašas ir jų kontraktai. Šito failo keisti nereikia:
 * funkcijas parašyk faile funkcijos.c. Kaip veikia .h failai, sužinosi
 * 7 temoje.
 * Homework 5: the list of functions and their contracts. You don't need to
 * change this file: write the functions in funkcijos.c. Topic 7 explains
 * how .h files work.
 */
#ifndef ND05_FUNKCIJOS_H
#define ND05_FUNKCIJOS_H

/* Didžiausias bendras daliklis, rekursiškai (Euklido algoritmas).
   Prieš: a >= 0, b >= 0 ir ne abu lygūs 0.
   Po: didžiausias skaičius, iš kurio dalijasi ir a, ir b.
   The greatest common divisor, recursively (Euclid's algorithm).
   Before: a >= 0, b >= 0 and not both 0.
   After: the largest number that divides both a and b. */
int dbd(int a, int b);

/* Skaitmenų suma, rekursiškai. Prieš: n >= 0. Po: pvz. 472 -> 13.
   The sum of the digits, recursively. Before: n >= 0. After: e.g. 472 -> 13. */
int skaitmenu_suma(int n);

/* Ar n pirminis. Prieš: n >= 0. Po: 1, jei pirminis, kitaip 0 (0 ir 1 – ne).
   Whether n is prime. Before: n >= 0. After: 1 if prime, else 0 (0 and 1 are not). */
int ar_pirminis(int n);

#endif
