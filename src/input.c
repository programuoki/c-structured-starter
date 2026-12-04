/*
 * input.c – input.h įgyvendinimas. 9 temoje parašysi savo.
 * input.c – the implementation of input.h. In topic 9 you write your own.
 */
#include "input.h"

#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Parodo užklausą iškart, net jei ji nesibaigia \n.
   Shows the prompt at once, even when it doesn't end with \n. */
static void ask(const char *prompt) {
    if (prompt != NULL && prompt[0] != '\0') {
        fputs(prompt, stdout);
        fflush(stdout);
    }
}

/* Įvestis baigėsi: toliau klausti nebėra ko.
   The input ended: there is nothing left to ask. */
static void input_ended(void) {
    fputs("\nĮvestis baigėsi.\n", stderr);
    exit(EXIT_FAILURE);
}

/* Testai paleidžia programą su KURSAS_ECHO=1 ir įvestimi iš failo: tada
   įvesta eilutė parodoma išvestyje, kaip konsolėje, kai ją įvedi pats.
   Tests run the program with KURSAS_ECHO=1 and input from a file: then each
   line read is shown in the output, as the console shows what you type. */
static int echo_input(void) {
    const char *echo = getenv("KURSAS_ECHO");
    return echo != NULL && strcmp(echo, "1") == 0;
}

/* Perskaito vieną eilutę į text be \n (ir be \r).
   Grąžina 1, jei tilpo; 0, jei per ilga (likutis išmestas).
   Reads one line into text without \n (and without \r).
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

/* Ar nuo end iki eilutės galo liko tik tarpai?
   Is there only blank space from end to the end of the line? */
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
        printf("Netinka: įvesk sveikąjį skaičių.\n");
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
        printf("Netinka: įvesk skaičių su tašku, pvz. 7.5.\n");
    }
}

void read_line(const char *prompt, char text[], int size) {
    for (;;) {
        ask(prompt);
        if (get_line(text, size)) {
            return;
        }
        printf("Per ilga eilutė: daugiausia %d simbolių.\n", size - 2);
    }
}
