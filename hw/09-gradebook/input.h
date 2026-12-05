/*
 * Homework 9: your safe input module. Don't change the list of functions:
 * gradebook.c, main.c and the test programs call them. Turn the comments into
 * Doxygen, as in topic 7: the file and brief tags at the top, and for every
 * function brief, param, return (if it returns something) and pre.
 *
 * TODO: Doxygen comments.
 */
#ifndef INPUT_H
#define INPUT_H

/* The longest line read_int and read_double accept (without \n). */
#define INPUT_LINE_MAX 100

/* Shows prompt and reads a whole number. An unfit line is refused with
   "Not valid: enter a whole number." and asked again.
   Before: prompt is not NULL. */
int read_int(const char *prompt);

/* Like read_int, but a real number with a dot; the error message is
   "Not valid: enter a number with a dot, e.g. 7.5."
   Before: prompt is not NULL. */
double read_double(const char *prompt);

/* Shows prompt and reads a whole line (without \n) into text of size size.
   A line that is too long is refused with "Line too long: at most N
   characters." (N = size - 2) and asked again.
   Before: prompt and text are not NULL, size >= 2. */
void read_line(const char *prompt, char text[], int size);

#endif
