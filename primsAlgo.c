#include <stdio.h>
#include <limits.h>

#define MAX 20
#define INF INT_MAX

int n, cost[MAX][MAX];

void primMST(int start) {
    int inMST[MAX] = {0};
    int parent[MAX];
    int key[MAX];
    int totalCost = 0;

    for (int i = 0; i < n; i++) {
        key[i] = INF;
        parent[i] = -1;
    }

    key[start] = 0;

    for (int count = 0; count < n - 1; count++) {
        int minKey = INF, u = -1;

        for (int v = 0; v < n; v++) {
            if (!inMST[v] && key[v] < minKey) {
                minKey = key[v];
                u = v;
            }
        }

        if (u == -1) {
            printf("Graph is disconnected; spanning tree not possible.\n");
            return;
        }

        inMST[u] = 1;

        for (int v = 0; v < n; v++) {
            if (cost[u][v] != INF && !inMST[v] && cost[u][v] < key[v]) {
                key[v] = cost[u][v];
                parent[v] = u;
            }
        }
    }

    printf("\nEdge   Weight\n");
    for (int i = 0; i < n; i++) {
        if (parent[i] != -1) {
            printf("%d - %d    %d\n", parent[i], i, cost[i][parent[i]]);
            totalCost += cost[i][parent[i]];
        }
    }
    printf("Total Minimum Cost: %d\n", totalCost);
}

int main(void) {
    int e, u, v, w, start;

    printf("Enter number of vertices (1 to %d): ", MAX);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cost[i][j] = INF;
        }
    }

    printf("Enter number of edges: ");
    if (scanf("%d", &e) != 1 || e < 0) {
        printf("Invalid number of edges.\n");
        return 1;
    }

    printf("Enter edges (u v weight), e.g., 0 1 4:\n");
    for (int i = 0; i < e; i++) {
        if (scanf("%d %d %d", &u, &v, &w) != 3) {
            printf("Invalid edge input.\n");
            return 1;
        }
        if (u >= 0 && u < n && v >= 0 && v < n && w >= 0) {
            if (w < cost[u][v]) {
                cost[u][v] = w;
                cost[v][u] = w;
            }
        } else {
            printf("Skipping invalid edge (%d, %d, %d).\n", u, v, w);
        }
    }

    printf("Enter starting vertex (0 to %d): ", n - 1);
    if (scanf("%d", &start) != 1 || start < 0 || start >= n) {
        printf("Invalid starting vertex.\n");
        return 1;
    }

    primMST(start);
    return 0;
}