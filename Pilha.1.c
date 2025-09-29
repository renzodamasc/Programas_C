/*Faça um programa que calcule o resultado de
uma expressão em notação pós-fixada,
recebida através de um arquivo texto,
utilizando uma pilha.
Seu programa deverá exibir quais operações
estão sendo realizadas e o resultado final.
Exemplo:
Arquivo de Entrada:
6 5 2 3 + 8 * - 3 + *

Saída:
2 + 3 = 5
5 * 8 = 40
5 - 40 = -35
-35 + 3 = -32
6 * -32 = -192
Resultado: -192 */

#include <stdio.h>
#include <stdlib.h>

#define true 1
#define false 0

typedef int bool;

typedef int TIPOCHAVE;

typedef struct {
    TIPOCHAVE chave;
    //outros campos...
} REGISTRO;

typedef struct aux {
    REGISTRO reg;
    struct aux* prox;
} ELEMENTO;

typedef ELEMENTO* PONT;

typedef struct {
    PONT topo;
} PILHA;

void inicializarPilha(PILHA* p) {
    p->topo = NULL;
}

int tamanho(PILHA* p) {
    PONT end = p->topo;

    int tam = 0;

    while (end != NULL) {
        tam++;
        end = end->prox;
    }
    
    return tam; 
}

void exibirPilha(PILHA* p) {
    PONT end = p->topo;

    printf("Pilha: \" ");
    while (end != NULL) {
        printf("%i ", end->reg.chave);
        end = end->prox; 
    }
    
    printf("\"\n"); 
}

bool inserirElemPilha(PILHA* p, REGISTRO reg) {
    PONT novo = (PONT) malloc(sizeof(ELEMENTO));

    novo->reg = reg;
    novo->prox = p->topo;
    p->topo = novo;

    return true;
}

bool excluirElemPilha(PILHA* p, REGISTRO* reg) {
    if (p->topo == NULL) return false;

    *reg = p->topo->reg;
    PONT apagar = p->topo;
    p->topo = p->topo->prox;

    free(apagar);

    return true; 
}

void reinicializarPilha(PILHA* p) {
    PONT apagar;

    PONT posicao = p->topo;
    while (posicao != NULL) {
        apagar = posicao;
        posicao = posicao->prox;
        free(apagar); 
    }
    
    p->topo = NULL; 
}

void calcula(FILE *arq){
    PILHA pilha; 
    REGISTRO numero1, numero2, numero_novo;
    char operador;

    inicializarPilha(&pilha);

    while(fscanf(arq, "%c", &operador) != EOF){
        if(operador >= '0' && operador <= '9'){
            ungetc(operador, arq);

            fscanf(arq, "%d", &numero1.chave);
            inserirElemPilha(&pilha, numero1);
        } else if(operador == '+' || operador == '-' || operador == '/' || operador == '*'){
            excluirElemPilha(&pilha, &numero2);
            excluirElemPilha(&pilha, &numero1);

            switch(operador){
                case '+':
                numero_novo.chave = numero1.chave + numero2.chave;
                break;
                case '-':
                numero_novo.chave = numero1.chave - numero2.chave;
                break;
                case '*':
                numero_novo.chave = numero1.chave * numero2.chave;
                break;
                case '/':
                numero_novo.chave = numero1.chave/numero2.chave;
                break;
            }
            inserirElemPilha(&pilha, numero_novo);
            printf("%d %c %d = %d\n", numero1.chave, operador, numero2.chave, numero_novo.chave);
        }
    }
}

int main(){
    FILE *arquivo;
    PILHA p;

    arquivo = fopen("arquivoposfixada.txt", "r");

    if(arquivo == NULL){
        printf("Erro na abertura do arquivo.\n");
        return -1;
    }

    calcula(arquivo);

    free(arquivo);

    reinicializarPilha(&p);

    return 0;
}