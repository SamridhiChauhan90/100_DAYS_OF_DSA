#include <stdio.h>
#include <string.h>
#include <limits.h>
#define MAXE 100
#define INF  INT_MAX

typedef struct { int src, dest, weight; } Edge;

Edge edges[MAXE];
int  edgeCount, V;

void bellmanFord(int src) {
    int dist[V];
    for (int i = 0; i < V; i++) dist[i] = INF;
    dist[src] = 0;

    // Relax all edges V-1 times
    for (int i = 1; i <= V - 1; i++) {
        for (int j = 0; j < edgeCount; j++) {
            int u = edges[j].src;
            int v = edges[j].dest;
            int w = edges[j].weight;
            if (dist[u] != INF && dist[u] + w < dist[v])
                dist[v] = dist[u] + w;
        }
    }

    // Check for negative weight cycles
    for (int j = 0; j < edgeCount; j++) {
        int u = edges[j].src, v = edges[j].dest, w = edges[j].weight;
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            printf("Negative weight cycle detected!\n");
            return;
        }
    }

    printf("Bellman-Ford from vertex %d:\n", src);
    for (int i = 0; i < V; i++) {
        if (dist[i] == INF) printf("Vertex %d: INF\n", i);
        else printf("Vertex %d: %d\n", i, dist[i]);
    }
}

void addEdge(int s, int d, int w) {
    edges[edgeCount++] = (Edge){s, d, w};
}

int main() {
    V = 5; edgeCount = 0;
    addEdge(0,1,-1); addEdge(0,2, 4);
    addEdge(1,2, 3); addEdge(1,3, 2);
    addEdge(1,4, 2); addEdge(3,2, 5);
    addEdge(3,1, 1); addEdge(4,3,-3);

    bellmanFord(0);
    return 0;
}
// Output:
// Bellman-Ford from vertex 0:
// Vertex 0: 0
// Vertex 1: -1
// Vertex 2: 2
// Vertex 3: -2
// Vertex 4: 1

#include <stdio.h>
#include <string.h>
#include <limits.h>
#define MAXV 101
#define INF  INT_MAX

// Bellman-Ford with at most K+1 edges (K stops = K+1 edges)
int findCheapestPrice(int n, int** flights,
                      int flightsSize, int* colSize,
                      int src, int dst, int k) {
    int dist[MAXV];
    for (int i = 0; i < n; i++) dist[i] = INF;
    dist[src] = 0;

    // Relax edges exactly K+1 times
    for (int i = 0; i <= k; i++) {
        int temp[MAXV];
        memcpy(temp, dist, n * sizeof(int));

        for (int j = 0; j < flightsSize; j++) {
            int u = flights[j][0];
            int v = flights[j][1];
            int w = flights[j][2];
            // Use temp (last iteration's values) to avoid
            // using more than i+1 edges in one pass
            if (temp[u] != INF && temp[u] + w < dist[v])
                dist[v] = temp[u] + w;
        }
    }
    return dist[dst] == INF ? -1 : dist[dst];
}

int main() {
    // 4 cities, flights: 0->1(100), 1->2(100),
    //                    0->2(500)
    // src=0, dst=2, k=1
    int f[3][3] = {{0,1,100},{1,2,100},{0,2,500}};
    int* flights[3] = {f[0], f[1], f[2]};
    int cs[3] = {3,3,3};
    printf("Cheapest (k=1 stop): %d\n",
           findCheapestPrice(3, flights, 3, cs, 0, 2, 1)); // 200

    printf("Cheapest (k=0 stop): %d\n",
           findCheapestPrice(3, flights, 3, cs, 0, 2, 0)); // 500
    return 0;
}
// Output:
// Cheapest (k=1 stop): 200
// Cheapest (k=0 stop): 500
