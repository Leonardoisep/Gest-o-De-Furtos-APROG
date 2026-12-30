#include <stdio.h>
#include "ficheiros.h"
#include "ocorrencias.h"
#include "artigos.h"

/* Guarda tudo num ficheiro binario: quantidades, proximos IDs e vetores */
int guardarDados(Ocorrencia v[], int nOcorrencias, int proximoIdOc,
                 Artigo a[], int nArtigos, int proximoIdArt)
{
    FILE *f = fopen(FICHEIRO_DADOS, "wb");
    if (f == NULL)
    {
        printf("Erro ao abrir o ficheiro '%s' para escrita.\n", FICHEIRO_DADOS);
        return 0;
    }

    fwrite(&nOcorrencias, sizeof(int), 1, f);
    fwrite(&proximoIdOc,  sizeof(int), 1, f);
    if (nOcorrencias > 0)
        fwrite(v, sizeof(Ocorrencia), nOcorrencias, f);

    fwrite(&nArtigos,    sizeof(int), 1, f);
    fwrite(&proximoIdArt, sizeof(int), 1, f);
    if (nArtigos > 0)
        fwrite(a, sizeof(Artigo), nArtigos, f);

    fclose(f);
    return 1;
}

/* Carrega tudo pela mesma ordem exata em que foi gravado */
int carregarDados(Ocorrencia v[], int *nOcorrencias, int *proximoIdOc,
                  Artigo a[], int *nArtigos, int *proximoIdArt)
{
    FILE *f = fopen(FICHEIRO_DADOS, "rb");
    if (f == NULL)
    {
        /* Primeira execucao: o ficheiro ainda nao existe */
        return 0;
    }

    if (fread(nOcorrencias, sizeof(int), 1, f) != 1 ||
        fread(proximoIdOc,  sizeof(int), 1, f) != 1 ||
        *nOcorrencias < 0 || *nOcorrencias > MAX_OCORRENCIAS)
    {
        *nOcorrencias = 0;
        *proximoIdOc = 1;
        fclose(f);
        return 0;
    }

    if (*nOcorrencias > 0)
        fread(v, sizeof(Ocorrencia), *nOcorrencias, f);

    if (fread(nArtigos,    sizeof(int), 1, f) != 1 ||
        fread(proximoIdArt, sizeof(int), 1, f) != 1 ||
        *nArtigos < 0 || *nArtigos > MAX_ARTIGOS)
    {
        *nArtigos = 0;
        *proximoIdArt = 1;
        fclose(f);
        return 0;
    }

    if (*nArtigos > 0)
        fread(a, sizeof(Artigo), *nArtigos, f);

    fclose(f);
    return 1;
}
