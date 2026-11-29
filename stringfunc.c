#include <stdlib.h>
#include "stringfunc.h"

static int bukva(int znak)
{
    /* В KOI8-R русские буквы занимают коды 192–255, ё и Ё — 163 и 179. */
    return (znak >= 'a' && znak <= 'z') || (znak >= 'A' && znak <= 'Z') ||
           (znak >= 192 && znak <= 255) || znak == 163 || znak == 179;
}

static int cifra(int znak)
{
    return znak >= '0' && znak <= '9';
}

static int probel(int znak)
{
    return znak == ' ' || znak == '\t' || znak == '\n' || znak == '\r';
}

static size_t dlina_slova(const unsigned char *slovo, size_t ostatok)
{
    size_t i = 0;
    while (i < ostatok && (bukva(slovo[i]) || cifra(slovo[i])))
        i++;
    return i;
}

static int est_defis(const unsigned char *slovo, size_t dlina)
{
    for (size_t i = 0; i < dlina; i++)
        if (slovo[i] == '-')
            return 1;
    return 0;
}

static void kopirovat(unsigned char *kuda, const unsigned char *otkuda, size_t dlina)
{
    for (size_t i = 0; i < dlina; i++)
        kuda[i] = otkuda[i];
}

unsigned char *chitat_tekst(FILE *vhod, size_t *dlina)
{
    size_t razmer = 256;
    unsigned char *tekst = malloc(razmer);
    int znak;

    *dlina = 0;
    if (tekst == NULL)
        return NULL;

    while ((znak = fgetc(vhod)) != EOF)
    {
        if (*dlina == razmer)
        {
            if (razmer > (size_t)-1 / 2)
            {
                free(tekst);
                return NULL;
            }
            razmer *= 2;
            unsigned char *novy = malloc(razmer);
            if (novy == NULL)
            {
                free(tekst);
                return NULL;
            }
            kopirovat(novy, tekst, *dlina);
            free(tekst);
            tekst = novy;
        }
        tekst[*dlina] = (unsigned char)znak;
        (*dlina)++;
    }

    if (ferror(vhod))
    {
        free(tekst);
        return NULL;
    }
    return tekst;
}

/* Задача 1: вывести частоты символов. */
void chastoty(const unsigned char *tekst, size_t dlina, FILE *vyhod)
{
    size_t kol[256] = {0};

    for (size_t i = 0; i < dlina; i++)
        kol[tekst[i]]++;

    /* По возрастанию кода KOI8-R. Прочие управляющие знаки выводим как \xHH. */
    for (int znak = 0; znak < 256; znak++)
    {
        if (kol[znak] == 0)
            continue;
        switch (znak)
        {
            case '\n': fputs("\\n", vyhod); break;
            case '\t': fputs("\\t", vyhod); break;
            case '\r': fputs("\\r", vyhod); break;
            default:
                if (znak < 32 || znak == 127)
                    fprintf(vyhod, "\\x%02X", (unsigned)znak);
                else
                    fputc(znak, vyhod);
        }
        fprintf(vyhod, "\t%zu\n", kol[znak]);
    }
}

/* Задача 2/2: подсчитать слова длиной от одного до пяти символов. */
void korotkie_slova(const unsigned char *tekst, size_t dlina, FILE *vyhod)
{
    size_t i = 0, kol = 0;
    while (i < dlina)
    {
        size_t slovo = dlina_slova(tekst + i, dlina - i);
        if (slovo == 0)
            i++;
        else
        {
            if (slovo <= 5)
                kol++;
            i += slovo;
        }
    }
    fprintf(vyhod, "%zu\n", kol);
}

/* Задача 3/6: вывести непробельные фрагменты с дефисом. */
void slova_s_defisom(const unsigned char *tekst, size_t dlina, FILE *vyhod)
{
    size_t i = 0;
    while (i < dlina)
    {
        while (i < dlina && probel(tekst[i]))
            i++;
        size_t nachalo = i;
        while (i < dlina && !probel(tekst[i]))
            i++;

        /* Дефис подходит в любой позиции, в том числе сам по себе. */
        if (est_defis(tekst + nachalo, i - nachalo))
        {
            for (size_t j = nachalo; j < i; j++)
                fputc(tekst[j], vyhod);
            fputc('\n', vyhod);
        }
    }
}

/* Задача 4/2: поменять местами части каждого слова. */
void pomenyat_chasti(const unsigned char *tekst, size_t dlina, FILE *vyhod)
{
    size_t i = 0;
    while (i < dlina)
    {
        size_t slovo = dlina_slova(tekst + i, dlina - i);
        if (slovo == 0)
        {
            fputc(tekst[i], vyhod);
            i++;
        }
        else
        {
            size_t seredina = i + (slovo - slovo / 2);
            for (size_t j = seredina; j < i + slovo; j++)
                fputc(tekst[j], vyhod);
            for (size_t j = i; j < seredina; j++)
                fputc(tekst[j], vyhod);
            i += slovo;
        }
    }
}
