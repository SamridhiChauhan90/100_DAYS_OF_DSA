#include <stdio.h>
#include <stdlib.h>
#define MAX 6

typedef struct {
    int matrix[MAX][MAX];
    int vertices;
} Graph;

void initGraph(Graph* g, int v) {
    g->vertices = v;
    for (int i = 0; i < v; i++)
        for (int j = 0; j < v; j++)
            g->matrix[i][j] = 0;
}

void addEdge(Graph* g, int src, int dest) {
    g->matrix[src][dest] = 1;
    g->matrix[dest][src] = 1; // Undirected
}

void printGraph(Graph* g) {
    printf("Adjacency Matrix:\n   ");
    for (int i = 0; i < g->vertices; i++) printf("%2d", i);
    printf("\n");
    for (int i = 0; i < g->vertices; i++) {
        printf("%2d: ", i);
        for (int j = 0; j < g->vertices; j++)
            printf("%2d", g->matrix[i][j]);
        printf("\n");
    }
}

int main() {
    Graph g; initGraph(&g, 5);
    addEdge(&g, 0, 1); addEdge(&g, 0, 4);
    addEdge(&g, 1, 2); addEdge(&g, 1, 3);
    addEdge(&g, 1, 4); addEdge(&g, 2, 3);
    addEdge(&g, 3, 4);
    printGraph(&g);
    return 0;
}
// Output:
// Adjacency Matrix:
//     0 1 2 3 4
//  0: 0 1 0 0 1
//  1: 1 0 1 1 1
//  2: 0 1 0 1 0
//  3: 0 1 1 0 1
//  4: 1 1 0 1 0

#include <stdio.h>
#include <string.h>

#define MAX 200

int visited[MAX];

void dfs(int** grid, int node, int n) {
    visited[node] = 1;
    for (int j = 0; j < n; j++)
        if (grid[node][j] == 1 && !visited[j])
            dfs(grid, j, n);
}

int findCircleNum(int** isConnected, int n,
                  int* colSizes) {
    memset(visited, 0, sizeof(visited));
    int provinces = 0;
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfs(isConnected, i, n);
            provinces++;
        }
    }
    return provinces;
}

int main() {
    int n = 3;
    int r0[] = {1,1,0}, r1[] = {1,1,0}, r2[] = {0,0,1};
    int* grid[3] = {r0, r1, r2};
    int colSizes[3] = {3,3,3};
    printf("Provinces: %d\n",
           findCircleNum(grid, n, colSizes)); // 2
    return 0;
}
// Output: Provinces: 2
