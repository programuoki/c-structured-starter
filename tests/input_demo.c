/* Runs read_int, read_double and read_line on prepared input. */
#include <stdio.h>

#include "input.h"

int main(void) {
    int count = read_int("How many? ");
    printf("count=%d\n", count);
    int negative = read_int("Negative? ");
    printf("negative=%d\n", negative);
    double grade = read_double("Grade? ");
    printf("grade=%.2f\n", grade);
    char name[8];
    read_line("Name? ", name, (int)sizeof name);
    printf("name=[%s]\n", name);
    read_line("Empty? ", name, (int)sizeof name);
    printf("empty=[%s]\n", name);
    return 0;
}
