#include "dados.h"

#define MAX_OCORRENCIAS 100

/* v = vetor de ocorrencias, n = quantas existem */
int  procurarOcorrencia(Ocorrencia v[], int n, int id);
void adicionarOcorrencia(Ocorrencia v[], int *n, int *proximoId);
void listarOcorrencias(Ocorrencia v[], int n);
void mostrarEstado(int estado);
void atualizarEstado(Ocorrencia v[], int n);
void removerOcorrencia(Ocorrencia v[], int *n, Artigo a[], int *nArtigos);
