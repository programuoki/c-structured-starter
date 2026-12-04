/*
 * ND 9: įvesties testas. Šito failo keisti nereikia. Įvestis (tests/ivestis.in.txt)
 * turi netinkamų eilučių: jas tavo funkcijos turi atmesti ir klausti iš naujo.
 * Homework 9: the input test. You don't need to change this file. The input
 * (tests/ivestis.in.txt) has unfit lines: your functions must refuse them and
 * ask again.
 */
#include <stdio.h>

#include "input.h"

int main(void) {
    int a = read_int("Sveikasis: ");
    printf("a = %d\n", a);
    int b = read_int("Sveikasis: ");
    printf("b = %d\n", b);
    double x = read_double("Realusis: ");
    printf("x = %.2f\n", x);
    char trumpa[8];
    read_line("Trumpa eilutė: ", trumpa, (int)sizeof trumpa);
    printf("trumpa = \"%s\"\n", trumpa);
    char tuscia[8];
    read_line("Gali būti tuščia: ", tuscia, (int)sizeof tuscia);
    printf("tuscia = \"%s\"\n", tuscia);
    return 0;
}
