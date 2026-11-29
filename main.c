/* ENCODING: KOI8-R */
#include <stdio.h>
#include <stdlib.h>
#include "stringfunc.h"

static int ravny(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b)
    {
        a++;
        b++;
    }
    return *a == *b;
}

int main(int argc, char *argv[])
{
    const char *marshruty[] = {"1", "2/2", "3/6", "4/2"};
    int nomer;
    size_t dlina;
    unsigned char *tekst;

    if (argc != 2)
    {
        fputs("Используйте: ./main <маршрут> < input > output\n", stderr);
        return 2;
    }

    for (nomer = 0; nomer < 4; nomer++)
        if (ravny(argv[1], marshruty[nomer]))
            break;

    if (nomer == 4)
    {
        fputs("Маршрут не входит в вариант.\n", stderr);
        return 4;
    }

    tekst = chitat_tekst(stdin, &dlina);
    if (tekst == NULL)
    {
        fputs("Ошибка чтения текста или выделения памяти.\n", stderr);
        return 1;
    }

    switch (nomer)
    {
        case 0: chastoty(tekst, dlina, stdout); break;
        case 1: korotkie_slova(tekst, dlina, stdout); break;
        case 2: slova_s_defisom(tekst, dlina, stdout); break;
        case 3: pomenyat_chasti(tekst, dlina, stdout); break;
    }

    free(tekst);
    if (fflush(stdout) == EOF || ferror(stdout))
    {
        fputs("Ошибка записи результата.\n", stderr);
        return 1;
    }
    return 0;
}
