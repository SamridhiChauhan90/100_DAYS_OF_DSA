#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#define MAXV 10

int adj[MAXV][MAXV];
int visited[MAXV];
int V;

bool dfsCycle(int v, int parent) {
    visited[v] = 1;
    for (int i = 0; i < V; i++) {
        if (!adj[v][i]) continue;
        if (!visited[i]) {
            if (dfsCycle(i, v)) return true;
        } else if (i != parent) {
            // Visited neighbour that isn't parent = cycle
            return true;
        }
    }
    return false;
}

bool hasCycle() {
    memset(visited, 0, sizeof(visited));
    for (int i = 0; i < V; i++)
        if (!visited[i])
            if (dfsCycle(i, -1)) return true;
    return false;
}

void addEdge(int s, int d) { adj[s][d] = adj[d][s] = 1; }

int main() {
    // Graph 1: With cycle
    V = 4;
    memset(adj, 0, sizeof(adj));
    addEdge(0,1); addEdge(1,2);
    addEdge(2,3); addEdge(3,0); // Cycle: 0-1-2-3-0
    printf("Graph 1 has cycle: %s\n",
           hasCycle() ? "Yes" : "No"); // Yes

    // Graph 2: No cycle (tree)
    memset(adj, 0, sizeof(adj));
    addEdge(0,1); addEdge(1,2); addEdge(2,3);
    printf("Graph 2 has cycle: %s\n",
           hasCycle() ? "Yes" : "No"); // No
    return 0;
}
// Output:
// Graph 1 has cycle: Yes
// Graph 2 has cycle: No

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#define MAXV 100

int adj[MAXV][MAXV];
int visited[MAXV];
int parent[MAXV];
int V;

// BFS-based cycle detection for undirected graph
bool bfsCycle(int start) {
    int queue[MAXV];
    int front = 0, rear = 0;
    visited[start] = 1;
    parent[start]  = -1;
    queue[rear++]  = start;

    while (front < rear) {
        int v = queue[front++];
        for (int i = 0; i < V; i++) {
            if (!adj[v][i]) continue;
            if (!visited[i]) {
                visited[i] = 1;
                parent[i]  = v;
                queue[rear++] = i;
            } else if (i != parent[v]) {
                return true; // Back edge found
            }
        }
    }
    return false;
}

bool hasCycleBFS() {
    memset(visited, 0, sizeof(visited));
    for (int i = 0; i < V; i++)
        if (!visited[i])
            if (bfsCycle(i)) return true;
    return false;
}

void addEdge(int s, int d) { adj[s][d] = adj[d][s] = 1; }

int main() {
    V = 5;
    memset(adj, 0, sizeof(adj));
    addEdge(0,1); addEdge(1,2);
    addEdge(2,3); addEdge(3,4);
    addEdge(4,1); // Creates cycle: 1-2-3-4-1
    printf("Has Cycle (BFS): %s\n",
           hasCycleBFS() ? "Yes" : "No"); // Yes

    memset(adj, 0, sizeof(adj));
    addEdge(0,1); addEdge(1,2); addEdge(2,3);
    printf("Has Cycle (BFS): %s\n",
           hasCycleBFS() ? "Yes" : "No"); // No
    return 0;
}
// Output:
// Has Cycle (BFS): Yes
// Has Cycle (BFS): No