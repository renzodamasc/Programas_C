/*Escreva uma função para verificar se uma expressão
matemática tem os parênteses, colchetes e chaves
balanceados e agrupados de forma correta.
Exemplos de expressões incorretas:
- ( (A+B) ou A+B ( ou (A+B−[C+D)
- ) A+B (−C ou (A+B)) −(C+D ou ]A+B (−C
- [A+B (C−D)] ou (A+B* {D/E}) ]
Utilize uma pilha que armazene caracteres em sua solução.
Faça um programa principal que use a função.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

bool estaVazia(PILHA* p) {
    if (p->topo == NULL) return true;
    
    return false;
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
    if ( p->topo == NULL) return false;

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

int confere_expressao(char expressao[]){
    PILHA pilha;
    inicializarPilha(&pilha);

    int tam = strlen(expressao);
    char c;

    for (int indice = 0; indice < tam; indice++) {
        c = expressao[indice];

        if (c == '(' || c == '[' || c == '{') {
            REGISTRO reg = { c };
            inserirElemPilha(&pilha, reg);
        } else if (c == ')' || c == ']' || c == '}') {
            if (estaVazia(&pilha)) {
                return 0;
            }

            REGISTRO topo;
            excluirElemPilha(&pilha, &topo);

            if ((c == ')' && topo.chave != '(') || (c == ']' && topo.chave != '[') || (c == '}' && topo.chave != '{')) {
                return 0;
            }
        }
    }
    return estaVazia(&pilha);
}

int main() {
    char expressao[100];

    printf("Digite a expressao: ");
    fgets(expressao, sizeof(expressao), stdin);

    int tamanho = strlen(expressao);
    if (tamanho > 0 && expressao[tamanho - 1] == '\n') {
        expressao[tamanho - 1] = '\0';
    }

    if(confere_expressao(expressao)) {
        printf("A expressao esta balanceada.\n");
    } else {
        printf("A expressao nao esta balanceada.\n");
    }
    return 0;
}