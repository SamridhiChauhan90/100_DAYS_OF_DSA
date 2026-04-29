#include <stdio.h>
#include <stdlib.h>

typedef struct AdjNode {
    int dest;
    struct AdjNode* next;
} AdjNode;

typedef struct {
    AdjNode** heads;
    int vertices;
} Graph;

Graph* createGraph(int v) {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    g->vertices = v;
    g->heads = (AdjNode**)calloc(v, sizeof(AdjNode*));
    return g;
}

void addEdge(Graph* g, int src, int dest) {
    // Add src -> dest
    AdjNode* n1 = (AdjNode*)malloc(sizeof(AdjNode));
    n1->dest = dest; n1->next = g->heads[src];
    g->heads[src] = n1;
    // Add dest -> src (undirected)
    AdjNode* n2 = (AdjNode*)malloc(sizeof(AdjNode));
    n2->dest = src; n2->next = g->heads[dest];
    g->heads[dest] = n2;
}

void printGraph(Graph* g) {
    printf("Adjacency List:\n");
    for (int i = 0; i < g->vertices; i++) {
        printf("%d -> ", i);
        AdjNode* curr = g->heads[i];
        while (curr) {
            printf("%d ", curr->dest);
            curr = curr->next;
        }
        printf("\n");
    }
}

int main() {
    Graph* g = createGraph(5);
    addEdge(g, 0, 1); addEdge(g, 0, 4);
    addEdge(g, 1, 2); addEdge(g, 1, 3);
    addEdge(g, 2, 3); addEdge(g, 3, 4);
    printGraph(g);
    return 0;
}
// Output:
// 0 -> 4 1
// 1 -> 3 2 0
// 2 -> 3 1
// 3 -> 4 2 1
// 4 -> 3 0

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#define MAX 1000

bool visited[MAX];

// rooms[i] = list of keys in room i
// roomSizes[i] = number of keys in room i
void dfs(int** rooms, int* roomSizes, int room) {
    visited[room] = true;
    for (int i = 0; i < roomSizes[room]; i++) {
        int nextRoom = rooms[room][i];
        if (!visited[nextRoom])
            dfs(rooms, roomSizes, nextRoom);
    }
}

bool canVisitAllRooms(int** rooms, int n, int* roomSizes) {
    memset(visited, 0, sizeof(visited));
    dfs(rooms, roomSizes, 0); // Start from room 0
    for (int i = 0; i < n; i++)
        if (!visited[i]) return false;
    return true;
}

int main() {
    // rooms = [[1],[2],[3],[]]
    int r0[] = {1}, r1[] = {2}, r2[] = {3}, r3[] = {};
    int* rooms[4]    = {r0, r1, r2, r3};
    int  sizes[4]    = {1, 1, 1, 0};
    printf("Can visit all rooms: %s\n",
           canVisitAllRooms(rooms, 4, sizes) ? "true" : "false");

    // rooms = [[1,3],[3,0,1],[2],[0]]
    int s0[] = {1,3}, s1[] = {3,0,1}, s2[] = {2}, s3[] = {0};
    int* rooms2[4] = {s0, s1, s2, s3};
    int  sizes2[4] = {2, 3, 1, 1};
    printf("Can visit all rooms: %s\n",
           canVisitAllRooms(rooms2, 4, sizes2) ? "true" : "false");
    return 0;
}
// Output:
// Can visit all rooms: true
// Can visit all rooms: false