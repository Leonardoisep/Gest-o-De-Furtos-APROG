#include <stdio.h>
#include <string.h>
#include "ocorrencias.h"
#include "artigos.h"
#include "validacoes.h"

/* Devolve a posicao da ocorrencia com este ID, ou -1 se nao existir */
int procurarOcorrencia(Ocorrencia v[], int n, int id)
{
    int pos = -1;
    for (int i = 0; i < n && pos == -1; i++)
        if (v[i].id == id)
            pos = i;
    return pos;
}

void mostrarEstado(int estado)
{
    switch (estado) 
    {
        case ESTADO_PARTICIPADA:     printf("Participada"); break;
        case ESTADO_EM_INVESTIGACAO: printf("Em Investigacao"); break;
        case ESTADO_RESOLVIDA:       printf("Resolvida"); break;
        case ESTADO_SEM_RESOLUCAO:   printf("Sem Resolucao"); break;
        case ESTADO_CANCELADA:       printf("Cancelada"); break;
    }
}

void adicionarOcorrencia(Ocorrencia v[], int *n, int *proximoId)
{
    Ocorrencia o;
    int tipo;

    if (*n == MAX_OCORRENCIAS) 
    {
        printf("Limite de ocorrencias atingido.\n");
        return;
    }
    lerTexto ("Loja: ", o.loja, TAM_NOME);

    /* o tipo e texto: o menu evita escritas diferentes */
    tipo = lerInteiro("Tipo (1-Artigo, 2-Varios, 3-Tentativa): ", 1, 3);
    if (tipo == 1)
        strcpy(o.tipoOcorrencia, "Roubo de artigo");
    else if (tipo == 2)
        strcpy(o.tipoOcorrencia, "Roubo de varios artigos");
    else
        strcpy(o.tipoOcorrencia, "Tentativa de roubo");

    /* Repete a leitura da data ate ser uma data real no calendario */
    do
    {
        o.datahora.dia = lerInteiro("Dia: ", 1, 31);
        o.datahora.mes = lerInteiro("Mes: ", 1, 12);
        o.datahora.ano = lerInteiro("Ano: ", 2000, 2100);
        if (!dataValida(o.datahora.dia, o.datahora.mes, o.datahora.ano))
            printf("Data invalida! Introduza uma data real.\n");
    } while (!dataValida(o.datahora.dia, o.datahora.mes, o.datahora.ano));

    o.datahora.hora = lerInteiro("Hora: ", 0, 23);
    o.datahora.minuto = lerInteiro("Minuto: ", 0, 59);

    o.estado = ESTADO_PARTICIPADA;
    o.id = *proximoId;
    (*proximoId)++;             /* o proximo ID sera diferente */

    v[*n] = o;                  /* guarda na primeira posicao livre */
    (*n)++;
    printf("Ocorrencia %d registada.\n", o.id);
}

void listarOcorrencias(Ocorrencia v[], int n, Artigo a[], int nArtigos)
{
    if (n == 0)
    {
        printf("Nao ha ocorrencias.\n");
        return;
    }

    for (int i = 0; i < n; i++)
    {
        float total = calcularValorOcorrencia(a, nArtigos, v[i].id);

        printf("#%d | %s | %02d/%02d/%d %02d:%02d | %s | ",
               v[i].id, v[i].loja,
               v[i].datahora.dia, v[i].datahora.mes, v[i].datahora.ano,
               v[i].datahora.hora, v[i].datahora.minuto,
               v[i].tipoOcorrencia);
        mostrarEstado(v[i].estado);
        printf(" | Total: %.2f EUR\n", total);
    }
}

void atualizarEstado(Ocorrencia v[], int n, Artigo a[], int nArtigos)
{
    int pos = procurarOcorrencia(v, n,
                  lerInteiro("ID da ocorrencia: ", 1, 1000000));
    int novoEstado;

    if (pos == -1)
    {
        printf("Ocorrencia inexistente.\n");
        return;
    }
    printf("Estado atual: ");
    mostrarEstado(v[pos].estado);
    printf("\n1-Participada 2-Em Investigacao 3-Resolvida "
           "4-Sem Resolucao 5-Cancelada\n");

    novoEstado = lerInteiro("Novo estado: ", ESTADO_PARTICIPADA,
                            ESTADO_CANCELADA);

    /* Regra do enunciado: so pode passar a Resolvida se o caso foi solucionado
       ou se todos os artigos roubados tiverem sido recuperados */
    if (novoEstado == ESTADO_RESOLVIDA &&
        !todosArtigosRecuperados(a, nArtigos, v[pos].id))
    {
        printf("Aviso: Ainda existem artigos por recuperar nesta ocorrencia.\n");
        if (!confirmar("O caso foi solucionado por outra via? (s/n): "))
        {
            printf("Alteracao cancelada. Recupere os artigos primeiro.\n");
            return;
        }
    }

    v[pos].estado = novoEstado;
    printf("Estado atualizado.\n");
}

void removerOcorrencia(Ocorrencia v[], int *n, Artigo a[], int *nArtigos)
{
    int id, pos;

    id = lerInteiro("ID da ocorrencia: ", 1, 1000000);
    pos = procurarOcorrencia(v, *n, id);
    if (pos == -1)
    {
        printf("Ocorrencia inexistente.\n");
        return;
    }
    if (!confirmar("Remover a ocorrencia e os seus artigos? (s/n): "))
        return;

    removerArtigosDaOcorrencia(a, nArtigos, id);
    for (int i = pos; i < *n - 1; i++)
        v[i] = v[i + 1];
    (*n)--;
    printf("Removida.\n");
}
