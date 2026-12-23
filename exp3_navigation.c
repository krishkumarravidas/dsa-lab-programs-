#include <stdio.h>
#include <limits.h>

#define MAX 20
#define INF INT_MAX

int graph[MAX][MAX];
char name[MAX][30];

void printPath(int parent[], int v) {
    if (parent[v] != -1) {
        printPath(parent, parent[v]);
        printf(" -> ");
    }
    printf("%s", name[v]);
}

void dijkstra(int n, int src, int dest) {
    int dist[MAX], visited[MAX] = {0}, parent[MAX];

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;

        if (dist[u] == INF || u == dest)
            break;
        visited[u] = 1;

        for (int v = 0; v < n; v++)
            if (graph[u][v] && !visited[v] && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
    }

    if (dist[dest] == INF) {
        printf("No route from %s to %s\n", name[src], name[dest]);
        return;
    }
    printf("\nShortest route: ");
    printPath(parent, dest);
    printf("\nTotal distance: %d km\n", dist[dest]);
}

int main() {
    int n, e, u, v, d, src, dest;

    printf("Enter number of locations: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX)
        return 1;

    for (int i = 0; i < n; i++) {
        printf("Name of location %d: ", i);
        scanf("%29s", name[i]);
    }

    printf("Enter number of roads: ");
    if (scanf("%d", &e) != 1)
        return 1;

    printf("Enter each road as: from to distance\n");
    for (int i = 0; i < e; i++) {
        if (scanf("%d %d %d", &u, &v, &d) != 3)
            return 1;
        if (u < 0 || u >= n || v < 0 || v >= n || d <= 0) {
            printf("Invalid road, enter again\n");
            i--;
            continue;
        }
        graph[u][v] = graph[v][u] = d;
    }

    printf("Enter source and destination numbers: ");
    if (scanf("%d %d", &src, &dest) != 2 || src < 0 || src >= n || dest < 0 || dest >= n) {
        printf("Invalid location\n");
        return 1;
    }

    dijkstra(n, src, dest);
    return 0;
}
