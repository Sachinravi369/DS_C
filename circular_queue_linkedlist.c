#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *front = NULL;
Node *rear = NULL;

void enqueue(int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (!newNode) {
        printf("Memory allocation failed\n");
        return;
    }
    newNode->data = value;

    if (front == NULL) {
        newNode->next = newNode;
        front = rear = newNode;
    } else {
        newNode->next = front;
        rear->next = newNode;
        rear = newNode;
    }
    printf("element inserted\n");
}

int dequeue() {
    if (front == NULL) {
        printf("underflow\n");
        return -1;
    }

    Node *temp = front;
    int val = temp->data;

    if (front == rear) {
        front = rear = NULL;
    } else {
        front = front->next;
        rear->next = front;
    }

    free(temp);
    return val;
}

int countElements() {
    if (front == NULL) return 0;
    int count = 0;
    Node *curr = front;
    do {
        count++;
        curr = curr->next;
    } while (curr != front);
    return count;
}

void display() {
    if (front == NULL) {
        printf("empty\n");
        return;
    }
    Node *curr = front;
    printf("elements :");
    do {
        printf("%d\t", curr->data);
        curr = curr->next;
    } while (curr != front);
    printf("\n");
}

int main() {
    int choice, val;
    while (1) {
        printf("\n1.enqueue  2.dequeue  3.display  4.count  5.exit\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            printf("invalid input\n");
            while (getchar() != '\n');
            continue;
        }
        switch (choice) {
            case 1:
                printf("enter the no : ");
                if (scanf("%d", &val) == 1) enqueue(val);
                else {
                    printf("invalid value\n");
                    while (getchar() != '\n');
                }
                break;
            case 2:
                val = dequeue();
                if (val != -1) printf("deleted value: %d\n", val);
                break;
            case 3:
                display();
                break;
            case 4:
                printf("count: %d\n", countElements());
                break;
            case 5:
                while (front != NULL) dequeue();
                return 0;
            default:
                printf("invalid choice\n");
                break;
        }
    }
}