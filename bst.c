#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;

Node *createNode(int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node *insert(Node *root, int value) {
    if (root == NULL) {
        return createNode(value);
    }
    if (value < root->data) {
        root->left = insert(root->left, value);
    } else if (value > root->data) {
        root->right = insert(root->right, value);
    } else {
        printf("Duplicate value %d ignored\n", value);
    }
    return root;
}

bool search(Node *root, int key) {
    Node *curr = root;
    while (curr != NULL) {
        if (key == curr->data) return true;
        curr = (key < curr->data) ? curr->left : curr->right;
    }
    return false;
}

Node *findMinNode(Node *node) {
    while (node != NULL && node->left != NULL) {
        node = node->left;
    }
    return node;
}

Node *deleteNode(Node *root, int key, bool *deleted) {
    if (root == NULL) return NULL;

    if (key < root->data) {
        root->left = deleteNode(root->left, key, deleted);
    } else if (key > root->data) {
        root->right = deleteNode(root->right, key, deleted);
    } else {
        *deleted = true;
        if (root->left == NULL) {
            Node *temp = root->right;
            free(root);
            return temp;
        }
        if (root->right == NULL) {
            Node *temp = root->left;
            free(root);
            return temp;
        }
        Node *succ = findMinNode(root->right);
        root->data = succ->data;
        root->right = deleteNode(root->right, succ->data, deleted);
    }
    return root;
}

void inorder(Node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void freeTree(Node *root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void) {
    Node *root = NULL;
    int choice, val;

    while (1) {
        printf("\n1.Insert  2.Delete  3.Search  4.Inorder  5.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter value: ");
                if (scanf("%d", &val) == 1) root = insert(root, val);
                else {
                    printf("Invalid value\n");
                    while (getchar() != '\n');
                }
                break;
            case 2: {
                printf("Enter value to delete: ");
                if (scanf("%d", &val) == 1) {
                    bool deleted = false;
                    root = deleteNode(root, val, &deleted);
                    printf(deleted ? "Deleted %d\n" : "%d not found\n", val);
                } else {
                    printf("Invalid value\n");
                    while (getchar() != '\n');
                }
                break;
            }
            case 3:
                printf("Enter value to search: ");
                if (scanf("%d", &val) == 1) {
                    printf(search(root, val) ? "%d found in BST\n" : "%d not found\n", val);
                } else {
                    printf("Invalid value\n");
                    while (getchar() != '\n');
                }
                break;
            case 4:
                printf("Inorder: ");
                inorder(root);
                printf("\n");
                break;
            case 5:
                freeTree(root);
                return 0;
            default:
                printf("Invalid choice\n");
                break;
        }
    }
}