/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Victor da Veiga Amaral Lopes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 06/12/2026
Objetivo    : Implementar uma Árvore Binária de Busca (ABP) dinâmica para inteiros com inserção, busca, remoção e percursos
Dificuldade : Implementar a remoção de nós substituindo casos de dois filhos pelo predecessor (maior elemento da subárvore esquerda)
Uso de IA   : Auxílio na lógica recursiva de remoção na ABP e ajuste do tratamento de casos com um ou dois filhos
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct cel {
    int valor;
    struct cel *dir;
    struct cel *esq;
} cel;

cel* CriaNovo(int valor) {
    cel *novo = (cel*)malloc(sizeof(cel));
    if (novo == NULL) exit(1);
    novo->valor = valor;
    novo->dir = NULL;
    novo->esq = NULL;
    return novo;
}

cel* inserir(cel *raiz, int valor) {
    if (raiz == NULL) {
        return CriaNovo(valor);
    }

    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = inserir(raiz->dir, valor);
    }

    return raiz;
}

int x;

void Erd(cel *r) {
    if (r != NULL) {
        Erd(r->esq);
        if (x == 0) {
            printf(" ");
        }
        printf("%d", r->valor);
        x = 0;
        Erd(r->dir);
    }
}

void Red(cel *r) {
    if (r != NULL) {
        if (x == 0) {
            printf(" ");
        }
        printf("%d", r->valor);
        x = 0;
        Red(r->esq);
        Red(r->dir);
    }
}

void Edr(cel *r) {
    if (r != NULL) {
        Edr(r->esq);
        Edr(r->dir);
        if (x == 0) {
            printf(" ");
        }
        printf("%d", r->valor);
        x = 0;
    }
}

void LiberaArvore(cel *r) {
    if (r != NULL) {
        LiberaArvore(r->esq);
        LiberaArvore(r->dir);
        free(r);
    }
}

void Busca(int k, cel *r) {
    if (r == NULL) {
        printf("%d nao existe\n", k);
        return;
    }
    if (r->valor == k) {
        printf("%d existe\n", k);
        return;
    }
    if (r->valor > k) {
        Busca(k, r->esq);
    } else {
        Busca(k, r->dir);
    }
}

cel *RemoveRaiz(cel *r) {
    cel *p, *q;
    if (r->esq == NULL) {
        q = r->dir;
    } else if (r->dir == NULL) {
        q = r->esq;
    } else {
        p = r;
        q = r->esq;
        while (q->dir != NULL) {
            p = q;
            q = q->dir;
        }
        if (p != r) {
            p->dir = q->esq;
            q->esq = r->esq;
        }
        q->dir = r->dir;
    }
    free(r);
    return q;
}

cel *Remove(cel *r, int k) {
    if (r == NULL) return NULL;
    if (k < r->valor) {
        r->esq = Remove(r->esq, k);
    } else if (k > r->valor) {
        r->dir = Remove(r->dir, k);
    } else {
        return RemoveRaiz(r);
    }
    return r;
}

int main() {
    char Info[20];
    int valor;
    cel *raiz = NULL;

    while (scanf("%s", Info) != EOF) {
        if (strcmp(Info, "I") == 0) {
            scanf(" %d", &valor);
            raiz = inserir(raiz, valor);
        }
        if (strcmp(Info, "PREFIXA") == 0) {
            x = 1;
            Red(raiz);
            printf("\n");
        }
        if (strcmp(Info, "INFIXA") == 0) {
            x = 1;
            Erd(raiz);
            printf("\n");
        }
        if (strcmp(Info, "POSFIXA") == 0) {
            x = 1;
            Edr(raiz);
            printf("\n");
        }
        if (strcmp(Info, "P") == 0) {
            scanf(" %d", &valor);
            Busca(valor, raiz);
        }
        if (strcmp(Info, "R") == 0) {
            scanf(" %d", &valor);
            raiz = Remove(raiz, valor);
        }
    }
    LiberaArvore(raiz);
    return 0;
}
