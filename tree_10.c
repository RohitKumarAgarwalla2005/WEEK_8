#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left, *right;
};

struct node* createNode(int data) {
    struct node* n = malloc(sizeof(struct node));
    if (!n) return NULL;
    n->data = data;
    n->left = n->right = NULL;
    return n;
}

struct queue {
    int front, rear, size, capacity;
    struct node **array;
};

struct queue* createQueue(unsigned capacity) {
    struct queue* q = malloc(sizeof(struct queue));
    if (!q) return NULL;
    
    q->array = malloc(capacity * sizeof(struct node*));
    if (!q->array) {
        free(q);
        return NULL;
    }
    
    q->capacity = capacity;
    q->front = q->size = 0;
    q->rear = capacity - 1;
    return q;
}

int isEmpty(struct queue* q) {
    return (q->size == 0);
}

void enqueue(struct queue* q, struct node* item) {
    if (q->size == q->capacity) return;
    q->rear = (q->rear + 1) % q->capacity;
    q->array[q->rear] = item;
    q->size++;
}

struct node* dequeue(struct queue* q) {
    if (isEmpty(q)) return NULL;
    struct node* item = q->array[q->front];
    q->front = (q->front + 1) % q->capacity;
    q->size--;
    return item;
}

void freeQueue(struct queue* q) {
    if (q) {
        free(q->array);
        free(q);
    }
}

void levelOrder(struct node* root) {
    if (!root) return;
    
    struct queue* q = createQueue(100);
    if (!q) return;
    
    enqueue(q, root);
    while (!isEmpty(q)) {
        struct node* node = dequeue(q);
        printf("%d ", node->data);
        
        if (node->left) 
            enqueue(q, node->left);
        if (node->right)
            enqueue(q, node->right);
    }
    
    freeQueue(q);
}

void freeTree(struct node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void) {
    struct node* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);

    printf("Level order traversal: ");
    levelOrder(root);
    printf("\n");

    freeTree(root);
    return 0;
}