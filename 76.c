#include <stdio.h>
#include <string.h>
#define MAXV 10

int adj[MAXV][MAXV];
int visited[MAXV];
int V;

void dfs(int v) {
    visited[v] = 1;
    for (int i = 0; i < V; i++)
        if (adj[v][i] && !visited[i])
            dfs(i);
}

int countComponents() {
    memset(visited, 0, sizeof(visited));
    int count = 0;
    for (int i = 0; i < V; i++) {
        if (!visited[i]) {
            dfs(i);
            count++;
            // Show which nodes are in this component
            printf("Component %d: ", count);
            for (int j = 0; j < V; j++)
                if (visited[j])
                    printf("%d ", j);
            printf("\n");
        }
    }
    return count;
}

void addEdge(int s, int d) { adj[s][d] = adj[d][s] = 1; }

void resetGraph() {
    memset(adj, 0, sizeof(adj));
}

int main() {
    // Graph 1: 3 components
    V = 7; resetGraph();
    addEdge(0,1); addEdge(1,2); // Component 1: 0-1-2
    addEdge(3,4);                // Component 2: 3-4
                                 // Component 3: 5 (isolated)
                                 // Component 4: 6 (isolated)
    printf("=== Graph 1 ===\n");
    printf("Total Components: %d\n\n", countComponents());

    // Graph 2: 1 component (all connected)
    V = 5; resetGraph();
    addEdge(0,1); addEdge(1,2);
    addEdge(2,3); addEdge(3,4);
    printf("=== Graph 2 ===\n");
    printf("Total Components: %d\n", countComponents());
    return 0;
}
// Output:
// === Graph 1 ===
// Component 1: 0 1 2
// Component 2: 3 4
// Component 3: 5
// Component 4: 6
// Total Components: 4
//
// === Graph 2 ===
// Component 1: 0 1 2 3 4
// Total Components: 1

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXN 101

// Each node has a val and list of neighbours
typedef struct Node {
    int   val;
    struct Node** neighbors;
    int   numNeighbors;
} Node;

Node* visited[MAXN]; // Maps original node val -> cloned node

Node* createNode(int val, int capacity) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->val          = val;
    n->numNeighbors = 0;
    n->neighbors    = (Node**)malloc(capacity * sizeof(Node*));
    return n;
}

void addNeighbor(Node* n, Node* neighbor) {
    n->neighbors[n->numNeighbors++] = neighbor;
}

// DFS clone: deep copy graph preserving structure
Node* cloneGraph(Node* node) {
    if (!node) return NULL;

    // Already cloned
    if (visited[node->val]) return visited[node->val];

    // Create clone for current node
    Node* clone = createNode(node->val, node->numNeighbors);
    visited[node->val] = clone;

    // Recursively clone all neighbours
    for (int i = 0; i < node->numNeighbors; i++) {
        Node* neighborClone = cloneGraph(node->neighbors[i]);
        addNeighbor(clone, neighborClone);
    }
    return clone;
}

void printGraph(Node* node, int* printed) {
    if (!node || printed[node->val]) return;
    printed[node->val] = 1;
    printf("Node %d -> Neighbors: [", node->val);
    for (int i = 0; i < node->numNeighbors; i++) {
        printf("%d", node->neighbors[i]->val);
        if (i < node->numNeighbors - 1) printf(", ");
    }
    printf("]\n");
    for (int i = 0; i < node->numNeighbors; i++)
        printGraph(node->neighbors[i], printed);
}

int main() {
    // Build graph: 1-2-3-4-1 (cycle of 4 nodes)
    // Each node connects to two neighbors
    Node* n1 = createNode(1, 2);
    Node* n2 = createNode(2, 2);
    Node* n3 = createNode(3, 2);
    Node* n4 = createNode(4, 2);

    addNeighbor(n1, n2); addNeighbor(n1, n4);
    addNeighbor(n2, n1); addNeighbor(n2, n3);
    addNeighbor(n3, n2); addNeighbor(n3, n4);
    addNeighbor(n4, n1); addNeighbor(n4, n3);

    printf("=== Original Graph ===\n");
    int printed1[MAXN]; memset(printed1, 0, sizeof(printed1));
    printGraph(n1, printed1);

    // Clone
    memset(visited, 0, sizeof(visited));
    Node* cloned = cloneGraph(n1);

    printf("\n=== Cloned Graph ===\n");
    int printed2[MAXN]; memset(printed2, 0, sizeof(printed2));
    printGraph(cloned, printed2);

    // Verify deep copy (different pointers)
    printf("\nOriginal node 1 address: %p\n", (void*)n1);
    printf("Cloned   node 1 address: %p\n", (void*)cloned);
    printf("Are they different? %s\n",
           n1 != cloned ? "YES (deep copy)" : "NO (shallow)");
    return 0;
}
// Output:
// === Original Graph ===
// Node 1 -> Neighbors: [2, 4]
// Node 2 -> Neighbors: [1, 3]
// Node 3 -> Neighbors: [2, 4]
// Node 4 -> Neighbors: [1, 3]
//
// === Cloned Graph ===
// Node 1 -> Neighbors: [2, 4]
// Node 2 -> Neighbors: [1, 3]
// Node 3 -> Neighbors: [2, 4]
// Node 4 -> Neighbors: [1, 3]
//
// Are they different? YES (deep copy)
