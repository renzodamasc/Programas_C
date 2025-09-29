/*Versão recursiva do SelectionSort*/

#include <stdio.h>
#include <stdlib.h>

#define true 1
#define false 0

typedef int bool;

int selectionSort(int tam, int v[]){
    bool trocado = false;
    int auxiliar, indice, indice2, menor;
    for(indice = 0; indice < tam; indice++){
        menor = indice;
        for(indice2 = indice+1; indice2 < tam; indice2++){
            if(v[indice2] < v[menor]){
                menor = indice2;
                trocado = true;
            }
        }
        auxiliar = v[indice];
        v[indice] = v[menor];
        v[menor] = auxiliar;
    }

    if(trocado == false){
        return -1;
    }

    return selectionSort(tam, v);
}

void mostraSelectionSort(int tam, int v[]){
    for(int indice = 0; indice < tam; indice++){
        printf("[%d] ", v[indice]);
    }
}

int main(){
    int tam = 7;
    int vetor[tam];

    printf("Insira os elementos do vetor: ");
    for(int indice = 0; indice < tam; indice++){
        printf("\nElemento %d: ", indice+1);
        scanf("%d", &vetor[indice]);
    }

    selectionSort(tam, vetor);

    printf("\nMostrando o vetor arrumado: ");
    mostraSelectionSort(tam, vetor);

    return 0;
}