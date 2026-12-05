/*
 * Homework 9: the echo test. You don't need to change this file. The test
 * runs the program with INPUT_ECHO=1: your read_line and read_int must show
 * what they read.
 */
#include <stdio.h>

#include "input.h"

int main(void) {
    char text[50];
    read_line("Line: ", text, (int)sizeof text);
    printf("Got: %s\n", text);
    int x = read_int("Number: ");
    printf("Got: %d\n", x);
    return 0;
}
