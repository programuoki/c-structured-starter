/*
 * Homework 5: a precondition test. You don't need to change this file.
 * gcd(-1, 5) breaks the precondition, so the assert inside gcd must stop the
 * program. If it reaches the printf, the assert is missing.
 */
#include <stdio.h>

#include "numbers.h"

int main(void) {
    int d = gcd(-1, 5);
    printf("gcd(-1, 5) returned %d: no assert stopped it.\n", d);
    return 0;
}
