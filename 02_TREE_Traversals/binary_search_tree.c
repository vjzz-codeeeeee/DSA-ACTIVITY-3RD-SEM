#include <stdio.h>
#include <stdlib.h>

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

Node *insert(Node *root, int val) {
    if (!root) return newNode(val);
    if (val < root->val)
        root->left = insert(root->left, val);
    else if (val > root->val)
        root->right = insert(root->right, val);
    return root;
}

int search(const Node *root, int val) {
    if (!root) return 0;
    if (val == root->val) return 1;
    return search(val < root->val ? root->left : root->right, val);
}

Node *deleteNode(Node *root, int val) {
    if (!root) return NULL;
    if (val < root->val) {
        root->left = deleteNode(root->left, val);
    } else if (val > root->val) {
        root->right = deleteNode(root->right, val);
    } else if (!root->left || !root->right) {
        Node *child = root->left ? root->left : root->right;
        free(root);
        return child;
    } else {
        Node *succ = root->right;
        while (succ->left) succ = succ->left;
        root->val = succ->val;
        root->right = deleteNode(root->right, succ->val);
    }
    return root;
}

void inorder(const Node *n) {
    if (!n) return;
    inorder(n->left);
    printf("%d ", n->val);
    inorder(n->right);
}

void freeTree(Node *n) {
    if (!n) return;
    freeTree(n->left);
    freeTree(n->right);
    free(n);
}

int main(void) {
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    Node *root = NULL;

    for (size_t i = 0; i < sizeof values / sizeof values[0]; i++)
        root = insert(root, values[i]);

    printf("Inorder: "); inorder(root);
    printf("\nSearch 60: %s\n", search(root, 60) ? "found" : "not found");

    root = deleteNode(root, 50);
    printf("After deleting 50: "); inorder(root);
    printf("\n");

    freeTree(root);
    return 0;
}
