#ifndef ARTIGOS_H
#define ARTIGOS_H

#include "dados.h"

#define MAX_ARTIGOS 300

/* a = vetor de artigos, n = quantos existem */
int   procurarArtigo(Artigo a[], int n, int id);
void  apagarArtigo(Artigo a[], int *n, int pos);
void  adicionarArtigo(Artigo a[], int *n, int *proximoId,
                      Ocorrencia v[], int nOcorrencias);
void  listarArtigos(Artigo a[], int n);
void  listarArtigosDaOcorrencia(Artigo a[], int n, int idOcorrencia);
void  recuperarArtigo(Artigo a[], int n);
void  removerArtigo(Artigo a[], int *n);
void  removerArtigosDaOcorrencia(Artigo a[], int *n, int idOcorrencia);
float calcularValorOcorrencia(Artigo a[], int n, int idOcorrencia);
int   todosArtigosRecuperados(Artigo a[], int n, int idOcorrencia);

#endif // ARTIGOS_H
 
