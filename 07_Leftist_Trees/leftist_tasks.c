/* LEFTIST TREE APPLICATION: Task scheduler (smaller number = more urgent) */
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

int main(void) {
    Node *root = NULL;
    int choice, id, priority;
    while (1) {
        printf("\n1.Add task  2.Run next  3.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1 || choice == 3) break;
        if (choice == 1) {
            printf("Task ID and priority: ");
            if (scanf("%d %d", &id, &priority) != 2) break;
            root = insert(root, priority, id);
        } else if (choice == 2) {
            if (!root) { printf("No tasks\n"); continue; }
            printf("Running task %d (priority %d)\n", root->id, root->key);
            root = removeMin(root);
        } else {
            printf("Invalid choice\n");
        }
    }
    return 0;
}
