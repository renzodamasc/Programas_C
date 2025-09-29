/*Versão recursiva do BubbleSort*/

#include <stdio.h>
#include <stdlib.h>

#define true 1
#define false 0

typedef int bool;

int bubbleSort(int tam, int v[]){
    int indice, auxiliar;
    bool trocado = false;
    for(indice = 0; indice < tam; indice++){
        if(v[indice] > v[indice+1]){
            auxiliar = v[indice];
            v[indice] = v[indice+1];
            v[indice+1] = auxiliar;
            trocado = true;
        }
    }
    if(tam < 1 || trocado == false){
        return -1;
    }

    return bubbleSort(tam-1, v);
}

void mostraBubbleSort(int tam, int v[]){
    for(int indice = 0; indice < tam; indice++){
        printf("[%d] ", v[indice]);
    }
}

int main(){
    int tam = 5;
    int vetor[tam];

    printf("Insira os elementos do vetor: ");
    for(int indice = 0; indice < tam; indice++){
        printf("\nElemento %d: ", indice+1);
        scanf("%d", &vetor[indice]);
    }

    bubbleSort(tam, vetor);

    printf("\nMostrando o vetor arrumado: ");
    mostraBubbleSort(tam, vetor);

    return 0;
}