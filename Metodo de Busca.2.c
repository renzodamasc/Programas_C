/*Faça a função void buscaMenorMaiorBin(int
arr[], int tam, int el, int *menor, int *maior) 
que, dado um arranjo arr ordenado com tam
números inteiros e distintos e um inteiro el, atualize o
número de elementos do arranjo que são menores do
que a el em *menor e também o número de elementos
que são maiores do que el em *maior. Sua proposta
de solução deve ser construída usando busca binária.
*/

#include <stdio.h>
#include <stdlib.h>

int checa_vetor(int tamanho, int *pvetor){
    for(int indice = 1; indice < tamanho; indice++){
        if(*(pvetor + indice - 1) > *(pvetor + indice) || *(pvetor + indice - 1) == *(pvetor + indice)){
            return -1;
        } else continue;
    }
    return 1;
}

void buscaMenorMaiorBin(int arr[], int tam, int el, int *menor, int *maior){
    int fim = tam-1;
    int ini = 0;

    while (ini <= fim) {
        int meio = (fim + ini)/2;

        if (arr[meio] < el) {
            *menor +=  meio - ini + 1;
            ini = meio + 1;
        } else {
            if (arr[meio] > el) {
                *maior += fim - meio + 1;
                fim = meio - 1;
            } else {
                *menor += meio - ini;
                *maior += fim - meio;
                ini = fim+1;
            }
        }
    }
}

int main(){
    int tam;
    int elemento;
    int *vetor;
    int maior = 0, menor = 0;
    
    printf("Digite o tamanho do vetor: ");
    scanf("%d", &tam);
    
    vetor = (int *) malloc(tam * sizeof(int));
    if(vetor == NULL){
        printf("\nErro na alocacao de memoria.\n");
        return -1;
    }

    printf("\nDigite os elementos do vetor: ");
    for(int indice = 0; indice < tam; indice++){

        printf("\nElemento %d: ", indice + 1);
        scanf("%d", &vetor[indice]);
    }

    int termina = checa_vetor(tam, vetor);
    if(termina == -1){
        printf("\nErro. Vetor nao esta devidamente ordenado.\n");
        return -1;
    }
    
    printf("\nDigite o elemento que tu deseja buscar: ");
    scanf("%d", &elemento);

    buscaMenorMaiorBin(vetor, tam, elemento, &menor, &maior);
    
    printf("\nMenor: %d  Maior: %d\n", menor, maior);
    
    return 0;
}