#include <stdio.h>
#include <string.h>
#define MAXV 8

int adjMatrix[MAXV][MAXV];
int visited[MAXV];
int queue[MAXV];
int V;

void bfs(int start) {
    int front = 0, rear = 0;
    visited[start] = 1;
    queue[rear++]  = start;

    printf("BFS from %d: ", start);
    while (front < rear) {
        int v = queue[front++];
        printf("%d ", v);
        for (int i = 0; i < V; i++) {
            if (adjMatrix[v][i] && !visited[i]) {
                visited[i]    = 1;
                queue[rear++] = i;
            }
        }
    }
    printf("\n");
}

void addEdge(int s, int d) {
    adjMatrix[s][d] = adjMatrix[d][s] = 1;
}

int main() {
    V = 7;
    memset(adjMatrix, 0, sizeof(adjMatrix));
    memset(visited,   0, sizeof(visited));

    addEdge(0,1); addEdge(0,2);
    addEdge(1,3); addEdge(1,4);
    addEdge(2,5); addEdge(2,6);

    bfs(0);

    // BFS level-by-level
    memset(visited, 0, sizeof(visited));
    int front = 0, rear = 0;
    visited[0] = 1; queue[rear++] = 0;
    printf("BFS levels:\n");
    while (front < rear) {
        int sz = rear - front;
        printf("Level: ");
        for (int i = 0; i < sz; i++) {
            int v = queue[front++];
            printf("%d ", v);
            for (int j = 0; j < V; j++)
                if (adjMatrix[v][j] && !visited[j]) {
                    visited[j] = 1;
                    queue[rear++] = j;
                }
        }
        printf("\n");
    }
    return 0;
}
// Output:
// BFS from 0: 0 1 2 3 4 5 6
// BFS levels:
// Level: 0
// Level: 1 2
// Level: 3 4 5 6

#include <stdio.h>
#include <string.h>
#define MAXR 10
#define MAXC 10

typedef struct { int r, c; } Cell;

int orangesRotting(int** grid, int rows, int cols) {
    Cell queue[MAXR * MAXC];
    int front = 0, rear = 0;
    int fresh = 0;

    // Enqueue all initially rotten oranges
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            if (grid[i][j] == 2) queue[rear++] = (Cell){i,j};
            if (grid[i][j] == 1) fresh++;
        }

    if (fresh == 0) return 0;

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};
    int minutes = 0;

    while (front < rear) {
        int sz = rear - front;
        int spread = 0;
        for (int i = 0; i < sz; i++) {
            Cell curr = queue[front++];
            for (int d = 0; d < 4; d++) {
                int nr = curr.r + dr[d];
                int nc = curr.c + dc[d];
                if (nr>=0 && nr<rows && nc>=0 && nc<cols
                    && grid[nr][nc] == 1) {
                    grid[nr][nc] = 2;
                    queue[rear++] = (Cell){nr,nc};
                    fresh--;
                    spread = 1;
                }
            }
        }
        if (spread) minutes++;
    }
    return fresh == 0 ? minutes : -1;
}

int main() {
    int r = 3, c = 3;
    int row0[] = {2,1,1}, row1[] = {1,1,0}, row2[] = {0,1,1};
    int* grid[3] = {row0, row1, row2};
    printf("Minutes to rot all: %d\n",
           orangesRotting(grid, r, c)); // 4
    return 0;
}
// Output: Minutes to rot all: 4
