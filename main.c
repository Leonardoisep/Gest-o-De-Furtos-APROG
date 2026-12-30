#include <stdio.h>
#include <stdlib.h>
#include "dados.h"
#include "validacoes.h"
#include "ocorrencias.h"
#include "artigos.h"
#include "relatorios.h"
#include "ficheiros.h"

void mostrarMenu()
{
    printf("\n################### GESTAO DE FURTOS ###################\n");
    printf("Escolha uma das opcoes abaixo:\n");
    printf(" 1- Adicionar Ocorrencia\n");
    printf(" 2- Remover Ocorrencia\n");
    printf(" 3- Listar todas as Ocorrencias\n");
    printf(" 4- Listar Ocorrencias ordenadas por data e hora\n");
    printf(" 5- Atualizar estado de uma Ocorrencia\n");
    printf(" 6- Associar Artigo Roubado a uma Ocorrencia\n");
    printf(" 7- Remover Artigo Roubado\n");
    printf(" 8- Listar todos os Artigos Roubados\n");
    printf(" 9- Registar Recuperacao de um Artigo\n");
    printf("10- Pesquisar Ocorrencias por Loja\n");
    printf("11- Ver Estatisticas do Sistema\n");
    printf("12- Guardar Dados em Ficheiro\n");
    printf(" 0- Guardar e Sair\n");
    printf("########################################################\n");
}

int main()
{
    Ocorrencia ocorrencias[MAX_OCORRENCIAS];
    Artigo artigos[MAX_ARTIGOS];
    int totalOcorrencias = 0;
    int totalArtigos = 0;
    int proximoIdOc = 1;
    int proximoIdArt = 1;
    int opcao;

    /* Tenta carregar dados guardados de sessoes anteriores */
    if (carregarDados(ocorrencias, &totalOcorrencias, &proximoIdOc,
                      artigos, &totalArtigos, &proximoIdArt))
    {
        printf("Dados carregados: %d ocorrencia(s) e %d artigo(s).\n",
               totalOcorrencias, totalArtigos);
    }
    else
    {
        printf("Nenhum ficheiro anterior encontrado. A iniciar sistema vazio.\n");
    }

    do
    {
        mostrarMenu();
        opcao = lerInteiro("Opcao: ", 0, 12);

        switch (opcao)
        {
        case 1:
            adicionarOcorrencia(ocorrencias, &totalOcorrencias, &proximoIdOc);
            break;
        case 2:
            removerOcorrencia(ocorrencias, &totalOcorrencias,
                              artigos, &totalArtigos);
            break;
        case 3:
            listarOcorrencias(ocorrencias, totalOcorrencias,
                              artigos, totalArtigos);
            break;
        case 4:
            listarOcorrenciasOrdenadas(ocorrencias, totalOcorrencias,
                                       artigos, totalArtigos);
            break;
        case 5:
            atualizarEstado(ocorrencias, totalOcorrencias,
                            artigos, totalArtigos);
            break;
        case 6:
            adicionarArtigo(artigos, &totalArtigos, &proximoIdArt,
                            ocorrencias, totalOcorrencias);
            break;
        case 7:
            removerArtigo(artigos, &totalArtigos);
            break;
        case 8:
            listarArtigos(artigos, totalArtigos);
            break;
        case 9:
            recuperarArtigo(artigos, totalArtigos);
            break;
        case 10:
            listarOcorrenciasPorLoja(ocorrencias, totalOcorrencias,
                                     artigos, totalArtigos);
            break;
        case 11:
            mostrarEstatisticas(ocorrencias, totalOcorrencias,
                                artigos, totalArtigos);
            break;
        case 12:
            if (guardarDados(ocorrencias, totalOcorrencias, proximoIdOc,
                             artigos, totalArtigos, proximoIdArt))
                printf("Dados guardados com sucesso em '%s'.\n", FICHEIRO_DADOS);
            break;
        case 0:
            if (guardarDados(ocorrencias, totalOcorrencias, proximoIdOc,
                             artigos, totalArtigos, proximoIdArt))
                printf("Dados guardados com sucesso.\n");
            printf("A sair do programa...\n");
            break;
        }
    } while (opcao != 0);

    return 0;
}
