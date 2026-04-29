#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#define MAXV 8

int adj[MAXV][MAXV];
int visited[MAXV];
int recStack[MAXV]; // Tracks nodes in current DFS path
int V;

bool dfsDirCycle(int v) {
    visited[v]  = 1;
    recStack[v] = 1;

    for (int i = 0; i < V; i++) {
        if (!adj[v][i]) continue;
        if (!visited[i] && dfsDirCycle(i)) return true;
        // If neighbour is in current recursion stack -> cycle
        else if (recStack[i]) return true;
    }
    recStack[v] = 0; // Remove from path on backtrack
    return false;
}

bool hasCycleDirected() {
    memset(visited,  0, sizeof(visited));
    memset(recStack, 0, sizeof(recStack));
    for (int i = 0; i < V; i++)
        if (!visited[i])
            if (dfsDirCycle(i)) return true;
    return false;
}

void addEdge(int s, int d) { adj[s][d] = 1; } // Directed!

int main() {
    // Graph 1: With cycle 0->1->2->0
    V = 4;
    memset(adj, 0, sizeof(adj));
    addEdge(0,1); addEdge(1,2);
    addEdge(2,0); addEdge(2,3);
    printf("Directed Graph 1 cycle: %s\n",
           hasCycleDirected() ? "Yes" : "No"); // Yes

    // Graph 2: DAG (no cycle)
    memset(adj, 0, sizeof(adj));
    addEdge(0,1); addEdge(0,2);
    addEdge(1,3); addEdge(2,3);
    printf("Directed Graph 2 cycle: %s\n",
           hasCycleDirected() ? "Yes" : "No"); // No
    return 0;
}
// Output:
// Directed Graph 1 cycle: Yes
// Directed Graph 2 cycle: No

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#define MAXV 2000

int adj[MAXV][MAXV];
int visited[MAXV];
int recStack[MAXV];
int numCourses;

bool dfsCycle(int v) {
    visited[v] = recStack[v] = 1;
    for (int i = 0; i < numCourses; i++) {
        if (!adj[v][i]) continue;
        if (!visited[i] && dfsCycle(i)) return true;
        else if (recStack[i]) return true;
    }
    recStack[v] = 0;
    return false;
}

// Returns true if all courses can be finished
bool canFinish(int n, int** prerequisites,
               int preSize, int* colSize) {
    numCourses = n;
    memset(adj,      0, sizeof(adj));
    memset(visited,  0, sizeof(visited));
    memset(recStack, 0, sizeof(recStack));

    for (int i = 0; i < preSize; i++)
        adj[prerequisites[i][0]][prerequisites[i][1]] = 1;

    for (int i = 0; i < n; i++)
        if (!visited[i])
            if (dfsCycle(i)) return false;
    return true;
}

int main() {
    // [[1,0]]: course 1 requires 0 (no cycle)
    int p1[1][2] = {{1,0}};
    int* pre1[1] = {p1[0]};
    int cs1[1]   = {2};
    printf("Can finish 2 courses [1,0]: %s\n",
           canFinish(2, pre1, 1, cs1) ? "true" : "false");

    // [[1,0],[0,1]]: cycle!
    int p2[2][2] = {{1,0},{0,1}};
    int* pre2[2] = {p2[0], p2[1]};
    int cs2[2]   = {2,2};
    printf("Can finish 2 courses [1,0][0,1]: %s\n",
           canFinish(2, pre2, 2, cs2) ? "true" : "false");
    return 0;
}
// Output:
// Can finish 2 courses [1,0]: true
// Can finish 2 courses [1,0][0,1]: false