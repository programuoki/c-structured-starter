/*
 * ND 9: tavo saugaus įvedimo modulis. Funkcijų sąrašo nekeisk: jas kviečia
 * knygele.c, main.c ir testų programos. Komentarus pakeisk į Doxygen, kaip
 * 7 temoje: failo pradžioje žymės file ir brief, o kiekvienai funkcijai
 * brief, param, return (jei grąžina) ir pre.
 * Homework 9: your safe input module. Don't change the list of functions:
 * knygele.c, main.c and the test programs call them. Turn the comments into
 * Doxygen, as in topic 7: the file and brief tags at the top, and for every
 * function brief, param, return (if it returns something) and pre.
 *
 * TODO: Doxygen komentarai. / TODO: Doxygen comments.
 */
#ifndef INPUT_H
#define INPUT_H

/* Ilgiausia eilutė, kurią priima read_int ir read_double (be \n).
   The longest line read_int and read_double accept (without \n). */
#define INPUT_LINE_MAX 100

/* Parodo prompt ir perskaito sveikąjį skaičių. Netinkamą eilutę atmeta su
   „Netinka: įvesk sveikąjį skaičių." ir klausia iš naujo. Prieš: prompt ne NULL.
   Shows prompt and reads a whole number. An unfit line is refused with the
   message above and asked again. Before: prompt is not NULL. */
int read_int(const char *prompt);

/* Kaip read_int, tik realusis skaičius su tašku; klaidos pranešimas
   „Netinka: įvesk skaičių su tašku, pvz. 7.5." Prieš: prompt ne NULL.
   Like read_int, but a real number with a dot; the error message is the one
   above. Before: prompt is not NULL. */
double read_double(const char *prompt);

/* Parodo prompt ir perskaito visą eilutę (be \n) į text, kurio dydis size.
   Per ilgą eilutę atmeta su „Per ilga eilutė: daugiausia N simbolių."
   (N = size - 2) ir klausia iš naujo. Prieš: prompt ir text ne NULL, size >= 2.
   Shows prompt and reads a whole line (without \n) into text of size size.
   A line that is too long is refused with the message above (N = size - 2)
   and asked again. Before: prompt and text are not NULL, size >= 2. */
void read_line(const char *prompt, char text[], int size);

#endif
