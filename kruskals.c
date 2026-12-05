#include <stdio.h>
#include <stdlib.h>

#define MAX_V 50
#define MAX_E 500

typedef struct {
    int u;
    int v;
    int weight;
} Edge;

int parent[MAX_V];
int rankArr[MAX_V];

void makeSet(int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        rankArr[i] = 0;
    }
}

int find(int x) {
    if (parent[x] != x) {
        parent[x] = find(parent[x]); /* Path compression */
    }
    return parent[x];
}

void unionSets(int x, int y) {
    int rx = find(x);
    int ry = find(y);
    if (rx == ry) return;

    if (rankArr[rx] < rankArr[ry]) {
        parent[rx] = ry;
    } else if (rankArr[rx] > rankArr[ry]) {
        parent[ry] = rx;
    } else {
        parent[ry] = rx;
        rankArr[rx]++;
    }
}

int compareEdges(const void *a, const void *b) {
    const Edge *e1 = (const Edge *)a;
    const Edge *e2 = (const Edge *)b;
    if (e1->weight != e2->weight) {
        return (e1->weight > e2->weight) - (e1->weight < e2->weight);
    }
    if (e1->u != e2->u) return e1->u - e2->u;
    return e1->v - e2->v;
}

void kruskalMST(int V, int E, Edge edges[]) {
    qsort(edges, E, sizeof(Edge), compareEdges);
    makeSet(V);

    Edge mst[MAX_V];
    int mstCount = 0;
    long long totalCost = 0;

    for (int i = 0; i < E && mstCount < V - 1; i++) {
        int ru = find(edges[i].u);
        int rv = find(edges[i].v);

        if (ru != rv) {
            mst[mstCount++] = edges[i];
            totalCost += edges[i].weight;
            unionSets(ru, rv);
        }
    }

    if (mstCount < V - 1) {
        printf("\nGraph is disconnected; spanning tree does not exist.\n");
        printf("Edges in spanning forest: %d, partial cost: %lld\n", mstCount, totalCost);
        return;
    }

    printf("\nEdges in Minimum Cost Spanning Tree:\n");
    printf("Edge (u - v)   Weight\n");
    for (int i = 0; i < mstCount; i++) {
        printf("  %2d - %2d        %4d\n", mst[i].u, mst[i].v, mst[i].weight);
    }
    printf("Minimum Spanning Tree Cost: %lld\n", totalCost);
}

int main(void) {
    int V, E;
    Edge edges[MAX_E];

    printf("Enter number of vertices (1 to %d): ", MAX_V);
    if (scanf("%d", &V) != 1 || V <= 0 || V > MAX_V) {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter number of edges (0 to %d): ", MAX_E);
    if (scanf("%d", &E) != 1 || E < 0 || E > MAX_E) {
        printf("Invalid number of edges.\n");
        return 1;
    }

    printf("Enter edges as: u v weight (vertices 0 to %d)\n", V - 1);
    int validEdges = 0;
    for (int i = 0; i < E; i++) {
        int u, v, w;
        if (scanf("%d %d %d", &u, &v, &w) != 3) {
            printf("Invalid edge input.\n");
            return 1;
        }
        if (u >= 0 && u < V && v >= 0 && v < V && u != v) {
            edges[validEdges].u = u;
            edges[validEdges].v = v;
            edges[validEdges].weight = w;
            validEdges++;
        } else {
            printf("Skipping invalid or self-loop edge (%d, %d, %d).\n", u, v, w);
        }
    }

    kruskalMST(V, validEdges, edges);
    return 0;
}