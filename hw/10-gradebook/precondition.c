/*
 * Homework 10: a precondition test. You don't need to change this file.
 * best_student(s, 0) breaks the precondition n >= 1 (nothing to choose
 * from), so the assert inside best_student must stop the program.
 */
#include <stdio.h>

#include "gradebook.h"

int main(void) {
    Student s[1] = {{"Ona Petraite", {8}, 1}};
    int i = best_student(s, 0);
    printf("best_student(s, 0) = %d: no assert stopped it.\n", i);
    return 0;
}
