#include <stdio.h>
#include <stdlib.h>

#define MAX 20

typedef struct Node {
    int vertex;
    struct Node *next;
} Node;

int n;
Node *adj[MAX] = {NULL};
int visited[MAX] = {0};

Node *createNode(int v) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}

void addEdge(int u, int v) {
    Node *newNode = createNode(v);
    newNode->next = adj[u];
    adj[u] = newNode;

    /* Remove these 4 lines for a directed graph */
    newNode = createNode(u);
    newNode->next = adj[v];
    adj[v] = newNode;
}

void displayAdjList(void) {
    printf("\nAdjacency List:\n");
    for (int i = 0; i < n; i++) {
        printf("%d:", i);
        for (Node *temp = adj[i]; temp != NULL; temp = temp->next) {
            printf(" -> %d", temp->vertex);
        }
        printf(" -> NULL\n");
    }
}

void dfs(int v) {
    visited[v] = 1;
    printf("%d ", v);

    for (Node *temp = adj[v]; temp != NULL; temp = temp->next) {
        if (!visited[temp->vertex]) {
            dfs(temp->vertex);
        }
    }
}

void freeGraph(void) {
    for (int i = 0; i < n; i++) {
        Node *temp = adj[i];
        while (temp != NULL) {
            Node *next = temp->next;
            free(temp);
            temp = next;
        }
        adj[i] = NULL;
    }
}

int main(void) {
    int e, u, v, start;

    printf("Enter number of vertices (1 to %d): ", MAX);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter number of edges: ");
    if (scanf("%d", &e) != 1 || e < 0) {
        printf("Invalid number of edges.\n");
        return 1;
    }

    printf("Enter edges (u v), e.g., 0 1:\n");
    for (int i = 0; i < e; i++) {
        if (scanf("%d %d", &u, &v) != 2) {
            printf("Invalid edge input.\n");
            freeGraph();
            return 1;
        }
        if (u >= 0 && u < n && v >= 0 && v < n) {
            addEdge(u, v);
        } else {
            printf("Skipping out-of-range edge (%d, %d).\n", u, v);
        }
    }

    displayAdjList();

    printf("\nEnter starting vertex (0 to %d): ", n - 1);
    if (scanf("%d", &start) != 1 || start < 0 || start >= n) {
        printf("Invalid starting vertex.\n");
        freeGraph();
        return 1;
    }

    printf("DFS Traversal: ");
    dfs(start);
    printf("\n");

    freeGraph();
    return 0;
}