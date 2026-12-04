/*
 * ND 4: Stipendija. / Homework 4: The scholarship.
 * Užduotis – 4 temos namų darbe. / The task is in topic 4's homework.
 *
 * Kolegos programa susikompiliuoja, bet skaičiuoja neteisingai. Rask
 * klaidas derintuvu, pataisyk jas ir sutvarkyk kodą. Ką radai, aprašyk
 * faile nd/04/DERINIMAS.md.
 * A colleague's program compiles but calculates wrongly. Find the bugs
 * with the debugger, fix them and tidy the code. Describe what you found
 * in nd/04/DERINIMAS.md.
 */
#include <stdio.h>
#include "input.h"
int main(void){
int n=read_int("Kiek pažymių? ");
int s=0;int m=0;
for(int i=0;i<=n;i++){int p=read_int("Pažymys: ");
s+=p;if(p<m)m=p;}
double v=s/n;
printf("Vidurkis: %.2f\n",v);printf("Mažiausias: %d\n",m);
if(v>=8.5&&m>=6)printf("Stipendija: taip\n");else printf("Stipendija: ne\n");
return 0;}
