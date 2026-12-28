#ifndef DADOS_H
#define DADOS_H
#define TAM_NOME 100

typedef struct Datahora{
int dia;
int mes;
int ano;
int hora;
int minuto;
}Datahora;


typedef struct Ocorrencia{
int id;
char loja[TAM_NOME];
char tipoOcorrencia[TAM_NOME];
int estado;
Datahora datahora;
}Ocorrencia;


typedef struct Artigo{
int id;
char descricao[TAM_NOME];
float valorEstimado;
int quantidadeRoubada;
int idOcorrencia;
int recuperado;
}Artigo;



#endif // DADOS
