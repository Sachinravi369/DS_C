#include <stdio.h>

#define MAX 20

int n, adj[MAX][MAX] = {0};
int visited[MAX] = {0};

void dfs(int v) {
    visited[v] = 1;
    printf("%d ", v);

    for (int i = 0; i < n; i++) {
        if (adj[v][i] == 1 && !visited[i]) {
            dfs(i);
        }
    }
}

void displayMatrix() {
    printf("\nAdjacency Matrix:\n   ");
    for (int i = 0; i < n; i++) {
        printf("%2d ", i);
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%2d ", i);
        for (int j = 0; j < n; j++) {
            printf("%2d ", adj[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int e, u, v, start;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter number of edges: ");
    scanf("%d", &e);

    printf("Enter edges (u v), e.g., 0 1:\n");
    for (int i = 0; i < e; i++) {
        scanf("%d %d", &u, &v);
        if (u >= 0 && u < n && v >= 0 && v < n) {
            adj[u][v] = 1;
            adj[v][u] = 1; /* Remove this line for a directed graph */
        }
    }

    displayMatrix();

    printf("\nEnter starting vertex (0 to %d): ", n - 1);
    scanf("%d", &start);

    if (start >= 0 && start < n) {
        printf("DFS Traversal: ");
        dfs(start);
        printf("\n");
    } else {
        printf("Invalid starting vertex.\n");
    }

    return 0;
}