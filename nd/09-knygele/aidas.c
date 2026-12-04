/*
 * ND 9: aido testas. Šito failo keisti nereikia. Testas paleidžia programą su
 * KURSAS_ECHO=1: tavo read_line ir read_int turi parodyti, ką perskaitė.
 * Homework 9: the echo test. You don't need to change this file. The test
 * runs the program with KURSAS_ECHO=1: your read_line and read_int must show
 * what they read.
 */
#include <stdio.h>

#include "input.h"

int main(void) {
    char text[50];
    read_line("Eilutė: ", text, (int)sizeof text);
    printf("Gauta: %s\n", text);
    int x = read_int("Skaičius: ");
    printf("Gauta: %d\n", x);
    return 0;
}
