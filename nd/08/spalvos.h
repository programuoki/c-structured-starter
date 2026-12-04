/**
 * @file spalvos.h
 * @brief ND 8: spalva kaip vienas skaičius 0xRRGGBB ir bitų operacijos su ja.
 *        Šito failo keisti nereikia: funkcijas parašyk faile spalvos.c.
 *        Homework 8: a colour as one number 0xRRGGBB and bit operations on
 *        it. You don't need to change this file: write the functions in
 *        spalvos.c.
 */
#ifndef ND08_SPALVOS_H
#define ND08_SPALVOS_H

/** Didžiausia vienos dedamosios (R, G arba B) reikšmė. */
#define MAX_DEDAMOJI 255u

/** Didžiausia supakuotos spalvos reikšmė. */
#define MAX_SPALVA 0xFFFFFFu

/**
 * @brief Supakuoja tris dedamąsias į vieną skaičių 0xRRGGBB.
 * @param r raudona
 * @param g žalia
 * @param b mėlyna
 * @pre r, g ir b <= MAX_DEDAMOJI
 * @return (r << 16) | (g << 8) | b, pvz. 255, 128, 0 -> 0xFF8000.
 */
unsigned int supakuok(unsigned int r, unsigned int g, unsigned int b);

/**
 * @brief Išskaido spalvą į tris dedamąsias ir grąžina jas per rodykles.
 * @param spalva 0xRRGGBB
 * @param r čia įrašoma raudona
 * @param g čia įrašoma žalia
 * @param b čia įrašoma mėlyna
 * @pre spalva <= MAX_SPALVA, r, g ir b ne NULL
 */
void isskaidyk(unsigned int spalva, unsigned int *r, unsigned int *g, unsigned int *b);

/**
 * @brief Priešinga spalva: kiekvienas iš 24 bitų apverstas.
 * @param spalva 0xRRGGBB
 * @pre spalva <= MAX_SPALVA
 * @return pvz. 0xFF8000 -> 0x007FFF.
 */
unsigned int invertuok(unsigned int spalva);

/**
 * @brief Pilka tokio pat šviesumo spalva: visos trys dedamosios lygios
 *        (r + g + b) / 3 (sveikoji dalyba).
 * @param spalva 0xRRGGBB
 * @pre spalva <= MAX_SPALVA
 * @return pvz. 0xFF8000 -> 0x7F7F7F.
 */
unsigned int pilka(unsigned int spalva);

/**
 * @brief Sukeičia raudoną ir mėlyną dedamąsias toje pačioje vietoje.
 * @param spalva rodyklė į spalvą, kuri pakeičiama
 * @pre spalva != NULL, *spalva <= MAX_SPALVA
 */
void sukeisk_rb(unsigned int *spalva);

/**
 * @brief Kiek x bitų lygūs 1.
 * @param x bet koks skaičius
 * @return nuo 0 iki 32, pvz. 0xFF8000 -> 9.
 */
int bitu_skaicius(unsigned int x);

#endif
