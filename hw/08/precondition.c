/*
 * Homework 8: a precondition test. You don't need to change this file.
 * pack(256, 0, 0) breaks the precondition, so the assert inside pack must
 * stop the program.
 */
#include <stdio.h>

#include "colors.h"

int main(void) {
    unsigned int c = pack(256, 0, 0);
    printf("pack(256, 0, 0) = %06X: no assert stopped it.\n", c);
    return 0;
}
