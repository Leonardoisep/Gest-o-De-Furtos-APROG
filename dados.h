#ifndef DADOS.H
#define DADOS.H

typedef Datahora{
int dia;
int mês;
int ano;
int hora;
int minuto;
}Datahora
typedef Ocorrencia{
int id;
char loja;
char tipo de ocorrencia;
Datahora datahora;
}
typedef Artigo{
int id;
char descricao[];
float valor estimado;
int quantia roubada;
Ocorrencia ocorrencia id;
}
#endif // DADOS
