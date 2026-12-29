#include "dados.h"
 
#define MAX_ARTIGOS 300
 
/* a = vetor de artigos, n = quantos existem */
int  procurarArtigo(Artigo a[], int n, int id);
void apagarArtigo(Artigo a[], int *n, int pos);
void adicionarArtigo(Artigo a[], int *n, int *proximoId,
                     Ocorrencia v[], int nOcorrencias);
void listarArtigos(Artigo a[], int n);
void recuperarArtigo(Artigo a[], int n);
void removerArtigo(Artigo a[], int *n);
void removerArtigosDaOcorrencia(Artigo a[], int *n, int idOcorrencia);
 
