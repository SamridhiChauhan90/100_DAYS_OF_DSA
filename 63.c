#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXV 10

int adjMatrix[MAXV][MAXV];
int visited[MAXV];
int V;

void dfs(int v) {
    visited[v] = 1;
    printf("%d ", v);
    for (int i = 0; i < V; i++)
        if (adjMatrix[v][i] == 1 && !visited[i])
            dfs(i);
}

void addEdge(int src, int dest) {
    adjMatrix[src][dest] = 1;
    adjMatrix[dest][src] = 1;
}

int main() {
    V = 6;
    memset(adjMatrix, 0, sizeof(adjMatrix));
    memset(visited,   0, sizeof(visited));

    addEdge(0,1); addEdge(0,2);
    addEdge(1,3); addEdge(1,4);
    addEdge(2,5);

    printf("DFS from vertex 0: ");
    dfs(0);
    printf("\n");

    // DFS for disconnected graph
    memset(visited, 0, sizeof(visited));
    printf("DFS (all components): ");
    for (int i = 0; i < V; i++)
        if (!visited[i]) dfs(i);
    printf("\n");
    return 0;
}
// Output:
// DFS from vertex 0: 0 1 3 4 2 5
// DFS (all components): 0 1 3 4 2 5

#include <stdio.h>
#include <stdlib.h>

int rows, cols;

void dfs(int** image, int r, int c,
         int oldColor, int newColor) {
    if (r < 0 || r >= rows || c < 0 || c >= cols) return;
    if (image[r][c] != oldColor) return;
    if (image[r][c] == newColor) return;

    image[r][c] = newColor;
    // Flood all 4 directions
    dfs(image, r+1, c, oldColor, newColor);
    dfs(image, r-1, c, oldColor, newColor);
    dfs(image, r, c+1, oldColor, newColor);
    dfs(image, r, c-1, oldColor, newColor);
}

int** floodFill(int** image, int imageSize,
                int* colSize, int sr, int sc,
                int color, int* retSize,
                int** retColSize) {
    rows = imageSize;
    cols = colSize[0];
    int oldColor = image[sr][sc];
    if (oldColor != color)
        dfs(image, sr, sc, oldColor, color);
    *retSize    = imageSize;
    *retColSize = colSize;
    return image;
}

void printImage(int** img, int r, int c) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++)
            printf("%d ", img[i][j]);
        printf("\n");
    }
}

int main() {
    int r = 3, c = 3;
    int row0[] = {1,1,1}, row1[] = {1,1,0}, row2[] = {1,0,1};
    int* image[3] = {row0, row1, row2};
    int colSize[3] = {3,3,3};
    int retSize, *retCol;

    printf("Before:\n"); printImage(image, r, c);
    floodFill(image, r, colSize, 1, 1, 2,
              &retSize, &retCol);
    printf("After (flood from [1,1] with color 2):\n");
    printImage(image, r, c);
    return 0;
}
// Output:
// Before: 1 1 1 / 1 1 0 / 1 0 1
// After:  2 2 2 / 2 2 0 / 2 0 1