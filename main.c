#include <stdio.h>
#include <stdlib.h>
#include "dados.h"

void Mostrarmenu(){
printf("###################GESTAO DE FURTOS###################\n");
printf("Escolha uma das opcoes abaixo:/n");
printf("1- Adicionar Ocorrência");
printf("2- Remover Ocorrência");
printf("3- Listar todas as Ocorrência");
printf("4- Listar Ocorrência por data e hora");
printf("5- Atualizar estado Ocorrência");
printf("6- Associar Artigo Roubado");
printf("7- Remover Artigo Roubado");
printf("8- Listar todos os artigos Roubados");
printf("9- Registar Recuperacao do Artigo");
printf("0- Sair");
}

int main()
{
  Sistema sis = {NULL, 0, NULL, 0};
  int opcao;
  do{
        Mostrarmenu()
        scanf("%d", &opcao);
         switch(opcao)
            case 1
                printf("Opcao 1 em construcao...\n")
                break;
            case 2
                printf("Opcao 2 em construcao...\n")
                break;
            case 3
                printf("Opcao 3 em construcao...\n")
                break;
            case 4
                printf("Opcao 4 em construcao...\n")
                break;
            case 5
                printf("Opcao 5 em construcao...\n")
                break;
            case 6
                printf("Opcao 6 em construcao...\n")
                break;
            case 7
                printf("Opcao 7 em construcao...\n")
                break;
            case 8
                printf("Opcao 8 em construcao...\n")
                break;
            case 9
                printf("Opcao 9 em construcao...\n")
                break;
            case 0
                printf("A sair....\n");
                default
                printf("Opcao invalida!\n")
          } while(opcao != 0);
          free(sis.ocorrencias);
          free(sis.artigos);
}

