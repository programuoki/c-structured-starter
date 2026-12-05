/*
 * Homework 11: function tests. You don't need to change this file. When a
 * test fails, assert prints which line was false. The tests create files
 * hw11_*.txt in the folder they run in and delete them.
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "gradebook.h"

#define TEST_FILE "hw11_test.txt"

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

/* load_students from a file with the given text. */
static Error load_text(const char *text, int max, int *n, int *line_no) {
    static Student s[MAX_STUDENTS];
    write_text(text);
    return load_students(TEST_FILE, s, max, n, line_no);
}

int main(void) {
    int grades[] = {8, 10, 7, 9, 10};
    assert(nearly_equal(average(grades, 5), 8.8));
    Student a[] = {{"Ona Petraite", {8, 10, 7}, 3}, {"Jonas Jonaitis", {6, 7}, 2}};
    assert(find_student(a, 2, "Jonas Jonaitis") == 1);

    assert(strcmp(error_text(GB_OK), "ok") == 0);
    assert(strcmp(error_text(GB_CANNOT_OPEN), "cannot open the file") == 0);
    assert(strcmp(error_text(GB_BAD_FORMAT), "bad line format") == 0);
    assert(strcmp(error_text(GB_TOO_MANY), "too many students") == 0);
    assert(strcmp(error_text(GB_WRITE_FAILED), "write failed") == 0);

    /* Save and load. */
    assert(save_students(TEST_FILE, a, 2) == GB_OK);
    FILE *f = fopen(TEST_FILE, "r");
    assert(f != NULL);
    char line[100];
    assert(fgets(line, sizeof line, f) != NULL && strcmp(line, "Ona Petraite: 8 10 7\n") == 0);
    assert(fgets(line, sizeof line, f) != NULL && strcmp(line, "Jonas Jonaitis: 6 7\n") == 0);
    assert(fgets(line, sizeof line, f) == NULL);
    fclose(f);

    Student b[MAX_STUDENTS];
    int n = -1;
    int line_no = -1;
    assert(load_students(TEST_FILE, b, MAX_STUDENTS, &n, &line_no) == GB_OK);
    assert(n == 2);
    assert(strcmp(b[0].name, "Ona Petraite") == 0 && b[0].count == 3 && b[0].grades[2] == 7);
    assert(strcmp(b[1].name, "Jonas Jonaitis") == 0 && b[1].count == 2 && b[1].grades[0] == 6);

    /* An empty gradebook is an empty file. */
    assert(save_students(TEST_FILE, a, 0) == GB_OK);
    assert(load_students(TEST_FILE, b, MAX_STUDENTS, &n, &line_no) == GB_OK && n == 0);

    /* The last line without \n. */
    assert(load_text("Ona Petraite: 8 10", MAX_STUDENTS, &n, &line_no) == GB_OK && n == 1);

    /* No such file; no such folder. */
    remove("hw11_missing.txt");
    assert(load_students("hw11_missing.txt", b, MAX_STUDENTS, &n, &line_no) == GB_CANNOT_OPEN);
    assert(save_students("hw11_no_such_folder/x.txt", a, 2) == GB_CANNOT_OPEN);

    /* Bad format: which line, and how many were read before it. */
    const char *good = "Ona Petraite: 8 10 7\n";
    char text[200];
    const char *bad[] = {
        "Jonas Jonaitis 6 7\n",   /* no ':' */
        "Jonas Jonaitis: 6 11\n", /* a grade > 10 */
        "Jonas Jonaitis: 0 7\n",  /* a grade < 1 */
        "Jonas Jonaitis: 8,5\n",  /* a comma */
        "Jonas Jonaitis: 7 x\n",  /* not a number */
        "Jonas Jonaitis:\n",      /* no grades */
        ": 8 9\n",                /* no name */
        "R2D2: 8\n",              /* is_name == 0 */
        "\n",                     /* an empty line */
        /* a name longer than MAX_NAME */
        "Jonas Jonaitis Jonaitis Jonaitis Jonaitis: 8\n",
    };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; i++) {
        snprintf(text, sizeof text, "%s%s", good, bad[i]);
        n = -1;
        line_no = -1;
        assert(load_text(text, MAX_STUDENTS, &n, &line_no) == GB_BAD_FORMAT);
        assert(line_no == 2 && n == 1);
    }

    /* Too many students. */
    assert(load_text("Ona Petraite: 8\nJonas Jonaitis: 7\nAgne Kazlauskaite: 9\n", 2, &n,
                     &line_no) == GB_TOO_MANY);
    assert(line_no == 3 && n == 2);

    remove(TEST_FILE);
    printf("All function tests passed.\n");
    return 0;
}
