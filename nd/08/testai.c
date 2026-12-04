/*
 * ND 8: funkcijų testai. Šito failo keisti nereikia. Jei testas nepavyksta,
 * assert parašo, kuri eilutė netiesa.
 * Homework 8: function tests. You don't need to change this file. When a
 * test fails, assert prints which line was false.
 */
#include <assert.h>
#include <stdio.h>

#include "spalvos.h"

int main(void) {
    assert(supakuok(255, 128, 0) == 0xFF8000u);
    assert(supakuok(1, 2, 3) == 0x010203u);
    assert(supakuok(0, 0, 0) == 0u);

    unsigned int r = 999;
    unsigned int g = 999;
    unsigned int b = 999;
    isskaidyk(0x123456u, &r, &g, &b);
    assert(r == 0x12u && g == 0x34u && b == 0x56u);
    isskaidyk(0xFF8000u, &r, &g, &b);
    assert(r == 255u && g == 128u && b == 0u);

    assert(invertuok(0xFF8000u) == 0x007FFFu);
    assert(invertuok(0u) == 0xFFFFFFu);

    assert(pilka(0xFF8000u) == 0x7F7F7Fu);
    assert(pilka(0x123456u) == 0x343434u);

    unsigned int s = 0x123456u;
    sukeisk_rb(&s);
    assert(s == 0x563412u);
    sukeisk_rb(&s);
    assert(s == 0x123456u);

    assert(bitu_skaicius(0u) == 0);
    assert(bitu_skaicius(0xFFu) == 8);
    assert(bitu_skaicius(0xFF8000u) == 9);
    assert(bitu_skaicius(0xFFFFFFFFu) == 32);

    printf("Visi funkcijų testai praėjo. / All function tests passed.\n");
    return 0;
}
