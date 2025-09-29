/*Altere o método de busca binária para que, a
cada divisão do vetor, ele imprima quantos
elementos foram descartados na busca.
Faça um programa principal para testar a 
função implementada.
Entrada:
Digite a quantidade de elementos do vetor: 5
Digite os elementos do vetor: 1 2 3 4 5
Digite o elemento procurado: 1
Saída:
1a. iteração: 3
2a. iteração: 1
*/

#include <stdio.h>
#include <stdlib.h>

int checa_vetor(int tam, int *pvetor){
    for(int indice = 1; indice < tam; indice++){
        if(*(pvetor + indice - 1) > *(pvetor + indice) || *(pvetor + indice - 1) == *(pvetor + indice)){
            return -1;
        } else continue;
    }
    return 1;
}

int buscaBin(int arr[], int tam, int el){
    int fim = tam-1;
    int ini = 0;
    int descarte;
    int indice = 0;

    while (ini <= fim) {
        int meio = (fim + ini)/2;

        if (arr[meio] < el){ 
            descarte = meio - ini + 1;
            ini = meio + 1;
        } else {
            if (arr[meio] > el){
                descarte = fim - meio + 1;
                fim = meio - 1;
            } else {
                descarte = (meio - ini) + (fim - meio);
                if(descarte == 0){
                    return meio;
                }
                printf("\n%da interacao: %d \n", indice+1, descarte);
                return meio;
            }
        }
        printf("\n%da interacao: %d \n", indice+1, descarte);
        indice++;
    }

    return -1;
}

int main(){
    int n;
    int *vetor;
    int elemento;

    printf("Digite a quantidade de elementos do vetor: ");
    scanf("%d", &n);

    vetor = (int*) malloc(n * sizeof(int));
    if(vetor == NULL){
        printf("\nErro na alocacao de memoria.\n");
        return -1;
    }

    printf("\nDigite os elementos do vetor: ");
    for(int indice = 0; indice < n; indice++){
        printf("\nElemento %d: ", indice+1);
        scanf("%d", &vetor[indice]);
    }

    int termina = checa_vetor(n, vetor);
    if(termina == -1){
        printf("\nErro. Vetor nao esta devidamente ordenado.\n");
        return -1;
    }

    printf("\nDigite o elemento procurado: ");
    scanf("%d", &elemento);

    int confere = buscaBin(vetor, n, elemento);

    if(vetor[confere] == elemento){
        printf("\nO elemento foi achado dentro do vetor.\n");
    } else {
        printf("\nO elemento nao foi achado dentro do vetor.\n");
    }

    return 0;
}