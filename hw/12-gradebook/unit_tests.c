/*
 * Homework 12: function tests. You don't need to change this file. When a
 * test fails, assert prints which line was false. GitHub CI runs them with
 * AddressSanitizer: memory that isn't freed is an error too.
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "gradebook.h"

#define TEST_FILE "hw12_test.txt"

/* Whether two doubles are nearly equal. */
static int nearly_equal(double a, double b) {
    return a - b < 0.000001 && b - a < 0.000001;
}

/* Writes text to TEST_FILE. */
static void write_text(const char *text) {
    FILE *f = fopen(TEST_FILE, "w");
    assert(f != NULL);
    assert(fputs(text, f) != EOF);
    assert(fclose(f) == 0);
}

int main(void) {
    int grades[] = {8, 10, 7, 9, 10};
    assert(nearly_equal(average(grades, 5), 8.8));

    Group g;
    group_init(&g);
    assert(g.s == NULL && g.n == 0 && g.capacity == 0);

    /* 25 students - more than MAX_STUDENTS, in reverse order:
       "Student Y", "Student X", ..., "Student A". */
    for (int i = 0; i < 25; i++) {
        Student s;
        snprintf(s.name, sizeof s.name, "Student %c", 'Y' - i);
        s.count = 1;
        s.grades[0] = 1 + i % 10;
        assert(group_add(&g, &s) == 1);
        assert(g.n == i + 1 && g.capacity >= g.n);
    }
    assert(g.capacity == 32); /* 4, 8, 16, 32 */
    assert(strcmp(g.s[0].name, "Student Y") == 0);
    assert(strcmp(g.s[24].name, "Student A") == 0 && g.s[24].grades[0] == 5);

    /* The old functions without the MAX_STUDENTS limit. */
    sort_by_name(g.s, g.n);
    assert(strcmp(g.s[0].name, "Student A") == 0);
    assert(strcmp(g.s[17].name, "Student R") == 0);
    assert(find_student(g.s, g.n, "Student T") == 19);
    /* P and F have 10; after sorting F is first. */
    assert(best_student(g.s, g.n) == 5);

    /* Save and load 25. */
    assert(group_save(TEST_FILE, &g) == GB_OK);
    Group h;
    group_init(&h);
    int line_no = -1;
    assert(group_load(TEST_FILE, &h, &line_no) == GB_OK);
    assert(h.n == 25);
    assert(strcmp(h.s[24].name, "Student Y") == 0 && h.s[5].grades[0] == 10);
    group_free(&h);
    assert(h.s == NULL && h.n == 0 && h.capacity == 0);
    group_free(&g);
    assert(g.s == NULL && g.n == 0 && g.capacity == 0);

    /* One line. */
    Student s;
    assert(parse_student("Ona Petraite: 8 10 7\n", &s) == 1);
    assert(strcmp(s.name, "Ona Petraite") == 0 && s.count == 3 && s.grades[1] == 10);
    assert(parse_student("Ona Petraite: 9", &s) == 1 && s.count == 1);
    assert(parse_student("Ona Petraite: 8,5\n", &s) == 0);
    assert(parse_student("Ona Petraite 8\n", &s) == 0);
    assert(parse_student("Ona Petraite: 11\n", &s) == 0);
    assert(parse_student("\n", &s) == 0);

    /* Errors: no file; a bad line 2 - 1 stays in the group and must be freed. */
    remove("hw12_missing.txt");
    assert(group_load("hw12_missing.txt", &h, &line_no) == GB_CANNOT_OPEN && h.n == 0);
    write_text("Ona Petraite: 8\nJonas Jonaitis: 11\n");
    assert(group_load(TEST_FILE, &h, &line_no) == GB_BAD_FORMAT);
    assert(line_no == 2 && h.n == 1);
    group_free(&h);

    remove(TEST_FILE);
    printf("All function tests passed.\n");
    return 0;
}
