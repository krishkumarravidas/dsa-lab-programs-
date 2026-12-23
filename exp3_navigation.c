#include <stdio.h>
#define INF 99999

int g[20][20], n;
char name[20][30];

void printPath(int p[], int v) {
    if (p[v] != -1) { printPath(p, p[v]); printf(" -> "); }
    printf("%s", name[v]);
}

int main() {
    int e, u, v, d, src, dest, dist[20], vis[20] = {0}, p[20];
    printf("Enter number of locations: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) { printf("Name of location %d: ", i); scanf("%s", name[i]); }
    printf("Enter number of roads: ");
    scanf("%d", &e);
    printf("Enter each road as: from to distance\n");
    for (int i = 0; i < e; i++) { scanf("%d %d %d", &u, &v, &d); g[u][v] = g[v][u] = d; }
    printf("Enter source and destination numbers: ");
    scanf("%d %d", &src, &dest);
    for (int i = 0; i < n; i++) { dist[i] = INF; p[i] = -1; }
    dist[src] = 0;
    for (int c = 0; c < n; c++) {
        int m = -1;
        for (int i = 0; i < n; i++)
            if (!vis[i] && (m == -1 || dist[i] < dist[m])) m = i;
        vis[m] = 1;
        for (int i = 0; i < n; i++)
            if (g[m][i] && !vis[i] && dist[m] + g[m][i] < dist[i]) { dist[i] = dist[m] + g[m][i]; p[i] = m; }
    }
    if (dist[dest] == INF) { printf("No route\n"); return 0; }
    printf("\nShortest route: ");
    printPath(p, dest);
    printf("\nTotal distance: %d km\n", dist[dest]);
    return 0;
}
