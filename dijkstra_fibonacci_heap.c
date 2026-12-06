
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>

#define INF LLONG_MAX

// Adjacency list node
typedef struct AdjNode {
    int vertex;
    int weight;
    struct AdjNode *next;
} AdjNode;

// Graph
typedef struct {
    int V;
    AdjNode **adj;
} Graph;

// Fibonacci Heap Node
typedef struct FibNode {
    int vertex;
    long long key;
    int degree;
    int mark;

    struct FibNode *parent;
    struct FibNode *child;
    struct FibNode *left;
    struct FibNode *right;
} FibNode;

// Fibonacci Heap
typedef struct {
    FibNode *min;
    int n;
} FibHeap;

// Create graph
Graph* createGraph(int V) {
    Graph *g = malloc(sizeof(Graph));

    g->V = V;
    g->adj = calloc(V, sizeof(AdjNode*));

    return g;
}

// Add undirected weighted edge
void addEdge(Graph *g, int u, int v, int w) {
    AdjNode *newNode = malloc(sizeof(AdjNode));

    newNode->vertex = v;
    newNode->weight = w;
    newNode->next = g->adj[u];
    g->adj[u] = newNode;

    newNode = malloc(sizeof(AdjNode));

    newNode->vertex = u;
    newNode->weight = w;
    newNode->next = g->adj[v];
    g->adj[v] = newNode;
}

// Create Fibonacci heap
FibHeap* createHeap() {
    FibHeap *h = malloc(sizeof(FibHeap));

    h->min = NULL;
    h->n = 0;

    return h;
}

// Create Fibonacci heap node
FibNode* createFibNode(int vertex, long long key) {
    FibNode *x = malloc(sizeof(FibNode));

    x->vertex = vertex;
    x->key = key;
    x->degree = 0;
    x->mark = 0;

    x->parent = NULL;
    x->child = NULL;

    x->left = x;
    x->right = x;

    return x;
}

// Insert node into root list
void addRoot(FibHeap *h, FibNode *x) {
    x->parent = NULL;
    x->mark = 0;

    if (h->min == NULL) {
        x->left = x;
        x->right = x;
        h->min = x;
    } else {
        x->left = h->min;
        x->right = h->min->right;

        h->min->right->left = x;
        h->min->right = x;

        if (x->key < h->min->key)
            h->min = x;
    }
}

// Remove node from circular doubly linked list
void removeNode(FibNode *x) {
    x->left->right = x->right;
    x->right->left = x->left;

    x->left = x;
    x->right = x;
}

// Insert a vertex into Fibonacci heap
void insert(FibHeap *h, FibNode *x) {
    addRoot(h, x);
    h->n++;
}

// Link one tree under another
void linkTrees(FibHeap *h, FibNode *y, FibNode *x) {
    removeNode(y);

    y->parent = x;
    y->mark = 0;

    if (x->child == NULL) {
        x->child = y;
        y->left = y;
        y->right = y;
    } else {
        y->left = x->child;
        y->right = x->child->right;

        x->child->right->left = y;
        x->child->right = y;
    }

    x->degree++;
}

// Consolidate trees of equal degree
void consolidate(FibHeap *h) {
    int n = h->n;

    FibNode **A = calloc(n + 2, sizeof(FibNode*));
    FibNode **roots = malloc((n + 1) * sizeof(FibNode*));

    int count = 0;

    if (h->min == NULL) {
        free(A);
        free(roots);
        return;
    }

    // Save current root list
    FibNode *w = h->min;
    FibNode *x = w;

    do {
        roots[count++] = x;
        x = x->right;
    } while (x != w);

    // Combine trees having equal degree
    for (int i = 0; i < count; i++) {
        x = roots[i];

        if (x->parent != NULL)
            continue;

        int d = x->degree;

        while (A[d] != NULL) {
            FibNode *y = A[d];

            if (x->key > y->key) {
                FibNode *temp = x;
                x = y;
                y = temp;
            }

            A[d] = NULL;

            linkTrees(h, y, x);

            d++;
        }

        A[d] = x;
    }

    // Find new minimum root
    h->min = NULL;

    for (int i = 0; i < n + 2; i++) {
        if (A[i] != NULL) {
            if (h->min == NULL ||
                A[i]->key < h->min->key) {
                h->min = A[i];
            }
        }
    }

    free(A);
    free(roots);
}

// Extract minimum node
FibNode* extractMin(FibHeap *h) {
    FibNode *z = h->min;

    if (z == NULL)
        return NULL;

    // Move all children of z to root list
    while (z->child != NULL) {
        FibNode *x = z->child;

        if (x->right == x)
            z->child = NULL;
        else {
            z->child = x->right;
            removeNode(x);
        }

        z->degree--;

        addRoot(h, x);
    }

    // Remove minimum node
    if (z->right == z) {
        h->min = NULL;
    } else {
        FibNode *next = z->right;

        removeNode(z);
        h->min = next;
    }

    h->n--;

    if (h->min != NULL)
        consolidate(h);

    z->parent = NULL;
    z->child = NULL;
    z->left = z;
    z->right = z;

    return z;
}

// Cut a node from its parent
void cut(FibHeap *h, FibNode *x, FibNode *y) {
    if (x->right == x) {
        y->child = NULL;
    } else {
        if (y->child == x)
            y->child = x->right;

        removeNode(x);
    }

    y->degree--;

    addRoot(h, x);
}

// Cascading cut
void cascadingCut(FibHeap *h, FibNode *y) {
    FibNode *z = y->parent;

    if (z != NULL) {
        if (y->mark == 0) {
            y->mark = 1;
        } else {
            cut(h, y, z);
            cascadingCut(h, z);
        }
    }
}

// Decrease key operation
void decreaseKey(FibHeap *h, FibNode *x, long long newKey) {
    if (x == NULL || newKey > x->key)
        return;

    x->key = newKey;

    FibNode *y = x->parent;

    if (y != NULL && x->key < y->key) {
        cut(h, x, y);
        cascadingCut(h, y);
    }

    if (h->min == NULL || x->key < h->min->key)
        h->min = x;
}

// Dijkstra's algorithm
void dijkstra(Graph *g, int source) {
    int V = g->V;

    long long *dist = malloc(V * sizeof(long long));
    int *parent = malloc(V * sizeof(int));
    int *visited = calloc(V, sizeof(int));

    FibNode **nodes = malloc(V * sizeof(FibNode*));

    FibHeap *heap = createHeap();

    // Initialize distances and insert vertices
    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;

        nodes[i] = createFibNode(i, INF);
    }

    dist[source] = 0;
    nodes[source]->key = 0;

    for (int i = 0; i < V; i++)
        insert(heap, nodes[i]);

    printf("\nRunning Dijkstra's Algorithm...\n");

    // Process vertices
    while (heap->min != NULL) {
        FibNode *u = extractMin(heap);

        int vertex = u->vertex;

        // Remaining vertices are unreachable
        if (u->key == INF)
            break;

        visited[vertex] = 1;

        // Relax adjacent edges
        AdjNode *temp = g->adj[vertex];

        while (temp != NULL) {
            int v = temp->vertex;
            int weight = temp->weight;

            if (!visited[v] &&
                dist[vertex] <= LLONG_MAX - weight &&
                dist[vertex] + weight < dist[v]) {

                dist[v] = dist[vertex] + weight;
                parent[v] = vertex;

                // Decrease key operation
                decreaseKey(heap, nodes[v], dist[v]);
            }

            temp = temp->next;
        }
    }

    // Display shortest distances
    printf("\nShortest Distances from Source %d:\n", source);

    for (int i = 0; i < V; i++) {
        if (dist[i] == INF)
            printf("Vertex %d : Unreachable\n", i);
        else
            printf("Vertex %d : %lld\n", i, dist[i]);
    }

    // Display unreachable vertices
    printf("\nUnreachable Vertices: ");

    int found = 0;

    for (int i = 0; i < V; i++) {
        if (dist[i] == INF) {
            printf("%d ", i);
            found = 1;
        }
    }

    if (!found)
        printf("None");

    printf("\n");

    // Display path to destination
    int dest;

    printf("\nEnter destination vertex: ");
    scanf("%d", &dest);

    if (dest < 0 || dest >= V) {
        printf("Invalid destination!\n");
    }
    else if (dist[dest] == INF) {
        printf("No path exists from %d to %d.\n",
               source, dest);
    }
    else {
        int *path = malloc(V * sizeof(int));
        int count = 0;

        int current = dest;

        while (current != -1 && count < V) {
            path[count++] = current;
            current = parent[current];
        }

        printf("Shortest Path: ");

        for (int i = count - 1; i >= 0; i--) {
            printf("%d", path[i]);

            if (i > 0)
                printf(" -> ");
        }

        printf("\nShortest Distance = %lld\n", dist[dest]);

        free(path);
    }

    // Free allocated memory
    for (int i = 0; i < V; i++)
        free(nodes[i]);

    free(nodes);
    free(dist);
    free(parent);
    free(visited);
    free(heap);
}

// Main function
int main() {
    int V, E;
    int u, v, w;
    int source;

    printf("Enter number of vertices: ");
    scanf("%d", &V);

    if (V <= 0) {
        printf("Invalid number of vertices!\n");
        return 1;
    }

    Graph *g = createGraph(V);

    printf("Enter number of edges: ");
    scanf("%d", &E);

    if (E < 0) {
        printf("Invalid number of edges!\n");
        return 1;
    }

    printf("\nEnter edges (source destination weight):\n");

    for (int i = 0; i < E; i++) {
        scanf("%d %d %d", &u, &v, &w);

        if (u < 0 || u >= V || v < 0 || v >= V || w < 0) {
            printf("Invalid edge! Use valid vertices and non-negative weights.\n");
            return 1;
        }

        addEdge(g, u, v, w);
    }

    printf("\nEnter source vertex: ");
    scanf("%d", &source);

    if (source < 0 || source >= V) {
        printf("Invalid source vertex!\n");
        return 1;
    }

    dijkstra(g, source);

    // Free graph memory
    for (int i = 0; i < V; i++) {
        AdjNode *temp = g->adj[i];

        while (temp != NULL) {
            AdjNode *next = temp->next;
            free(temp);
            temp = next;
        }
    }

    free(g->adj);
    free(g);

    return 0;
}
