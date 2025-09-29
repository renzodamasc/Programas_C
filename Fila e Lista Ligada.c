/*Um mercado possui 1 caixa de pagamento em que os clientes são
atendidos por ordem de chegada na fila. No início, a fila está vazia.
C clientes estão a efetuar compras neste supermercado. Cada
cliente é identificado por um nome, um tempo de chegada (em
segundos) ao caixa e número de produtos para pagar. Um cliente
com P produtos demora 10+P*K segundos a ser atendido na
caixa, onde K é uma constante que define quantos segundos o
operador da caixa demora a registrar um único produto, e 10 é o
tempo constante necessário para o cliente efetuar o pagamento.
- Entrada: A primeira linha contém um inteiro que representa K, a rapidez de
atendimento da caixa. A segunda linha contém um inteiro C, o número de clientes.
Seguem-se C linhas, cada uma contendo a descrição de um cliente no formato
"NOME SEGUNDO_CHEGADA NUMERO_PRODUTOS", onde NOME, é uma
sequência contíguas de caracteres (sem espaços) e SEGUNDO_CHEGADA e
NUMERO_PRODUTOS números inteiros indicando, respectivamente, o segundo de
chegada e o número de produtos do cliente. É garantido que os clientes são
informados por ordem estritamente crescente do segundo de chegada. As
informações sobre cada cliente devem ser armazenadas em uma estrutura de fila.
- Saída: Devem ser escritas C linhas, uma por cada cliente, no formato 
"NOME TEMPO_CHEGADA TEMPO_SAIDA", onde o TEMPO_SAIDA é o segundo onde 
o cliente termina o seu atendimento. Após todos os dados de entrada terem sido 
informados pelo usuário, a saída deve ir sendo escrita conforme os elementos 
forem sendo retirados da fila.
*/

#include <stdio.h>
#include <stdlib.h>
#define MAX 120
#define true 1
#define false 0

typedef int bool;

typedef int TIPOCHAVE;

typedef struct {
    TIPOCHAVE chave;
    char nome[MAX];
    int tempo_chegada;
    int tempo_saida;
    int produtos;
} REGISTRO;

typedef struct aux {
    REGISTRO reg;
    struct aux* prox;
} ELEMENTO;

typedef ELEMENTO* PONT;

typedef struct {
    PONT inicio;
    PONT fim;
} FILA;

void inicializarFila(FILA* f) {
    f->inicio = NULL;
    f->fim = NULL;
}

int tamanho(FILA* f) {
    PONT end = f->inicio;
    int tam = 0;
    
    while (end != NULL) {
        tam++;
        end = end->prox; 
    }

    return tam; 
}

void exibirFila(FILA* f) {
    PONT end = f->inicio;
    
    printf("Fila: \" ");
    while (end != NULL) {
        printf("%s ", end->reg.nome);
        printf("%d ", end->reg.tempo_chegada);
        printf("%d ", end->reg.tempo_saida);
        end = end->prox; 
    }
    printf("\"\n"); 
}

bool inserirNaFila(FILA* f,REGISTRO reg) {
    PONT novo = (PONT) malloc(sizeof(ELEMENTO));
    
    novo->reg = reg;
    novo->prox = NULL;
    
    if (f->inicio==NULL) f->inicio = novo;
    else f->fim->prox = novo;
    
    f->fim = novo;
    
    return true;
}

bool excluirDaFila(FILA* f, REGISTRO* reg) {
    if (f->inicio==NULL) return false;

    *reg = f->inicio->reg;
    PONT apagar = f->inicio;
    f->inicio = f->inicio->prox;

    free(apagar);

    if (f->inicio == NULL) f->fim = NULL;

    return true; 
}

void reinicializarFila(FILA* f) {
    PONT end = f->inicio;
 
    while (end != NULL) {
        PONT apagar = end;
        end = end->prox;
        free(apagar);
    }
 
    f->inicio = NULL;
    f->fim = NULL;
}

int main(){
    REGISTRO cliente;
    FILA fila;
    int C;
    int K;

    printf("Digite a rapidez que o(a) caixa passa os produtos: ");
    scanf("%d", &K);

    printf("\nDigite a quantidade de clientes na fila do caixa: ");
    scanf("%d", &C);

    inicializarFila(&fila);

    for(int indice = 0; indice < C; indice++){
        printf("\nDados do cliente: ");
        scanf("%s %d %d", cliente.nome, &cliente.tempo_chegada, &cliente.produtos);
        inserirNaFila(&fila, cliente);
    }

    atendimentoFila(&fila, K);

    exibirFila(&fila);

    return 0;
}

void atendimentoFila(FILA *f, int tempo_caixa){
    PONT cliente = f->inicio;
    int atendimento;
    int espera = 0;

    while(cliente != NULL){
        atendimento = 10 + (cliente->reg.produtos * tempo_caixa);

        cliente->reg.tempo_saida = cliente->reg.tempo_chegada + atendimento + espera;

        if(cliente->prox != NULL){
            if(cliente->reg.tempo_saida > cliente->prox->reg.tempo_chegada){
                espera = (cliente->reg.tempo_saida) - (cliente->prox->reg.tempo_chegada);
            } else espera = 0;
        }
        cliente = cliente->prox;
    }

    cliente = NULL;
    free(cliente);
}