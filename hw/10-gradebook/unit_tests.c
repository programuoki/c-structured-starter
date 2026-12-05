/*
 * Homework 10: function tests. You don't need to change this file. When a
 * test fails, assert prints which line was false.
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "gradebook.h"

/* Whether two doubles are nearly equal. */
static int nearly_equal(double a, double b) {
    return a - b < 0.000001 && b - a < 0.000001;
}

int main(void) {
    int grades[] = {8, 10, 7, 9, 10};
    assert(nearly_equal(average(grades, 5), 8.8));
    assert(is_name("R2D2") == 0);
    char out[20];
    initials("Ona Petraite", out, (int)sizeof out);
    assert(strcmp(out, "O. P.") == 0);

    Student s[] = {
        {"Ona Petraite", {8, 10, 7}, 3},
        {"Jonas Jonaitis", {6, 7}, 2},
        {"Agne Kazlauskaite", {9, 9}, 2},
        {"Bronius Brazinskas", {10, 8, 9, 10}, 4},
    };
    assert(nearly_equal(student_average(&s[0]), 25.0 / 3));
    assert(nearly_equal(student_average(&s[3]), 9.25));
    assert(find_student(s, 4, "Jonas Jonaitis") == 1);
    assert(find_student(s, 4, "Jonas") == -1);
    assert(find_student(s, 0, "Ona Petraite") == -1);
    assert(best_student(s, 4) == 3);
    assert(best_student(s, 1) == 0);

    sort_by_name(s, 4);
    assert(strcmp(s[0].name, "Agne Kazlauskaite") == 0);
    assert(strcmp(s[1].name, "Bronius Brazinskas") == 0);
    assert(strcmp(s[2].name, "Jonas Jonaitis") == 0);
    assert(strcmp(s[3].name, "Ona Petraite") == 0);
    /* The grades travel with the name. */
    assert(s[3].count == 3 && s[3].grades[1] == 10);
    assert(s[2].count == 2 && s[2].grades[0] == 6);
    assert(find_student(s, 4, "Jonas Jonaitis") == 2);
    assert(best_student(s, 4) == 1);

    /* Equal averages: the first one. */
    Student equal[] = {{"Ruta Rimke", {9}, 1}, {"Ieva Ivanauske", {9}, 1}};
    assert(best_student(equal, 2) == 0);

    printf("All function tests passed.\n");
    return 0;
}
