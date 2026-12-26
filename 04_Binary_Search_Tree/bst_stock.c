/* BINARY SEARCH TREE APPLICATION: Product Inventory (insert, delete, display) */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int id, qty;
    struct Node *left, *right;
} Node;

Node *insert(Node *root, int id, int qty) {
    if (!root) {
        root = (Node *)malloc(sizeof(Node));
        if (!root) exit(1);
        root->id = id;
        root->qty = qty;
        root->left = root->right = NULL;
    } else if (id < root->id) {
        root->left = insert(root->left, id, qty);
    } else if (id > root->id) {
        root->right = insert(root->right, id, qty);
    } else {
        root->qty = qty;                      /* update stock */
    }
    return root;
}

Node *removeNode(Node *root, int id) {
    Node *temp;
    if (!root) {
        printf("Product not found\n");
    } else if (id < root->id) {
        root->left = removeNode(root->left, id);
    } else if (id > root->id) {
        root->right = removeNode(root->right, id);
    } else if (root->left && root->right) {   /* two children */
        for (temp = root->right; temp->left; temp = temp->left) {}
        root->id = temp->id;
        root->qty = temp->qty;
        root->right = removeNode(root->right, temp->id);
    } else {                                  /* zero or one child */
        temp = root->left ? root->left : root->right;
        free(root);
        return temp;
    }
    return root;
}

void display(Node *r) {
    if (r) {
        display(r->left);
        printf("  ID %-6d Stock %d\n", r->id, r->qty);
        display(r->right);
    }
}

int main(void) {
    Node *root = NULL;
    int choice, id, qty;

    while (1) {
        printf("\n1.Add  2.Delete  3.Display  4.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1 || choice == 4) break;
        if (choice == 1) {
            printf("Product ID and quantity: ");
            if (scanf("%d %d", &id, &qty) != 2) break;
            root = insert(root, id, qty);
        } else if (choice == 2) {
            printf("Product ID: ");
            if (scanf("%d", &id) != 1) break;
            root = removeNode(root, id);
        } else if (choice == 3) {
            if (!root) printf("Inventory is empty\n");
            display(root);
        } else {
            printf("Invalid choice\n");
        }
    }
    return 0;
}
