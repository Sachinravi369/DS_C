
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

typedef struct BTreeNode {
    int keys[MAX];
    struct BTreeNode *child[MAX + 1];
    int n;
    int leaf;
} BTreeNode;

BTreeNode *root = NULL;
int t;

// Create a new node
BTreeNode* createNode(int leaf) {
    BTreeNode *node = (BTreeNode*)malloc(sizeof(BTreeNode));

    node->leaf = leaf;
    node->n = 0;

    for (int i = 0; i <= MAX; i++)
        node->child[i] = NULL;

    return node;
}

// Search a key
BTreeNode* search(BTreeNode *node, int key) {
    if (node == NULL)
        return NULL;

    int i = 0;

    while (i < node->n && key > node->keys[i])
        i++;

    if (i < node->n && key == node->keys[i])
        return node;

    if (node->leaf)
        return NULL;

    return search(node->child[i], key);
}

// Split a full child
void splitChild(BTreeNode *parent, int i) {
    BTreeNode *y = parent->child[i];
    BTreeNode *z = createNode(y->leaf);

    z->n = t - 1;

    // Copy last t-1 keys
    for (int j = 0; j < t - 1; j++)
        z->keys[j] = y->keys[j + t];

    // Copy last t children
    if (!y->leaf) {
        for (int j = 0; j < t; j++)
            z->child[j] = y->child[j + t];
    }

    y->n = t - 1;

    // Shift parent's children
    for (int j = parent->n; j >= i + 1; j--)
        parent->child[j + 1] = parent->child[j];

    parent->child[i + 1] = z;

    // Shift parent's keys
    for (int j = parent->n - 1; j >= i; j--)
        parent->keys[j + 1] = parent->keys[j];

    // Promote middle key
    parent->keys[i] = y->keys[t - 1];
    parent->n++;
}

// Insert into a non-full node
void insertNonFull(BTreeNode *node, int key) {
    int i = node->n - 1;

    if (node->leaf) {
        while (i >= 0 && key < node->keys[i]) {
            node->keys[i + 1] = node->keys[i];
            i--;
        }

        node->keys[i + 1] = key;
        node->n++;
    }
    else {
        while (i >= 0 && key < node->keys[i])
            i--;

        i++;

        if (node->child[i]->n == 2 * t - 1) {
            splitChild(node, i);

            if (key > node->keys[i])
                i++;
        }

        insertNonFull(node->child[i], key);
    }
}

// Insert a key
void insert(int key) {
    if (search(root, key) != NULL) {
        printf("Duplicate keys are not allowed!\n");
        return;
    }

    if (root == NULL) {
        root = createNode(1);
        root->keys[0] = key;
        root->n = 1;
        printf("Key inserted successfully.\n");
        return;
    }

    if (root->n == 2 * t - 1) {
        BTreeNode *newRoot = createNode(0);

        newRoot->child[0] = root;

        splitChild(newRoot, 0);

        root = newRoot;
    }

    insertNonFull(root, key);

    printf("Key inserted successfully.\n");
}

// Find minimum key
int getMin(BTreeNode *node) {
    while (!node->leaf)
        node = node->child[0];

    return node->keys[0];
}

// Find maximum key
int getMax(BTreeNode *node) {
    while (!node->leaf)
        node = node->child[node->n];

    return node->keys[node->n - 1];
}

// Find predecessor
int getPredecessor(BTreeNode *node, int idx) {
    BTreeNode *cur = node->child[idx];

    while (!cur->leaf)
        cur = cur->child[cur->n];

    return cur->keys[cur->n - 1];
}

// Find successor
int getSuccessor(BTreeNode *node, int idx) {
    BTreeNode *cur = node->child[idx + 1];

    while (!cur->leaf)
        cur = cur->child[0];

    return cur->keys[0];
}

// Borrow from left sibling
void borrowFromPrev(BTreeNode *node, int idx) {
    BTreeNode *child = node->child[idx];
    BTreeNode *sibling = node->child[idx - 1];

    // Shift child's keys
    for (int i = child->n - 1; i >= 0; i--)
        child->keys[i + 1] = child->keys[i];

    // Shift child's children
    if (!child->leaf) {
        for (int i = child->n; i >= 0; i--)
            child->child[i + 1] = child->child[i];
    }

    // Parent key moves down
    child->keys[0] = node->keys[idx - 1];

    // Sibling's last child moves
    if (!child->leaf)
        child->child[0] = sibling->child[sibling->n];

    // Sibling's last key moves up
    node->keys[idx - 1] = sibling->keys[sibling->n - 1];

    child->n++;
    sibling->n--;
}

// Borrow from right sibling
void borrowFromNext(BTreeNode *node, int idx) {
    BTreeNode *child = node->child[idx];
    BTreeNode *sibling = node->child[idx + 1];

    // Parent key moves down
    child->keys[child->n] = node->keys[idx];

    // Sibling's first child moves
    if (!child->leaf)
        child->child[child->n + 1] = sibling->child[0];

    // Sibling's first key moves up
    node->keys[idx] = sibling->keys[0];

    // Shift sibling keys
    for (int i = 1; i < sibling->n; i++)
        sibling->keys[i - 1] = sibling->keys[i];

    // Shift sibling children
    if (!sibling->leaf) {
        for (int i = 1; i <= sibling->n; i++)
            sibling->child[i - 1] = sibling->child[i];

        sibling->child[sibling->n] = NULL;
    }

    child->n++;
    sibling->n--;
}

// Merge two sibling nodes
void merge(BTreeNode *node, int idx) {
    BTreeNode *child = node->child[idx];
    BTreeNode *sibling = node->child[idx + 1];

    // Bring parent key down
    child->keys[t - 1] = node->keys[idx];

    // Copy sibling keys
    for (int i = 0; i < sibling->n; i++)
        child->keys[i + t] = sibling->keys[i];

    // Copy sibling children
    if (!child->leaf) {
        for (int i = 0; i <= sibling->n; i++)
            child->child[i + t] = sibling->child[i];
    }

    child->n += sibling->n + 1;

    // Remove key from parent
    for (int i = idx + 1; i < node->n; i++)
        node->keys[i - 1] = node->keys[i];

    // Remove child pointer
    for (int i = idx + 2; i <= node->n; i++)
        node->child[i - 1] = node->child[i];

    node->child[node->n] = NULL;
    node->n--;

    free(sibling);
}

// Fill a child that has minimum keys
void fill(BTreeNode *node, int idx) {
    if (idx != 0 &&
        node->child[idx - 1]->n >= t) {
        borrowFromPrev(node, idx);
    }
    else if (idx != node->n &&
             node->child[idx + 1]->n >= t) {
        borrowFromNext(node, idx);
    }
    else {
        if (idx != node->n)
            merge(node, idx);
        else
            merge(node, idx - 1);
    }
}

// Remove key from leaf node
void removeFromLeaf(BTreeNode *node, int idx) {
    for (int i = idx + 1; i < node->n; i++)
        node->keys[i - 1] = node->keys[i];

    node->n--;
}

// Remove key from internal node
void removeFromNonLeaf(BTreeNode *node, int idx) {
    int key = node->keys[idx];

    if (node->child[idx]->n >= t) {
        int pred = getPredecessor(node, idx);

        node->keys[idx] = pred;

        deleteKey(node->child[idx], pred);
    }
    else if (node->child[idx + 1]->n >= t) {
        int succ = getSuccessor(node, idx);

        node->keys[idx] = succ;

        deleteKey(node->child[idx + 1], succ);
    }
    else {
        merge(node, idx);

        deleteKey(node->child[idx], key);
    }
}

// Delete a key from subtree
void deleteKey(BTreeNode *node, int key) {
    if (node == NULL)
        return;

    int idx = 0;

    while (idx < node->n && node->keys[idx] < key)
        idx++;

    if (idx < node->n && node->keys[idx] == key) {
        if (node->leaf)
            removeFromLeaf(node, idx);
        else
            removeFromNonLeaf(node, idx);
    }
    else {
        if (node->leaf)
            return;

        int flag = (idx == node->n);

        if (node->child[idx]->n < t)
            fill(node, idx);

        if (flag && idx > node->n)
            deleteKey(node->child[idx - 1], key);
        else
            deleteKey(node->child[idx], key);
    }
}

// Delete operation
void delete(int key) {
    if (search(root, key) == NULL) {
        printf("Key not found!\n");
        return;
    }

    deleteKey(root, key);

    // Reduce tree height if root becomes empty
    if (root->n == 0) {
        BTreeNode *temp = root;

        if (root->leaf)
            root = NULL;
        else
            root = root->child[0];

        free(temp);
    }

    printf("Key deleted successfully.\n");
}

// Inorder traversal
void inorder(BTreeNode *node) {
    if (node == NULL)
        return;

    int i;

    for (i = 0; i < node->n; i++) {
        if (!node->leaf)
            inorder(node->child[i]);

        printf("%d ", node->keys[i]);
    }

    if (!node->leaf)
        inorder(node->child[i]);
}

// Level order traversal
void levelOrder(BTreeNode *node) {
    if (node == NULL) {
        printf("Tree is empty!\n");
        return;
    }

    BTreeNode *queue[1000];

    int front = 0, rear = 0;

    queue[rear++] = node;

    printf("\nLevel Order Traversal:\n");

    while (front < rear) {
        int count = rear - front;

        while (count--) {
            BTreeNode *temp = queue[front++];

            printf("[");

            for (int i = 0; i < temp->n; i++)
                printf("%d ", temp->keys[i]);

            printf("] ");

            if (!temp->leaf) {
                for (int i = 0; i <= temp->n; i++)
                    queue[rear++] = temp->child[i];
            }
        }

        printf("\n");
    }
}

// Calculate height
int height(BTreeNode *node) {
    if (node == NULL)
        return 0;

    if (node->leaf)
        return 1;

    return 1 + height(node->child[0]);
}

// Count total nodes
int countNodes(BTreeNode *node) {
    if (node == NULL)
        return 0;

    int count = 1;

    if (!node->leaf) {
        for (int i = 0; i <= node->n; i++)
            count += countNodes(node->child[i]);
    }

    return count;
}

// Free tree memory
void freeTree(BTreeNode *node) {
    if (node == NULL)
        return;

    if (!node->leaf) {
        for (int i = 0; i <= node->n; i++)
            freeTree(node->child[i]);
    }

    free(node);
}

// Main function
int main() {
    int choice, key, n, degree;

    printf("Enter minimum degree of B-Tree (t): ");
    scanf("%d", &degree);

    if (degree < 2 || degree > 10) {
        printf("Minimum degree must be between 2 and 10.\n");
        return 1;
    }

    t = degree;

    while (1) {
        printf("\n\n------ B-TREE MENU ------\n");
        printf("1. Create Empty B-Tree\n");
        printf("2. Insert Keys\n");
        printf("3. Display Inorder Traversal\n");
        printf("4. Display Level Order Traversal\n");
        printf("5. Search Key\n");
        printf("6. Delete Key\n");
        printf("7. Find Minimum Key\n");
        printf("8. Find Maximum Key\n");
        printf("9. Display Height\n");
        printf("10. Count Total Nodes\n");
        printf("11. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            freeTree(root);
            root = NULL;
            printf("Empty B-Tree created.\n");
            break;

        case 2:
            printf("Enter number of keys: ");
            scanf("%d", &n);

            printf("Enter keys:\n");

            for (int i = 0; i < n; i++) {
                scanf("%d", &key);
                insert(key);
            }
            break;

        case 3:
            printf("Inorder Traversal: ");
            inorder(root);
            printf("\n");
            break;

        case 4:
            levelOrder(root);
            break;

        case 5:
            printf("Enter key to search: ");
            scanf("%d", &key);

            if (search(root, key))
                printf("Key found!\n");
            else
                printf("Key not found!\n");

            break;

        case 6:
            printf("Enter key to delete: ");
            scanf("%d", &key);
            delete(key);
            break;

        case 7:
            if (root)
                printf("Minimum key = %d\n", getMin(root));
            else
                printf("Tree is empty!\n");
            break;

        case 8:
            if (root)
                printf("Maximum key = %d\n", getMax(root));
            else
                printf("Tree is empty!\n");
            break;

        case 9:
            printf("Height = %d\n", height(root));
            break;

        case 10:
            printf("Total Nodes = %d\n", countNodes(root));
            break;

        case 11:
            freeTree(root);
            printf("Exiting...\n");
            return 0;

        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}
