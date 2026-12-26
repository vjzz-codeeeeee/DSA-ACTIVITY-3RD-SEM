/* LIBRARY CATALOGUE using a right-threaded binary tree */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char name[30];
    int data, thread;              /* data = book ID, thread = 1: right points to successor */
    struct Node *left, *right;
} Node;

Node *insert(Node *root, int value, const char *name) {
    Node *p = root, *parent = NULL, *n;
    while (p) {
        if (value == p->data) return root;          /* ignore duplicate */
        parent = p;
        if (value < p->data) p = p->left;
        else p = p->thread ? NULL : p->right;
    }
    n = (Node *)malloc(sizeof(Node));
    if (!n) exit(1);
    n->data = value; strcpy(n->name, name); n->left = n->right = NULL; n->thread = 1;
    if (!parent) return n;
    if (value < parent->data) {
        parent->left = n;
        n->right = parent;
    } else {
        n->right = parent->right;
        parent->right = n;
        parent->thread = 0;
    }
    return root;
}

void inorder(Node *p) {
    while (p && p->left) p = p->left;
    while (p) {
        printf("  %-8d %s\n", p->data, p->name);
        if (p->thread) {
            p = p->right;                           /* follow the thread */
        } else {
            p = p->right;
            while (p->left) p = p->left;
        }
    }
}

int main(void) {
    Node *root = NULL;
    char name[30];
    int n, i, value;
    printf("Enter number of books: ");
    if (scanf("%d", &n) != 1 || n < 1) return 1;
    for (i = 0; i < n; i++) {
        printf("Book ID and title: ");
        if (scanf("%d %29s", &value, name) != 2) return 1;
        root = insert(root, value, name);
    }
    printf("\n  BOOK ID  TITLE\n");
    inorder(root);
    return 0;
}
