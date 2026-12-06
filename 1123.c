/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Victor da Veiga Amaral Lopes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 06/12/2026
Objetivo    : Encontrar o menor custo de pedágio entre a cidade de origem e o destino respeitando a restrição da rota original
Dificuldade : Modelar as restrições de transição da rota
Uso de IA   : Auxílio na modelagem das restrições
-------------------------------------------------------------------------- */

#include <stdio.h>

#define INF 1000000000

int custo[255][255];
int dist[255];
int visitado[255];

int Dijkstra(int n, int origem, int destino) {
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visitado[i] = 0;
    }
    dist[origem] = 0;

    for (int passo = 0; passo < n; passo++) {
        int u = -1;
        int menor = INF;

        for (int i = 0; i < n; i++) {
            if (visitado[i] == 0 && dist[i] < menor) {
                menor = dist[i];
                u = i;
            }
        }

        if (u == -1) break;
        visitado[u] = 1;

        for (int v = 0; v < n; v++) {
            if (custo[u][v] < INF && dist[u] + custo[u][v] < dist[v]) {
                dist[v] = dist[u] + custo[u][v];
            }
        }
    }

    return dist[destino];
}

int main() {
    int n, m, c, k, u, v, p;

    while (scanf("%d %d %d %d", &n, &m, &c, &k) && (n || m || c || k)) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                custo[i][j] = INF;
            }
        }

        for (int i = 0; i < m; i++) {
            scanf("%d %d %d", &u, &v, &p);

            if (u >= c - 1 || v == u + 1) {
                if (p < custo[u][v]) custo[u][v] = p;
            }
            if (v >= c - 1 || u == v + 1) {
                if (p < custo[v][u]) custo[v][u] = p;
            }
        }

        printf("%d\n", Dijkstra(n, k, c - 1));
    }

    return 0;
}
