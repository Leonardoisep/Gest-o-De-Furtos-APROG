#ifndef FICHEIROS_H
#define FICHEIROS_H

#include "dados.h"

#define FICHEIRO_DADOS "dados_furtos.bin"

/* Guarda ocorrencias, artigos e contadores de ID em ficheiro binario */
int guardarDados(Ocorrencia v[], int nOcorrencias, int proximoIdOc,
                 Artigo a[], int nArtigos, int proximoIdArt);

/* Carrega os dados do ficheiro binario (devolve 1 se carregou, 0 se nao existe) */
int carregarDados(Ocorrencia v[], int *nOcorrencias, int *proximoIdOc,
                  Artigo a[], int *nArtigos, int *proximoIdArt);

#endif // FICHEIROS_H
