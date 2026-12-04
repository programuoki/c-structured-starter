/*
 * input.h – saugus duomenų įvedimas iš klaviatūros.
 * input.h – safe input from the keyboard.
 *
 * Naudok nuo 2 temos. 9 temoje parašysi tokį patį failą pats ir
 * suprasi, kaip jis veikia viduje.
 * Use it from topic 2. In topic 9 you write this file yourself and see
 * how it works inside.
 *
 * Kiekviena funkcija parodo užklausą (prompt) ir klausia tol, kol
 * įvestis tinka. Jei įvestis baigiasi (failo pabaiga), programa baigiasi
 * su klaidos kodu.
 * Each function shows the prompt and asks again until the input fits. If
 * the input ends (end of file), the program exits with an error code.
 */
#ifndef KURSAS_INPUT_H
#define KURSAS_INPUT_H

/* Ilgiausia eilutė, kurią priima read_int ir read_double (be \n).
   The longest line read_int and read_double accept (without \n). */
#define INPUT_LINE_MAX 100

/* Sveikasis skaičius, pvz. 42 arba -7. / A whole number, e.g. 42 or -7. */
int read_int(const char *prompt);

/* Realusis skaičius su tašku, pvz. 7.5. / A real number with a dot, e.g. 7.5. */
double read_double(const char *prompt);

/* Visa eilutė (be \n) į masyvą text, kurio dydis size. Per ilgą eilutę
   atmeta ir klausia iš naujo. Naudosi nuo 6 temos (masyvai).
   A whole line (without \n) into the array text of size size. A line that
   is too long is refused and asked again. You use it from topic 6 (arrays). */
void read_line(const char *prompt, char text[], int size);

#endif
