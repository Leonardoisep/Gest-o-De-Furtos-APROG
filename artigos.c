
#include <stdio.h>
#include "artigos.h"
#include "ocorrencias.h"
#include "validacoes.h"
 
int procurarArtigo(Artigo a[], int n, int id)
{
    int pos = -1;
    for (int i = 0; i < n && pos == -1; i++)
        if (a[i].id == id)
            pos = i;
    return pos;
}
 
/* Apaga o artigo da posicao pos, puxando os seguintes para tras */
void apagarArtigo(Artigo a[], int *n, int pos)
{
    for (int i = pos; i < *n - 1; i++)
      {
        a[i] = a[i + 1];
      }
    (*n)--;
}
 
void adicionarArtigo(Artigo a[], int *n, int *proximoId,
                     Ocorrencia v[], int nOcorrencias)
{
    Artigo novo;
 
    if (*n == MAX_ARTIGOS) 
    {
        printf("Limite de artigos atingido.\n");
        return;
    }
    novo.idOcorrencia = lerInteiro("ID da ocorrencia: ", 1, 1000000);
    if (procurarOcorrencia(v, nOcorrencias, novo.idOcorrencia) == -1)
    {
        printf("Ocorrencia inexistente.\n");
        return;
    }
    lerTexto("Descricao: ", novo.descricao, TAM_NOME);
    novo.valorEstimado = lerValor("Valor estimado (EUR): ");
    novo.quantidadeRoubada = lerInteiro("Quantidade: ", 1, 10000);
    novo.recuperado = 0;
    novo.id = *proximoId;
    (*proximoId)++;
 
    a[*n] = novo;
    (*n)++;
    printf("Artigo %d associado a ocorrencia %d.\n",
           novo.id, novo.idOcorrencia);
}
 
void listarArtigos(Artigo a[], int n)
{
    if (n == 0)
        printf("Nao ha artigos.\n");
  
    for (int i = 0; i < n; i++)
      {
        printf("Artigo %d (ocorrencia %d) | %s | %.2f EUR | qtd %d | ",
               a[i].id, a[i].idOcorrencia, a[i].descricao,
               a[i].valorEstimado, a[i].quantidadeRoubada);
        if (a[i].recuperado)
            printf("Recuperado\n");
        else
            printf("Por recuperar\n");
    }
}
 
void recuperarArtigo(Artigo a[], int n)
{
    int pos = procurarArtigo(a, n, lerInteiro("ID do artigo: ", 1, 1000000));
 
    if (pos == -1)
        printf("Artigo inexistente.\n");
    else if (a[pos].recuperado)
        printf("Ja estava recuperado.\n");
    else 
    {
        a[pos].recuperado = 1;
        printf("Recuperacao registada.\n");
    }
}
 
void removerArtigo(Artigo a[], int *n)
{
    int pos = procurarArtigo(a, *n, lerInteiro("ID do artigo: ", 1, 1000000));
 
    if (pos == -1)
    {
        printf("Artigo inexistente.\n");
        return;
    }
    if (confirmar("Remover? (s/n): "))
    {
        apagarArtigo(a, n, pos);
        printf("Removido.\n");
    }
}
 
/* De tras para a frente, para nao saltar elementos ao apagar */
void removerArtigosDaOcorrencia(Artigo a[], int *n, int idOcorrencia)
{
    for (int i = *n - 1; i >= 0; i--)
        if (a[i].idOcorrencia == idOcorrencia)
            apagarArtigo(a, n, i);
}

/* Lista apenas os artigos associados a uma ocorrencia especifica */
void listarArtigosDaOcorrencia(Artigo a[], int n, int idOcorrencia)
{
    int encontrou = 0;

    for (int i = 0; i < n; i++)
    {
        if (a[i].idOcorrencia == idOcorrencia)
        {
            printf("  Artigo %d | %s | %.2f EUR | qtd %d | %s\n",
                   a[i].id, a[i].descricao, a[i].valorEstimado,
                   a[i].quantidadeRoubada,
                   a[i].recuperado ? "Recuperado" : "Por recuperar");
            encontrou = 1;
        }
    }

    if (!encontrou)
        printf("  (Sem artigos associados a esta ocorrencia.)\n");
}

/* Soma valorEstimado * quantidadeRoubada de todos os artigos da ocorrencia */
float calcularValorOcorrencia(Artigo a[], int n, int idOcorrencia)
{
    float total = 0.0f;

    for (int i = 0; i < n; i++)
    {
        if (a[i].idOcorrencia == idOcorrencia)
            total += a[i].valorEstimado * a[i].quantidadeRoubada;
    }

    return total;
}

/* Devolve 1 se todos os artigos da ocorrencia ja estiverem recuperados, 0 caso contrario */
int todosArtigosRecuperados(Artigo a[], int n, int idOcorrencia)
{
    for (int i = 0; i < n; i++)
    {
        if (a[i].idOcorrencia == idOcorrencia && a[i].recuperado == 0)
            return 0;
    }
    return 1;
}
 
