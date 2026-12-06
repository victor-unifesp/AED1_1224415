/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Victor da Veiga Amaral Lopes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 05/12/2026
Objetivo    : Construir e exibir matrizes quadradas dinamicamente alocadas com elementos 2^(i+j) alinhados à direita
Dificuldade : Alocação e liberação dinâmica de matrizes e formatação dinâmica da largura de impressão
Uso de IA   : Revisão dos índices dos laços e explicação da formatação de alinhamento com %*d
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main(){
    int x;
    
    scanf("%d", &x);
    while(x!=0){
        int** matriz= (int**) malloc(x*sizeof(int*));
        for(int i=0; i<x ; i++){
            matriz[i] = (int*) malloc(x*sizeof(int));
        }
        for(int i=0; i<x; i++){
            if(i==0){
                matriz[0][i]=1;
            } 
            else{
                matriz[0][i] = 2*matriz[0][i-1];
            }
        }
        for(int i=1; i<x; i++){
            for(int j=0; j<x; j++){
                matriz[i][j] = 2*matriz[i-1][j];
            }
        }
        int maior = matriz[x - 1][x - 1];
        int digitos = 0;
        while (maior > 0) {
            maior /= 10;
            digitos++;
        }
        for (int i = 0; i < x; i++) {
            for (int j = 0; j < x; j++) {
                if (j == x - 1) printf("%*d", digitos, matriz[i][j]);
                else printf("%*d ", digitos, matriz[i][j]);
            }
            printf("\n");
        }
        printf("\n");
        for(int i=0; i<x ; i++){
            free(matriz[i]);
        }
        free(matriz);
        scanf("%d", &x);
    }
    return 0;
}
