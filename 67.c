#include <stdio.h>
#include <string.h>
#define MAXV 8

int adj[MAXV][MAXV];
int visited[MAXV];
int stack[MAXV];
int stackTop;
int V;

void dfsTopoSort(int v) {
    visited[v] = 1;
    for (int i = 0; i < V; i++)
        if (adj[v][i] && !visited[i])
            dfsTopoSort(i);
    stack[++stackTop] = v; // Push to stack after all descendants
}

void topologicalSort() {
    memset(visited, 0, sizeof(visited));
    stackTop = -1;
    for (int i = 0; i < V; i++)
        if (!visited[i]) dfsTopoSort(i);

    printf("Topological Order (DFS): ");
    while (stackTop >= 0) printf("%d ", stack[stackTop--]);
    printf("\n");
}

void addEdge(int s, int d) { adj[s][d] = 1; }

int main() {
    // Course dependency graph
    V = 6;
    memset(adj, 0, sizeof(adj));
    addEdge(5,2); addEdge(5,0);
    addEdge(4,0); addEdge(4,1);
    addEdge(2,3); addEdge(3,1);
    topologicalSort();
    return 0;
}
// Output: Topological Order (DFS): 5 4 2 3 1 0

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAXV 2000

int adj[MAXV][MAXV];
int visited[MAXV];  // 0=unvisited, 1=visiting, 2=done
int result[MAXV];
int resIdx;
int N;

bool dfs(int v) {
    if (visited[v] == 1) return false; // Cycle!
    if (visited[v] == 2) return true;  // Already processed

    visited[v] = 1; // Mark as being visited
    for (int i = 0; i < N; i++) {
        if (adj[v][i])
            if (!dfs(i)) return false;
    }
    visited[v]       = 2;
    result[resIdx++] = v;
    return true;
}

int* findOrder(int numCourses, int** prereqs,
               int preSize, int* colSize,
               int* returnSize) {
    N = numCourses;
    memset(adj,     0, sizeof(adj));
    memset(visited, 0, sizeof(visited));
    resIdx = 0;

    for (int i = 0; i < preSize; i++)
        adj[prereqs[i][0]][prereqs[i][1]] = 1;

    for (int i = 0; i < numCourses; i++)
        if (!visited[i])
            if (!dfs(i)) { *returnSize = 0; return NULL; }

    // Reverse result (we pushed in post-order)
    for (int i = 0, j = resIdx-1; i < j; i++, j--) {
        int tmp = result[i]; result[i] = result[j]; result[j] = tmp;
    }
    *returnSize = resIdx;
    return result;
}

int main() {
    int p[2][2] = {{1,0},{2,0}};
    int* pre[2] = {p[0], p[1]};
    int cs[2]   = {2, 2};
    int returnSize;
    int* order = findOrder(3, pre, 2, cs, &returnSize);

    printf("Course order: ");
    for (int i = 0; i < returnSize; i++)
        printf("%d ", order[i]);
    printf("\n");
    return 0;
}
// Output: Course order: 0 1 2  (or 0 2 1)