/*
 * ND 11: čia nukopijuok savo funkcijas iš nd/10-knygele/knygele.c ir
 * parašyk naujas – darbui su failu.
 * Homework 11: copy your functions from nd/10-knygele/knygele.c here and
 * write the new ones – for working with a file.
 *
 * Kiekviena funkcija pirmiausia patikrina prieš-sąlygą su assert.
 * Ištrink (void) eilutes, kai funkcija naudos savo parametrus.
 * Every function first checks its precondition with assert.
 * Delete the (void) lines once the function uses its parameters.
 */
#include "knygele.h"

#include <assert.h>
#include <stdio.h>

#include "input.h"

void ivesk(int p[], int kiek) {
    /* TODO */
    (void)p;
    (void)kiek;
}

void spausdink(const int p[], int kiek) {
    /* TODO */
    (void)p;
    (void)kiek;
}

double vidurkis(const int p[], int kiek) {
    /* TODO */
    (void)p;
    (void)kiek;
    return 0.0;
}

int didziausias(const int p[], int kiek) {
    /* TODO */
    (void)p;
    (void)kiek;
    return 0;
}

int maziausias(const int p[], int kiek) {
    /* TODO */
    (void)p;
    (void)kiek;
    return 0;
}

void rikiuok(int p[], int kiek) {
    /* TODO */
    (void)p;
    (void)kiek;
}

int rask(const int p[], int kiek, int reiksme) {
    /* TODO */
    (void)p;
    (void)kiek;
    (void)reiksme;
    return 0;
}

void pasiskirstymas(const int p[], int kiek) {
    /* TODO */
    (void)p;
    (void)kiek;
}

int ar_vardas(const char *vardas) {
    /* TODO */
    (void)vardas;
    return 0;
}

void inicialai(const char *vardas, char inic[], int dydis) {
    /* TODO */
    (void)vardas;
    (void)dydis;
    inic[0] = '\0';
}

void ivesk_studenta(Studentas *s) {
    /* TODO */
    (void)s;
}

double studento_vidurkis(const Studentas *s) {
    /* TODO */
    (void)s;
    return 0.0;
}

void spausdink_studenta(const Studentas *s) {
    /* TODO */
    (void)s;
}

int rask_studenta(const Studentas s[], int n, const char *vardas) {
    /* TODO */
    (void)s;
    (void)n;
    (void)vardas;
    return 0;
}

void rikiuok_pagal_varda(Studentas s[], int n) {
    /* TODO */
    (void)s;
    (void)n;
}

int geriausias(const Studentas s[], int n) {
    /* TODO */
    (void)s;
    (void)n;
    return 0;
}

const char *klaidos_tekstas(Klaida k) {
    /* TODO */
    (void)k;
    return "";
}

Klaida issaugok(const char *kelias, const Studentas s[], int n) {
    /* TODO */
    (void)kelias;
    (void)s;
    (void)n;
    return KN_NEIRASYTA;
}

Klaida ikelk(const char *kelias, Studentas s[], int max, int *n, int *nr) {
    /* TODO */
    (void)kelias;
    (void)s;
    (void)max;
    (void)n;
    (void)nr;
    return KN_NEATIDARYTA;
}
