/*Considerando o esqueleto de programa C a seguir, complete seu conteúdo
e teste os resultados de acordo com o seguinte roteiro de atividades:
• a) Pense em duas formas distintas de atribuir o valor 10 para variável
*i. Em seguida, experimente essas duas formas e avalie os resultados.
• b) Sem alterar a declaração da variável notas, como é possível
armazenar nessa variável 5 notas (números entre 0 e 10 com uma casa
decimal) distintas? Implemente o código necessário, leia as cinco
notas do teclado e depois imprima os valores lidos na tela.
• c) Pense como carregar na variável nome o seu primeiro e último
nome usando somente letras minúsculas. Depois pense como alterar
as primeiras letras dos nomes para caracteres maiúsculos. Implemente
esse código e teste os resultados.*/

#include <stdio.h>
#include <stdlib.h>

void insere_nota(float *nota){
    
    for(int indice = 0; indice < 5; indice++){
        
        printf("Nota %d: ", indice+1);
        scanf("%f", nota+indice);
        
        printf("\n");

        
    }
}

int main (){
    int *i, j;
    float *notas;
    char *nome;
    
    j = 10;
    i = &j;
    //ou *i = 10;

    nome = (char *) malloc(50 *  sizeof(char));
    
    if(nome == NULL){
        
        printf("Erro de alocacao de memoria. \n");
        return -1;
    }
    
    notas = (float *) calloc(5, sizeof(float));
    
    if(!notas){
        
        printf("Erro de alocacao de memoria. \n");
        return -1;
    }
    
    printf("Insira as notas do aluno \n");

    insere_nota(notas);

    for(int indice = 0; indice < 5; indice++){
        if(*(notas + indice) < 0 || *(notas + indice) > 10){
            printf("Detectado valor invalido. \n");
            return 0;
        }
    }

    printf("Insira o o nome e sobrenome do aluno (em letras minusculas): ");
    scanf("%s", nome);

    printf("\n");

    *nome -= 32;

    for(int indice = 0; *(nome + indice) != '\0'; indice++){
        if(*(nome + indice) == ' '){
        *(nome + indice + 1) -= 32;
        }
    }
    
    for(int indice = 0; indice < 5; indice++){
        
        printf("Nota %d: %.1f \n", indice + 1, *(notas + indice));
    }
    
    printf("Nome alterado: %s \n", nome);
    
    return 0;
}