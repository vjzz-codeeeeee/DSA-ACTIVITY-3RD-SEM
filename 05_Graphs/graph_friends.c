/* GRAPH APPLICATION: Friend network using BFS and DFS */
#include <stdio.h>
#define MAX 20

int g[MAX][MAX], visited[MAX], n;

void dfs(int u) {
    int v;
    visited[u] = 1;
    printf("%d ", u);
    for (v = 0; v < n; v++)
        if (g[u][v] && !visited[v]) dfs(v);
}

void bfs(int start) {
    int queue[MAX], level[MAX], front = 0, rear = 0, u, v;
    for (v = 0; v < n; v++) level[v] = -1;
    level[start] = 0;
    queue[rear++] = start;
    while (front < rear) {
        u = queue[front++];
        if (u != start)
            printf("  Person %d : %d step(s) away\n", u, level[u]);
        for (v = 0; v < n; v++)
            if (g[u][v] && level[v] == -1) {
                level[v] = level[u] + 1;
                queue[rear++] = v;
            }
    }
}

int main(void) {
    int e, i, u, v, start;
    printf("Enter number of people and friendships: ");
    if (scanf("%d %d", &n, &e) != 2 || n < 1 || n > MAX) return 1;
    printf("Enter each friendship (person1 person2):\n");
    for (i = 0; i < e; i++) {
        if (scanf("%d %d", &u, &v) != 2 ||
            u < 0 || u >= n || v < 0 || v >= n) return 1;
        g[u][v] = g[v][u] = 1;
    }
    printf("Enter starting person: ");
    if (scanf("%d", &start) != 1 || start < 0 || start >= n) return 1;

    printf("\nConnections (BFS):\n");
    bfs(start);
    printf("\nDFS order: ");
    dfs(start);
    printf("\n");
    return 0;
}
