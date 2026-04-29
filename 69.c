#include <stdio.h>
#include <string.h>
#include <limits.h>
#define MAXV 9
#define INF  INT_MAX

int graph[MAXV][MAXV];
int V;

int minDistance(int dist[], bool visited[]) {
    int min = INF, minIdx = -1;
    for (int v = 0; v < V; v++)
        if (!visited[v] && dist[v] <= min) {
            min = dist[v]; minIdx = v;
        }
    return minIdx;
}

void dijkstra(int src) {
    int  dist[MAXV];
    bool visited[MAXV];

    for (int i = 0; i < V; i++) {
        dist[i]    = INF;
        visited[i] = false;
    }
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, visited);
        if (u == -1) break;
        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v]
                && dist[u] != INF
                && dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v];
        }
    }

    printf("Dijkstra from vertex %d:\n", src);
    printf("%-8s %-10s\n", "Vertex", "Distance");
    for (int i = 0; i < V; i++) {
        if (dist[i] == INF) printf("%-8d INF\n", i);
        else                printf("%-8d %-10d\n", i, dist[i]);
    }
}

int main() {
    V = 5;
    memset(graph, 0, sizeof(graph));
    // Weighted undirected graph
    graph[0][1] = graph[1][0] = 10;
    graph[0][2] = graph[2][0] = 3;
    graph[1][2] = graph[2][1] = 1;
    graph[1][3] = graph[3][1] = 2;
    graph[2][3] = graph[3][2] = 8;
    graph[2][4] = graph[4][2] = 2;
    graph[3][4] = graph[4][3] = 7;

    dijkstra(0);
    return 0;
}
// Output:
// Vertex   Distance
// 0        0
// 1        4
// 2        3
// 3        6
// 4        5

#include <stdio.h>
#include <string.h>
#include <limits.h>
#define MAXV 101
#define INF  INT_MAX

int graph[MAXV][MAXV];
int V;

int minDist(int dist[], int vis[]) {
    int min = INF, idx = -1;
    for (int i = 1; i <= V; i++)
        if (!vis[i] && dist[i] < min) { min = dist[i]; idx = i; }
    return idx;
}

// times[i] = [u, v, w]: signal from u to v takes w ms
int networkDelayTime(int** times, int timesSize,
                     int* colSize, int n, int k) {
    V = n;
    memset(graph, 0, sizeof(graph));
    for (int i = 0; i < timesSize; i++)
        graph[times[i][0]][times[i][1]] = times[i][2];

    int dist[MAXV], vis[MAXV];
    for (int i = 1; i <= n; i++) { dist[i] = INF; vis[i] = 0; }
    dist[k] = 0;

    for (int c = 0; c < n - 1; c++) {
        int u = minDist(dist, vis);
        if (u == -1) break;
        vis[u] = 1;
        for (int v = 1; v <= n; v++) {
            if (graph[u][v] && !vis[v]
                && dist[u] != INF
                && dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v];
        }
    }

    int maxDist = 0;
    for (int i = 1; i <= n; i++) {
        if (dist[i] == INF) return -1;
        if (dist[i] > maxDist) maxDist = dist[i];
    }
    return maxDist;
}

int main() {
    // times = [[2,1,1],[2,3,1],[3,4,1]], n=4, k=2
    int t[3][3] = {{2,1,1},{2,3,1},{3,4,1}};
    int* times[3] = {t[0], t[1], t[2]};
    int cs[3] = {3,3,3};
    printf("Network delay time: %d\n",
           networkDelayTime(times, 3, cs, 4, 2)); // 2
    return 0;
}
// Output: Network delay time: 2