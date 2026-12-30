#include <stdio.h>
#include <string.h>
#include "utils.h"
 
/* Le e deita fora o que sobrou na linha (incluindo o Enter) */
void limparBuffer()
{
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}
 
/* Le uma frase (aceita espacos) e nao a deixa ficar vazia */
void lerTexto(char msg[], char s[], int tam)
{
    int n;
    do {
        printf("%s", msg);
        fgets(s, tam, stdin);
        n = strlen(s);
        if (n > 0 && s[n - 1] == '\n')
            s[n - 1] = '\0';        /* tira o Enter */
        else
            limparBuffer();         /* a frase era comprida demais */
    } while (strlen(s) == 0);
}
 
/* Repete ate ser lido um inteiro entre min e max */
int lerInteiro(char msg[], int min, int max)
{
    int n, lidos, valido;
    do {
        printf("%s", msg);
        lidos = scanf("%d", &n);    /* scanf devolve quantos valores leu */
        limparBuffer();
        valido = lidos == 1 && n >= min && n <= max;
        if (!valido)
            printf("Valor invalido (entre %d e %d).\n", min, max);
    } while (!valido);
    return n;
}
 
/* Le um valor positivo (usar ponto: 9.99) */
float lerValor(char msg[])
{
    float v;
    int lidos, valido;
    do {
        printf("%s", msg);
        lidos = scanf("%f", &v);
        limparBuffer();
        valido = lidos == 1 && v > 0;
        if (!valido)
            printf("Valor invalido.\n");
    } while (!valido);
    return v;
}
 
/* Devolve 1 se a resposta comecar por 's' */
int confirmar(char msg[])
{
    char r[10];
    lerTexto(msg, r, 10);
    return r[0] == 's' || r[0] == 'S';
}
 
