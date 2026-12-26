/* QUEUE APPLICATION: Hospital Token System using two circular queues */
#include <stdio.h>
#include <string.h>

#define MAX 5
#define LEN 30

typedef struct {
    char name[MAX][LEN];
    int token[MAX];
    int front, count;
} Queue;

void enqueue(Queue *q, const char *name, int token) {
    int rear = (q->front + q->count) % MAX;      /* circular position */
    strcpy(q->name[rear], name);
    q->token[rear] = token;
    q->count++;
}

int dequeue(Queue *q, char *name) {
    int token = q->token[q->front];
    strcpy(name, q->name[q->front]);
    q->front = (q->front + 1) % MAX;
    q->count--;
    return token;
}

void show(const char *title, const Queue *q) {
    int i, pos;
    printf("\n  %s\n  +-------+--------------------------------+\n", title);
    printf("  | Token | Patient                        |\n");
    printf("  +-------+--------------------------------+\n");
    if (q->count == 0)
        printf("  | %-5s | %-30s |\n", "-", "(empty)");
    for (i = 0; i < q->count; i++) {
        pos = (q->front + i) % MAX;
        printf("  | %-5d | %-30s |\n", q->token[pos], q->name[pos]);
    }
    printf("  +-------+--------------------------------+\n");
}

int readLine(char *text) {
    int c;
    if (!fgets(text, LEN, stdin)) return 0;
    if (!strchr(text, '\n'))                     /* discard extra characters */
        while ((c = getchar()) != '\n' && c != EOF) {}
    text[strcspn(text, "\n")] = '\0';
    return 1;
}

int main(void) {
    Queue emergency, normal, *q;
    char input[LEN], name[LEN];
    int nextToken = 101, token;

    emergency.front = emergency.count = 0;
    normal.front = normal.count = 0;

    while (1) {
        printf("\n  ====================================\n");
        printf("        CITY HOSPITAL TOKEN SYSTEM\n");
        printf("  ====================================\n");
        printf("  Waiting - Emergency: %d   Normal: %d\n", emergency.count, normal.count);
        printf("  1. Normal patient     2. Emergency patient\n");
        printf("  3. Call next patient  4. Show queues\n");
        printf("  5. Exit\n");
        printf("  Choice: ");
        if (!readLine(input)) break;

        if (strcmp(input, "1") == 0 || strcmp(input, "2") == 0) {
            q = (input[0] == '1') ? &normal : &emergency;
            if (q->count == MAX) {
                printf("  >> Queue is full!\n");
                continue;
            }
            printf("  Patient name: ");
            if (!readLine(name)) break;
            if (name[0] == '\0') continue;
            enqueue(q, name, nextToken);
            printf("  >> Token %d issued to %s\n", nextToken++, name);
        } else if (strcmp(input, "3") == 0) {
            if (emergency.count > 0)
                q = &emergency;                  /* emergency goes first */
            else if (normal.count > 0)
                q = &normal;
            else {
                printf("  >> No patients waiting!\n");
                continue;
            }
            token = dequeue(q, name);
            printf("  >> NOW SERVING: Token %d - %s\n", token, name);
        } else if (strcmp(input, "4") == 0) {
            show("EMERGENCY QUEUE", &emergency);
            show("NORMAL QUEUE", &normal);
        } else if (strcmp(input, "5") == 0) {
            break;
        } else {
            printf("  >> Invalid choice!\n");
        }
    }
    printf("\n  Thank you!\n");
    return 0;
}
