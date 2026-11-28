#include <stdio.h>

#define MAX 20

int n, adj[MAX][MAX] = {0};

void topologicalSort(void) {
    int indegree[MAX] = {0};
    int queue[MAX], front = 0, rear = 0;
    int topo[MAX], count = 0;

    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            if (adj[u][v] == 1) {
                indegree[v]++;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0) {
            queue[rear++] = i;
        }
    }

    while (front < rear) {
        int u = queue[front++];
        topo[count++] = u;

        for (int v = 0; v < n; v++) {
            if (adj[u][v] == 1) {
                indegree[v]--;
                if (indegree[v] == 0) {
                    queue[rear++] = v;
                }
            }
        }
    }

    if (count != n) {
        printf("Cycle detected: topological ordering is not possible.\n");
        return;
    }

    printf("Topological Order: ");
    for (int i = 0; i < count; i++) {
        printf("%d ", topo[i]);
    }
    printf("\n");
}

int main(void) {
    int e, u, v;

    printf("Enter number of vertices (1 to %d): ", MAX);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter number of directed edges: ");
    if (scanf("%d", &e) != 1 || e < 0) {
        printf("Invalid number of edges.\n");
        return 1;
    }

    printf("Enter directed edges (u v), meaning u comes before v:\n");
    for (int i = 0; i < e; i++) {
        if (scanf("%d %d", &u, &v) != 2) {
            printf("Invalid edge input.\n");
            return 1;
        }
        if (u >= 0 && u < n && v >= 0 && v < n) {
            adj[u][v] = 1;
        } else {
            printf("Skipping out-of-range edge (%d, %d).\n", u, v);
        }
    }

    topologicalSort();
    return 0;
}