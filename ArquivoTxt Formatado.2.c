/*Você foi contratado para escrever programas para auxiliar o
treinamento dos maratonistas de um país que irão participar
das próximas Olimpíadas. Estes atletas treinam realizando
corridas e medindo seus tempos. A sua primeira tarefa é
escrever um programa que descubra qual atleta obteve o
menor tempo total durante o treinamento. O treinamento
constitui-se de uma série de corridas realizadas durante
diversos dias. Sua tarefa é, sabendo o número de atletas, o
número de corridas que eles fizeram e os tempos de cada
corrida, descobrir qual foi o atleta com o menor tempo total.
Os dados devem ser lidos de um arquivo texto chamado
"tempos.txt".
• Entrada: A primeira linha do arquivo de entrada contém dois inteiros A e
C representando o número de atletas e o número de corridas,
respectivamente. Cada uma das A linhas seguintes contém os C tempos
obtidos por cada atleta nas corridas. Cada tempo será representado por 3
inteiros no formato horas, minutos e segundos. Mesmo quando o tempo
(hora, minuto e/ou segundo) for igual a 0 ele está escrito no arquivo.
Garante-se que não houve dois atletas que obtiveram o mesmo tempo
total para completar o treinamento inteiro e que os tempos fornecidos
estão corretos e dentro do formato exigido.
• Saída: A saída, mostrada na tela, consiste de um único inteiro, que
corresponde ao número do atleta que obteve o menor tempo. Considere
que os atletas são numerados de 1 até A.
• Restrições: A > 0 e C > 0*/

#include <stdio.h>
#include <stdlib.h>
#define MAX 100

struct tempo_corrida{
    int hora;
    int minuto;
    int segundos;
} tempo_corrida;

int main(){

    FILE *corrida;
    struct tempo_corrida t;
    int A, C;
    int tempo[MAX][MAX];
    int minimo;
    int indicador;

    corrida = fopen("arquivotempos.txt", "r");

    if(corrida == NULL){
        printf("Erro na abertura do arquivo corrida. \n");
        return -1;
    }

    fscanf(corrida, "%d %d\n", &A, &C);
    printf("Temos %d corredores e %d corridas. \n", A, C);

    if(A <= 0 || C <= 0){
        printf("Valores invalidos para corredores ou para numero de corridas. \n");
        return -1;
    }

    while(!feof(corrida)){
        for(int indice = 0; indice < A; indice++){
            for(int indice2 = 0; indice2 < C; indice2++){
                fscanf(corrida, "%d %d %d", &t.hora, &t.minuto, &t.segundos);

                printf("O corredor %d tem os seguintes tempos de corrida: %d:%d:%d \n", indice + 1, t.hora, t.minuto, t.segundos);

                tempo[indice][indice2] = 3600*(t.hora) + 60*(t.minuto) + t.segundos;
                
                if(indice2 > 0){
                    tempo[indice][indice2] += tempo[indice][indice2 - 1];
                } else continue;
            }
        }
    }

    for(int indice = 0; indice < A; indice++){
        printf("Tempo total de corrida do corredor %d: %d\n", indice + 1, tempo[indice][C - 1]);
    }
    
    minimo = tempo[0][C - 1];
    indicador = 1;
    for(int indice2 = 0; indice2 < A; indice2++){
        if(minimo < tempo[indice2][C - 1]){
            continue;
        } else{
            minimo = tempo[indice2][C - 1];
            indicador = indice2 + 1;
        }
    }

    printf("O menor tempo eh do corredor %d. \n", indicador);
    
    fclose(corrida);

    return 0;
}