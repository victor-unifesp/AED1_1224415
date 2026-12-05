/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Victor da Veiga Amaral Lopes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 05/12/2026
Objetivo    : Contar o total de diamantes (<>) extraídos de uma expressão utilizando pilha encadeada
Dificuldade : Gerenciamento de memória da pilha entre múltiplos casos de teste e contagem de pares
Uso de IA   : Revisão da inicialização da cabeça da pilha e correção da reinicialização do contador
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct cel {
	char valor;
	struct cel *prox;
};
typedef struct cel cel;

void Inserecomeco(cel *cabeca, char c) {

    cel* novo = (cel*)malloc(sizeof(cel));
    novo->valor = c;
    novo->prox = cabeca->prox;
    cabeca->prox = novo;

}

void Desempilha(cel *cabeca) {
    if(cabeca->prox==NULL){
        return;
    }
    cel* atual = cabeca->prox;
    cabeca->prox = atual->prox;
    free(atual);
    
}
void Libera(cel* cabeca){
    
    cel* atual=cabeca->prox;

    cel* liberado;
    
    while(atual!=NULL){
        liberado=atual;
        atual=atual->prox;
        free(liberado);
    }
    
    cabeca->prox=NULL;
    
}

int main() {
    cel *cabeca = (cel *) malloc(sizeof(cel));
    cabeca->prox = NULL;
    
    char vetor[1001];
    int diamantes=0;
    
    int n;
    scanf("%d", &n);
    
    while(n>0){
        scanf("%s", vetor);
        int tamanho = strlen(vetor);
        for(int i = 0 ; i<tamanho; i++){
            if(vetor[i]=='<') Inserecomeco(cabeca, vetor[i]);
            if((vetor[i]=='>') && cabeca->prox != NULL){
                Desempilha(cabeca);
                diamantes++;
            }
        }
        printf("%d\n", diamantes);
        diamantes = 0;
        Libera(cabeca);
        n--;
    }
    free(cabeca);
    return 0;
}
