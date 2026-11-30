#include <stdio.h>
#include "stringfunc.h"

int simvol_slova(int c)
{
    /* Русские буквы в KOI8-R, включая ё и Ё. */
    return (c >= 192 && c <= 255) || c == 163 || c == 179 ||
           (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
           (c >= '0' && c <= '9');
}

int probel(int c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

void chastoty(unsigned char tekst[], int n)
{
    int kol[256] = {0};
    int i;
    for (i = 0; i < n; i++)
        kol[tekst[i]]++;

    for (i = 0; i < 256; i++)
    {
        if (kol[i] > 0)
        {
            if (i == '\n') printf("\\n");
            else if (i == '\t') printf("\\t");
            else if (i == '\r') printf("\\r");
            else if (i < 32 || i == 127) printf("\\x%02X", (unsigned)i);
            else putchar(i);
            printf("\t%d\n", kol[i]);
        }
    }
}

int korotkie_slova(unsigned char tekst[], int n)
{
    int i = 0, kol = 0;
    while (i < n)
    {
        int nachalo = i;
        while (i < n && simvol_slova(tekst[i]))
            i++;
        if (i == nachalo)
            i++;
        else if (i - nachalo <= 5)
            kol++;
    }
    return kol;
}

void slova_s_defisom(unsigned char tekst[], int n)
{
    int i = 0;
    while (i < n)
    {
        while (i < n && probel(tekst[i]))
            i++;
        int nachalo = i;
        int defis = 0;
        while (i < n && !probel(tekst[i]))
        {
            if (tekst[i] == '-')
                defis = 1;
            i++;
        }
        if (defis)
        {
            for (int j = nachalo; j < i; j++)
                putchar(tekst[j]);
            putchar('\n');
        }
    }
}

void pomenyat_chasti(unsigned char tekst[], int n)
{
    int i = 0;
    while (i < n)
    {
        if (simvol_slova(tekst[i]))
        {
            int nachalo = i;
            while (i < n && simvol_slova(tekst[i]))
                i++;
            int seredina = i - (i - nachalo) / 2;
            for (int j = seredina; j < i; j++)
                putchar(tekst[j]);
            for (int j = nachalo; j < seredina; j++)
                putchar(tekst[j]);
        }
        else
        {
            putchar(tekst[i]);
            i++;
        }
    }
}
