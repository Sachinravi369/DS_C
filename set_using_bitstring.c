#include <stdio.h>

#define MAX 100

void readSubset(int U[], int n, int bitSet[], const char *name) {
    int m, elem;
    for (int i = 0; i < n; i++) bitSet[i] = 0;

    printf("\nHow many elements in Set %s (max %d)? ", name, n);
    scanf("%d", &m);
    if (m < 0) m = 0;
    if (m > n) m = n;

    printf("Enter elements of Set %s (must belong to Universal Set): ", name);
    for (int i = 0; i < m; i++) {
        scanf("%d", &elem);
        int found = 0;
        for (int j = 0; j < n; j++) {
            if (U[j] == elem) {
                bitSet[j] = 1;
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("  Warning: %d is not in Universal Set (ignored)\n", elem);
        }
    }
}

void printBitString(int bitSet[], int n) {
    printf("Bit string: ");
    for (int i = 0; i < n; i++) printf("%d", bitSet[i]);
    printf("\n");
}

void printSetElements(int U[], int bitSet[], int n) {
    printf("Elements: { ");
    int first = 1;
    for (int i = 0; i < n; i++) {
        if (bitSet[i]) {
            if (!first) printf(", ");
            printf("%d", U[i]);
            first = 0;
        }
    }
    printf(" }\n");
}

void showResult(int U[], int res[], int n, const char *label) {
    printf("\n--- %s ---\n", label);
    printBitString(res, n);
    printSetElements(U, res, n);
}

int main() {
    int U[MAX], A[MAX], B[MAX], res[MAX];
    int n, choice;

    printf("Enter size of Universal Set (1 to %d): ", MAX);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Invalid universal set size.\n");
        return 1;
    }

    printf("Enter %d elements of Universal Set: ", n);
    for (int i = 0; i < n; i++) scanf("%d", &U[i]);

    readSubset(U, n, A, "A");
    readSubset(U, n, B, "B");

    while (1) {
        printf("\n1. Display Sets (Bit String & Elements)\n");
        printf("2. Union (A U B)\n");
        printf("3. Intersection (A n B)\n");
        printf("4. Difference (A - B)\n");
        printf("5. Difference (B - A)\n");
        printf("6. Complement (A' and B')\n");
        printf("7. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                showResult(U, A, n, "Set A");
                showResult(U, B, n, "Set B");
                break;
            case 2:
                for (int i = 0; i < n; i++) res[i] = A[i] | B[i];
                showResult(U, res, n, "Union (A U B)");
                break;
            case 3:
                for (int i = 0; i < n; i++) res[i] = A[i] & B[i];
                showResult(U, res, n, "Intersection (A n B)");
                break;
            case 4:
                for (int i = 0; i < n; i++) res[i] = A[i] & (!B[i]);
                showResult(U, res, n, "Difference (A - B)");
                break;
            case 5:
                for (int i = 0; i < n; i++) res[i] = B[i] & (!A[i]);
                showResult(U, res, n, "Difference (B - A)");
                break;
            case 6:
                for (int i = 0; i < n; i++) res[i] = !A[i];
                showResult(U, res, n, "Complement (A')");
                for (int i = 0; i < n; i++) res[i] = !B[i];
                showResult(U, res, n, "Complement (B')");
                break;
            case 7:
                return 0;
            default:
                printf("Invalid choice\n");
                break;
        }
    }
}