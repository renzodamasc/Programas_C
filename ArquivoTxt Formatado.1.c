/*Escreva um programa que calcule e informe o
número de vezes que uma determinada palavra
aparece em um arquivo texto. Para testar seu
programa, crie um arquivo em um editor de textos
qualquer. Solicite ao usuário o nome do arquivo a ser
utilizado e a palavra a ser buscada. A busca deve ser
case insensitive (não há diferenciação entre
maiúsculas e minúsculas).
• Para simplificar, considere que o arquivo texto não
conterá nenhum tipo de pontuação.*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 200

void converte_minuscula(char *string, int tamanho){
    for(int indice = 0; indice < tamanho; indice++){
        if(*(string + indice) >= 'A' && *(string + indice) <= 'Z'){
            *(string + indice) += 32;
        } else continue;
    }
}

int main(){
    FILE *arquivo;
    char texto[MAX];
    char palavra[MAX];
    char *nome; 
    int contador;
    int auxiliar = 0;

    printf("Insira o nome do arquivo a ser aberto: ");
    scanf("%s", nome);
    printf("\n");

    arquivo = fopen(nome, "r");

    if(arquivo == NULL){
        printf("Erro na abertura do arquivo. \n");
        return -1;
    }

    printf("Insira a palavra a ser buscada no arquivo: ");
    scanf("%[^\n]", &palavra);
    printf("\n");

    int tamanho2 = strlen(palavra);
    converte_minuscula(palavra, tamanho2);

    printf("Tamanho da palavra: %d\n");

    while(!feof(arquivo)){
        fscanf(arquivo, "%[A-Z a-z] \n", texto);
        printf("O conteudo do arquivo: %s\n", texto);

        int tamanho = strlen(texto);
        converte_minuscula(texto, tamanho);

        printf("O conteudo do arquivo corrigido: ");
        puts(texto);

        printf("Tamanho do texto: %d\n\n", tamanho);

        for(int indice = 0; texto[indice] != '\0' ; indice++){
            contador = 0;

            while(contador < tamanho2 && texto[indice + contador] == palavra[contador]){
                contador++;
            }

            if(contador == tamanho2) 
                auxiliar += contador;
        }
    }
    
    int resposta = 0;
    resposta = (auxiliar/tamanho2);

    if(resposta > 0){
        printf("A palavra %s aparece %d vezes dentro do arquivo. \n", palavra, resposta);
    } else{
        printf("A palavra %s nao aparece nenhuma vez dentro do arquivo. \n", palavra);
    }

    fclose(arquivo);

    return 0;
}