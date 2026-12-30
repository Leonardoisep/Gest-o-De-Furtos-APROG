/* utils.h - prototipos das funcoes de leitura */
void  limparBuffer();
void  lerTexto(char msg[], char s[], int tam);
int   lerInteiro(char msg[], int min, int max);
float lerValor(char msg[]);
int   confirmar(char msg[]);
int   dataValida(int dia, int mes, int ano);
