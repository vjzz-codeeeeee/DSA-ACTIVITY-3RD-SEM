/* GRAPH APPLICATION: Shortest road route between cities (Dijkstra) */
#include <stdio.h>
#define MAX 20
#define INF 1000000000

void printPath(int parent[], int v) {
    if (parent[v] != -1) {
        printPath(parent, parent[v]);
        printf(" -> ");
    }
    printf("%d", v);
}

int main(void) {
    int g[MAX][MAX] = {{0}}, dist[MAX], parent[MAX], done[MAX] = {0};
    int n, e, i, k, u, v, w, src, dest;

    printf("Enter number of cities and roads: ");
    if (scanf("%d %d", &n, &e) != 2 || n < 1 || n > MAX) return 1;
    printf("Enter each road (city1 city2 km):\n");
    for (i = 0; i < e; i++) {
        if (scanf("%d %d %d", &u, &v, &w) != 3 ||
            u < 0 || u >= n || v < 0 || v >= n || w <= 0) return 1;
        g[u][v] = g[v][u] = w;
    }
    printf("Enter source and destination: ");
    if (scanf("%d %d", &src, &dest) != 2 ||
        src < 0 || src >= n || dest < 0 || dest >= n) return 1;

    for (i = 0; i < n; i++) { dist[i] = INF; parent[i] = -1; }
    dist[src] = 0;

    for (k = 0; k < n; k++) {
        u = -1;
        for (i = 0; i < n; i++)              /* nearest unvisited city */
            if (!done[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (dist[u] == INF) break;
        done[u] = 1;
        for (v = 0; v < n; v++)              /* improve neighbours */
            if (g[u][v] && dist[u] + g[u][v] < dist[v]) {
                dist[v] = dist[u] + g[u][v];
                parent[v] = u;
            }
    }

    if (dist[dest] == INF) {
        printf("No route found\n");
    } else {
        printf("\nShortest distance : %d km\nRoute             : ", dist[dest]);
        printPath(parent, dest);
        printf("\n");
    }
    return 0;
}
