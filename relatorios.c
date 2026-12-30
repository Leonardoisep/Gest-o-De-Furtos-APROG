#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "relatorios.h"
#include "ocorrencias.h"
#include "artigos.h"
#include "validacoes.h"

/* Compara duas datas/horas campo a campo: ano -> mes -> dia -> hora -> minuto */
int compararDatahora(Datahora d1, Datahora d2)
{
    if (d1.ano != d2.ano)       return d1.ano - d2.ano;
    if (d1.mes != d2.mes)       return d1.mes - d2.mes;
    if (d1.dia != d2.dia)       return d1.dia - d2.dia;
    if (d1.hora != d2.hora)     return d1.hora - d2.hora;
    return d1.minuto - d2.minuto;
}

/* Ordena uma copia das ocorrencias por data/hora (Bubble Sort) e lista-as */
void listarOcorrenciasOrdenadas(Ocorrencia v[], int n, Artigo a[], int nArtigos)
{
    Ocorrencia copia[MAX_OCORRENCIAS];
    Ocorrencia temp;

    if (n == 0)
    {
        printf("Nao ha ocorrencias.\n");
        return;
    }

    /* Copia para nao alterar a ordem original do vetor */
    for (int i = 0; i < n; i++)
        copia[i] = v[i];

    /* Bubble Sort: compara elementos vizinhos e troca se estiverem fora de ordem */
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (compararDatahora(copia[j].datahora, copia[j + 1].datahora) > 0)
            {
                temp = copia[j];
                copia[j] = copia[j + 1];
                copia[j + 1] = temp;
            }
        }
    }

    printf("\n--- Ocorrencias Ordenadas por Data e Hora ---\n");
    listarOcorrencias(copia, n, a, nArtigos);
}

/* Funcao auxiliar: verifica se 'termo' aparece em 'texto' (ignora maiusculas) */
static int contemTexto(char texto[], char termo[])
{
    char t1[TAM_NOME], t2[TAM_NOME];
    int i;

    for (i = 0; texto[i] != '\0' && i < TAM_NOME - 1; i++)
        t1[i] = (char)tolower((unsigned char)texto[i]);
    t1[i] = '\0';

    for (i = 0; termo[i] != '\0' && i < TAM_NOME - 1; i++)
        t2[i] = (char)tolower((unsigned char)termo[i]);
    t2[i] = '\0';

    return strstr(t1, t2) != NULL;
}

/* Filtra ocorrencias pelo nome (ou parte do nome) da loja */
void listarOcorrenciasPorLoja(Ocorrencia v[], int n, Artigo a[], int nArtigos)
{
    char pesquisa[TAM_NOME];
    int encontrou = 0;
    float prejuizoLoja = 0.0f;

    if (n == 0)
    {
        printf("Nao ha ocorrencias registadas.\n");
        return;
    }

    lerTexto("Nome (ou parte do nome) da loja: ", pesquisa, TAM_NOME);
    printf("\n--- Ocorrencias encontradas para \"%s\" ---\n", pesquisa);

    for (int i = 0; i < n; i++)
    {
        if (contemTexto(v[i].loja, pesquisa))
        {
            float valorOc = calcularValorOcorrencia(a, nArtigos, v[i].id);
            printf("#%d | %s | %02d/%02d/%d %02d:%02d | %s | ",
                   v[i].id, v[i].loja,
                   v[i].datahora.dia, v[i].datahora.mes, v[i].datahora.ano,
                   v[i].datahora.hora, v[i].datahora.minuto,
                   v[i].tipoOcorrencia);
            mostrarEstado(v[i].estado);
            printf(" | Total: %.2f EUR\n", valorOc);
            listarArtigosDaOcorrencia(a, nArtigos, v[i].id);

            prejuizoLoja += valorOc;
            encontrou++;
        }
    }

    if (encontrou == 0)
        printf("Nenhuma ocorrencia encontrada para essa loja.\n");
    else
        printf("\nTotal na loja: %d ocorrencia(s) | Prejuizo estimado: %.2f EUR\n",
               encontrou, prejuizoLoja);
}

/* Mostra estatisticas globais do sistema */
void mostrarEstatisticas(Ocorrencia v[], int n, Artigo a[], int nArtigos)
{
    int porEstado[6] = {0}; /* indices 1 a 5 correspondem as constantes ESTADO_* */
    int artigosRecuperados = 0;
    int totalUnidades = 0;
    float valorTotalRoubado = 0.0f;
    float valorTotalRecuperado = 0.0f;

    for (int i = 0; i < n; i++)
    {
        if (v[i].estado >= ESTADO_PARTICIPADA && v[i].estado <= ESTADO_CANCELADA)
            porEstado[v[i].estado]++;
    }

    for (int i = 0; i < nArtigos; i++)
    {
        float subtotal = a[i].valorEstimado * a[i].quantidadeRoubada;
        valorTotalRoubado += subtotal;
        totalUnidades += a[i].quantidadeRoubada;

        if (a[i].recuperado)
        {
            artigosRecuperados++;
            valorTotalRecuperado += subtotal;
        }
    }

    printf("\n=========== ESTATISTICAS DO SISTEMA ===========\n");
    printf("Total de ocorrencias: %d\n", n);
    printf("  - Participadas:     %d\n", porEstado[ESTADO_PARTICIPADA]);
    printf("  - Em Investigacao:  %d\n", porEstado[ESTADO_EM_INVESTIGACAO]);
    printf("  - Resolvidas:       %d\n", porEstado[ESTADO_RESOLVIDA]);
    printf("  - Sem Resolucao:    %d\n", porEstado[ESTADO_SEM_RESOLUCAO]);
    printf("  - Canceladas:       %d\n", porEstado[ESTADO_CANCELADA]);
    printf("-----------------------------------------------\n");
    printf("Total de registos de artigos: %d (%d unidades)\n", nArtigos, totalUnidades);
    if (nArtigos > 0)
    {
        float perc = (artigosRecuperados * 100.0f) / nArtigos;
        printf("Artigos recuperados:          %d / %d (%.1f%%)\n",
               artigosRecuperados, nArtigos, perc);
    }
    else
    {
        printf("Artigos recuperados:          0 / 0 (0.0%%)\n");
    }
    printf("Valor total roubado:          %.2f EUR\n", valorTotalRoubado);
    printf("Valor total recuperado:       %.2f EUR\n", valorTotalRecuperado);
    printf("Prejuizo ainda por recuperar: %.2f EUR\n",
           valorTotalRoubado - valorTotalRecuperado);
    printf("===============================================\n");
}
