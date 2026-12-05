#include <stdio.h>
#include <stdlib.h>

#define MAX 20

typedef struct Node {
    int vertex;
    struct Node *next;
} Node;

int V;
Node *adj[MAX] = {NULL};

Node *createNode(int v) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}

void addDirectedEdge(int u, int v) {
    Node *newNode = createNode(v);
    newNode->next = adj[u];
    adj[u] = newNode;
}

void dfsUtil(int v, int visited[]) {
    visited[v] = 1;
    printf("%d ", v);

    for (Node *curr = adj[v]; curr != NULL; curr = curr->next) {
        if (!visited[curr->vertex]) {
            dfsUtil(curr->vertex, visited);
        }
    }
}

void dfs(int start) {
    int visited[MAX] = {0};
    printf("DFS (%d): ", start);
    dfsUtil(start, visited);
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

        for (Node *curr = adj[v]; curr != NULL; curr = curr->next) {
            if (!visited[curr->vertex]) {
                visited[curr->vertex] = 1;
                queue[rear++] = curr->vertex;
            }
        }
    }
    printf("\n");
}

/* Kahn's Algorithm for Topological Ordering on a DAG */
void topologicalSortKahn(void) {
    int inDegree[MAX] = {0};
    for (int u = 0; u < V; u++) {
        for (Node *curr = adj[u]; curr != NULL; curr = curr->next) {
            inDegree[curr->vertex]++;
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

        for (Node *curr = adj[u]; curr != NULL; curr = curr->next) {
            int v = curr->vertex;
            inDegree[v]--;
            if (inDegree[v] == 0) {
                queue[rear++] = v;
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

void freeGraph(void) {
    for (int i = 0; i < V; i++) {
        Node *curr = adj[i];
        while (curr != NULL) {
            Node *next = curr->next;
            free(curr);
            curr = next;
        }
        adj[i] = NULL;
    }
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
        dfs(start);
        bfs(start);
    }

    topologicalSortKahn();

    freeGraph();
    return 0;
}