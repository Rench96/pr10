#include <stdio.h>
#include "stringfunc.h"

#define MAX_TEXT 10000

int main(void)
{
    unsigned char tekst[MAX_TEXT];
    int n = 0;
    int c;

    while ((c = getchar()) != EOF)
    {
        if (n == MAX_TEXT)
        {
            printf("Input exceeds %d bytes.\n", MAX_TEXT);
            return 1;
        }
        tekst[n] = c;
        n++;
    }

    printf("1.\n");
    chastoty(tekst, n);
    printf("2.\n");
    printf("%d\n", korotkie_slova(tekst, n));
    printf("3.\n");
    slova_s_defisom(tekst, n);
    printf("4.\n");
    pomenyat_chasti(tekst, n);
    return 0;
}
