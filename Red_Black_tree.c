
#include <stdio.h>
#include <stdlib.h>

#define RED 1
#define BLACK 0

typedef struct Node {
    int key, color;
    struct Node *left, *right, *parent;
} Node;

Node *root, *NIL;

// Create an empty Red-Black Tree
void createTree() {
    NIL = (Node *)malloc(sizeof(Node));
    NIL->color = BLACK;
    NIL->left = NIL->right = NIL->parent = NIL;
    root = NIL;
}

// Create a new node
Node *createNode(int key) {
    Node *z = (Node *)malloc(sizeof(Node));

    z->key = key;
    z->color = RED;
    z->left = z->right = z->parent = NIL;

    return z;
}

// Left rotation
void leftRotate(Node *x) {
    Node *y = x->right;

    x->right = y->left;

    if (y->left != NIL)
        y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == NIL)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;
}

// Right rotation
void rightRotate(Node *y) {
    Node *x = y->left;

    y->left = x->right;

    if (x->right != NIL)
        x->right->parent = y;

    x->parent = y->parent;

    if (y->parent == NIL)
        root = x;
    else if (y == y->parent->right)
        y->parent->right = x;
    else
        y->parent->left = x;

    x->right = y;
    y->parent = x;
}

// Search a key
Node *search(Node *x, int key) {
    if (x == NIL || x->key == key)
        return x;

    if (key < x->key)
        return search(x->left, key);

    return search(x->right, key);
}

// Fix Red-Black properties after insertion
void insertFix(Node *z) {
    while (z->parent->color == RED) {

        if (z->parent == z->parent->parent->left) {
            Node *y = z->parent->parent->right;

            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else {
                if (z == z->parent->right) {
                    z = z->parent;
                    leftRotate(z);
                }

                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rightRotate(z->parent->parent);
            }
        }
        else {
            Node *y = z->parent->parent->left;

            if (y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else {
                if (z == z->parent->left) {
                    z = z->parent;
                    rightRotate(z);
                }

                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                leftRotate(z->parent->parent);
            }
        }
    }

    root->color = BLACK;
}

// Insert a key
void insert(int key) {
    if (search(root, key) != NIL) {
        printf("Duplicate key not allowed!\n");
        return;
    }

    Node *z = createNode(key);
    Node *y = NIL;
    Node *x = root;

    while (x != NIL) {
        y = x;

        if (z->key < x->key)
            x = x->left;
        else
            x = x->right;
    }

    z->parent = y;

    if (y == NIL)
        root = z;
    else if (z->key < y->key)
        y->left = z;
    else
        y->right = z;

    insertFix(z);
}

// Find minimum node
Node *minimum(Node *x) {
    while (x->left != NIL)
        x = x->left;

    return x;
}

// Find maximum node
Node *maximum(Node *x) {
    while (x->right != NIL)
        x = x->right;

    return x;
}

// Replace one subtree with another
void transplant(Node *u, Node *v) {
    if (u->parent == NIL)
        root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;

    v->parent = u->parent;
}

// Fix Red-Black properties after deletion
void deleteFix(Node *x) {
    while (x != root && x->color == BLACK) {

        if (x == x->parent->left) {
            Node *w = x->parent->right;

            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(x->parent);
                w = x->parent->right;
            }

            if (w->left->color == BLACK &&
                w->right->color == BLACK) {
                w->color = RED;
                x = x->parent;
            }
            else {
                if (w->right->color == BLACK) {
                    w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(w);
                    w = x->parent->right;
                }

                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->right->color = BLACK;
                leftRotate(x->parent);
                x = root;
            }
        }
        else {
            Node *w = x->parent->left;

            if (w->color == RED) {
                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(x->parent);
                w = x->parent->left;
            }

            if (w->right->color == BLACK &&
                w->left->color == BLACK) {
                w->color = RED;
                x = x->parent;
            }
            else {
                if (w->left->color == BLACK) {
                    w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(w);
                    w = x->parent->left;
                }

                w->color = x->parent->color;
                x->parent->color = BLACK;
                w->left->color = BLACK;
                rightRotate(x->parent);
                x = root;
            }
        }
    }

    x->color = BLACK;
}

// Delete a key
void deleteKey(int key) {
    Node *z = search(root, key);

    if (z == NIL) {
        printf("Key not found!\n");
        return;
    }

    Node *y = z;
    Node *x;
    int originalColor = y->color;

    if (z->left == NIL) {
        x = z->right;
        transplant(z, z->right);
    }
    else if (z->right == NIL) {
        x = z->left;
        transplant(z, z->left);
    }
    else {
        y = minimum(z->right);
        originalColor = y->color;
        x = y->right;

        if (y->parent == z)
            x->parent = y;
        else {
            transplant(y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }

        transplant(z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    free(z);

    if (originalColor == BLACK)
        deleteFix(x);

    if (root != NIL)
        root->color = BLACK;
}

// Inorder traversal
void inorder(Node *x) {
    if (x == NIL)
        return;

    inorder(x->left);

    printf("%d(%s) ", x->key,
           x->color == RED ? "R" : "B");

    inorder(x->right);
}

// Preorder traversal
void preorder(Node *x) {
    if (x == NIL)
        return;

    printf("%d(%s) ", x->key,
           x->color == RED ? "R" : "B");

    preorder(x->left);
    preorder(x->right);
}

// Level-order traversal
void levelOrder() {
    if (root == NIL) {
        printf("Tree is empty!\n");
        return;
    }

    Node *queue[1000];
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        int count = rear - front;

        while (count--) {
            Node *x = queue[front++];

            printf("%d(%s) ", x->key,
                   x->color == RED ? "R" : "B");

            if (x->left != NIL)
                queue[rear++] = x->left;

            if (x->right != NIL)
                queue[rear++] = x->right;
        }

        printf("\n");
    }
}

// Check Red-Black properties
int verify(Node *x, int min, int max) {
    if (x == NIL)
        return 1;

    // BST property
    if (x->key <= min || x->key >= max)
        return -1;

    // Red node cannot have red children
    if (x->color == RED &&
        (x->left->color == RED ||
         x->right->color == RED))
        return -1;

    int left = verify(x->left, min, x->key);
    int right = verify(x->right, x->key, max);

    if (left < 0 || right < 0 || left != right)
        return -1;

    return left + (x->color == BLACK);
}

// Verify complete tree
void checkTree() {
    if (root == NIL) {
        printf("Tree is empty. Properties maintained.\n");
        return;
    }

    if (root->color != BLACK ||
        root->parent != NIL ||
        verify(root, -2147483647 - 1, 2147483647) < 0)
        printf("Red-Black properties violated!\n");
    else
        printf("All Red-Black Tree properties maintained!\n");
}

// Main function
int main() {
    int choice, key, n;

    createTree();

    do {
        printf("\n\n--- RED-BLACK TREE MENU ---\n");
        printf("1. Create Empty Tree\n");
        printf("2. Insert Keys\n");
        printf("3. Inorder Traversal\n");
        printf("4. Preorder Traversal\n");
        printf("5. Level Order Traversal\n");
        printf("6. Search Key\n");
        printf("7. Delete Key\n");
        printf("8. Find Minimum\n");
        printf("9. Find Maximum\n");
        printf("10. Verify Red-Black Properties\n");
        printf("11. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createTree();
                printf("Empty Red-Black Tree created!\n");
                break;

            case 2:
                printf("Enter number of keys: ");
                scanf("%d", &n);

                printf("Enter keys: ");
                for (int i = 0; i < n; i++) {
                    scanf("%d", &key);
                    insert(key);
                    checkTree();
                }
                break;

            case 3:
                printf("Inorder: ");
                inorder(root);
                printf("\n");
                break;

            case 4:
                printf("Preorder: ");
                preorder(root);
                printf("\n");
                break;

            case 5:
                printf("Level Order:\n");
                levelOrder();
                break;

            case 6:
                printf("Enter key to search: ");
                scanf("%d", &key);

                if (search(root, key) != NIL)
                    printf("Key found!\n");
                else
                    printf("Key not found!\n");
                break;

            case 7:
                printf("Enter key to delete: ");
                scanf("%d", &key);
                deleteKey(key);
                checkTree();
                break;

            case 8:
                if (root == NIL)
                    printf("Tree is empty!\n");
                else
                    printf("Minimum = %d\n",
                           minimum(root)->key);
                break;

            case 9:
                if (root == NIL)
                    printf("Tree is empty!\n");
                else
                    printf("Maximum = %d\n",
                           maximum(root)->key);
                break;

            case 10:
                checkTree();
                break;

            case 11:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 11);

    return 0;
}
