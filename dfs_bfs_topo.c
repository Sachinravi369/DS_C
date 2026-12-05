#include <stdio.h>

#define MAX 20

int V;
int adj[MAX][MAX] = {0};

void addDirectedEdge(int u, int v) {
    adj[u][v] = 1;
}

/* Recursive DFS */
void dfsRecursiveUtil(int v, int visited[]) {
    visited[v] = 1;
    printf("%d ", v);

    for (int i = 0; i < V; i++) {
        if (adj[v][i] && !visited[i]) {
            dfsRecursiveUtil(i, visited);
        }
    }
}

void dfsRecursive(int start) {
    int visited[MAX] = {0};
    printf("DFS Recursive (%d): ", start);
    dfsRecursiveUtil(start, visited);
    printf("\n");
}

/* Iterative DFS using an explicit stack */
void dfsIterative(int start) {
    int visited[MAX] = {0};
    int stack[MAX], top = -1;

    stack[++top] = start;
    printf("DFS Iterative (%d): ", start);

    while (top >= 0) {
        int v = stack[top--];

        if (visited[v]) {
            continue;
        }
        visited[v] = 1;
        printf("%d ", v);

        for (int i = 0; i < V; i++) {
            if (adj[v][i] && !visited[i]) {
                stack[++top] = i;
            }
        }
    }
    printf("\n");
}

void bfs(int start) {
    int visited[MAX] = {0};
    int queue[MAX], front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    printf("BFS (%d): ", start);
    while (front < rear) {
        int v = queue[front++];
        printf("%d ", v);

        for (int i = 0; i < V; i++) {
            if (adj[v][i] && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
    printf("\n");
}

/* Kahn's Algorithm for Topological Ordering on a DAG */
void topologicalSortKahn(void) {
    int inDegree[MAX] = {0};
    for (int u = 0; u < V; u++) {
        for (int v = 0; v < V; v++) {
            if (adj[u][v]) {
                inDegree[v]++;
            }
        }
    }

    int queue[MAX], front = 0, rear = 0;
    for (int i = 0; i < V; i++) {
        if (inDegree[i] == 0) {
            queue[rear++] = i;
        }
    }

    int topo[MAX], idx = 0;
    while (front < rear) {
        int u = queue[front++];
        topo[idx++] = u;

        for (int v = 0; v < V; v++) {
            if (adj[u][v]) {
                inDegree[v]--;
                if (inDegree[v] == 0) {
                    queue[rear++] = v;
                }
            }
        }
    }

    if (idx != V) {
        printf("Topological sort not possible: graph contains a cycle.\n");
        return;
    }

    printf("Topological Order: ");
    for (int i = 0; i < idx; i++) {
        printf("%d ", topo[i]);
    }
    printf("\n");
}

int main(void) {
    int E, u, v, start;

    printf("Enter number of vertices (1 to %d): ", MAX);
    if (scanf("%d", &V) != 1 || V <= 0 || V > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter number of directed edges: ");
    if (scanf("%d", &E) != 1 || E < 0) {
        printf("Invalid number of edges.\n");
        return 1;
    }

    printf("Enter directed edges (u v) meaning u -> v:\n");
    for (int i = 0; i < E; i++) {
        scanf("%d %d", &u, &v);
        if (u >= 0 && u < V && v >= 0 && v < V) {
            addDirectedEdge(u, v);
        }
    }

    printf("Enter start vertex for DFS/BFS (0 to %d): ", V - 1);
    scanf("%d", &start);
    if (start >= 0 && start < V) {
        dfsRecursive(start);
        dfsIterative(start);
        bfs(start);
    }

    topologicalSortKahn();

    return 0;
}
