/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Victor da Veiga Amaral Lopes
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 06/12/2026
Objetivo    : Calcular o total de movimentos para desenhar um labirinto retornando ao início
Dificuldade : Evitar a contagem duplicada de arestas repetidas
Uso de IA   : Explicação da modelagem via matriz de adjacência
-------------------------------------------------------------------------- */

#include <stdio.h>

int main() {
    int t, inicio, v, a, x, y, cont;
    int mat[50][50];

    scanf("%d", &t);
    for (int k = 0; k < t; k++) {
        scanf("%d", &inicio);
        scanf("%d %d", &v, &a);

        for (int i = 0; i < 50; i++) {
            for (int j = 0; j < 50; j++) {
                mat[i][j] = 0;
            }
        }

        cont = 0;
        for (int i = 0; i < a; i++) {
            scanf("%d %d", &x, &y);
            if (mat[x][y] == 0) {
                mat[x][y] = 1;
                mat[y][x] = 1;
                cont++;
            }
        }

        printf("%d\n", cont * 2);
    }

    return 0;
}
