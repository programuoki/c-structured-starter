/*
 * input.c - the implementation of input.h. In topic 9 you write your own.
 */
#include "input.h"

#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Shows the prompt at once, even when it doesn't end with \n. */
static void ask(const char *prompt) {
    if (prompt != NULL && prompt[0] != '\0') {
        fputs(prompt, stdout);
        fflush(stdout);
    }
}

/* The input ended: there is nothing left to ask. */
static void input_ended(void) {
    fputs("\nThe input ended.\n", stderr);
    exit(EXIT_FAILURE);
}

/* Tests run the program with INPUT_ECHO=1 and input from a file: then each
   line read is shown in the output, as the console shows what you type. */
static int echo_input(void) {
    const char *echo = getenv("INPUT_ECHO");
    return echo != NULL && strcmp(echo, "1") == 0;
}

/* Reads one line into text without \n (and without \r).
   Returns 1 if it fit; 0 if it was too long (the rest is thrown away). */
static int get_line(char text[], int size) {
    if (fgets(text, size, stdin) == NULL) {
        input_ended();
    }
    int echo = echo_input();
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[--len] = '\0';
    } else if (!feof(stdin)) {
        if (echo) {
            fputs(text, stdout);
        }
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            if (echo) {
                putchar(c);
            }
        }
        if (echo) {
            putchar('\n');
        }
        return 0;
    }
    if (len > 0 && text[len - 1] == '\r') {
        text[--len] = '\0';
    }
    if (echo) {
        printf("%s\n", text);
    }
    return 1;
}

/* Is there only blank space from end to the end of the line? */
static int only_spaces(const char *end) {
    while (*end == ' ' || *end == '\t') {
        end++;
    }
    return *end == '\0';
}

int read_int(const char *prompt) {
    char text[INPUT_LINE_MAX + 2];
    for (;;) {
        ask(prompt);
        if (get_line(text, (int)sizeof text)) {
            char *end;
            errno = 0;
            long value = strtol(text, &end, 10);
            if (end != text && only_spaces(end) && errno == 0 && value >= INT_MIN &&
                value <= INT_MAX) {
                return (int)value;
            }
        }
        printf("Not valid: enter a whole number.\n");
    }
}

double read_double(const char *prompt) {
    char text[INPUT_LINE_MAX + 2];
    for (;;) {
        ask(prompt);
        if (get_line(text, (int)sizeof text)) {
            char *end;
            errno = 0;
            double value = strtod(text, &end);
            if (end != text && only_spaces(end) && errno == 0 && isfinite(value)) {
                return value;
            }
        }
        printf("Not valid: enter a number with a dot, e.g. 7.5.\n");
    }
}

void read_line(const char *prompt, char text[], int size) {
    for (;;) {
        ask(prompt);
        if (get_line(text, size)) {
            return;
        }
        printf("Line too long: at most %d characters.\n", size - 2);
    }
}
