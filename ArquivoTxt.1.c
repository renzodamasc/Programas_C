/*Faça um programa que recebe como entrada o nome de um arquivo texto.
Seu programa deve calcular e exibir a quantidade de vezes que cada uma
das vogais aparecem no arquivo (deve ser case insensitive e não precisa
incluir vogais acentuadas na contagem).
• Arquivo de entrada:
Este eh um exemplo de arquivo de entrada
O importante eh contar as vogais
caso uma vogal nao apareca, exibir zero
• Saída em tela:
a 14
e 13
i 5
o 10
u 3*/

#include <stdio.h>
#include <stdlib.h>

int main(){
    
    FILE *pa;
    int c;
    int contador_a = 0;
    int contador_e = 0;
    int contador_i = 0;
    int contador_o = 0;
    int contador_u = 0;
    
    pa = fopen("arquivo.txt", "r");

    if(pa == NULL){

        printf("Arquivo nao pode ser aberto. \n");
        return -1;
    }

    while(!feof(pa)){
        c = fgetc(pa);

        printf("%c", c);

    }

    printf("\n");

    rewind(pa);

    while(!feof(pa)){

        c = fgetc(pa);

        switch(c){
            case 'a':
                contador_a++;
                break;
            case 'A':
                contador_a++;
                break; 
            case 'e':
                contador_e++;
                break;
            case 'E':
                contador_e++;
                break;
            case 'i':
                contador_i++;
                break;
            case 'I':
                contador_i++;
                break;
            case 'o':
                contador_o++;
                break;
            case 'O':
                contador_o++;
                break;
            case 'u':
                contador_u++;
                break;
            case 'U':
                contador_u++;
                break; 
        }
    }
    printf("a %d \ne %d \ni %d \no %d \nu %d \n", contador_a, contador_e, contador_i, contador_o, contador_u);

    fclose(pa);

    return 0;
}