/*Implemente a função posicao que tem o seguinte protótipo:
int posicao(char *substr, char *str);
Esta função deve verificar se a cadeia apontada por
substr está presente na cadeia apontada por str e
retornar a posição em que a sub-cadeia aparece em cadeia
(deve ser retornada a posição em que inicia a primeira
ocorrência, mesmo que a substring se repita na string).
• Faça um programa principal para testar a função
implementada.*/

#include <stdio.h>
#include <stdlib.h>
#define TAM 100

int posicao(char *substr, char *str){
    
    int contador = 0;
    int auxiliar;
    
    for(int indice = 0; *(substr + indice) != '\0'; indice++){
        contador++;
    }
    
    for(int indice2 = 0; *(str + indice2) != '\0'; indice2++){
        auxiliar = 0;
       
        while(auxiliar < contador && *(substr + auxiliar) == *(str + indice2 + auxiliar)){
            auxiliar++;   
        } if(auxiliar == contador){
            return indice2;
        }
    }

    return -1;
}

int main(){
    
    char string[TAM];
    char substring[TAM];
    
    printf("Digite a string desejada: ");
    scanf("%s", string);
    
    printf("\nDigite a substring desejada: ");
    scanf("%s", substring);
    
    int posicao_substr = posicao(substring, string);

    printf("\n");
    
    if(posicao_substr == -1){
        
        printf("Nao ha repeticao da substring na string.\n");
    } else {
        printf("A substring \"%s\" se repete na string principal \"%s\" na posicao %d \n", substring, string, posicao_substr);
    }

    return 0; 
}