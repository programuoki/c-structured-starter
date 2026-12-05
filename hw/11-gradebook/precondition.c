/*
 * Homework 11: a precondition test. You don't need to change this file.
 * save_students("x.txt", s, -1) breaks the precondition n >= 0, so the
 * assert inside save_students must stop the program.
 */
#include <stdio.h>

#include "gradebook.h"

int main(void) {
    Student s[1] = {{"Ona Petraite", {8}, 1}};
    Error e = save_students("hw11_precondition.txt", s, -1);
    printf("save_students(..., -1) = %d: no assert stopped it.\n", (int)e);
    return 0;
}
