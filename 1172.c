/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Victor da Veiga Amaral Lopes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 05/12/2026
Objetivo    : Ler um vetor de 10 inteiros e substituir valores menores ou iguais a zero por 1 sem utilizar colchetes
Dificuldade : Manipulação e acesso aos elementos do vetor exclusivamente via aritmética de ponteiros
Uso de IA   : Revisão de sintaxe de aritmética de ponteiros e geração de casos de teste
-------------------------------------------------------------------------- */

#include <stdlib.h>
#include <stdio.h>

int main()
{
    int *x = (int *) malloc(10 * sizeof(int));
    for(int i = 0; i<10; i++){
        scanf("%d", x+i);
        if(*(x+i) <= 0) *(x+i) = 1;
        printf("X[%d] = %d\n", i, *(x+i));
    }
    free(x);
    return 0;
}
