/*Faça um programa que recebe como entrada o nome de um arquivo texto e
o nome de um arquivo de saída. Esses dados devem vir da chamada do
programa (via linha de comando). Cada linha do arquivo de entrada possui
colunas de até 80 caracteres. No arquivo de saída, deverá ser escrito o
arquivo de entrada com o conteúdo de cada linha na ordem inversa. Veja
um exemplo:
• Arquivo de entrada:
Hoje eh dia de prova de Prog 2
A prova esta facil
Vou tirar uma boa nota
• Arquivo de saída:
2 gorP ed avorp ed aid he ejoH
licaf atse avorp A
aton aob amu rarit uoV*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 80

int main(){

    FILE *arq2;
    FILE *arq3;
    char *nome = "arquivo3.txt";
    char texto[MAX];
    char otxet[MAX];
    int indice = 0;
    char c;

    arq2 = fopen("C:\\Users\\Cliente\\programas em c\\arquivo2.txt", "r");
    arq3 = fopen(nome, "w+");

    if(arq2 == NULL){
        printf("Arquivo 2 nao pode ser aberto. \n");
        return -1;
    }

    if(arq3 == NULL){
        printf("Arquivo 3 nao pode ser aberto. \n");
        return -1;
    }

    do{
        if(!fgets(texto, MAX, arq2)) break;
        
        int tamanho = strlen(texto);

        if(texto[tamanho - 1] == '\n') tamanho--;

        indice = tamanho - 1;
        for(int i = 0; indice>=0 ; i++){

            otxet[i] = texto[indice];

            indice--;
        }

        otxet[tamanho] = '\0';
        fputs(otxet, arq3);
        fputc('\n', arq3);
    }while(!feof(arq2));

    rewind(arq3);

    printf("Terminada a escrita, agora vem a leitura do arquivo. \n\n");

    while(!feof(arq3)){
        //fgets(otxet, MAX, arq3);
        //puts(otxet);
        c = fgetc(arq3);
        putchar(c);
    }

    fclose(arq2);
    fclose(arq3);

    return 0;
}