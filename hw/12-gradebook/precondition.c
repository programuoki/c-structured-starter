/*
 * Homework 12: a precondition test. You don't need to change this file.
 * group_add(NULL, &s) breaks the precondition g != NULL, so the assert
 * inside group_add must stop the program.
 */
#include <stdio.h>

#include "gradebook.h"

int main(void) {
    Student s = {"Ona Petraite", {8}, 1};
    int r = group_add(NULL, &s);
    printf("group_add(NULL, &s) = %d: no assert stopped it.\n", r);
    return 0;
}
