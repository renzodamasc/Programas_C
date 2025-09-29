/*Uma melhoria que pode ser realizada na
implementação do método de ordenação bubble sort
é estabelecer um critério de parada imediato, caso,
em alguma passagem, não houver nenhuma troca.
Reescreba o algoritmo do BubbleSort para efetuar esta melhora.
*/

#include <stdio.h> 
#include <stdlib.h>

#define true 1
#define false 0

typedef int bool;

int bubbleSort(int tam, int v[]){
    int auxiliar, indice, indice2;
    bool troca;
    for(indice = tam-1; indice > 0; indice--){
        troca = false;
        for(indice2 = 0; indice2 < indice; indice2++){
            if(v[indice2] > v[indice2+1]){
                auxiliar = v[indice2+1];
                v[indice2+1] = v[indice2];
                v[indice2] = auxiliar;
                troca = true;
            }
        }
        if(troca == false){
            return -1;
        }
    }

    return 1;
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

    int checa = bubbleSort(tam, vetor);

    printf("\nMostrando o vetor arrumado: ");
    mostraBubbleSort(tam, vetor);

    printf("\nMostrando o checa: %d", checa);

    return 0;
}

//Complexidade p/ melhor caso: O(n)