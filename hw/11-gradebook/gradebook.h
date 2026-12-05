/*
 * Homework 11: the gradebook module. Replace the first part with your
 * gradebook.h from hw/10-gradebook and leave the new part as it is. Don't
 * change the list of functions: unit_tests.c calls them.
 *
 * TODO: the first part from hw/10.
 */
#ifndef GRADEBOOK_H
#define GRADEBOOK_H

#define MAX_GRADES 30
#define MAX_NAME 40

void read_grades(int grades[], int count);
void print_grades(const int grades[], int count);
double average(const int grades[], int count);
int highest(const int grades[], int count);
int lowest(const int grades[], int count);
void sort_grades(int grades[], int count);
int find_grade(const int grades[], int count, int value);
void print_distribution(const int grades[], int count);
int is_name(const char *name);
void initials(const char *name, char out[], int size);

/* -- New in topic 10 -- */

/** The most students the gradebook holds. */
#define MAX_STUDENTS 10

/** One student: the name and their grades. */
typedef struct {
    char name[MAX_NAME];    /**< first name and surname */
    int grades[MAX_GRADES]; /**< grades from 1 to 10 */
    int count;              /**< how many grades, from 1 to MAX_GRADES */
} Student;

/**
 * @brief Reads a student: the name (until is_name returns 1), the number of
 *        grades (from 1 to MAX_GRADES) and the grades.
 *
 * Asks with the same words as topic 9's main: "Full name: ",
 * "How many grades? " and read_grades.
 *
 * @param s the student to write to
 * @pre s != NULL
 */
void read_student(Student *s);

/**
 * @brief The average of the student's grades.
 * @param s the student
 * @return average(s->grades, s->count)
 * @pre s != NULL, 1 <= s->count <= MAX_GRADES
 */
double student_average(const Student *s);

/**
 * @brief Prints the student on one line:
 *        "Ona Petraite (O. P.), average 8.33: 8 10 7".
 * @param s the student
 * @pre s != NULL, 1 <= s->count <= MAX_GRADES
 */
void print_student(const Student *s);

/**
 * @brief Finds a student by the exact name (strcmp).
 * @param s the array of students
 * @param n how many there are
 * @param name the full name to look for
 * @return the index of the first one found, or -1
 * @pre s != NULL, name != NULL, 0 <= n <= MAX_STUDENTS
 */
int find_student(const Student s[], int n, const char *name);

/**
 * @brief Sorts the students by name, as strcmp does, by selection.
 * @param s the array of students
 * @param n how many there are
 * @pre s != NULL, 0 <= n <= MAX_STUDENTS
 */
void sort_by_name(Student s[], int n);

/**
 * @brief The student with the highest average.
 * @param s the array of students
 * @param n how many there are
 * @return their index; when several are equal, the first one's
 * @pre s != NULL, 1 <= n <= MAX_STUDENTS
 */
int best_student(const Student s[], int n);

/* -- New in topic 11 -- */

/** The file that holds the gradebook (in the program's folder). */
#define GRADEBOOK_FILE "gradebook.txt"

/** How the work with the file ended. */
typedef enum {
    GB_OK = 0,      /**< it worked */
    GB_CANNOT_OPEN, /**< the file couldn't be opened */
    GB_BAD_FORMAT,  /**< a line isn't "Name Surname: 8 10 7" */
    GB_TOO_MANY,    /**< the file has more students than fit */
    GB_WRITE_FAILED /**< an error happened while writing */
} Error;

/**
 * @brief A description of the error code for a person.
 * @param e the error code
 * @return "ok", "cannot open the file", "bad line format",
 *         "too many students" or "write failed"
 */
const char *error_text(Error e);

/**
 * @brief Saves the students to a file, one per line: "Ona Petraite: 8 10 7".
 *
 * The file is written from scratch. Checks the results of fprintf and fclose.
 *
 * @param path the file's path
 * @param s the array of students
 * @param n how many there are
 * @return GB_OK, GB_CANNOT_OPEN or GB_WRITE_FAILED
 * @pre path != NULL, s != NULL, 0 <= n <= MAX_STUDENTS
 */
Error save_students(const char *path, const Student s[], int n);

/**
 * @brief Loads the students from a file that save_students wrote.
 *
 * Each line: the name (up to the first ':', is_name returns 1, it fits in
 * MAX_NAME), then 1 to MAX_GRADES grades from 1 to 10, separated by
 * spaces. Any other line (an empty one and "8,5" too) is GB_BAD_FORMAT.
 * An empty file is GB_OK and *n = 0.
 *
 * @param path the file's path
 * @param s the array to write to
 * @param max the most students that fit in s
 * @param n receives how many students were read (on an error - up to it)
 * @param line_no on an error - receives the number of the line it stopped at (from 1)
 * @return GB_OK, GB_CANNOT_OPEN, GB_BAD_FORMAT or GB_TOO_MANY
 * @pre path, s, n, line_no != NULL, 1 <= max <= MAX_STUDENTS
 */
Error load_students(const char *path, Student s[], int max, int *n, int *line_no);

#endif
