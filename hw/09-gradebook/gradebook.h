/*
 * Homework 9: the gradebook module. Replace the first part with your
 * gradebook.h from hw/07-gradebook (with Doxygen comments) and leave the new
 * parts as they are. Don't change the list of functions: unit_tests.c calls
 * them.
 *
 * TODO: the Doxygen comments from hw/07.
 */
#ifndef GRADEBOOK_H
#define GRADEBOOK_H

#define MAX_GRADES 30

/* Reads count grades, each from 1 to 10, and asks again when a grade is
   invalid. Before: 1 <= count <= MAX_GRADES. */
void read_grades(int grades[], int count);

/* Prints the grades on one line, separated by a space.
   Before: 0 <= count <= MAX_GRADES. */
void print_grades(const int grades[], int count);

/* The arithmetic mean. Before: 1 <= count <= MAX_GRADES. */
double average(const int grades[], int count);

/* The largest value. Before: 1 <= count <= MAX_GRADES. */
int highest(const int grades[], int count);

/* The smallest value. Before: 1 <= count <= MAX_GRADES. */
int lowest(const int grades[], int count);

/* Sorts in ascending order, by selection.
   Before: 0 <= count <= MAX_GRADES. */
void sort_grades(int grades[], int count);

/* Linear search: the index of the first such value, or -1.
   Before: 0 <= count <= MAX_GRADES. */
int find_grade(const int grades[], int count, int value);

/* Prints how many times each grade occurs (only the ones present).
   Before: 0 <= count <= MAX_GRADES, every grades[i] is from 1 to 10. */
void print_distribution(const int grades[], int count);

/* --- New in topic 9 --- */

/** The size of the full name array (with \0). */
#define MAX_NAME 40

/**
 * @brief Whether the text will do as a full name.
 *
 * It will when it has at least one character that isn't a space and not a
 * single digit (isdigit).
 *
 * @param name the text to check
 * @return 1 - it will do, 0 - it won't
 * @pre name != NULL
 */
int is_name(const char *name);

/**
 * @brief Initials: the first letter of each word with a dot, separated by a
 *        space.
 *
 * "Ona Petraite" -> "O. P.". Words are separated by one or more spaces.
 * A letter in UTF-8 can take several bytes (Ž, Ą): copy the first byte and
 * all the continuation bytes right after it, that is, the ones with
 * (b & 0xC0u) == 0x80u ("Žydrūnė Ąžuolaitė" -> "Ž. Ą.").
 * An initial (with the space before it) is added only when all of it fits
 * together with \0; from the first one that doesn't fit, nothing more is
 * added.
 *
 * @param name the full name
 * @param out the initials are written here; always ends with \0
 * @param size the size of the array out
 * @pre name != NULL, out != NULL, size >= 1
 */
void initials(const char *name, char out[], int size);

#endif
