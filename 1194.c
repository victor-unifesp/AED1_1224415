/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Victor da Veiga Amaral Lopes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 06/12/2026
Objetivo    : Reconstruir uma árvore binária a partir dos percursos prefixo e infixo e imprimir seu percurso posfixo
Dificuldade : Delimitar recursivamente os índices das subárvores esquerda e direita na string infixa a partir da raiz obtida na prefixa
Uso de IA   : Auxílio na estruturação da função recursiva de reconstrução da árvore usando índices e gerenciamento de memória
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    char valor;
    struct cel *dir;
    struct cel *esq;
} cel;

cel* CriaNovo(char valor) {
    cel *novo = (cel*)malloc(sizeof(cel));
    if (novo == NULL) exit(1);
    novo->valor = valor;
    novo->dir = NULL;
    novo->esq = NULL;
    return novo;
}

cel* MontaArvore(char Pre[], char Inf[], int *preIdx, int infIni, int infFim) {
    if (infIni > infFim) {
        return NULL;
    }

    char letraRaiz = Pre[*preIdx];
    (*preIdx)++;
    cel *raiz = CriaNovo(letraRaiz);

    if (infIni == infFim) {
        return raiz;
    }

    int pos = infIni;
    while (Inf[pos] != letraRaiz) {
        pos++;
    }

    raiz->esq = MontaArvore(Pre, Inf, preIdx, infIni, pos - 1);
    raiz->dir = MontaArvore(Pre, Inf, preIdx, pos + 1, infFim);

    return raiz;
}

void Edr(cel *r) {
    if (r != NULL) {
        Edr(r->esq);
        Edr(r->dir);
        printf("%c", r->valor);
    }
}

void LiberaArvore(cel *r) {
    if (r != NULL) {
        LiberaArvore(r->esq);
        LiberaArvore(r->dir);
        free(r);
    }
}

int main() {
    int c, n, preIdx;
    char Pre[55], Inf[55];
    cel *raiz = NULL;

    scanf("%d", &c);
    for (int i = 0; i < c; i++) {
        scanf("%d %s %s", &n, Pre, Inf);
        preIdx = 0;
        raiz = MontaArvore(Pre, Inf, &preIdx, 0, n - 1);
        Edr(raiz);
        printf("\n");
        LiberaArvore(raiz);
        raiz = NULL;
    }

    return 0;
}
