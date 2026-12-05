/*
 * Homework 7: function tests. You don't need to change this file. They call
 * your functions through gradebook.h, so they build only while the list of
 * functions is as given. When a test fails, assert prints which line was
 * false, e.g.:
 *   Assertion failed: highest(grades, 5) == 10, file .../unit_tests.c, line 21
 */
#include <assert.h>
#include <stdio.h>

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
    assert(find_grade(grades, 5, 10) == 1);
    assert(find_grade(grades, 5, 6) == -1);

    sort_grades(grades, 5);
    assert(grades[0] == 7 && grades[1] == 8 && grades[2] == 9 && grades[3] == 10 &&
           grades[4] == 10);

    int one[] = {4};
    assert(nearly_equal(average(one, 1), 4.0));
    assert(highest(one, 1) == 4);
    assert(lowest(one, 1) == 4);
    assert(find_grade(one, 1, 4) == 0);

    printf("All function tests passed.\n");
    return 0;
}
