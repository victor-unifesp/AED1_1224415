/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Victor da Veiga Amaral Lopes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 06/12/2026
Objetivo    : Identificar e listar em ordem alfabética todos os componentes conexos de um grafo não direcionado
Dificuldade : Implementar busca em profundidade (DFS) recursiva
Uso de IA   : Revisão de leitura de caracteres
-------------------------------------------------------------------------- */

#include <stdio.h>

int matriz[26][26];
int visitado[26];
int grupo[26];

void LimpaGrafo() {
    for (int i = 0; i < 26; i++) {
        visitado[i] = 0;
        for (int j = 0; j < 26; j++) {
            matriz[i][j] = 0;
        }
    }
}

void Criagrafo(char um, char dois) {
    int u = um - 'a';
    int v = dois - 'a';
    matriz[u][v] = 1;
    matriz[v][u] = 1;
}

void Busca(int atual, int vertices) {
    visitado[atual] = 1;
    grupo[atual] = 1;

    for (int prox = 0; prox < vertices; prox++) {
        if (matriz[atual][prox] == 1 && visitado[prox] == 0) {
            Busca(prox, vertices);
        }
    }
}

void ImprimeGrupo(int vertices) {
    for (int j = 0; j < vertices; j++) {
        if (grupo[j] == 1) {
            printf("%c,", j + 'a');
        }
    }
    printf("\n");
}

int AchaConnected(int vertices) {
    int total = 0;

    for (int i = 0; i < vertices; i++) {
        if (visitado[i] == 0) {
            for (int j = 0; j < vertices; j++) {
                grupo[j] = 0;
            }
            Busca(i, vertices);
            ImprimeGrupo(vertices);
            total++;
        }
    }

    return total;
}

int main() {
    int testes, x = 0, vertices, arestas, y;
    char um, dois;

    scanf("%d", &testes);
    while (x < testes) {
        x++;
        LimpaGrafo();
        scanf("%d %d", &vertices, &arestas);
        for (int i = 0; i < arestas; i++) {
            scanf(" %c %c", &um, &dois);
            Criagrafo(um, dois);
        }
        printf("Case #%d:\n", x);
        y = AchaConnected(vertices);
        printf("%d connected components\n\n", y);
    }

    return 0;
}
