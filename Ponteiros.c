/*Implemente e teste uma função com a seguinte assinatura: void max(int *v, int *n) 
que atualize o valor do argumento passado através do parâmetro n 
com o valor do maior número dentre os n primeiros elementos de um vetor (acessado a partir do ponteiro v)*/

#include <stdio.h>

void max (int *v, int *n){
    
    int auxiliar;
    int maximo;
    
    auxiliar = *n;
    
    maximo = v[0];
    
    for(int indice = 1; indice < auxiliar; indice++){
        
        if (v[indice] >= maximo)
            maximo = v[indice];
        
    }
    
    *n = maximo;

}

int main(){
    
    int vetor[] = {466, 136, 386, 689, 842, 400, 450, 926, 108, 1028, 455, 478, 322, 1976};
    int tamanho = sizeof(vetor)/sizeof(vetor[0]);
    int numero;
    
    printf("Vetor: %d, ", vetor[0]);
    
    for(int indice = 1; indice < tamanho-1; indice++){
        
        printf("%d, ", vetor[indice]);   
        
    }
    
    printf("%d \n", vetor[tamanho-1]);
    
    printf("\nTamanho do vetor: %d \n", tamanho);
    
    printf("\nInsira a quantidade de primeiros vetores que serao lidos: ");
    scanf("%d", &numero);
    
    if(numero > tamanho){
        
        printf("\nContagem maior que o vetor\n");
        
        return 0;
    } if(numero <= 0){
        
        printf("\nContagem menor que o vetor\n");
        return 0;
    }
    
    max(vetor, &numero);
    
    printf("\nnumero = %i \n", numero);
    
    return 0;
}
