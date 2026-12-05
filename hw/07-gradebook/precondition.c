/*
 * Homework 7: a precondition test. You don't need to change this file.
 * average(grades, 0) breaks the precondition (division by 0), so the
 * assert inside average must stop the program.
 */
#include <stdio.h>

#include "gradebook.h"

int main(void) {
    int grades[] = {8};
    double a = average(grades, 0);
    printf("average(grades, 0) = %.2f: no assert stopped it.\n", a);
    return 0;
}
