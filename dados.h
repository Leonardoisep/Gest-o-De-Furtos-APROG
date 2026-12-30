//Definir o nome da biblioteca de dados
#ifndef DADOS_H
#define DADOS_H
//Tamanho das variáveis Char
#define TAM_NOME 100
// Estados possiveis de uma ocorrencia
#define ESTADO_PARTICIPADA     1
#define ESTADO_EM_INVESTIGACAO 2
#define ESTADO_RESOLVIDA       3
#define ESTADO_SEM_RESOLUCAO   4
#define ESTADO_CANCELADA       5

typedef struct Datahora
{
    int dia;
    int mes;
    int ano;
    int hora;
    int minuto;
} Datahora;


typedef struct Ocorrencia
{
    int id;
    char loja[TAM_NOME];
    char tipoOcorrencia[TAM_NOME];
    int estado;
    Datahora datahora;
} Ocorrencia;


typedef struct Artigo
{
    int id;
    char descricao[TAM_NOME];
    float valorEstimado;
    int quantidadeRoubada;
    int idOcorrencia;
    int recuperado; //0 = Não recuperado e 1 = recuperado
} Artigo;


typedef struct Sistema{
Ocorrencia *ocorrencias;
int totalOcorrencias;
Artigo *artigos;
int totalArtigos;
}Sistema;

#endif // DADOS
