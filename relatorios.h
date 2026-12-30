#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "dados.h"

/* Compara duas datas/horas: devolve <0 se d1 < d2, >0 se d1 > d2, 0 se iguais */
int  compararDatahora(Datahora d1, Datahora d2);

/* Lista todas as ocorrencias ordenadas por data e hora (mais antiga primeiro) */
void listarOcorrenciasOrdenadas(Ocorrencia v[], int n, Artigo a[], int nArtigos);

/* Valorizacao: pesquisa ocorrencias por loja e mostra os seus artigos */
void listarOcorrenciasPorLoja(Ocorrencia v[], int n, Artigo a[], int nArtigos);

/* Valorizacao: mostra resumo estatistico do centro comercial */
void mostrarEstatisticas(Ocorrencia v[], int n, Artigo a[], int nArtigos);

#endif // RELATORIOS_H
