/*
 * Homework 9: the input test. You don't need to change this file. The input
 * (tests/bad_input.in.txt) has unfit lines: your functions must refuse them
 * and ask again.
 */
#include <stdio.h>

#include "input.h"

int main(void) {
    int a = read_int("Whole number: ");
    printf("a = %d\n", a);
    int b = read_int("Whole number: ");
    printf("b = %d\n", b);
    double x = read_double("Real number: ");
    printf("x = %.2f\n", x);
    char short_line[8];
    read_line("Short line: ", short_line, (int)sizeof short_line);
    printf("short_line = \"%s\"\n", short_line);
    char empty_line[8];
    read_line("May be empty: ", empty_line, (int)sizeof empty_line);
    printf("empty_line = \"%s\"\n", empty_line);
    return 0;
}
