/* BINARY SEARCH TREE APPLICATION: Phone Directory (insert, search, display) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char name[30], phone[15];
    struct Node *left, *right;
} Node;

Node *insert(Node *root, const char *name, const char *phone) {
    int cmp;
    if (!root) {
        root = (Node *)malloc(sizeof(Node));
        if (!root) exit(1);
        strcpy(root->name, name);
        strcpy(root->phone, phone);
        root->left = root->right = NULL;
        return root;
    }
    cmp = strcmp(name, root->name);
    if (cmp < 0) root->left = insert(root->left, name, phone);
    else if (cmp > 0) root->right = insert(root->right, name, phone);
    else strcpy(root->phone, phone);          /* update existing contact */
    return root;
}

Node *search(Node *root, const char *name) {
    int cmp;
    while (root && (cmp = strcmp(name, root->name)) != 0)
        root = cmp < 0 ? root->left : root->right;
    return root;
}

void display(Node *r) {                       /* inorder = alphabetical */
    if (r) {
        display(r->left);
        printf("  %-20s %s\n", r->name, r->phone);
        display(r->right);
    }
}

int main(void) {
    Node *root = NULL, *found;
    char name[30], phone[15];
    int choice;

    while (1) {
        printf("\n1.Add  2.Search  3.Display  4.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1 || choice == 4) break;
        if (choice == 1) {
            printf("Name and phone: ");
            if (scanf("%29s %14s", name, phone) != 2) break;
            root = insert(root, name, phone);
        } else if (choice == 2) {
            printf("Name: ");
            if (scanf("%29s", name) != 1) break;
            found = search(root, name);
            if (found) printf("Phone: %s\n", found->phone);
            else printf("Contact not found\n");
        } else if (choice == 3) {
            if (!root) printf("Directory is empty\n");
            display(root);
        } else {
            printf("Invalid choice\n");
        }
    }
    return 0;
}
