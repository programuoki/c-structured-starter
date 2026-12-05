/*
 * Homework 9: a precondition test. You don't need to change this file.
 * initials with size 0 breaks the precondition size >= 1 (no room even for
 * \0), so the assert inside initials must stop the program.
 */
#include <stdio.h>

#include "gradebook.h"

int main(void) {
    char out[4];
    initials("Ona Petraite", out, 0);
    printf("initials(..., 0): no assert stopped it.\n");
    return 0;
}
