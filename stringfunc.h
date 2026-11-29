#ifndef STRINGFUNC_H
#define STRINGFUNC_H

#include <stdio.h>

unsigned char *chitat_tekst(FILE *vhod, size_t *dlina);
void chastoty(const unsigned char *tekst, size_t dlina, FILE *vyhod);
void korotkie_slova(const unsigned char *tekst, size_t dlina, FILE *vyhod);
void slova_s_defisom(const unsigned char *tekst, size_t dlina, FILE *vyhod);
void pomenyat_chasti(const unsigned char *tekst, size_t dlina, FILE *vyhod);

#endif
