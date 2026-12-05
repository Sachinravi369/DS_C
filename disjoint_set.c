#include <stdio.h>
#include <stdbool.h>

#define MAX 100

int parent[MAX];
int rankArr[MAX];
int n;

void makeSet(int size) {
    n = size;
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        rankArr[i] = 0;
    }
}

void makeSingleton(int x) {
    if (x < 0 || x >= n) {
        printf("Invalid element (valid range: 0 to %d)\n", n - 1);
        return;
    }
    parent[x] = x;
    rankArr[x] = 0;
    printf("Singleton set {%d} created\n", x);
}

int find(int x) {
    if (x < 0 || x >= n) return -1;
    while (parent[x] != x) {
        x = parent[x];
    }
    return x;
}

void unionSets(int x, int y) {
    int rx = find(x);
    int ry = find(y);

    if (rx == -1 || ry == -1) {
        printf("Invalid element (valid range: 0 to %d)\n", n - 1);
        return;
    }
    if (rx == ry) {
        printf("%d and %d are already in the same set (representative %d)\n", x, y, rx);
        return;
    }

    if (rankArr[rx] < rankArr[ry]) {
        parent[rx] = ry;
    } else if (rankArr[rx] > rankArr[ry]) {
        parent[ry] = rx;
    } else {
        parent[ry] = rx;
        rankArr[rx]++;
    }
    printf("Union completed for %d and %d\n", x, y);
}

bool isConnected(int x, int y) {
    int rx = find(x);
    int ry = find(y);
    if (rx == -1 || ry == -1) return false;
    return rx == ry;
}

void display(void) {
    if (n <= 0) {
        printf("No elements\n");
        return;
    }

    printf("\nRepresentatives (Roots) and their sets:\n");
    for (int root = 0; root < n; root++) {
        if (find(root) == root) {
            printf("Representative %d : { ", root);
            int first = 1;
            for (int i = 0; i < n; i++) {
                if (find(i) == root) {
                    if (!first) printf(", ");
                    printf("%d", i);
                    first = 0;
                }
            }
            printf(" } (rank %d)\n", rankArr[root]);
        }
    }
}

int main(void) {
    int size, choice, x, y;

    printf("Enter number of elements (1 to %d): ", MAX);
    if (scanf("%d", &size) != 1 || size <= 0 || size > MAX) {
        printf("Invalid size\n");
        return 1;
    }
    makeSet(size);

    while (1) {
        printf("\n1.Union  2.Find  3.Same Set?  4.Display  5.Singleton  6.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter two elements: ");
                scanf("%d %d", &x, &y);
                unionSets(x, y);
                break;
            case 2:
                printf("Enter element: ");
                scanf("%d", &x);
                y = find(x);
                if (y != -1) printf("Representative of %d is %d\n", x, y);
                else printf("Invalid element\n");
                break;
            case 3:
                printf("Enter two elements: ");
                scanf("%d %d", &x, &y);
                printf(isConnected(x, y) ? "Same set\n" : "Different sets\n");
                break;
            case 4:
                display();
                break;
            case 5:
                printf("Enter element: ");
                scanf("%d", &x);
                makeSingleton(x);
                break;
            case 6:
                return 0;
            default:
                printf("Invalid choice\n");
                break;
        }
    }
}