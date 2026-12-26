#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100

typedef struct Node {
    int val;
    struct Node *left, *right;
} Node;

Node *newNode(int val) {
    Node *n = malloc(sizeof *n);
    if (!n) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    n->val = val;
    n->left = n->right = NULL;
    return n;
}

void preorder(const Node *n) {
    if (!n) return;
    printf("%d ", n->val);
    preorder(n->left);
    preorder(n->right);
}

void inorder(const Node *n) {
    if (!n) return;
    inorder(n->left);
    printf("%d ", n->val);
    inorder(n->right);
}

void postorder(const Node *n) {
    if (!n) return;
    postorder(n->left);
    postorder(n->right);
    printf("%d ", n->val);
}

/* Breadth-first, using an array as a queue (up to MAX_NODES nodes) */
void levelorder(const Node *root) {
    const Node *queue[MAX_NODES];
    int head = 0, tail = 0;

    if (root) queue[tail++] = root;
    while (head < tail) {
        const Node *n = queue[head++];
        printf("%d ", n->val);
        if (n->left && tail < MAX_NODES) queue[tail++] = n->left;
        if (n->right && tail < MAX_NODES) queue[tail++] = n->right;
    }
}

void freeTree(Node *n) {
    if (!n) return;
    freeTree(n->left);
    freeTree(n->right);
    free(n);
}

int main(void) {
    Node *root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);
    root->left->left = newNode(4);
    root->left->right = newNode(5);

    printf("Preorder:    "); preorder(root);
    printf("\nInorder:     "); inorder(root);
    printf("\nPostorder:   "); postorder(root);
    printf("\nLevel order: "); levelorder(root);
    printf("\n");

    freeTree(root);
    return 0;
}
