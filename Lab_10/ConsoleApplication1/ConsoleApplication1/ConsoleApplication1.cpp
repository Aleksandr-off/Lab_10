#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <queue>

#define INF 1000000

void BFSD(int** G, int n, int v, int* DIST) {
    for (int i = 0; i < n; i++) {
        DIST[i] = INF;
    }
    std::queue<int> Q;
    Q.push(v);
    DIST[v] = 0;

    while (!Q.empty()) {
        int curr = Q.front();
        Q.pop();

        for (int i = 0; i < n; i++) {
            if (G[curr][i] > 0 && DIST[i] > DIST[curr] + G[curr][i]) {
                Q.push(i);
                DIST[i] = DIST[curr] + G[curr][i];
            }
        }
    }
}

int main() {
    setlocale(LC_ALL, "Rus");
    srand((unsigned int)time(NULL));

    int n;
    double prob;
    printf("Введите количество вершин: ");
    scanf("%d", &n);
    printf("Введите вероятность появления ребер (от 0.0 до 1.0): ");
    setlocale(LC_NUMERIC, "C");
    scanf("%lf", &prob);
    setlocale(LC_ALL, "Rus");

    if (prob < 0.0) prob = 0.0;
    if (prob > 1.0) prob = 1.0;

    int** G = (int**)malloc(n * sizeof(int*));
    int** D_mat = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        G[i] = (int*)calloc(n, sizeof(int));
        D_mat[i] = (int*)malloc(n * sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                G[i][j] = 0;
            }
            else if (j < i) {
                G[i][j] = G[j][i];
            }
            else {
                double r_val = (double)rand() / RAND_MAX;
                if (prob > 0.0 && r_val <= prob) {
                    G[i][j] = rand() % 9 + 1;
                }
            }
        }
    }

    printf("\nМатрица смежности (вероятность %.2f):\n", prob);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%2d ", G[i][j]);
        }
        printf("\n");
    }

    int* isolated = (int*)calloc(n, sizeof(int));
    int has_isolated = 0;
    for (int i = 0; i < n; i++) {
        int degree = 0;
        for (int j = 0; j < n; j++) {
            if (G[i][j] > 0) degree++;
        }
        if (degree == 0) {
            isolated[i] = 1;
            has_isolated = 1;
        }
    }

    if (has_isolated) {
        printf("\nОбнаружены и исключены изолированные вершины: ");
        for (int i = 0; i < n; i++) {
            if (isolated[i]) printf("%d ", i + 1);
        }
        printf("\n");
    }

    for (int i = 0; i < n; i++) {
        if (isolated[i]) {
            for (int j = 0; j < n; j++) D_mat[i][j] = (i == j) ? 0 : INF;
        }
        else {
            BFSD(G, n, i, D_mat[i]);
        }
    }

    int* ecc = (int*)malloc(n * sizeof(int));
    int r = INF, d = -1;
    int disconnected = 0;

    for (int i = 0; i < n; i++) {
        if (isolated[i]) {
            ecc[i] = -1;
            continue;
        }
        int max_d = -1;
        for (int j = 0; j < n; j++) {
            if (isolated[j]) continue;
            if (D_mat[i][j] == INF) {
                max_d = INF;
                disconnected = 1;
                break;
            }
            if (D_mat[i][j] > max_d) max_d = D_mat[i][j];
        }
        ecc[i] = max_d;
        if (ecc[i] != INF) {
            if (ecc[i] < r) r = ecc[i];
            if (ecc[i] > d) d = ecc[i];
        }
    }

    printf("\nМатрица расстояний и эксцентриситеты:\n    |");
    for (int j = 0; j < n; j++) {
        if (!isolated[j]) printf(" %2d", j + 1);
    }
    printf(" | e(v)\n----+");
    for (int j = 0; j < n; j++) {
        if (!isolated[j]) printf("---");
    }
    printf("-+----------\n");

    for (int i = 0; i < n; i++) {
        if (isolated[i]) continue;
        printf(" %2d |", i + 1);
        for (int j = 0; j < n; j++) {
            if (isolated[j]) continue;
            if (D_mat[i][j] == INF) printf("  -");
            else printf(" %2d", D_mat[i][j]);
        }

        if (ecc[i] == INF) {
            printf(" | inf\n");
        }
        else {
            printf(" | %2d", ecc[i]);
            if (!disconnected && d != -1) {
                if (ecc[i] == r && ecc[i] == d) printf(" (R, D)");
                else if (ecc[i] == r) printf(" (R - радиус)");
                else if (ecc[i] == d) printf(" (D - диаметр)");
            }
            printf("\n");
        }
    }

    if (!disconnected && d != -1) {
        printf("\nРадиус r(G) = %d (Центральные вершины: ", r);
        for (int i = 0; i < n; i++) {
            if (!isolated[i] && ecc[i] == r) printf("%d ", i + 1);
        }
        printf(")\nДиаметр D(G) = %d (Периферийные вершины: ", d);
        for (int i = 0; i < n; i++) {
            if (!isolated[i] && ecc[i] == d) printf("%d ", i + 1);
        }
        printf(")\n");
    }
    else {
        printf("\nОставшаяся часть графа несвязная (или все вершины изолированы), радиус и диаметр не определены.\n");
    }

    for (int i = 0; i < n; i++) {
        free(G[i]);
        free(D_mat[i]);
    }
    free(G);
    free(D_mat);
    free(isolated);
    free(ecc);

    return 0;
}
