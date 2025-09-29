/*Implemente as funções sendo usadas no programa principal a
seguir:
• grava(pFile, N) armazene no arquivo binário
(pFile) valores inteiros de 1 até N, em ordem decrescente.
• recupera(pFile) retorna um ponteiro para uma região
de memória alocada dinamicamente onde são armazenados
todos os dados recuperados a partir do arquivo (pFile)
através de uma única chamada da função fread (todos os
N números armazenados no arquivo).
• exibe_vetor(vetor,N) exibe em tela todos os N
elementos armazenados em vetor.
• modifica(pFile,M) verifica os últimos M números
armazenados no arquivo (pFile) e dentre estes,
substituiu (neste arquivo) os números que forem pares
pelos seus dobros. O intervalo permitido para M é (0,N].
• recupera_exibe(pFile) deve recuperar todos os
números gravados no arquivo (pFile) e exibí-los em
tela.
• No caso das funções tipadas, não esqueça de verificar os
resultados de retorno que indicam erros, conforme pode ser
observado a partir dos testes presentes no programa
principal.*/

#include <stdio.h>
#include <stdlib.h>

int grava(FILE *arquivo, int numero){
    int numero_decresce;
    int contador = 0;

    for(int indice = 0; indice < numero; indice++){
        numero_decresce = numero - indice;

        fwrite(&numero_decresce, sizeof(int), 1, arquivo);

        printf("%d ", numero_decresce);
    
        contador++;
    }
    printf("\n");
    printf("%d \n", contador);

    return contador;
}

int recupera(FILE *arquivo){
    int *numero_exibe;
    int tamanho;

    fseek(arquivo, 0, SEEK_END);

    tamanho = ftell(arquivo);

    printf("Tamanho: %d \n", tamanho);

    fseek(arquivo, 0, SEEK_SET);

    numero_exibe = (int*)malloc(tamanho * sizeof(int));

    fread(numero_exibe, sizeof(int), tamanho, arquivo);

    printf("Recuperando os dados do arquivo: ");
    printf("%d \n", numero_exibe);

    return numero_exibe;
}

void exibe_vetor(int *armazena, int numero){
    for(int indice = 0; indice < numero; indice++){
        printf("%d ", *(armazena + indice));
    }
    printf("\n");
}

int modifica(FILE *arquivo, int limite){
    fseek(arquivo, -limite, SEEK_END);

    int numero;
    int contador = 0;

    while(fread(&numero, sizeof(int), 1, arquivo) == 1){

        if((numero%2) == 0){
            numero = numero/2;
            fseek(arquivo, -1, SEEK_CUR);
            fwrite(&numero, sizeof(int), 1, arquivo);
            contador++;
        } else numero = numero;
    }

    return contador;
}

void recupera_exibe(FILE *arquivo){
    fseek(arquivo, 0, SEEK_END);

    int tamanho = ftell(arquivo);
    
    int *auxiliar;

    auxiliar = (int*)malloc(tamanho * sizeof(int));

    rewind(arquivo);

    fread(auxiliar, sizeof(int), tamanho, arquivo);

    for(int indice = 0; indice < tamanho; indice++){
        printf("%d ", *(auxiliar + indice));
    }
    printf("\n");
}

int main(){
    FILE *pFile;
    int N, M, mod, *vetor;
    char nome_arquivo[100];
    
    printf("Informe o nome do arquivo a ser criado: ");
    gets(nome_arquivo);

    pFile = fopen(nome_arquivo , "wb+");
    
    if (!pFile){ 
        printf("Erro na criacao do arquivo...");
        return -1;
    }

    fseek(pFile, 0, SEEK_SET);

    printf("Informe um numero positivo: ");
    scanf("%d", &N);

    int contador = grava(pFile, N);
   
    if (contador != N){
        printf("\nErro na gravacao do arquivo...");
        return -1;
    } if(contador == N){
        printf("\nFuncao 'grava' funcionando.\n\n");
    }

    vetor = recupera(pFile);
    
    if(vetor == NULL){
        printf("Erro na recuperacao de dados do arquivo...");
        return -1;
    }

    printf("\nFuncao 'recupera' funcionou.\n\n");
    
    exibe_vetor(vetor, N);

    fseek(pFile, 0, SEEK_SET);
    
    printf("\nInforme um numero positivo M correspondente a quantidade de valores a partir do final do arquivo que deseja alterar: "); 
    scanf("%d", &M);

    if(M <= 0 || M > N){
        printf("Numero invalido para M. \n");
        return -1;
    }

    mod = modifica(pFile, M); 
    
    if(mod == -1){
        printf("Valor de M fora do intervalo permitido...");
        return -1;
    }

    if(mod != M){ 
        printf("Erro de leitura e/ou gravacao no arquivo...");
        return -1;
    }

    fseek(pFile, 0, SEEK_SET);
    
    recupera_exibe(pFile);
    
    fclose (pFile);
    
    return 0;
}