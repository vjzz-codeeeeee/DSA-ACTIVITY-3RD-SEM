/* LEFTIST TREE APPLICATION: Merging two printer queues (fewest pages first) */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key, id, s;                 /* s = shortest path to a NULL link */
    struct Node *left, *right;
} Node;

Node *merge(Node *a, Node *b) {
    Node *t;
    if (!a) return b;
    if (!b) return a;
    if (b->key < a->key) { t = a; a = b; b = t; }   /* smaller key on top */
    a->right = merge(a->right, b);
    if (!a->left || a->left->s < a->right->s) {     /* leftist property */
        t = a->left; a->left = a->right; a->right = t;
    }
    a->s = a->right ? a->right->s + 1 : 1;
    return a;
}

Node *insert(Node *root, int key, int id) {
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) exit(1);
    n->key = key; n->id = id; n->s = 1;
    n->left = n->right = NULL;
    return merge(root, n);
}

Node *removeMin(Node *root) {
    Node *rest = merge(root->left, root->right);
    free(root);
    return rest;
}

Node *readQueue(int number) {
    Node *root = NULL;
    int n, i, id, pages;
    printf("Number of jobs in printer %d: ", number);
    if (scanf("%d", &n) != 1) exit(1);
    for (i = 0; i < n; i++) {
        printf("Job ID and pages: ");
        if (scanf("%d %d", &id, &pages) != 2) exit(1);
        root = insert(root, pages, id);
    }
    return root;
}

int main(void) {
    Node *a = readQueue(1), *b = readQueue(2);
    Node *root = merge(a, b);                 /* printer 2 moves its jobs */
    printf("\nMerged print order:\n");
    while (root) {
        printf("  Job %d (%d pages)\n", root->id, root->key);
        root = removeMin(root);
    }
    return 0;
}
