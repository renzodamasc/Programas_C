/*Versão recursiva do InsertionSort*/

#include <stdio.h>
#include <stdlib.h>

#define true 1
#define false 0

typedef int bool;

int insertionSort(int tam, int v[]){
    int auxiliar, indice, indice2;
    bool trocado = false;
    for(indice = 1; indice < tam; indice++){
        auxiliar = v[indice];
        indice2 = indice;

        while((indice2 > 0) && (auxiliar < v[indice2-1])){
            v[indice2] = v[indice2-1]; 
            indice2--;
            trocado = true;
        }
        v[indice2] = auxiliar;
    }

    if(trocado == false){
        return -1;
    }

    return insertionSort(tam, v);
}

void mostraInsertionSort(int tam, int v[]){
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

    insertionSort(tam, vetor);

    printf("\nMostrando o vetor arrumado: ");
    mostraInsertionSort(tam, vetor);

    return 0;
}