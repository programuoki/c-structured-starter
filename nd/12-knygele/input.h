/*
 * ND 12: čia įkelk savo input.h iš nd/11-knygele (su Doxygen).
 * Homework 12: put your input.h from nd/11-knygele here (with Doxygen).
 *
 * TODO: savas input.h. / TODO: your own input.h.
 */
#ifndef INPUT_H
#define INPUT_H

#define INPUT_LINE_MAX 100

int read_int(const char *prompt);
double read_double(const char *prompt);
void read_line(const char *prompt, char text[], int size);

#endif
