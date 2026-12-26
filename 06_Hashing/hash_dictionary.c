/* HASHING APPLICATION: Word dictionary using separate chaining */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 11

typedef struct Node {
    char word[30], meaning[30];
    struct Node *next;
} Node;

Node *table[SIZE];

unsigned hash(const char *s) {
    unsigned h = 0;
    while (*s) h = h * 31 + (unsigned char)*s++;
    return h % SIZE;
}

Node *find(const char *word) {
    Node *p = table[hash(word)];
    while (p && strcmp(p->word, word) != 0) p = p->next;
    return p;
}

void add(const char *word, const char *meaning) {
    Node *p = find(word);
    unsigned h = hash(word);
    if (!p) {                                  /* new word: add at front */
        p = (Node *)malloc(sizeof(Node));
        if (!p) exit(1);
        strcpy(p->word, word);
        p->next = table[h];
        table[h] = p;
    }
    strcpy(p->meaning, meaning);
    printf("Saved in bucket %u\n", h);
}

int main(void) {
    char word[30], meaning[30];
    int choice;
    Node *p;
    while (1) {
        printf("\n1.Add  2.Search  3.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1 || choice == 3) break;
        if (choice == 1) {
            printf("Word and meaning: ");
            if (scanf("%29s %29s", word, meaning) != 2) break;
            add(word, meaning);
        } else if (choice == 2) {
            printf("Word: ");
            if (scanf("%29s", word) != 1) break;
            p = find(word);
            if (p) printf("Meaning: %s\n", p->meaning);
            else printf("Word not found\n");
        } else {
            printf("Invalid choice\n");
        }
    }
    return 0;
}
