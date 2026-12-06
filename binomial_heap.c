
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    int degree;
    struct Node *parent;
    struct Node *child;
    struct Node *sibling;
} Node;

// Create a new node
Node* createNode(int key) {
    Node *newNode = (Node*)malloc(sizeof(Node));

    newNode->key = key;
    newNode->degree = 0;
    newNode->parent = NULL;
    newNode->child = NULL;
    newNode->sibling = NULL;

    return newNode;
}

// Link two binomial trees
void linkTrees(Node *y, Node *z) {
    y->parent = z;
    y->sibling = z->child;
    z->child = y;
    z->degree++;
}

// Merge root lists in increasing order of degree
Node* mergeRootLists(Node *h1, Node *h2) {
    if (!h1) return h2;
    if (!h2) return h1;

    Node *head = NULL, *tail = NULL;

    while (h1 && h2) {
        Node *temp;

        if (h1->degree <= h2->degree) {
            temp = h1;
            h1 = h1->sibling;
        } else {
            temp = h2;
            h2 = h2->sibling;
        }

        if (!head)
            head = tail = temp;
        else {
            tail->sibling = temp;
            tail = temp;
        }
    }

    tail->sibling = h1 ? h1 : h2;

    return head;
}

// Union of two binomial heaps
Node* unionHeap(Node *h1, Node *h2) {
    Node *head = mergeRootLists(h1, h2);

    if (!head) return NULL;

    Node *prev = NULL;
    Node *curr = head;
    Node *next = curr->sibling;

    while (next) {
        if (curr->degree != next->degree ||
            (next->sibling &&
             next->sibling->degree == curr->degree)) {

            prev = curr;
            curr = next;
        }
        else if (curr->key <= next->key) {
            curr->sibling = next->sibling;
            linkTrees(next, curr);
        }
        else {
            if (prev)
                prev->sibling = next;
            else
                head = next;

            linkTrees(curr, next);
            curr = next;
        }

        next = curr->sibling;
    }

    return head;
}

// Insert an element
Node* insert(Node *heap, int key) {
    Node *newNode = createNode(key);
    return unionHeap(heap, newNode);
}

// Find minimum element
Node* findMin(Node *heap) {
    if (!heap) return NULL;

    Node *minNode = heap;

    for (Node *temp = heap; temp; temp = temp->sibling) {
        if (temp->key < minNode->key)
            minNode = temp;
    }

    return minNode;
}

// Reverse child list
Node* reverseList(Node *head) {
    Node *prev = NULL;
    Node *curr = head;

    while (curr) {
        Node *next = curr->sibling;
        curr->sibling = prev;
        curr->parent = NULL;
        prev = curr;
        curr = next;
    }

    return prev;
}

// Extract minimum element
Node* extractMin(Node **heap) {
    if (!*heap) {
        printf("Heap is empty!\n");
        return NULL;
    }

    Node *minNode = *heap;
    Node *prevMin = NULL;
    Node *prev = NULL;

    for (Node *temp = *heap; temp; temp = temp->sibling) {
        if (temp->key < minNode->key) {
            minNode = temp;
            prevMin = prev;
        }
        prev = temp;
    }

    if (prevMin)
        prevMin->sibling = minNode->sibling;
    else
        *heap = minNode->sibling;

    Node *children = reverseList(minNode->child);

    *heap = unionHeap(*heap, children);

    minNode->sibling = NULL;
    minNode->child = NULL;

    return minNode;
}

// Search for a key
Node* search(Node *heap, int key) {
    if (!heap) return NULL;

    if (heap->key == key)
        return heap;

    Node *found = search(heap->child, key);

    if (found)
        return found;

    return search(heap->sibling, key);
}

// Decrease key
void decreaseKey(Node *heap, int oldKey, int newKey) {
    Node *node = search(heap, oldKey);

    if (!node) {
        printf("Element not found!\n");
        return;
    }

    if (newKey > oldKey) {
        printf("New key must be smaller!\n");
        return;
    }

    node->key = newKey;

    Node *parent = node->parent;

    while (parent && node->key < parent->key) {
        int temp = node->key;
        node->key = parent->key;
        parent->key = temp;

        node = parent;
        parent = node->parent;
    }

    printf("Key decreased successfully.\n");
}

// Delete an element
void deleteKey(Node **heap, int key) {
    Node *node = search(*heap, key);

    if (!node) {
        printf("Element not found!\n");
        return;
    }

    decreaseKey(*heap, key, -999999);

    Node *removed = extractMin(heap);

    if (removed)
        free(removed);

    printf("Element deleted successfully.\n");
}

// Display individual binomial tree
void displayTree(Node *root, int level) {
    if (!root) return;

    for (int i = 0; i < level; i++)
        printf("   ");

    printf("%d\n", root->key);

    Node *child = root->child;

    while (child) {
        displayTree(child, level + 1);
        child = child->sibling;
    }
}

// Display heap
void displayHeap(Node *heap) {
    if (!heap) {
        printf("Heap is empty!\n");
        return;
    }

    printf("\nBinomial Heap:\n");

    for (Node *temp = heap; temp; temp = temp->sibling) {
        printf("\nB%d Tree:\n", temp->degree);
        displayTree(temp, 0);
    }
}

// Free heap memory
void freeHeap(Node *heap) {
    while (heap) {
        Node *next = heap->sibling;
        freeHeap(heap->child);
        free(heap);
        heap = next;
    }
}

int main() {
    Node *heap1 = NULL;
    Node *heap2 = NULL;

    int choice, key, newKey, n;

    while (1) {
        printf("\n\n--- BINOMIAL HEAP ---\n");
        printf("1. Create Empty Heap\n");
        printf("2. Insert Elements\n");
        printf("3. Display Heap\n");
        printf("4. Find Minimum\n");
        printf("5. Merge Two Heaps\n");
        printf("6. Extract Minimum\n");
        printf("7. Decrease Key\n");
        printf("8. Delete Element\n");
        printf("9. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            freeHeap(heap1);
            heap1 = NULL;
            freeHeap(heap2);
            heap2 = NULL;
            printf("Empty heap created.\n");
            break;

        case 2:
            printf("Enter number of elements: ");
            scanf("%d", &n);

            printf("Enter elements:\n");

            for (int i = 0; i < n; i++) {
                scanf("%d", &key);
                heap1 = insert(heap1, key);
            }
            break;

        case 3:
            displayHeap(heap1);
            break;

        case 4: {
            Node *minNode = findMin(heap1);

            if (minNode)
                printf("Minimum element = %d\n", minNode->key);
            else
                printf("Heap is empty!\n");

            break;
        }

        case 5:
            printf("Enter number of elements for second heap: ");
            scanf("%d", &n);

            for (int i = 0; i < n; i++) {
                scanf("%d", &key);
                heap2 = insert(heap2, key);
            }

            heap1 = unionHeap(heap1, heap2);
            heap2 = NULL;

            printf("Heaps merged successfully.\n");
            break;

        case 6: {
            Node *removed = extractMin(&heap1);

            if (removed) {
                printf("Extracted minimum = %d\n", removed->key);
                free(removed);
            }

            break;
        }

        case 7:
            printf("Enter existing key: ");
            scanf("%d", &key);

            printf("Enter new smaller key: ");
            scanf("%d", &newKey);

            decreaseKey(heap1, key, newKey);
            break;

        case 8:
            printf("Enter element to delete: ");
            scanf("%d", &key);

            deleteKey(&heap1, key);
            break;

        case 9:
            freeHeap(heap1);
            freeHeap(heap2);
            printf("Exiting...\n");
            return 0;

        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}
