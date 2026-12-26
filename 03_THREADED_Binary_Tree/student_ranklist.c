/* STUDENT RANK LIST using a double-threaded binary tree */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char name[30];
    int data, lthread, rthread;    /* data = marks; 1 = thread */
    struct Node *left, *right;
} Node;

Node *insert(Node *root, int value, const char *name) {
    Node *p = root, *parent = NULL, *n;
    while (p) {
        parent = p;
        if (value < p->data) p = p->lthread ? NULL : p->left;
        else p = p->rthread ? NULL : p->right;
    }
    n = (Node *)malloc(sizeof(Node));
    if (!n) exit(1);
    n->data = value; strcpy(n->name, name); n->lthread = n->rthread = 1;
    n->left = n->right = NULL;
    if (!parent) return n;
    if (value < parent->data) {
        n->left = parent->left;    /* predecessor */
        n->right = parent;         /* successor   */
        parent->left = n;
        parent->lthread = 0;
    } else {
        n->right = parent->right;
        n->left = parent;
        parent->right = n;
        parent->rthread = 0;
    }
    return root;
}

void rankList(Node *p) {
    int rank = 1;
    while (p && !p->rthread) p = p->right;
    while (p) {
        printf("  %-6d %-20s %d\n", rank++, p->name, p->data);
        if (p->lthread) {
            p = p->left;
        } else {
            p = p->left;
            while (!p->rthread) p = p->right;
        }
    }
}

int main(void) {
    Node *root = NULL;
    char name[30];
    int n, i, value;
    printf("Enter number of students: ");
    if (scanf("%d", &n) != 1 || n < 1) return 1;
    for (i = 0; i < n; i++) {
        printf("Marks and name: ");
        if (scanf("%d %29s", &value, name) != 2) return 1;
        root = insert(root, value, name);
    }
    printf("\n  RANK   NAME                 MARKS\n");
    rankList(root);
    return 0;
}
