#include <stdio.h>
#include <string.h>

#define MAX 10
#define LEN 50

typedef struct {
    char page[MAX][LEN];
    int top;
} Stack;

void push(Stack *s, const char *p) {
    if (s->top == MAX - 1) {                 /* full: drop the oldest page */
        memmove(s->page[0], s->page[1], (MAX - 1) * LEN);
        s->top--;
    }
    strcpy(s->page[++s->top], p);
}

void pop(Stack *s, char *p) {
    strcpy(p, s->page[s->top--]);
}

void show(const char *title, const Stack *s) {
    int i;
    printf("\n  %s\n  +--------------------------------+\n", title);
    if (s->top == -1)
        printf("  | %-30s |\n", "(empty)");
    for (i = s->top; i >= 0; i--)
        printf("  | %-30.30s |%s\n", s->page[i], i == s->top ? " <- TOP" : "");
    printf("  +--------------------------------+\n");
}

int readLine(char *text) {
    if (!fgets(text, LEN, stdin)) return 0;
    if (!strchr(text, '\n')) {               /* discard extra characters */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    text[strcspn(text, "\n")] = '\0';
    return 1;
}

int main(void) {
    Stack back, forward;
    char current[LEN] = "home", input[LEN];
    back.top = -1;
    forward.top = -1;

    while (1) {
        printf("\n  ==================================\n");
        printf("          BROWSER HISTORY\n");
        printf("  ==================================\n");
        printf("  Current page : %s\n", current);
        printf("  ----------------------------------\n");
        printf("  1. Visit page     2. Back\n");
        printf("  3. Forward        4. Show history\n");
        printf("  5. Exit\n");
        printf("  Choice: ");
        if (!readLine(input)) break;

        if (strcmp(input, "1") == 0) {
            printf("  Enter website: ");
            if (!readLine(input)) break;
            if (input[0] == '\0') continue;
            push(&back, current);
            strcpy(current, input);
            forward.top = -1;                /* new visit clears forward */
        } else if (strcmp(input, "2") == 0) {
            if (back.top == -1) {
                printf("  >> No page to go back to!\n");
            } else {
                push(&forward, current);
                pop(&back, current);
            }
        } else if (strcmp(input, "3") == 0) {
            if (forward.top == -1) {
                printf("  >> No page to go forward to!\n");
            } else {
                push(&back, current);
                pop(&forward, current);
            }
        } else if (strcmp(input, "4") == 0) {
            show("BACK STACK", &back);
            show("FORWARD STACK", &forward);
        } else if (strcmp(input, "5") == 0) {
            break;
        } else {
            printf("  >> Invalid choice!\n");
        }
    }
    printf("\n  Thank you!\n");
    return 0;
}