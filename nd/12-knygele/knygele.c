/*
 * ND 12: čia nukopijuok savo funkcijas iš nd/11-knygele/knygele.c ir
 * parašyk naujas – grupei dinaminėje atmintyje.
 * Homework 12: copy your functions from nd/11-knygele/knygele.c here and
 * write the new ones – for a group in dynamic memory.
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

void grupe_pradek(Grupe *g) {
    /* TODO */
    (void)g;
}

int grupe_pridek(Grupe *g, const Studentas *s) {
    /* TODO */
    (void)g;
    (void)s;
    return 0;
}

void grupe_atlaisvink(Grupe *g) {
    /* TODO */
    (void)g;
}

int eilute_i_studenta(const char *eilute, Studentas *s) {
    /* TODO */
    (void)eilute;
    (void)s;
    return 0;
}

Klaida grupe_ikelk(const char *kelias, Grupe *g, int *nr) {
    /* TODO */
    (void)kelias;
    (void)g;
    (void)nr;
    return KN_NEATIDARYTA;
}

Klaida grupe_issaugok(const char *kelias, const Grupe *g) {
    /* TODO */
    (void)kelias;
    (void)g;
    return KN_NEIRASYTA;
}
