/*
 * input.h - safe input from the keyboard.
 *
 * Use it from topic 2. In topic 9 you write this file yourself and see how
 * it works inside.
 *
 * Each function shows the prompt and asks again until the input fits. If
 * the input ends (end of file), the program exits with an error code.
 */
#ifndef COURSE_INPUT_H
#define COURSE_INPUT_H

/* The longest line read_int and read_double accept (without \n). */
#define INPUT_LINE_MAX 100

/* A whole number, e.g. 42 or -7. */
int read_int(const char *prompt);

/* A real number with a dot, e.g. 7.5. */
double read_double(const char *prompt);

/* A whole line (without \n) into the array text of size size. A line that
   is too long is refused and asked again. You use it from topic 6 (arrays). */
void read_line(const char *prompt, char text[], int size);

#endif
