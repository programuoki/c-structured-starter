/*
 * Homework 9: function tests. You don't need to change this file. When a
 * test fails, assert prints which line was false, e.g.:
 *   Assertion failed: strcmp(out, "O. P.") == 0, file .../unit_tests.c, line 37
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
    assert(highest(grades, 5) == 10);
    assert(lowest(grades, 5) == 7);
    assert(find_grade(grades, 5, 9) == 3);
    assert(find_grade(grades, 5, 6) == -1);
    sort_grades(grades, 5);
    assert(grades[0] == 7 && grades[1] == 8 && grades[2] == 9 && grades[3] == 10 &&
           grades[4] == 10);

    assert(is_name("Ona Petraite") == 1);
    assert(is_name("Žydrūnė") == 1);
    assert(is_name("") == 0);
    assert(is_name("   ") == 0);
    assert(is_name("R2D2") == 0);
    assert(is_name("Ona 2") == 0);

    char out[20];
    initials("Ona Petraite", out, (int)sizeof out);
    assert(strcmp(out, "O. P.") == 0);
    initials("Ona", out, (int)sizeof out);
    assert(strcmp(out, "O.") == 0);
    initials("  Jonas   Jonaitis ", out, (int)sizeof out);
    assert(strcmp(out, "J. J.") == 0);
    initials("Ana Marija Petraite-Jonaitiene", out, (int)sizeof out);
    assert(strcmp(out, "A. M. P.") == 0);
    initials("Žydrūnė Ąžuolaitė", out, (int)sizeof out);
    assert(strcmp(out, "Ž. Ą.") == 0);
    initials("", out, (int)sizeof out);
    assert(strcmp(out, "") == 0);

    /* Only the first initial fits: "O." + \0 = 3 bytes, " P." doesn't. */
    initials("Ona Petraite", out, 5);
    assert(strcmp(out, "O.") == 0);
    initials("Ona Petraite", out, 6);
    assert(strcmp(out, "O. P.") == 0);
    initials("Ona", out, 2);
    assert(strcmp(out, "") == 0);
    /* Ž is 2 bytes: "Ž." + \0 = 4. */
    initials("Žydrūnė", out, 3);
    assert(strcmp(out, "") == 0);
    initials("Žydrūnė", out, 4);
    assert(strcmp(out, "Ž.") == 0);

    printf("All function tests passed.\n");
    return 0;
}
