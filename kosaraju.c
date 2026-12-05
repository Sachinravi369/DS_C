#include <stdio.h>
#include <stdlib.h>

#define MAX 50

typedef struct Node {
    int vertex;
    struct Node *next;
} Node;

int V;
Node *adj[MAX] = {NULL};
Node *revAdj[MAX] = {NULL};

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

void addEdge(Node *graph[], int u, int v) {
    Node *newNode = createNode(v);
    newNode->next = graph[u];
    graph[u] = newNode;
}

void buildTranspose(void) {
    for (int u = 0; u < V; u++) {
        for (Node *curr = adj[u]; curr != NULL; curr = curr->next) {
            addEdge(revAdj, curr->vertex, u);
        }
    }
}

void dfsFinishOrder(int v, int visited[], int stack[], int *top) {
    visited[v] = 1;
    for (Node *curr = adj[v]; curr != NULL; curr = curr->next) {
        if (!visited[curr->vertex]) {
            dfsFinishOrder(curr->vertex, visited, stack, top);
        }
    }
    stack[(*top)++] = v;
}

void dfsCollectSCC(int v, int visited[]) {
    visited[v] = 1;
    printf("%d ", v);
    for (Node *curr = revAdj[v]; curr != NULL; curr = curr->next) {
        if (!visited[curr->vertex]) {
            dfsCollectSCC(curr->vertex, visited);
        }
    }
}

void kosarajuSCC(void) {
    int visited[MAX] = {0};
    int stack[MAX], top = 0;

    /* Step 1: Order vertices by finishing time in original graph */
    for (int i = 0; i < V; i++) {
        if (!visited[i]) {
            dfsFinishOrder(i, visited, stack, &top);
        }
    }

    /* Step 2: Build transpose graph */
    buildTranspose();

    /* Step 3: Process vertices in reverse finishing order on transpose graph */
    for (int i = 0; i < V; i++) {
        visited[i] = 0;
    }

    printf("\nStrongly Connected Components:\n");
    int sccCount = 0;
    while (top > 0) {
        int v = stack[--top];
        if (!visited[v]) {
            sccCount++;
            printf("SCC %d: ", sccCount);
            dfsCollectSCC(v, visited);
            printf("\n");
        }
    }
}

void freeGraph(Node *graph[]) {
    for (int i = 0; i < V; i++) {
        Node *curr = graph[i];
        while (curr != NULL) {
            Node *next = curr->next;
            free(curr);
            curr = next;
        }
        graph[i] = NULL;
    }
}

int main(void) {
    int E, u, v;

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
            addEdge(adj, u, v);
        } else {
            printf("Skipping out-of-range edge (%d, %d).\n", u, v);
        }
    }

    kosarajuSCC();

    freeGraph(adj);
    freeGraph(revAdj);
    return 0;
}