/*
 * Homework 12: copy your functions from hw/11-gradebook/gradebook.c here and
 * write the new ones - for a group in dynamic memory.
 *
 * Every function first checks its precondition with assert.
 * Delete the (void) lines once the function uses its parameters.
 */
#include "gradebook.h"

#include <assert.h>
#include <stdio.h>

#include "input.h"

void read_grades(int grades[], int count) {
    /* TODO */
    (void)grades;
    (void)count;
}

void print_grades(const int grades[], int count) {
    /* TODO */
    (void)grades;
    (void)count;
}

double average(const int grades[], int count) {
    /* TODO */
    (void)grades;
    (void)count;
    return 0.0;
}

int highest(const int grades[], int count) {
    /* TODO */
    (void)grades;
    (void)count;
    return 0;
}

int lowest(const int grades[], int count) {
    /* TODO */
    (void)grades;
    (void)count;
    return 0;
}

void sort_grades(int grades[], int count) {
    /* TODO */
    (void)grades;
    (void)count;
}

int find_grade(const int grades[], int count, int value) {
    /* TODO */
    (void)grades;
    (void)count;
    (void)value;
    return 0;
}

void print_distribution(const int grades[], int count) {
    /* TODO */
    (void)grades;
    (void)count;
}

int is_name(const char *name) {
    /* TODO */
    (void)name;
    return 0;
}

void initials(const char *name, char out[], int size) {
    /* TODO */
    (void)name;
    (void)size;
    out[0] = '\0';
}

void read_student(Student *s) {
    /* TODO */
    (void)s;
}

double student_average(const Student *s) {
    /* TODO */
    (void)s;
    return 0.0;
}

void print_student(const Student *s) {
    /* TODO */
    (void)s;
}

int find_student(const Student s[], int n, const char *name) {
    /* TODO */
    (void)s;
    (void)n;
    (void)name;
    return 0;
}

void sort_by_name(Student s[], int n) {
    /* TODO */
    (void)s;
    (void)n;
}

int best_student(const Student s[], int n) {
    /* TODO */
    (void)s;
    (void)n;
    return 0;
}

const char *error_text(Error e) {
    /* TODO */
    (void)e;
    return "";
}

Error save_students(const char *path, const Student s[], int n) {
    /* TODO */
    (void)path;
    (void)s;
    (void)n;
    return GB_WRITE_FAILED;
}

Error load_students(const char *path, Student s[], int max, int *n, int *line_no) {
    /* TODO */
    (void)path;
    (void)s;
    (void)max;
    (void)n;
    (void)line_no;
    return GB_CANNOT_OPEN;
}

void group_init(Group *g) {
    /* TODO */
    (void)g;
}

int group_add(Group *g, const Student *s) {
    /* TODO */
    (void)g;
    (void)s;
    return 0;
}

void group_free(Group *g) {
    /* TODO */
    (void)g;
}

int parse_student(const char *line, Student *s) {
    /* TODO */
    (void)line;
    (void)s;
    return 0;
}

Error group_load(const char *path, Group *g, int *line_no) {
    /* TODO */
    (void)path;
    (void)g;
    (void)line_no;
    return GB_CANNOT_OPEN;
}

Error group_save(const char *path, const Group *g) {
    /* TODO */
    (void)path;
    (void)g;
    return GB_WRITE_FAILED;
}
