#include <stdio.h>
#include <string.h>
#include "validacoes.h"
 
/* Le e deita fora o que sobrou na linha (incluindo o Enter) */
void limparBuffer()
{
    int c;
    do 
    {
        c = getchar();
    } while (c != '\n' && c != EOF);
}
 
/* Le uma frase (aceita espacos) e nao a deixa ficar vazia */
void lerTexto(char msg[], char s[], int tam)
{
    int n;
    do 
    {
        printf("%s", msg);
        fgets (s, tam, stdin);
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
    do
     {
        printf("%s", msg);
        lidos = scanf("%d", &n);    /* scanf devolve quantos valores leu */
        limparBuffer();
        valido = lidos == 1 && n >= min && n <= max;
        if (valido != 1)
            printf("Valor invalido (entre %d e %d).\n", min, max);
    } while (valido != 1);
    return n;
}
 
/* Le um valor positivo (usar ponto: 9.99) */
float lerValor(char msg[])
{
    float valor;
    int lidos, valido;
    do 
    {
        printf("%s", msg);
        lidos = scanf("%f", &valor);
        limparBuffer();
        valido = lidos == 1 && valor > 0;
        if (valido != 1)
            printf("Valor invalido.\n");
    } while (valido != 1);
    return valor;
}
 
/* Devolve 1 se a resposta comecar por 's' */
int confirmar(char msg[])
{
    char r[10];
    lerTexto(msg, r, 10);

    if (r[0] == 's' || r[0] == 'S')
        return 1;
    else
        return 0;
}

int dataValida(int dia, int mes, int ano)
{
    int maxDias;

    if (mes < 1 || mes > 12 || dia < 1)
        return 0;

    if (mes == 4 || mes == 6 || mes == 9 || mes == 11)
        maxDias = 30;
    else if (mes == 2)
    {
        if ((ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0)
            maxDias = 29;
        else
            maxDias = 28;
    }
    else
        maxDias = 31;

    if (dia <= maxDias)
        return 1;
    else
        return 0;
}
 
