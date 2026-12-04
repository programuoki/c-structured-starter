/* Paleidžia read_int, read_double ir read_line su paruošta įvestimi.
   Runs read_int, read_double and read_line on prepared input. */
#include <stdio.h>

#include "input.h"

int main(void) {
    int count = read_int("Kiek? ");
    printf("count=%d\n", count);
    int negative = read_int("Neigiamas? ");
    printf("negative=%d\n", negative);
    double grade = read_double("Pažymys? ");
    printf("grade=%.2f\n", grade);
    char name[8];
    read_line("Vardas? ", name, (int)sizeof name);
    printf("name=[%s]\n", name);
    read_line("Tuščia? ", name, (int)sizeof name);
    printf("empty=[%s]\n", name);
    return 0;
}
