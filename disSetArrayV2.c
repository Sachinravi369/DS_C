#include <stdio.h>

#define MAX 100

int parent[MAX];
int sz[MAX];
int n = 0;

void makeSet(int x) {
    if (x >= 0 && x < MAX) {
        parent[x] = x;
        sz[x] = 1;
    }
}

void createCollection(int size) {
    if (size < 0 || size > MAX) {
        printf("Invalid size (0-%d).\n", MAX);
        return;
    }
    n = size;
    for (int i = 0; i < n; i++) {
        makeSet(i);
    }
    printf("Collection created with %d elements.\n", n);
}

int find(int x) {
    if (x < 0 || x >= n) {
        return -1;
    }
    if (parent[x] == x) {
        return x;
    }
    return parent[x] = find(parent[x]);
}

void unionSets(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);

    if (rootX == -1 || rootY == -1) {
        printf("Invalid elements.\n");
        return;
    }
    if (rootX == rootY) {
        printf("Elements are already in the same set.\n");
        return;
    }

    if (sz[rootX] < sz[rootY]) {
        int temp = rootX;
        rootX = rootY;
        rootY = temp;
    }
    parent[rootY] = rootX;
    sz[rootX] += sz[rootY];
    printf("Union completed.\n");
}

void isSameSet(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);

    if (rootX == -1 || rootY == -1) {
        printf("Invalid elements.\n");
        return;
    }
    if (rootX == rootY) {
        printf("Elements belong to the same set.\n");
    } else {
        printf("Elements belong to different sets.\n");
    }
}

void displayRepresentatives(void) {
    if (n == 0) {
        printf("Collection is empty.\n");
        return;
    }
    printf("\nElement -> Representative\n");
    for (int i = 0; i < n; i++) {
        printf("%d -> %d\n", i, find(i));
    }
}

void displayDisjointSets(void) {
    if (n == 0) {
        printf("Collection is empty.\n");
        return;
    }
    int visited[MAX] = {0};
    for (int i = 0; i < n; i++) {
        int root = find(i);
        if (root != -1 && !visited[root]) {
            visited[root] = 1;
            printf("Set (root %d): { ", root);
            for (int j = 0; j < n; j++) {
                if (find(j) == root) {
                    printf("%d ", j);
                }
            }
            printf("}\n");
        }
    }
}

void insertElement(void) {
    if (n >= MAX) {
        printf("Cannot insert: max capacity reached.\n");
        return;
    }
    makeSet(n);
    printf("Inserted element %d as a singleton set.\n", n);
    n++;
}

int countDisjointSets(void) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (parent[i] == i) {
            count++;
        }
    }
    return count;
}

void displaySetSizes(void) {
    if (n == 0) {
        printf("Collection is empty.\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        if (parent[i] == i) {
            printf("Set (root %d) -> size %d\n", i, sz[i]);
        }
    }
}

int main(void) {
    int choice, size, x, y;

    while (1) {
        printf("\n1. Create collection\n");
        printf("2. MakeSet\n");
        printf("3. Find representative\n");
        printf("4. Union\n");
        printf("5. Check if in same set\n");
        printf("6. Display representatives\n");
        printf("7. Display disjoint sets\n");
        printf("8. Insert new singleton element\n");
        printf("9. Total number of disjoint sets\n");
        printf("10. Display set sizes\n");
        printf("11. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter size: ");
                scanf("%d", &size);
                createCollection(size);
                break;
            case 2:
                printf("Enter index (0-%d): ", n - 1);
                scanf("%d", &x);
                if (x >= 0 && x < n) {
                    makeSet(x);
                    printf("Element %d initialized.\n", x);
                } else {
                    printf("Invalid element.\n");
                }
                break;
            case 3:
                printf("Enter element: ");
                scanf("%d", &x);
                y = find(x);
                if (y == -1) {
                    printf("Invalid element.\n");
                } else {
                    printf("Representative of %d is %d.\n", x, y);
                }
                break;
            case 4:
                printf("Enter two elements: ");
                scanf("%d %d", &x, &y);
                unionSets(x, y);
                break;
            case 5:
                printf("Enter two elements: ");
                scanf("%d %d", &x, &y);
                isSameSet(x, y);
                break;
            case 6:
                displayRepresentatives();
                break;
            case 7:
                displayDisjointSets();
                break;
            case 8:
                insertElement();
                break;
            case 9:
                printf("Total disjoint sets: %d\n", countDisjointSets());
                break;
            case 10:
                displaySetSizes();
                break;
            case 11:
                return 0;
            default:
                printf("Invalid choice.\n");
                break;
        }
    }
}
