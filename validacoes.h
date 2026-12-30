#ifndef VALIDACOES_H
#define VALIDACOES_H

/* validacoes.h - prototipos das funcoes de leitura e validacao */
void  limparBuffer();
void  lerTexto(char msg[], char s[], int tam);
int   lerInteiro(char msg[], int min, int max);
float lerValor(char msg[]);
int   confirmar(char msg[]);
int   dataValida(int dia, int mes, int ano);

#endif // VALIDACOES_H
